# 第三方 Python 库（libs）

本目录用于放置**源码形式**的第三方库，保证项目可移植（不依赖 pip 安装）。  
程序会把 **libs** 及其中仓库根（如 pure-python-adb）加入 `sys.path`，可直接 `import`。

## pure-python-adb

Android 适配器使用 [pure-python-adb](https://github.com/Swind/pure-python-adb)，包名为 **ppadb**（在仓库内为 `ppadb/` 目录）。请将**完整仓库**克隆到本目录下：

```bash
git clone --depth 1 https://github.com/Swind/pure-python-adb.git libs/pure-python-adb
```

目录结构为 `libs/pure-python-adb/ppadb/`，程序会自动把 `libs/pure-python-adb` 加入 path，无需再复制或改代码。

### 说明

- ppadb 无第三方依赖，放入即可用。
- ppadb 连接本机 ADB 服务（127.0.0.1:5037）。请将 `adb` 放入 **deps** 并执行一次 `adb start-server` 或任意 adb 命令以启动服务。
