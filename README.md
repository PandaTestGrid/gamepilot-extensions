# GamePilot Extensions

GamePilot 的第三方插件仓库。插件包是带清单和校验值的 ZIP，不包含宿主代码。

## 目录

```text
registry/index.json        官方插件索引，宿主只读取这个文件
schemas/extension.schema.json  manifest v2 JSON Schema
examples/hello-world/      最小 Web 插件
scripts/build_extension.py 构建插件包并打印索引条目
```

## 构建最小插件

```bash
python3 scripts/build_extension.py examples/hello-world
```

产物在 `dist/`。把产物上传到 GitHub Release，再把脚本打印的条目合并到
`registry/index.json`，更新 `download` 为 Release 资产地址。

## manifest v2

插件必须声明：

- `apiVersion: 1`
- `engines.gamepilot`
- `platforms`
- `panels[].renderer: "web"` 和 `entry`
- 所有非 `extension.json` 文件的 SHA-256

宿主在沙箱 iframe 中运行 HTML，只通过 `window.gamepilot` 暴露白名单 API。

## 发布

1. 修改插件版本。
2. 构建 ZIP。
3. 创建 GitHub Release 并上传 ZIP。
4. 更新 `registry/index.json` 的 `version`、`download`、`sha256`、`size`。
5. 推送 `registry/index.json`。

插件包不提交到 git；Release 资产才是分发源。
