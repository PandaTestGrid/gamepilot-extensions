# 发布插件

## 版本和标签

每个插件版本对应一个 GitHub Release。标签建议使用 `v<version>`，例如 `v1.0.0`。

## 构建

```bash
node packages/cli/bin/gamepilot-plugin.mjs pack ./my-plugin
```

产物：

```text
my-plugin/dist/my-plugin-1.0.0.zip
my-plugin/dist/my-plugin-1.0.0.json
```

ZIP 内的 `extension.json` 已写入每个文件的 SHA-256。

## 上传

```bash
gh release create v1.0.0 my-plugin/dist/my-plugin-1.0.0.zip \
  --title "my-plugin 1.0.0" \
  --notes "首个版本"
```

## 更新索引

把 `my-plugin-1.0.0.json` 的条目合并到 `registry/index.json`，确认：

- `download` 指向刚才上传的资产
- `sha256` 和 `size` 与 ZIP 一致
- `platforms` 覆盖实际支持的平台

提交并推送 `registry/index.json`。GamePilot 扩展页刷新后会看到新版本。

## 安全边界

当前宿主校验 HTTPS 域名、ZIP 大小、SHA-256、manifest 和权限；
发布者签名和自动更新尚未启用。不要发布来源不可信的 ZIP。
