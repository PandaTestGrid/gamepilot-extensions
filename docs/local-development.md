# 本地开发与安装

这条链路对应 VS Code 的本地 VSIX 测试：先构建扩展，再让宿主从本地目录安装、更新和运行。不需要先发 GitHub Release，也不需要签名密钥。

## 1. 创建或进入插件

```bash
node packages/cli/bin/gamepilot-plugin.mjs create /tmp/my-plugin \
  --id example.my-plugin --name "My Plugin"
```

已有插件直接进入目录，例如 `examples/hello-world`。

## 2. 启动本地插件仓库

```bash
node packages/cli/bin/gamepilot-plugin.mjs dev examples/hello-world
```

它会：

1. 构建 `dist/<id>-<version>.zip`
2. 把 ZIP 和 `index.json` 写到 `.gamepilot-dev/`
3. 在 `http://127.0.0.1:17890/index.json` 提供服务

终端会打印启动宿主所需的两个环境变量。修改代码后重新运行 `dev`，再在应用里点「刷新」。

## 3. 让宿主连接本地仓库

先完全退出正在运行的 GamePilot 开发进程，再启动：

```bash
cd /Users/mini/Downloads/Gamepilot-main
GAMEPILOT_EXTENSION_DEV=1 \
GAMEPILOT_EXTENSION_REGISTRY=http://127.0.0.1:17890/index.json \
pnpm --filter @gamepilot/desktop tauri dev
```

`GAMEPILOT_EXTENSION_DEV=1` 只允许访问 `127.0.0.1`/`localhost`，生产环境仍然只接受 HTTPS。

打开右侧「扩展」面板 → 「刷新」：

- 未安装：显示「安装」
- 已安装旧版本：显示「更新」
- 已是最新：显示「已安装」

安装/更新后，在「已安装」里点「打开」即可运行 Web 面板。

## 4. 不走本地仓库时

也可以直接拖入构建好的 ZIP，或点「安装 ZIP…」选择：

```bash
node packages/cli/bin/gamepilot-plugin.mjs pack examples/hello-world
# examples/hello-world/dist/gamepilot.hello-world-1.1.0.zip
```

安装 ZIP 会走和仓库安装相同的校验、平台检查、版本目录和卸载逻辑。

## 5. 常见问题

**扩展仓库显示 0**

刷新按钮现在会同时刷新已安装列表和仓库。如果仍然是 0，确认：

```bash
curl http://127.0.0.1:17890/index.json
```

以及宿主启动时确实带了 `GAMEPILOT_EXTENSION_DEV=1`。

**改了 Python 宿主代码但没生效**

Vite 只热更新前端。扩展仓库相关逻辑在引擎进程里，必须重启引擎或重新启动 `tauri dev`。

**端口冲突**

```bash
node packages/cli/bin/gamepilot-plugin.mjs dev examples/hello-world --port 17891
```

同时把 `GAMEPILOT_EXTENSION_REGISTRY` 改成对应端口。
