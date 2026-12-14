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
node packages/cli/bin/gamepilot-plugin.mjs publish ./my-plugin \
  --tag v1.0.0 \
  --registry registry/index.json
```

`publish` 会打包、创建或更新 GitHub Release、上传 ZIP，并把条目写入 registry/index.json；
需要已登录的 `gh` CLI。先用 `--dry-run` 查看 Release 命令和索引条目：

```bash
node packages/cli/bin/gamepilot-plugin.mjs publish ./my-plugin --tag v1.0.0 --dry-run
```

## 更新索引

`publish` 会自动合并 `registry/index.json`；也可以手工合并 `my-plugin-1.0.0.json`，确认：

- `download` 指向刚才上传的资产
- `sha256` 和 `size` 与 ZIP 一致
- `platforms` 覆盖实际支持的平台

提交并推送 `registry/index.json`。GamePilot 扩展页刷新后会看到新版本。

## 发布者签名（可选）

首先生成 Ed25519 密钥（默认保存在 `~/.gamepilot/plugin-signing.pem`，不要提交到仓库）：

```bash
node packages/cli/bin/gamepilot-plugin.mjs keygen
```

构建、签名、重新打包：

```bash
node packages/cli/bin/gamepilot-plugin.mjs pack ./my-plugin
node packages/cli/bin/gamepilot-plugin.mjs sign ./my-plugin
node packages/cli/bin/gamepilot-plugin.mjs pack ./my-plugin
```

签名写入 `extension.json` 的 `signature` 字段，格式为 `ed25519:<SPKI DER base64url>:<签名 base64url>`；签名覆盖去掉 `signature` 后的完整 manifest。`validate` 会检查签名是否匹配。GamePilot 宿主对带签名的 ZIP 精确解包时验签；未签名包仍可用于本地开发。当前没有发布者身份认证中心，发布前应通过可信渠道分发公钥。

## 安全边界

宿主校验 HTTPS 域名、ZIP 大小、SHA-256、manifest 和权限；带签名的包另外校验发布者签名；
自动更新和插件市场尚未启用。不要发布来源不可信的 ZIP。

## 多平台发布

同一条目再次发布时，CLI 会按 manifest 的 `platforms` 更新对应平台资产，并保留其他平台已有资产。发布前请确认 registry 中同一版本的每个平台资产都可下载。
