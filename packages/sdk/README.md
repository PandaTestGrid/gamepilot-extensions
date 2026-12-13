# @gamepilot/plugin-sdk

Web 插件面板的类型契约。宿主向面板注入 `window.gamepilot`；插件不需要打包这份运行时。

```ts
import type { GamePilotApi } from '@gamepilot/plugin-sdk';

const api = window.gamepilot as GamePilotApi;
const context = api.context;
await api.storage.set({ hello: 'world' });
```

完整方法见 `index.d.ts`。所有调用都会经过宿主权限检查和 1 MiB 参数上限；设备相关调用必须使用当前设备 ID。
