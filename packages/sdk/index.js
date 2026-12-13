export function api() {
  if (typeof window === 'undefined' || !window.gamepilot) throw new Error('GamePilot plugin API is not available');
  return window.gamepilot;
}
