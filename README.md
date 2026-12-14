# GamePilot Extensions

GamePilot 的第三方插件仓库。插件包是带清单和校验值的 ZIP，不包含宿主代码。

## 目录

```text
registry/index.json          官方插件索引，宿主只读取这个文件
schemas/extension.schema.json manifest v2 JSON Schema
packages/sdk/                @gamepilot/plugin-sdk 类型契约
packages/cli/                @gamepilot/plugin-cli 创建/校验/打包/本地仓库
templates/basic/             新插件模板
examples/hello-world/        已发布的最小 Web 插件
examples/perfdeck/           Android 性能采集插件
examples/pikafish/           中国象棋辅助插件
examples/gomoku/             五子棋辅助插件
examples/go/                 围棋辅助插件（源码）
examples/douzero/            斗地主辅助插件（源码）
scripts/build_extension.py   无 Node 环境的构建脚本
```

## 创建和打包

```bash
node packages/cli/bin/gamepilot-plugin.mjs create ./my-plugin \
  --id example.hello --name "Hello"
node packages/cli/bin/gamepilot-plugin.mjs pack ./my-plugin
```

产物在 `my-plugin/dist/`，同时生成一份可合并到 `registry/index.json` 的 JSON。
也可以使用 `python3 scripts/build_extension.py my-plugin`。

## 本地安装测试

完整流程见 [docs/local-development.md](docs/local-development.md)：启动本地仓库后，GamePilot 可以直接安装和更新，不需要先发 Release。

```bash
node packages/cli/bin/gamepilot-plugin.mjs dev examples/hello-world
```

也可以直接把 `my-plugin/dist/*.zip` 拖入扩展面板，或点「安装 ZIP…」选择。

## manifest v2

插件必须声明：

- `apiVersion: 1`
- `engines.gamepilot`
- `platforms`
- `panels[].renderer: "web"` + `entry`，或兼容内置视图的 `renderer: "host"` + `view`
- 所有非 `extension.json` 文件的 SHA-256

宿主在沙箱 iframe 中运行 HTML，只通过 `window.gamepilot` 暴露白名单 API。

## 发布

1. 修改插件版本。
2. 构建 ZIP。
3. 创建 GitHub Release 并上传 ZIP。
4. 更新 `registry/index.json` 的 `version`、`download`、`sha256`、`size`；多平台版本可用 `assets` 按平台列出各自的包，宿主会按当前平台选择。
5. 推送 `registry/index.json`。

插件包不提交到 git；Release 资产才是分发源。GitHub Release 标签和
`download` URL 必须一致。

详细契约见宿主仓库 [docs/plugin-system.md](https://github.com/PandaTestGrid/Gamepilot/blob/main/docs/plugin-system.md)。

## 迁移状态

| 插件 | 状态 |
| --- | --- |
| PerfDeck | 已迁移，扩展 1.0.3（manifest v2），组件 1.0.2，macOS arm64 + Windows x64 |
| 中国象棋辅助 | 已迁移，1.0.0（macOS arm64 + Windows x64，Windows CI 构建） |
| 五子棋辅助 | 已迁移，1.0.0（macOS arm64 + Windows x64，Windows CI 构建） |
| 围棋辅助 | 已迁移，1.0.0（Windows x64，CI 构建） |
| 斗地主辅助 | 已迁移，1.5.0（macOS arm64 + Windows x64，本地 ONNX 组件） |
