/** GamePilot extension API v1. The host injects `window.gamepilot` into Web panels. */
export type Permission = 'model.infer' | 'storage' | 'vision.read' | 'device.input' | 'perf.read' | 'perf.control';
export interface DeviceContext { device: { id: string; name: string } | null }
export interface GamePilotApi {
  readonly context: DeviceContext | null;
  call(method: string, params?: Record<string, unknown>): Promise<unknown>;
  storage: {
    get<T = unknown>(): Promise<T | undefined>;
    set(value: unknown): Promise<boolean>;
  };
  vision: {
    models(): Promise<unknown>;
    capture(params?: Record<string, unknown>): Promise<unknown>;
    detect(params?: Record<string, unknown>): Promise<unknown>;
    matchTemplates(params?: Record<string, unknown>): Promise<unknown>;
    detectClassify(params?: Record<string, unknown>): Promise<unknown>;
    classify(params?: Record<string, unknown>): Promise<unknown>;
  };
  device: { tap(params: { deviceId: string; x: number; y: number }): Promise<unknown> };
  model: { infer(input: unknown, timeoutMs?: number): Promise<unknown> };
  perf: {
    capabilities(): Promise<unknown>;
    devices(): Promise<unknown>;
    apps(params?: Record<string, unknown>): Promise<unknown>;
    processes(params?: Record<string, unknown>): Promise<unknown>;
    metrics(params?: Record<string, unknown>): Promise<unknown>;
    job(params?: Record<string, unknown>): Promise<unknown>;
    poll(params?: Record<string, unknown>): Promise<unknown>;
    sessions(): Promise<unknown>;
    start(params?: Record<string, unknown>): Promise<unknown>;
    cancel(params?: Record<string, unknown>): Promise<unknown>;
    stop(params?: Record<string, unknown>): Promise<unknown>;
    export(params?: Record<string, unknown>): Promise<unknown>;
  };
}
export interface GamePilotContextEvent extends CustomEvent<DeviceContext | null> {}
declare global {
  interface Window { gamepilot: GamePilotApi }
  interface WindowEventMap { 'gamepilot:context': GamePilotContextEvent }
}
/** Optional helper for plugins written in TypeScript. */
export declare function api(): GamePilotApi;
