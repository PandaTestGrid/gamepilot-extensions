"""PerfDeck 自带的 iOS 按 IP 直连隧道守护进程（管理员、建 TUN）。

守护进程，管理员、建 TUN。

方案来源： yunzhen.chen
"""

from __future__ import annotations

import argparse
import asyncio
import ctypes
import inspect
import json
import logging
import os
import plistlib
import sys
import time
import warnings
from contextlib import asynccontextmanager, suppress
from pathlib import Path
from urllib.parse import parse_qs, urlencode, urlsplit
from urllib.request import urlopen
from urllib.error import URLError

_HAPPYCLIENT = Path(__file__).resolve().parents[2]
if str(_HAPPYCLIENT) not in sys.path:
    sys.path.insert(0, str(_HAPPYCLIENT))

if sys.platform == "win32":
    with warnings.catch_warnings():
        warnings.simplefilter("ignore", category=DeprecationWarning)
        asyncio.set_event_loop_policy(asyncio.WindowsSelectorEventLoopPolicy())

log = logging.getLogger("ios_direct")

DIRECT_TUNNEL_HOST = "127.0.0.1"
DIRECT_TUNNEL_PORT = 49152
DIRECT_TUNNEL_URL = f"http://{DIRECT_TUNNEL_HOST}:{DIRECT_TUNNEL_PORT}/"
DIRECT_INTERFACE_PREFIX = "direct-"
HEARTBEAT_SERVICE = "com.apple.mobile.heartbeat"
REMOTE_PAIRING_PORT = 49152
MODE_LOCKDOWN = "lockdown"
MODE_REMOTE_PAIRING = "remotepairing"
_HEARTBEAT_WARMUP_SECONDS = 1.5
_RETRY_SECONDS = 3.0
_CONNECT_TIMEOUT_SECONDS = 15.0


def normalize_udid(udid: str) -> str:
    return str(udid or "").replace("-", "").upper()


async def _maybe_await(value):
    return await value if inspect.isawaitable(value) else value


def _is_admin() -> bool:
    if sys.platform != "win32":
        return os.geteuid() == 0 if hasattr(os, "geteuid") else True
    try:
        return bool(ctypes.windll.shell32.IsUserAnAdmin())
    except Exception:
        return False


def _pair_record_dirs() -> list[str]:
    dirs: list[str] = []
    if sys.platform == "win32":
        program_data = os.environ.get("ProgramData") or os.environ.get("ALLUSERSPROFILE") or ""
        if program_data:
            dirs.append(os.path.join(program_data, "Apple", "Lockdown"))
    dirs.append(os.path.join(os.path.expanduser("~"), ".pymobiledevice3"))
    return dirs


def load_pair_record(udid: str) -> dict | None:
    for folder in _pair_record_dirs():
        path = os.path.join(folder, f"{udid}.plist")
        try:
            with open(path, "rb") as fh:
                record = plistlib.load(fh)
        except (OSError, plistlib.InvalidFileException, ValueError):
            continue
        if isinstance(record, dict) and record.get("HostID"):
            return record
    return None


def has_remote_pair_record(udid: str) -> bool:
    try:
        from pymobiledevice3.common import get_home_folder
        from pymobiledevice3.pair_records import get_remote_pairing_record_filename

        return (get_home_folder() / f"{get_remote_pairing_record_filename(udid)}.plist").is_file()
    except Exception:
        return Path.home().joinpath(".pymobiledevice3", f"remote_{udid}.plist").is_file()


def _patch_lockdown() -> None:
    from pymobiledevice3.lockdown import LockdownClient

    if getattr(LockdownClient, "_perfdeck_direct_patched", False):
        return

    original_validate = LockdownClient.validate_pairing

    async def _request(self, request: str, options: dict | None = None, verify_request: bool = True) -> dict:
        message = {"Label": self.label, "Request": request}
        if options:
            message.update(options)
        response = await self.service.send_recv_plist(message)
        return self._verify_request_response(request, response, verify_request=verify_request)

    async def validate_pairing(self):
        values = dict(self.all_values or {})
        if not values.get("ProductVersion"):
            values["ProductVersion"] = "17.0"
            self.all_values = values
        return await original_validate(self)

    LockdownClient._request = _request
    LockdownClient.validate_pairing = validate_pairing
    LockdownClient._perfdeck_direct_patched = True


async def create_tcp_lockdown(udid: str, ip: str):
    from pymobiledevice3.lockdown import create_using_tcp

    _patch_lockdown()
    record = load_pair_record(udid)
    if record is None:
        raise RuntimeError(f"no lockdown pair record for {udid}")
    lockdown = await _maybe_await(create_using_tcp(
        hostname=ip, identifier=udid, autopair=False, pair_record=record,
    ))
    if not getattr(lockdown, "paired", False):
        with suppress(Exception):
            await _maybe_await(lockdown.close())
        raise RuntimeError(f"pair record rejected by {udid} at {ip}")
    return lockdown


async def create_remote_pairing_service(udid: str, ip: str):
    from pymobiledevice3.remote.tunnel_service import create_core_device_tunnel_service_using_remotepairing

    if not has_remote_pair_record(udid):
        raise RuntimeError(f"no RemotePairing record for {udid}")
    return await create_core_device_tunnel_service_using_remotepairing(
        udid, ip, REMOTE_PAIRING_PORT, autopair=False,
    )


@asynccontextmanager
async def _start_lockdown_tcp_tunnel(service, udid: str):
    from pymobiledevice3.remote.tunnel_service import RemotePairingTcpTunnel

    tunnel = RemotePairingTcpTunnel(service=service)
    try:
        handshake = await tunnel.request_tunnel_establish()
        tunnel.start_tunnel(
            handshake["clientParameters"]["address"],
            handshake["clientParameters"]["mtu"],
            interface_name=f"hpdirect-{normalize_udid(udid)[-8:]}",
        )
    except Exception:
        with suppress(Exception):
            await tunnel.stop_tunnel()
        raise
    try:
        yield tunnel, str(handshake["serverAddress"]), int(handshake["serverRSDPort"])
    finally:
        with suppress(Exception):
            await tunnel.stop_tunnel()


async def _heartbeat_loop(lockdown, udid: str) -> None:
    service = await lockdown.start_lockdown_service(HEARTBEAT_SERVICE)
    try:
        while True:
            await service.recv_plist()
            await service.send_plist({"Command": "Polo"})
    finally:
        with suppress(Exception):
            await _maybe_await(service.close())


class DirectTunnelDaemon:
    def __init__(self, devices: dict[str, str]) -> None:
        self._devices = dict(devices)
        self._tunnels: dict[str, dict] = {}
        self._errors: dict[str, str] = {}
        self._tasks: dict[str, asyncio.Task] = {}
        self._modes: dict[str, str] = {}
        self._shutdown = asyncio.Event()

    def status(self) -> dict[str, dict]:
        return {
            udid: {
                "ip": ip,
                "state": "up" if udid in self._tunnels else "connecting",
                "mode": (self._tunnels.get(udid) or {}).get("mode") or self._modes.get(udid, ""),
                "error": self._errors.get(udid, ""),
            }
            for udid, ip in self._devices.items()
        }

    async def add_device(self, udid: str, ip: str) -> None:
        if self._devices.get(udid) == ip and udid in self._tasks and not self._tasks[udid].done():
            return
        await self.remove_device(udid)
        self._devices[udid] = ip
        self._tasks[udid] = asyncio.create_task(self._device_loop(udid, ip), name=f"direct-{udid}")
        log.info("[%s] registered via %s", udid, ip)

    async def remove_device(self, udid: str) -> None:
        task = self._tasks.pop(udid, None)
        self._devices.pop(udid, None)
        self._errors.pop(udid, None)
        if task is not None:
            task.cancel()
            await asyncio.gather(task, return_exceptions=True)

    def snapshot(self) -> dict[str, list[dict]]:
        return {udid: [dict(entry)] for udid, entry in self._tunnels.items()}

    @asynccontextmanager
    async def _open_lockdown_tunnel(self, udid: str, ip: str):
        from pymobiledevice3.remote.tunnel_service import CoreDeviceTunnelProxy

        lockdown = None
        service = None
        heartbeat: asyncio.Task | None = None
        try:
            lockdown = await asyncio.wait_for(create_tcp_lockdown(udid, ip), timeout=_CONNECT_TIMEOUT_SECONDS)
            heartbeat = asyncio.create_task(_heartbeat_loop(lockdown, udid), name=f"heartbeat-{udid}")
            await asyncio.sleep(_HEARTBEAT_WARMUP_SECONDS)
            if heartbeat.done():
                heartbeat.result()
            service = await lockdown.start_lockdown_service(CoreDeviceTunnelProxy.SERVICE_NAME)
            async with _start_lockdown_tcp_tunnel(service, udid) as (tunnel, address, port):
                yield tunnel, address, port, heartbeat
        finally:
            if heartbeat is not None:
                heartbeat.cancel()
                with suppress(asyncio.CancelledError, Exception):
                    await heartbeat
            for closable in (service, lockdown):
                if closable is not None:
                    with suppress(Exception):
                        await _maybe_await(closable.close())

    @asynccontextmanager
    async def _open_remote_pairing_tunnel(self, udid: str, ip: str):
        service = await asyncio.wait_for(create_remote_pairing_service(udid, ip), timeout=_CONNECT_TIMEOUT_SECONDS)
        try:
            async with service.start_tcp_tunnel() as result:
                yield result.client, str(result.address), int(result.port), None
        finally:
            with suppress(Exception):
                await service.close()

    def _alternate_mode(self, udid: str, mode: str) -> str:
        if mode == MODE_LOCKDOWN and has_remote_pair_record(udid):
            return MODE_REMOTE_PAIRING
        if mode == MODE_REMOTE_PAIRING and load_pair_record(udid) is not None:
            return MODE_LOCKDOWN
        return ""

    async def _device_loop(self, udid: str, ip: str) -> None:
        mode = self._modes.get(udid) or (
            MODE_LOCKDOWN if load_pair_record(udid) is not None else MODE_REMOTE_PAIRING
        )
        while True:
            was_up = False
            opener = self._open_remote_pairing_tunnel if mode == MODE_REMOTE_PAIRING else self._open_lockdown_tunnel
            try:
                async with opener(udid, ip) as (tunnel, address, port, heartbeat):
                    was_up = True
                    self._modes[udid] = mode
                    self._tunnels[udid] = {
                        "tunnel-address": address,
                        "tunnel-port": port,
                        "interface": f"{DIRECT_INTERFACE_PREFIX}{ip}",
                        "ip": ip,
                        "mode": mode,
                        "since": time.strftime("%Y-%m-%d %H:%M:%S"),
                    }
                    self._errors.pop(udid, None)
                    log.info("[%s] tunnel up via %s (%s) --rsd %s %s", udid, ip, mode, address, port)
                    closed = asyncio.create_task(tunnel.wait_closed())
                    waiters = {closed} if heartbeat is None else {closed, heartbeat}
                    done, _ = await asyncio.wait(waiters, return_when=asyncio.FIRST_COMPLETED)
                    closed.cancel()
                    if heartbeat is not None and heartbeat in done and heartbeat.exception() is not None:
                        log.warning("[%s] heartbeat lost: %r", udid, heartbeat.exception())
                log.warning("[%s] tunnel closed", udid)
            except asyncio.CancelledError:
                raise
            except Exception as exc:
                self._errors[udid] = f"{mode}: {type(exc).__name__}: {exc}"
                log.warning("[%s] tunnel via %s (%s) failed: %r", udid, ip, mode, exc)
            finally:
                self._tunnels.pop(udid, None)
            if not was_up:
                other = self._alternate_mode(udid, mode)
                if other:
                    log.info("[%s] %s failed, trying %s", udid, mode, other)
                    mode = other
            await asyncio.sleep(_RETRY_SECONDS)

    async def _handle_http(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter) -> None:
        try:
            request_line = await asyncio.wait_for(reader.readline(), timeout=5.0)
            while True:
                line = await asyncio.wait_for(reader.readline(), timeout=5.0)
                if line in (b"\r\n", b"\n", b""):
                    break
            parts = request_line.decode("latin-1", "replace").split()
            path = parts[1] if len(parts) >= 2 else "/"
            url = urlsplit(path)
            route = url.path
            query = {k: v[0] for k, v in parse_qs(url.query).items() if v}
            if route == "/":
                status, body = "200 OK", json.dumps(self.snapshot()).encode("utf-8")
            elif route == "/status":
                status, body = "200 OK", json.dumps(self.status()).encode("utf-8")
            elif route == "/add" and query.get("udid") and query.get("ip"):
                await self.add_device(query["udid"].strip(), query["ip"].strip())
                status, body = "200 OK", json.dumps(self.status()).encode("utf-8")
            elif route == "/remove" and query.get("udid"):
                await self.remove_device(query["udid"].strip())
                status, body = "200 OK", json.dumps(self.status()).encode("utf-8")
            elif route == "/shutdown":
                status, body = "200 OK", b'{"shutdown": true}'
                self._shutdown.set()
            else:
                status, body = "404 Not Found", b"{}"
            writer.write(
                f"HTTP/1.1 {status}\r\nContent-Type: application/json\r\n"
                f"Content-Length: {len(body)}\r\nConnection: close\r\n\r\n".encode("ascii") + body,
            )
            await writer.drain()
        except Exception:
            pass
        finally:
            with suppress(Exception):
                writer.close()

    async def run(self) -> None:
        server = await asyncio.start_server(self._handle_http, DIRECT_TUNNEL_HOST, DIRECT_TUNNEL_PORT)
        log.info("listening on %s", DIRECT_TUNNEL_URL)
        for udid, ip in list(self._devices.items()):
            await self.add_device(udid, ip)
        try:
            async with server:
                await self._shutdown.wait()
        finally:
            for udid in list(self._tasks):
                await self.remove_device(udid)


def parse_device_specs(specs: list[str]) -> dict[str, str]:
    devices: dict[str, str] = {}
    for spec in specs:
        text = str(spec or "")
        udid, sep, ip = text.partition("@" if "@" in text else "=")
        udid, ip = udid.strip(), ip.strip()
        if not sep or not udid or not ip:
            raise ValueError(f"invalid --device {spec!r}")
        devices[udid] = ip
    return devices


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="PerfDeck iOS direct-IP tunnel")
    parser.add_argument("--device", action="append", default=[], metavar="UDID@IP", required=True)
    args = parser.parse_args(argv)

    logging.basicConfig(level=logging.INFO, format="%(asctime)s [%(levelname)s] %(message)s")
    devices = parse_device_specs(args.device)
    if not _is_admin():
        log.error("administrator required; run this process as admin")
        return 2
    try:
        with urlopen(DIRECT_TUNNEL_URL, timeout=1.0) as resp:
            resp.read()
        log.error("another daemon already on %s", DIRECT_TUNNEL_URL)
        return 3
    except (URLError, OSError, TimeoutError):
        pass
    try:
        asyncio.run(DirectTunnelDaemon(devices).run())
    except KeyboardInterrupt:
        pass
    return 0


if __name__ == "__main__":
    sys.exit(main())
