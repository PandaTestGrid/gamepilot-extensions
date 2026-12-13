import { createHash } from 'node:crypto';
import { readdir, readFile, stat } from 'node:fs/promises';
import path from 'node:path';

const SKIP = new Set(['.git', 'dist', 'node_modules', '.DS_Store']);
export const ID_RE = /^[a-z0-9][a-z0-9._-]{1,63}$/;
export const VERSION_RE = /^[0-9A-Za-z][0-9A-Za-z._-]{0,63}$/;

export async function payloadFiles(root) {
  const out = [];
  async function walk(dir) {
    for (const entry of await readdir(dir)) {
      if (SKIP.has(entry) || entry.endsWith('.zip')) continue;
      const full = path.join(dir, entry);
      const rel = path.relative(root, full).split(path.sep).join('/');
      const info = await stat(full);
      if (info.isDirectory()) await walk(full);
      else if (info.isFile() && rel !== 'extension.json') out.push(rel);
    }
  }
  await walk(root);
  return out.sort();
}

export async function checksums(root) {
  const result = {};
  for (const rel of await payloadFiles(root)) {
    result[rel] = createHash('sha256').update(await readFile(path.join(root, rel))).digest('hex');
  }
  return result;
}

export function validateManifest(value) {
  if (!value || typeof value !== 'object' || Array.isArray(value)) throw new Error('extension.json 必须是对象');
  if (value.schemaVersion !== 2) throw new Error('schemaVersion 必须为 2');
  if (typeof value.id !== 'string' || !ID_RE.test(value.id)) throw new Error('id 格式无效');
  if (typeof value.name !== 'string' || !value.name.trim()) throw new Error('name 不能为空');
  if (typeof value.version !== 'string' || !VERSION_RE.test(value.version)) throw new Error('version 格式无效');
  if (value.apiVersion !== 1) throw new Error('apiVersion 必须为 1');
  if (!value.engines || typeof value.engines.gamepilot !== 'string' || !value.engines.gamepilot.trim()) throw new Error('engines.gamepilot 不能为空');
  if (!Array.isArray(value.platforms) || !value.platforms.length) throw new Error('platforms 不能为空');
  if (!Array.isArray(value.panels) || !value.panels.length) throw new Error('panels 不能为空');
  for (const panel of value.panels) {
    if (!panel || typeof panel !== 'object' || typeof panel.id !== 'string' || typeof panel.title !== 'string') throw new Error('panel 无效');
    if (panel.renderer === 'web') {
      if (typeof panel.entry !== 'string' || !panel.entry.endsWith('.html')) throw new Error('web panel 必须有 entry .html');
    } else if (panel.renderer === 'host') {
      if (typeof panel.view !== 'string' || !panel.view) throw new Error('host panel 必须有 view');
    } else {
      throw new Error('panel renderer 必须是 web 或 host');
    }
  }
  if (!Array.isArray(value.commands)) throw new Error('commands 必须是数组');
  return value;
}

export async function readManifest(root) {
  const text = await readFile(path.join(root, 'extension.json'), 'utf8');
  const value = JSON.parse(text);
  validateManifest(value);
  return value;
}
