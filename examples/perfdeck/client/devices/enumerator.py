from __future__ import annotations

import sys
import threading
import time
import traceback
from typing import Callable, Optional

from log import log
from .base import Device, DevicePlatform
from .android import AndroidAdapter
from .ios import IOSAdapter
from .windows import WindowsAdapter


def list_connected_devices(
    platform_filter: Optional[DevicePlatform] = None,
) -> list[Device]:
    
    adapters: list[tuple[DevicePlatform, type]] = [
        (DevicePlatform.ANDROID, AndroidAdapter),
        (DevicePlatform.IOS, IOSAdapter),
        (DevicePlatform.WINDOWS, WindowsAdapter),
    ]
    if platform_filter is not None:
        adapters = [(p, a) for p, a in adapters if p == platform_filter]

    result: list[Device] = []
    for platform, adapter_cls in adapters:
        try:
            result.extend(adapter_cls.list_devices())
        except Exception as e:
            log(f"{platform.value} 列举设备时异常: {e}")
            traceback.print_exc(file=sys.stderr)
            continue
    return result


def start_device_monitor_thread(
    on_device_connected: Callable[[Device], None],
    on_device_disconnected: Callable[[Device], None],
    platform_filter: Optional[DevicePlatform] = None,
    poll_interval_seconds: float = 3.0,
) -> Callable[[], None]:

    stop_event = threading.Event()

    def device_key(device: Device) -> tuple[str, bool]:
        return (device.device_id, device.is_wifi)

    known_devices = {}

    def worker() -> None:
        nonlocal known_devices
        while not stop_event.is_set():
            try:
                latest_devices = {
                    device_key(device): device
                    for device in list_connected_devices(
                        platform_filter=platform_filter
                    )
                }

                connected_keys = latest_devices.keys() - known_devices.keys()
                disconnected_keys = known_devices.keys() - latest_devices.keys()

                for key in connected_keys:
                    on_device_connected(latest_devices[key])
                for key in disconnected_keys:
                    on_device_disconnected(known_devices[key])

                known_devices = latest_devices
            except Exception as e:
                log(f"设备监控线程异常: {e}")
                traceback.print_exc(file=sys.stderr)

            stop_event.wait(poll_interval_seconds)

    thread = threading.Thread(
        target=worker, name="device-monitor-thread", daemon=True
    )
    thread.start()

    def stop() -> None:
        stop_event.set()
        thread.join(timeout=poll_interval_seconds + 0.5)

    return stop
