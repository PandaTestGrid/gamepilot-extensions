"""从 JSON 文件加载测试配置."""

from __future__ import annotations

import json
from pathlib import Path
from typing import Any

from .schema import TestConfig

# 从 JSON 文件读取测试配置
def load_config(path: str | Path) -> TestConfig:

    path = Path(path)
    if not path.exists():
        raise FileNotFoundError(f"配置文件不存在: {path}")

    try:
        with open(path, "r", encoding="utf-8") as f:
            data: dict[str, Any] = json.load(f)
    except json.JSONDecodeError as e:
        # 配置格式错误（如缺逗号、引号不配对等）时给出明确提示
        raise ValueError(f"配置文件 JSON 格式错误: {path}，原始错误: {e}") from e

    if not isinstance(data, dict):
        raise ValueError("配置文件根节点必须为 JSON 对象")

    return TestConfig.from_dict(data)
