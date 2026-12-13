# PerfDeck 性能测试扩展

Android 真机性能采集，作为 GamePilot 固定视图面板 + 独立本地组件运行。

## 目录

```text
worker.py                 NDJSON 协议入口
perfdeck_collector/       组件胶水：运行时、job、会话、perf 操作
client/                   vendored 采集运行时与 Android 原生资产
build_component.py        构建独立组件
build_extension.py        打包可安装扩展 ZIP
```

## 构建

需要独立 CPython 3.12（不要用 venv）：

```bash
python build_component.py \
  --runtime-python /path/to/cpython-3.12/bin/python3.12 \
  --adb /path/to/adb \
  --install-deps

python build_extension.py
```

产物在 `dist/`。安装到 GamePilot：扩展面板 → 安装 ZIP，或直接把 ZIP 拖进去。

## 组件协议

请求 `{"id": 1, "model": "perfdeck-collector", "input": {"op": "..."}}`，stdout 返回
`{"id": 1, "result": {...}}` 或 `{"id": 1, "error": "..."}`。

`hello`、`devices.list`、`apps.list`、`metrics.list`、`session.start`、`job.get`、
`job.cancel`、`session.poll`、`session.stop`、`sessions.list`、`export`、`shutdown`。

## 平台

- macOS arm64：Android（iOS 组件未随此包提供）
- Windows x64：需在 Windows 构建机单独打包

Android 原生资产和 APK 的包名保留为设备端既有标识，避免与已安装 APK、daemon 失配。
