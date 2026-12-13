"""配置加载与校验."""

from .loader import load_config
from .schema import TestConfig

__all__ = ["load_config", "TestConfig"]
