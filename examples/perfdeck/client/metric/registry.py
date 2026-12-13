"""MetricRegistry —— 全局指标注册表。"""

from __future__ import annotations

from typing import Callable

from .types import DynamicMetricType, MetricDef


class MetricRegistry:
    """全局指标注册表（单例）。

    - register(defs): 注册静态指标
    - register_dynamic(defs): 注册动态指标并触发 on_defs_changed 回调
    - unregister_dynamic(type): 清除某类动态指标
    """

    _instance: MetricRegistry | None = None

    def __init__(self) -> None:
        self._defs: dict[str, MetricDef] = {}
        self._listeners: list[Callable[[list[MetricDef]], None]] = []

    @classmethod
    def get_instance(cls) -> MetricRegistry:
        if cls._instance is None:
            cls._instance = cls()
        return cls._instance

    @classmethod
    def reset_instance(cls) -> None:
        cls._instance = None

    # ------------------------------------------------------------------
    # 注册
    # ------------------------------------------------------------------

    def register(self, defs: list[MetricDef]) -> None:
        for d in defs:
            self._defs[d.key] = d

    def register_dynamic(self, defs: list[MetricDef]) -> None:
        new_defs: list[MetricDef] = []
        for d in defs:
            if d.key not in self._defs:
                new_defs.append(d)
            self._defs[d.key] = d
        if new_defs:
            self._notify(new_defs)

    def unregister_dynamic(self, dynamic_type: DynamicMetricType) -> None:
        keys_to_remove = [
            k for k, d in self._defs.items()
            if d.is_dynamic and d.dynamic_def is not None and d.dynamic_def.type == dynamic_type
        ]
        for k in keys_to_remove:
            del self._defs[k]

    # ------------------------------------------------------------------
    # 查询
    # ------------------------------------------------------------------

    def get_all(self) -> list[MetricDef]:
        return list(self._defs.values())

    def get_by_key(self, key: str) -> MetricDef | None:
        return self._defs.get(key)

    def get_by_group(self) -> dict[str, list[MetricDef]]:
        groups: dict[str, list[MetricDef]] = {}
        for d in self._defs.values():
            groups.setdefault(d.group, []).append(d)
        return groups

    def get_static_groups(self) -> dict[str, list[MetricDef]]:
        """按 group 分组的静态指标（仅 show_in_tree=True，用于构建树节点）。"""
        groups: dict[str, list[MetricDef]] = {}
        for d in self._defs.values():
            if not d.is_dynamic and d.show_in_tree:
                groups.setdefault(d.group, []).append(d)
        return groups

    def get_dynamic_groups(self) -> dict[str, list[MetricDef]]:
        groups: dict[str, list[MetricDef]] = {}
        for d in self._defs.values():
            if d.is_dynamic and d.show_in_tree:
                groups.setdefault(d.group, []).append(d)
        return groups

    def get_by_dynamic_type(self, dynamic_type: DynamicMetricType) -> list[MetricDef]:
        return [
            d for d in self._defs.values()
            if d.is_dynamic and d.dynamic_def is not None and d.dynamic_def.type == dynamic_type
        ]

    def get_csv_columns(self) -> list[tuple[str, str]]:
        """返回 (key, csv_column) 列表。"""
        return [(d.key, d.csv_column) for d in self._defs.values()]

    # ------------------------------------------------------------------
    # 事件
    # ------------------------------------------------------------------

    def on_defs_changed(self, listener: Callable[[list[MetricDef]], None]) -> None:
        self._listeners.append(listener)

    def remove_listener(self, listener: Callable[[list[MetricDef]], None]) -> None:
        try:
            self._listeners.remove(listener)
        except ValueError:
            pass

    def _notify(self, new_defs: list[MetricDef]) -> None:
        for listener in self._listeners:
            try:
                listener(new_defs)
            except Exception:
                pass

    # ------------------------------------------------------------------
    # 工具
    # ------------------------------------------------------------------

    def clear(self) -> None:
        self._defs.clear()

    @staticmethod
    def get_static_defs_for_platform(platform: str) -> list[MetricDef]:
        """根据平台返回对应的静态 MetricDef 列表。"""
        from .android import ANDROID_STATIC_METRICS
        from .ios import IOS_STATIC_METRICS
        from .windows import WINDOWS_STATIC_METRICS

        if platform == "ios":
            return list(IOS_STATIC_METRICS)
        elif platform == "android":
            return list(ANDROID_STATIC_METRICS)
        elif platform == "windows":
            return list(WINDOWS_STATIC_METRICS)
        else:
            return []

    @staticmethod
    def filter_metrics_for_platform(platform: str, metrics: list[str], mode: str) -> list[str]:
        """留下当前平台和模式下可采集的指标；不支持的只记录日志并跳过。"""
        from log import log
        from .android import ANDROID_DYNAMIC_METRIC_KEYS
        from .ios import IOS_DYNAMIC_METRIC_KEYS
        from .windows import WINDOWS_CONFIG_ALIASES, WINDOWS_DYNAMIC_METRIC_KEYS

        mode_str = str(mode).lower()
        defs = MetricRegistry.get_static_defs_for_platform(platform)
        key_to_def = {d.key: d for d in defs}

        if platform == "android":
            dynamic_keys = set(ANDROID_DYNAMIC_METRIC_KEYS)
        elif platform == "ios":
            dynamic_keys = set(IOS_DYNAMIC_METRIC_KEYS)
        elif platform == "windows":
            dynamic_keys = set(WINDOWS_DYNAMIC_METRIC_KEYS)
        else:
            dynamic_keys = set()

        kept: list[str] = []
        for key in metrics or []:
            key = str(key).strip()
            if not key:
                continue
            reason = ""
            if key in dynamic_keys:
                reason = ""
            elif platform == "windows" and key in WINDOWS_CONFIG_ALIASES:
                reason = ""
            else:
                d = key_to_def.get(key)
                if d is None:
                    reason = f"{platform} 平台不支持"
                elif d.supported_modes is not None and mode_str not in d.supported_modes:
                    reason = f"不支持测试模式 {mode_str}"
            if reason:
                log(f"忽略不支持的指标 {key}: {reason}")
                continue
            kept.append(key)
        return kept

    @staticmethod
    def validate_metrics_for_platform(platform: str, metrics: list[str], mode: str) -> list[str]:
        """兼容旧名：不支持的指标会被忽略，不中断采集。"""
        return MetricRegistry.filter_metrics_for_platform(platform, metrics, mode)

    @staticmethod
    def default_metrics_for_platform_and_mode(platform: str, mode: str) -> list[str]:
        """当前平台与测试模式下可采集的全部指标 key。"""
        selected: list[str] = []
        for d in MetricRegistry.get_static_defs_for_platform(platform):
            if d.supported_modes is None or mode in d.supported_modes:
                if d.show_in_tree:
                    selected.append(d.key)
        # 加入平台的动态指标 key
        from .android import ANDROID_DYNAMIC_METRIC_KEYS
        from .ios import IOS_DYNAMIC_METRIC_KEYS
        from .windows import WINDOWS_DYNAMIC_METRIC_KEYS
        if platform == "android":
            selected.extend(ANDROID_DYNAMIC_METRIC_KEYS)
        elif platform == "ios":
            selected.extend(IOS_DYNAMIC_METRIC_KEYS)
        elif platform == "windows":
            selected.extend(WINDOWS_DYNAMIC_METRIC_KEYS)
        return selected
