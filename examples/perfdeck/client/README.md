# HappyClient 使用说明

---

## 1. 运行前准备

Python 版本要求：3.10 及以上。

安装 Python 依赖：

```bash
python -m pip install -r requirements.txt
```

## 2. 配置文件

默认读取 `config.json`，也可通过 `-c` 或 `--config` 指定配置文件。

可参考模板：`config.example.json`。

### 2.1 配置结构

顶层字段：

- `tests`：数组，每个元素代表一条测试用例

### 2.2 单条测试用例必填字段

以下字段必须配置且不能为空：

- `name`：测试 case 名
- `duration_seconds`：测试时长（秒，>= 0）
- `platform`：平台（`android` / `ios`）
- `device_id`：设备标识
- `package`：测试包名
- `metrics`：指标列表
- `test_mode`：模式（`usb` / `wifi`）

可选字段：

- `output_dir`：测试结果输出目录

### 2.3 设备标识说明

通过以下命令列举设备信息，并将设备序列号填入配置中`device_id`字段：

```bash
python main.py --list-devices
```

### 2.4 指标取值说明

- `POWER`
- `GPU_COUNTER`
- `FPS`
- `CPU_USAGE`

部分指标在 `usb` 与 `wifi` 模式下支持范围不同，例如 `POWER` 仅支持 `wifi` 模式测试，`GPU_COUNTER` 支持 `usb` 与 `wifi` 两种模式。

`FPS` 和 `CPU_USAGE` 仅做示例，目前支持 `POWER` 和 `GPU_COUNTER`。

### 2.5 测试模式说明

`usb` 模式：手机通过 USB 连接测试。  
`wifi` 模式：手机与客户端位于同一 WiFi 网络进行测试。

当使用 `wifi` 模式时，首次需通过 USB 完成初始化；出现断开 USB 提示后可继续测试。只要 ADB 远程连接未断开，后续无需重复连接 USB 初始化。

---

## 3. 常用命令

在 `HappyClient` 目录执行。

### 3.1 列出当前已连接设备

```bash
python -m main --list-devices
```

或

```bash
python main.py --list-devices
```

### 3.2 用默认配置执行测试

```bash
python -m main
```

### 3.3 指定配置文件执行

```bash
python -m main -c config.json
```

---

## 4. 测试流程注意

1. 首次运行会提示安装 `perfdeck` 应用，需要在手机上确认安装。
2. `wifi` 模式下出现“等待设备断开 USB...”提示时，可拔掉 USB。
3. 多个测试用例同时执行时，日志会交错打印，可通过方括号 tag 区分对应测试。

---

## 5. 数据输出

输出目录优先级：

1. 配置中的 `output_dir`
2. 未配置时默认当前目录下 `output` 文件夹

导出文件名格式：
`{case_name}_{手机序列号}_{年月日}_{时分秒}.csv`

---

## 6. 常见问题排查

### 6.1 配置加载失败

优先检查：

- JSON 语法是否正确
- 必填字段是否缺失
- `metrics`、`platform`、`test_mode` 是否合法

### 6.2 找不到设备 / 设备离线

- 执行 `--list-devices` 确认设备是否在线
- `wifi` 模式下确认设备与电脑在同一网段
- 重新通过 USB 连接完成初始化

### 6.3 无功耗数据或者数据都为0

- 部分 Xiaomi、Oppo、Vivo 等品牌手机会限制 App 后台活动。请在应用权限中为 PerfDeck 添加电源优化白名单，或将省电策略调整为“无限制”，或允许后台活动。
- USB 连接模式请使用“仅充电”，并在开发者选项中开启 USB 调试。

---

