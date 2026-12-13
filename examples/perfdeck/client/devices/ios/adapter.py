"""iOS 设备适配器"""

from __future__ import annotations

import asyncio
import contextlib
import sys
import threading
import time
import traceback
from typing import Any, Optional

from ..base import Device, DevicePlatform, DeviceAdapter
from . import init as ios_init
from log import log
from notification import StatusLevel, notify

_suppress = contextlib.suppress
_usbmux_list_logged = False
_ios_device_error_logged: set[str] = set()


def _run_async(coro):
    try:
        loop = asyncio.get_running_loop()
    except RuntimeError:
        loop = None
    if loop and loop.is_running():
        new_loop = asyncio.new_event_loop()
        try:
            return new_loop.run_until_complete(coro)
        finally:
            new_loop.close()
    else:
        return asyncio.run(coro)


class IOSAdapter(DeviceAdapter):

    def __init__(
        self,
        device_id: Optional[str] = None,
        config: Optional[dict[str, Any]] = None,
    ) -> None:
        super().__init__(device_id, config)
        self._lockdown = None
        self._service_provider = None
        self._rsd_address: tuple[str, int] | None = None
        self._legacy_wifi_ip: str = ""
        self._ios_version: str = ""
        self._collection_thread: Optional[threading.Thread] = None
        self._collection_loop: Optional[asyncio.AbstractEventLoop] = None
        self._stop_event: Optional[asyncio.Event] = None
        self._metrics_changed: Optional[asyncio.Event] = None
        self._loop_ready = threading.Event()
        self._collectors = []
        self._enabled_keys: set[str] = set()
        self._screenshot_interval_ms: int = 1000
        self._sample_count: int = 0
        self._last_sample_log_mono: float = 0.0
        self._collection_error: str | None = None
        self._collection_failed = threading.Event()
        self._test_mode = None
        if self._config:
            raw = str(self._config.get("test_mode") or "").strip().lower()
            if raw in ("wifi", "usb"):
                from test_spec import TestMode
                self._test_mode = TestMode(raw)

        if self._device_id:
            self._fetch_basic_info()

    @property
    def platform(self) -> DevicePlatform:
        return DevicePlatform.IOS

    @staticmethod
    def list_devices() -> list[Device]:
        from .direct import list_direct_tunnels, normalize_udid
        from .tunnel import log_tunnel_binary_probe

        log_tunnel_binary_probe()

        devices: list[Device] = []
        try:
            from pymobiledevice3.usbmux import list_devices as usbmux_list_devices
            from pymobiledevice3.lockdown import create_using_usbmux
        except ImportError as exc:
            log(f"iOS 列举依赖缺失: {exc}")
            usbmux_list_devices = None  # type: ignore[assignment]
            create_using_usbmux = None  # type: ignore[assignment]

        async def _list_usb():
            if usbmux_list_devices is None:
                return
            usb_devs = await usbmux_list_devices()
            global _usbmux_list_logged
            if not _usbmux_list_logged:
                _usbmux_list_logged = True
                log(
                    f"iOS usbmux 枚举到 {len(usb_devs)} 台: "
                    f"{[getattr(d, 'serial', '?') for d in usb_devs]}"
                )
            for dev in usb_devs:
                try:
                    lockdown = await create_using_usbmux(serial=dev.serial)
                    is_wifi = str(getattr(dev, "connection_type", "") or "") == "Network"
                    devices.append(Device(
                        platform=DevicePlatform.IOS,
                        device_id=dev.serial,
                        model=lockdown.product_type,
                        name=lockdown.display_name,
                        brand="Apple",
                        is_wifi=is_wifi,
                        extra={
                            "ios_version": lockdown.product_version,
                            "connection_type": getattr(dev, "connection_type", ""),
                        },
                    ))
                except Exception as exc:
                    serial = str(getattr(dev, "serial", "?") or "?")
                    if serial not in _ios_device_error_logged:
                        _ios_device_error_logged.add(serial)
                        log(f"iOS 设备 {serial} 读取失败: {exc}")
                    continue

        try:
            _run_async(_list_usb())
        except Exception as exc:
            log(f"iOS usbmux 列举失败: {exc}")

        tunnels = list_direct_tunnels() or {}
        seen_wifi = {normalize_udid(d.device_id) for d in devices if d.is_wifi}
        for key, entries in tunnels.items():
            if not entries or normalize_udid(key) in seen_wifi:
                continue
            entry = dict(entries[0])
            usb_hit = next(
                (d for d in devices if normalize_udid(d.device_id) == normalize_udid(key)),
                None,
            )
            devices.append(Device(
                platform=DevicePlatform.IOS,
                device_id=str(usb_hit.device_id if usb_hit else key),
                model=usb_hit.model if usb_hit else None,
                name=usb_hit.name if usb_hit else None,
                brand="Apple",
                is_wifi=True,
                extra={
                    "connection_type": "Direct",
                    "ip": str(entry.get("ip") or ""),
                    "ios_version": (usb_hit.extra or {}).get("ios_version") if usb_hit else "",
                },
            ))
        return devices

    def get_package_list(self):
        from ..app_entry import AppEntry

        def _ios_visible_app(bundle_id: str, info: dict) -> bool:
            ident = (bundle_id or "").strip()
            if not ident:
                return False
            lowered = ident.lower()
            if lowered.endswith(".xctrunner") or "webdriveragent" in lowered:
                return False
            app_type = str(info.get("ApplicationType") or info.get("Type") or "").strip()
            return not app_type or app_type == "User"

        async def _via_instproxy(provider) -> dict[str, dict]:
            from pymobiledevice3.lockdown import LockdownClient
            from pymobiledevice3.services.installation_proxy import InstallationProxyService

            service = InstallationProxyService(lockdown=provider)
            if isinstance(provider, LockdownClient) and (getattr(provider, "pair_record", None) or {}).get("EscrowBag"):
                service._include_escrow_bag = True
            async with service:
                apps = await asyncio.wait_for(
                    service.get_apps(application_type="User"),
                    timeout=20,
                )
            return apps if isinstance(apps, dict) else {}

        async def _via_dvt(provider) -> dict[str, dict]:
            from pymobiledevice3.services.dvt.instruments.application_listing import ApplicationListing
            from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider

            async with DvtProvider(provider) as dvt:
                async with ApplicationListing(dvt) as listing:
                    apps = await asyncio.wait_for(listing.applist(), timeout=20)
            result: dict[str, dict] = {}
            for app in apps or []:
                if not isinstance(app, dict):
                    continue
                app_type = str(app.get("Type") or app.get("ApplicationType") or "").strip()
                if app_type and app_type != "User":
                    continue
                bid = app.get("CFBundleIdentifier") or app.get("BundleIdentifier")
                if bid:
                    result[str(bid)] = app
            return result

        async def _read_icons(provider, bundle_ids: list[str]) -> dict[str, bytes]:
            try:
                from pymobiledevice3.services.springboard import SpringBoardServicesService
            except Exception:
                return {}
            icons: dict[str, bytes] = {}
            try:
                async with SpringBoardServicesService(lockdown=provider) as service:
                    for bid in bundle_ids:
                        try:
                            png = await service.get_icon_pngdata(bid)
                        except Exception:
                            continue
                        if isinstance(png, (bytes, bytearray, memoryview)) and png:
                            icons[bid] = bytes(png)
            except Exception as exc:
                log(f"iOS SpringBoard 读图标失败: {type(exc).__name__}: {exc!r}")
            return icons

        async def _get_apps():
            provider = await self._connect_lockdown_or_rsd()
            try:
                # iOS 16 无线 TCP 上 installation_proxy SSL 后会立刻被掐断；DVT 可用。
                if self._wants_wifi_lockdown():
                    log("iOS 经 DVT 获取应用列表")
                    apps = await _via_dvt(provider)
                else:
                    try:
                        apps = await _via_instproxy(provider)
                    except Exception as exc:
                        log(f"iOS installation_proxy 失败，改走 DVT: {type(exc).__name__}: {exc!r}")
                        apps = await _via_dvt(provider)
                visible = {
                    str(bundle_id).strip(): raw
                    for bundle_id, raw in (apps or {}).items()
                    if _ios_visible_app(str(bundle_id), raw if isinstance(raw, dict) else {})
                }
                icons = await _read_icons(provider, list(visible.keys()))
                return visible, icons
            finally:
                await self._aclose(provider)

        try:
            apps, icons = _run_async(_get_apps())
        except Exception as exc:
            log(f"iOS 获取应用列表失败: {type(exc).__name__}: {exc!r}")
            return []
        entries: list[AppEntry] = []
        for bundle_id, raw in (apps or {}).items():
            ident = str(bundle_id or "").strip()
            if not ident:
                continue
            info = raw if isinstance(raw, dict) else {}
            name = str(
                info.get("CFBundleDisplayName")
                or info.get("CFBundleName")
                or ""
            ).strip()
            app_type = str(
                info.get("ApplicationType") or info.get("Type") or ""
            ).strip()
            if ident.lower().endswith(".xctrunner") or "webdriveragent" in ident.lower():
                continue
            if app_type and app_type != "User":
                continue
            entries.append(
                AppEntry(
                    id=ident,
                    name=name,
                    icon_png=icons.get(ident),
                    app_type=app_type or "User",
                )
            )
        entries.sort(key=lambda item: item.sort_key())
        log(f"iOS 应用列表 {len(entries)} 个")
        return entries

    async def _aclose(self, obj) -> None:
        close = getattr(obj, "close", None) or getattr(obj, "aclose", None)
        if close is None:
            return
        with _suppress(Exception):
            result = close()
            if asyncio.iscoroutine(result):
                await result

    def _wifi_ip(self) -> str:
        from .direct import load_saved_ip

        return str(
            getattr(self, "_legacy_wifi_ip", "")
            or (self._config or {}).get("device_ip")
            or load_saved_ip(str(self._device_id or ""))
            or ""
        ).strip()

    async def _connect_wifi_lockdown(self):
        from pymobiledevice3.lockdown import create_using_usbmux
        from .direct import create_tcp_lockdown

        try:
            log(f"iOS 尝试 usbmux Network lockdown: {self._device_id}")
            return await asyncio.wait_for(
                create_using_usbmux(serial=self._device_id, connection_type="Network"),
                timeout=3,
            )
        except TypeError:
            try:
                return await asyncio.wait_for(
                    create_using_usbmux(serial=self._device_id),
                    timeout=3,
                )
            except Exception as exc:
                log(f"iOS usbmux lockdown 失败: {type(exc).__name__}: {exc!r}")
        except Exception as exc:
            log(f"iOS usbmux Network 失败: {type(exc).__name__}: {exc!r}")

        ip = self._wifi_ip()
        if not ip:
            raise RuntimeError("WiFi lockdown 不可用：usbmux Network 失败且没有设备 IP")
        log(f"iOS 使用 TCP lockdown: {self._device_id}@{ip}")
        return await asyncio.wait_for(
            create_tcp_lockdown(str(self._device_id), ip),
            timeout=15,
        )

    def _wants_wifi_lockdown(self) -> bool:
        from test_spec import TestMode

        if self._rsd_address:
            return False
        if getattr(self, "_legacy_wifi_ip", ""):
            return True
        mode = getattr(self, "_test_mode", None)
        mode_val = mode.value if hasattr(mode, "value") else str(mode or "")
        return self._is_wifi_connected or mode_val == TestMode.WIFI.value

    async def _connect_lockdown_or_rsd(self):
        from pymobiledevice3.lockdown import create_using_usbmux
        from pymobiledevice3.remote.remote_service_discovery import RemoteServiceDiscoveryService
        from .direct import get_direct_rsd_address
        from .tunnel import get_rsd_address

        # 拔线后 USB HappyIOSTunnel 的 RSD 已死，优先用还活着的直连隧道。
        addr = (
            get_direct_rsd_address(str(self._device_id or ""))
            or get_rsd_address(str(self._device_id or ""))
            or self._rsd_address
        )
        if addr:
            try:
                rsd = RemoteServiceDiscoveryService(addr)
                await rsd.connect()
                self._rsd_address = addr
                return rsd
            except Exception as exc:
                log(f"iOS RSD 不可用，改走 lockdown: {type(exc).__name__}: {exc}")
                if addr == self._rsd_address:
                    self._rsd_address = None

        if self._wants_wifi_lockdown():
            return await self._connect_wifi_lockdown()
        return await create_using_usbmux(serial=self._device_id)

    def _fetch_basic_info(self) -> None:
        from .direct import get_direct_tunnel
        from test_spec import TestMode

        entry = get_direct_tunnel(str(self._device_id or ""))
        if entry or self._test_mode == TestMode.WIFI:
            if entry:
                self._is_wifi_connected = True
                self._rsd_address = (
                    str(entry["tunnel-address"]), int(entry["tunnel-port"]),
                ) if entry.get("tunnel-address") else None
        try:
            from pymobiledevice3.lockdown import create_using_usbmux
            from pymobiledevice3.usbmux import list_devices as usbmux_list_devices
        except ImportError:
            if not self._device_info:
                self._device_info = {"serial_no": self._device_id, "brand": "Apple"}
            return

        async def _get_info():
            for dev in await usbmux_list_devices():
                if dev.serial == self._device_id:
                    if not self._is_wifi_connected:
                        self._is_wifi_connected = (dev.connection_type == "Network")
                    break

            lockdown = await create_using_usbmux(serial=self._device_id)
            return {
                "serial_no": self._device_id,
                "name": lockdown.display_name,
                "model": lockdown.product_type,
                "brand": "Apple",
                "ios_version": lockdown.product_version,
            }

        try:
            self._device_info = _run_async(_get_info())
            self._ios_version = self._device_info.get("ios_version", "")
        except Exception:
            info = {"serial_no": self._device_id, "brand": "Apple"}
            if entry:
                info["ip"] = str(entry.get("ip") or "")
                info["connection"] = "wifi"
            saved_ip = self._wifi_ip()
            if saved_ip and not info.get("ip"):
                try:
                    from .direct import create_tcp_lockdown

                    lockdown = _run_async(create_tcp_lockdown(str(self._device_id), saved_ip))
                    info.update({
                        "name": lockdown.display_name,
                        "model": lockdown.product_type,
                        "ios_version": lockdown.product_version,
                        "ip": saved_ip,
                        "connection": "wifi",
                    })
                    self._ios_version = lockdown.product_version
                    close = getattr(lockdown, "close", None)
                    if close is not None:
                        with _suppress(Exception):
                            result = close()
                            if asyncio.iscoroutine(result):
                                _run_async(result)
                except Exception:
                    info["ip"] = saved_ip
                    info["connection"] = "wifi"
            self._device_info = info

    def set_test_mode(self, test_mode) -> None:
        from test_spec import TestMode

        # TestMode 是 str Enum，isinstance(mode, str) 恒为真；
        # Python 3.13 上 str(TestMode.WIFI) 是 "TestMode.WIFI" 而不是 "wifi"。
        if not isinstance(test_mode, TestMode):
            raw = getattr(test_mode, "value", test_mode)
            test_mode = TestMode(str(raw).strip().lower())
        self._test_mode = test_mode
        if self._config is not None:
            self._config["test_mode"] = test_mode.value

    def init_device(self) -> None:
        ios_init.init_ios_device(self)
        if self._config:
            self._case_name = self._config.get("case_name") or ""
            # 命令行模式：从 config 读取指标并启用
            for key in self._config.get("metrics", []):
                self.enable_metric(True, key)

    # ------------------------------------------------------------------
    # MetricRegistry 接口
    # ------------------------------------------------------------------

    def get_metric_defs(self):
        from metric import IOS_STATIC_METRICS
        return list(IOS_STATIC_METRICS)

    def parse_to_samples(self, raw_data):
        return []

    # ------------------------------------------------------------------
    # 指标开关（服务级启停）
    # ------------------------------------------------------------------

    def enable_metric(self, enabled: bool, metric_key) -> None:
        """启用/禁用指标。测试运行中会动态启停对应 collector。"""
        key = str(metric_key) if not isinstance(metric_key, str) else metric_key
        if enabled:
            self._enabled_keys.add(key)
        else:
            self._enabled_keys.discard(key)

        if self._collection_loop and self._metrics_changed:
            self._collection_loop.call_soon_threadsafe(self._metrics_changed.set)

    def enable_gpu_metric(self, enable: bool, group_id: int, metric_id: int) -> None:
        pass

    def get_gpu_counter_metrics(self):
        return None

    # ------------------------------------------------------------------
    # 采集控制
    # ------------------------------------------------------------------

    def start_collection(self) -> None:
        case = self._case_name or self._config.get("case_name", "")
        pkg = self._config.get("package", "")
        test_mode = "wifi" if self._is_wifi_connected else "usb"
        self.begin_database_session(
            case_name=case,
            package_name=pkg,
            test_mode=test_mode,
        )
        # stop_event 必须在采集线程的 event loop 上创建；跨线程 set 用 call_soon_threadsafe
        self._stop_event = None
        self._loop_ready.clear()
        self._sample_count = 0
        self._last_sample_log_mono = 0.0
        self._collection_error = None
        self._collection_failed.clear()
        log(
            f"iOS 启动采集线程: device={self._device_id}, bundle={pkg or '(empty)'}, "
            f"metrics={sorted(self._enabled_keys)}, mode={test_mode}"
        )
        self._collection_thread = threading.Thread(
            target=self._collection_worker, daemon=True, name="ios-collector"
        )
        self._collection_thread.start()

    def has_collection_failed(self) -> bool:
        return self._collection_failed.is_set()

    def get_collection_error(self) -> str | None:
        return self._collection_error

    def stop_collection(self) -> None:
        if self._collection_thread and self._collection_thread.is_alive():
            self._loop_ready.wait(timeout=5.0)
        loop = self._collection_loop
        ev = self._stop_event
        if loop is not None and ev is not None:
            try:
                loop.call_soon_threadsafe(ev.set)
            except RuntimeError:
                with _suppress(Exception):
                    ev.set()
        elif ev is not None:
            with _suppress(Exception):
                ev.set()
        if self._collection_thread:
            self._collection_thread.join(timeout=15)
            if self._collection_thread.is_alive():
                log("iOS 采集线程停止超时，继续收尾导出")
            self._collection_thread = None
        if self._collection_error:
            log(f"iOS 采集异常摘要: {self._collection_error}")
        log(f"iOS 停止采集: 累计样本 {self._sample_count} 条")
        self.finish_database_session()

    def _collection_worker(self) -> None:
        loop = asyncio.new_event_loop()
        asyncio.set_event_loop(loop)
        self._collection_loop = loop

        def _silence_eof_error(loop, context):
            exc = context.get("exception")
            if exc and isinstance(exc, AssertionError) and "feed_data after feed_eof" in str(exc):
                return
            if exc and isinstance(exc, ConnectionResetError):
                return
            msg = context.get("message") or (str(exc) if exc else str(context))
            log(f"iOS 采集 loop 异常: {msg}")
            loop.default_exception_handler(context)

        loop.set_exception_handler(_silence_eof_error)
        try:
            loop.run_until_complete(self._async_collect())
        except Exception as e:
            self._collection_error = f"{type(e).__name__}: {e}"
            stack = "".join(traceback.format_exception(type(e), e, e.__traceback__))
            log(f"iOS 采集线程失败: {self._collection_error}")
            log(f"iOS 采集线程堆栈:\n{stack}")
            traceback.print_exc(file=sys.stderr)
            self._collection_failed.set()
        finally:
            self._loop_ready.clear()
            self._collectors = []
            self._collection_loop = None
            self._stop_event = None
            _pending = asyncio.all_tasks(loop)
            for t in _pending:
                t.cancel()
            if _pending:
                with _suppress(Exception):
                    loop.run_until_complete(asyncio.gather(*_pending, return_exceptions=True))
            loop.close()

    def _on_collector_samples(self, samples) -> None:
        """Collector 回调：缓存+持久化+转发 UI。"""
        if not samples:
            return
        self.collect_samples(samples)
        self._sample_count += len(samples)
        now = time.monotonic()
        if self._last_sample_log_mono <= 0.0:
            keys = ",".join(sorted({s.key for s in samples}))
            log(f"iOS 首批样本已到达: {len(samples)} 条 ({keys})，累计 {self._sample_count}")
            self._last_sample_log_mono = now
        elif now - self._last_sample_log_mono >= 5.0:
            log(f"iOS 采集中: 累计 {self._sample_count} 条样本")
            self._last_sample_log_mono = now
        if self._process_data_callback:
            self._process_data_callback(samples)

    def _on_screenshot_saved(self, png_path: str, timestamp_ns: int) -> None:
        """截图保存后记录（基类自动处理持久化+UI回调）。"""
        self.record_screenshot(timestamp_ns, png_path)

    def _should_start_collector(self, collector_id: str) -> bool:
        """判断某个 collector 是否有启用的指标。"""
        from metric import IOS_KEY_TO_COLLECTOR
        return any(
            IOS_KEY_TO_COLLECTOR.get(k) == collector_id
            for k in self._enabled_keys
        )

    def _create_collector(self, collector_id: str, dvt, bundle_id: str):
        """按 collector_id 创建对应的采集器实例。"""
        from .collectors import FpsCollector, GpuCollector, SysmonCollector, PowerCollector, ScreenshotCollector

        cb = self._on_collector_samples
        if collector_id == "fps":
            return FpsCollector(dvt, bundle_id, on_samples=cb)
        elif collector_id == "gpu":
            return GpuCollector(dvt, bundle_id, on_samples=cb)
        elif collector_id == "sysmon":
            return SysmonCollector(dvt, bundle_id, on_samples=cb)
        elif collector_id == "screenshot":
            from paths import default_screenshot_cache_dir
            return ScreenshotCollector(
                dvt, bundle_id,
                interval_ms=self._screenshot_interval_ms,
                output_dir=default_screenshot_cache_dir() / str(self._device_id),
                on_screenshot_saved=self._on_screenshot_saved,
            )
        elif collector_id == "power":
            return PowerCollector(
                dvt, bundle_id, device_id=self._device_id,
                provider=self._service_provider, on_samples=cb,
                wanted_keys=self._enabled_keys,
            )
        return None

    async def _connect_service_provider(self):
        """建立 RSD / lockdown 连接；RSD 握手超时会刷新地址并重试。"""
        from pymobiledevice3.remote.remote_service_discovery import RemoteServiceDiscoveryService
        from .tunnel import get_rsd_address

        if not self._rsd_address and self._wants_wifi_lockdown():
            return await self._connect_wifi_lockdown()

        if not self._rsd_address:
            log(f"iOS 使用 usbmux lockdown: {self._device_id}")
            from pymobiledevice3.lockdown import create_using_usbmux
            return await create_using_usbmux(serial=self._device_id)

        last_err: Exception | None = None
        for attempt in range(1, 4):
            if self._stop_event is not None and self._stop_event.is_set():
                raise RuntimeError("stopped during RSD connect")
            addr = self._rsd_address
            refreshed = get_rsd_address(str(self._device_id or ""))
            if refreshed:
                addr = refreshed
                self._rsd_address = refreshed
            if not addr:
                raise RuntimeError("RSD 地址为空，隧道可能已断开")
            try:
                log(f"iOS 连接 RSD ({attempt}/3): {addr[0]}:{addr[1]}")
                provider = RemoteServiceDiscoveryService(addr)
                await provider.connect()
                log("iOS RSD 连接成功")
                return provider
            except Exception as e:
                last_err = e
                log(f"iOS RSD 连接失败 ({attempt}/3): {type(e).__name__}: {e}")
                await asyncio.sleep(1.5 * attempt)
        assert last_err is not None
        raise last_err

    async def _async_collect(self) -> None:
        from pymobiledevice3.services.dvt.instruments.dvt_provider import DvtProvider
        from metric import IOS_KEY_TO_COLLECTOR

        # 必须在本协程（采集 loop）内创建，供主线程 call_soon_threadsafe 安全置位
        self._stop_event = asyncio.Event()
        self._metrics_changed = asyncio.Event()
        self._loop_ready.set()

        bundle_id = self._config.get("package", "")
        provider = await self._connect_service_provider()
        self._service_provider = provider
        heartbeat = None
        if self._wants_wifi_lockdown() and not self._rsd_address:
            from .direct import heartbeat_loop

            heartbeat = asyncio.create_task(
                heartbeat_loop(provider, str(self._device_id or "")),
                name="ios-wifi-heartbeat",
            )
            await asyncio.sleep(1.5)
            if heartbeat.done() and heartbeat.exception() is not None:
                log(f"iOS WiFi heartbeat 启动失败: {heartbeat.exception()}")

        if self._stop_event.is_set():
            log("iOS 采集在建立连接后收到停止信号，退出")
            if heartbeat is not None:
                heartbeat.cancel()
            return

        all_collector_ids = set(IOS_KEY_TO_COLLECTOR.values())
        log(f"iOS 打开 DvtProvider: bundle={bundle_id or '(empty)'}, metrics={sorted(self._enabled_keys)}")

        try:
            async with DvtProvider(provider) as dvt:
                log("iOS DvtProvider 就绪")
                running: dict[str, tuple[asyncio.Task, Any]] = {}

                def _on_collector_done(cid: str, task: asyncio.Task) -> None:
                    if task.cancelled():
                        return
                    exc = task.exception()
                    if exc is not None:
                        msg = f"{type(exc).__name__}: {exc}"
                        self._collection_error = msg
                        log(f"iOS collector[{cid}] 异常退出: {msg}")

                async def start(cid: str) -> None:
                    if cid in running:
                        return
                    collector = self._create_collector(cid, dvt, bundle_id)
                    if not collector:
                        log(f"iOS collector 创建失败: {cid}")
                        return
                    try:
                        await collector.init()
                    except Exception as e:
                        log(f"{collector.__class__.__name__} 初始化失败: {e}")
                        return
                    if self._stop_event is None:
                        return
                    task = asyncio.create_task(
                        collector.start(self._stop_event), name=f"ios-{cid}"
                    )
                    task.add_done_callback(lambda t, c=cid: _on_collector_done(c, t))
                    running[cid] = (task, collector)
                    self._collectors = [c for _, c in running.values()]
                    log(f"iOS collector 已启动: {cid} ({collector.__class__.__name__})")

                async def stop(cid: str) -> None:
                    entry = running.pop(cid, None)
                    if not entry:
                        return
                    task, collector = entry
                    task.cancel()
                    with _suppress(asyncio.CancelledError, Exception):
                        await task
                    with _suppress(Exception):
                        await collector.cleanup()
                    self._collectors = [c for _, c in running.values()]
                    log(f"iOS collector 已停止: {cid}")

                async def sync() -> None:
                    """根据 _enabled_keys 同步 running 状态。"""
                    needed = {
                        cid
                        for cid in all_collector_ids
                        if self._should_start_collector(cid)
                    }
                    for cid in list(running):
                        if cid not in needed:
                            await stop(cid)
                    for cid in needed:
                        await start(cid)
                    if not needed:
                        log("iOS 当前无启用指标对应的 collector，请检查 --metrics / GUI 勾选")

                await sync()

                while self._stop_event is not None and not self._stop_event.is_set():
                    self._metrics_changed.clear()
                    wait_stop = asyncio.create_task(self._stop_event.wait())
                    wait_change = asyncio.create_task(self._metrics_changed.wait())
                    done, pending = await asyncio.wait(
                        [wait_stop, wait_change],
                        return_when=asyncio.FIRST_COMPLETED,
                    )
                    for t in pending:
                        t.cancel()
                        with _suppress(asyncio.CancelledError):
                            await t
                    if self._stop_event.is_set():
                        break
                    await sync()

                for cid in list(running):
                    await stop(cid)
        finally:
            if heartbeat is not None:
                heartbeat.cancel()
                with _suppress(asyncio.CancelledError, Exception):
                    await heartbeat

        self._metrics_changed = None
        log(f"iOS 采集协程结束: 累计样本 {self._sample_count} 条")

    # ------------------------------------------------------------------
    # 兼容接口
    # ------------------------------------------------------------------

    def set_screenshot_interval(self, interval: int) -> None:
        self._screenshot_interval_ms = max(1000, interval * 1000)
        for c in self._collectors:
            from .collectors.screenshot import ScreenshotCollector
            if isinstance(c, ScreenshotCollector):
                c.set_interval(self._screenshot_interval_ms)
                break

    def clear_collected_data(self) -> None:
        super().clear_collected_data()
        for c in self._collectors:
            c.samples.clear()

    def shutdown(self) -> None:
        from .collectors.screenshot import _SCREENSHOT_SAVE_POOL
        _SCREENSHOT_SAVE_POOL.shutdown(wait=False)
