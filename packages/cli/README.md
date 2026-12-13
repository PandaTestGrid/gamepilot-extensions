# @gamepilot/plugin-cli

```bash
node bin/gamepilot-plugin.mjs create ./my-plugin --id example.plugin --name "Example"
cd my-plugin
node ../packages/cli/bin/gamepilot-plugin.mjs pack .
```

`pack` 会计算所有文件的 SHA-256、写入 `extension.json`，并生成确定性 ZIP 和仓库索引条目。产物不提交到 git。
