# 斗地主辅助（douzero）

本地 DouZero 斗地主建议面板。模型组件 `douzero-int8` 自带 CPython 运行时、
numpy/onnxruntime 和三个位置的 ONNX 权重，不下载模型，也不联网。

## 构建

```bash
python build_component.py --models-dir component/models
python build_extension.py --component dist/douzero-int8-1.0.0-darwin-arm64.zip
```

模型权重位于 `component/models/`（上游 `palemoky/douzero-baselines` 的 WP 基线），
来源与许可证见 `THIRD_PARTY_NOTICES.md`。当前组件仅在 macOS arm64 上本地验证；
Windows 需要在 Windows 上用对应 Python 运行时和 `.pyd` 依赖重新构建。

## 测试

```bash
python -m pytest tests -q
```

测试使用真实权重运行 ONNX 推理，并校验手牌、位置、历史与合法动作。

## 使用

- 左侧是牌桌；点右侧「校准」显示设备画面并框选「我的手牌 / 底牌 / 各家出牌」区域。
- 「设置牌局」填好地主、初始手牌、底牌；「开始游戏」启动自动识别与自动出牌。
- 自动出牌只在我方回合调用本地模型，得到候选动作后点击设备。
- 面板需要 `model.infer`、`storage`、`vision.read`、`device.input` 权限。

## 已知限制

- 对手「不出」需要手动在「牌局」页签记录，否则回合会错位。
- 点牌途中牌桌变化会放弃当前建议；已经点选的牌无法自动撤回。
- 自动识别依赖校准区域，仅在合成数据和单元测试上验证过。
- 目前发布 macOS arm64 包；Windows x64 等待构建产物。
