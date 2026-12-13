# PerfDeck 性能测试

GamePilot 内置的 PerfDeck 面板插件。面板渲染在宿主内，不执行插件自带 HTML；采集能力来自 `perfdeck-collector` 组件。

这个仓库里的示例只负责声明面板和权限。需要实际采集设备数据时，必须先构建并安装采集组件；组件依赖上游 HappyPerf 的 `HappyClient` 源码与原生资产，这些资产不随本仓库分发。

```bash
node packages/cli/bin/gamepilot-plugin.mjs pack examples/perfdeck
```

安装 ZIP 后打开「扩展 → 已安装 → 打开 性能测试」。
