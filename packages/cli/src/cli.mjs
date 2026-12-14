import { cp, mkdir, readFile, writeFile } from 'node:fs/promises';
import { createHash, generateKeyPairSync } from 'node:crypto';
import { homedir } from 'node:os';
import { execFileSync } from 'node:child_process';
import { createServer } from 'node:http';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { checksums, payloadFiles, readManifest, signManifest, verifyManifestSignature } from './manifest.mjs';
import { createZip } from './zip.mjs';

const here = path.dirname(fileURLToPath(import.meta.url));
const templates = path.resolve(here, '../../../templates');
const DEFAULT_KEY = path.join(homedir(), '.gamepilot', 'plugin-signing.pem');

function usage() {
  console.log(`gamepilot-plugin <command>

  create <dir> --id <id> --name <name>   创建插件
  validate <dir>                         校验清单和文件
  pack <dir>                             构建 dist/<id>-<version>.zip
  dev <dir> [--port 17890]               构建并启动本地插件仓库
  publish <dir> --tag <tag> [--registry registry/index.json] [--dry-run]  发布 GitHub Release 并更新索引
  keygen [file]                         生成 Ed25519 插件签名密钥（默认 ~/.gamepilot/plugin-signing.pem）
  sign <dir> [--key file]               给插件清单签名
`);
}
function option(args, name) {
  const index = args.indexOf(name);
  return index >= 0 ? args[index + 1] : undefined;
}
function fail(message) { throw new Error(message); }

async function create(args) {
  const target = args[0];
  const id = option(args, '--id');
  const name = option(args, '--name');
  if (!target || !id || !name) fail('用法: create <dir> --id <id> --name <name>');
  await cp(path.join(templates, 'basic'), target, { recursive: true, errorOnExist: true });
  for (const file of ['extension.json', 'ui/index.html', 'README.md']) {
    const full = path.join(target, file);
    const text = await readFile(full, 'utf8');
    await writeFile(full, text.replaceAll('__ID__', id).replaceAll('__NAME__', name));
  }
  console.log(`created ${target}`);
}

async function validate(args) {
  const root = path.resolve(args[0] ?? '.');
  const manifest = await readManifest(root);
  const files = await payloadFiles(root);
  const digest = await checksums(root);
  if (!manifest.checksums || Object.keys(manifest.checksums).length !== files.length)
    fail('checksums 未覆盖全部文件，请重新 pack');
  for (const file of files) {
    if (manifest.checksums[file] !== digest[file]) fail(`checksum 不匹配: ${file}`);
  }
  if (!verifyManifestSignature(manifest)) fail('签名无效');
  console.log(`valid ${manifest.id}@${manifest.version} (${files.length} files)`);
}

async function keygen(args) {
  const file = path.resolve(args[0] ?? DEFAULT_KEY);
  await mkdir(path.dirname(file), { recursive: true });
  const { privateKey, publicKey } = generateKeyPairSync('ed25519');
  await writeFile(file, privateKey.export({ type: 'pkcs8', format: 'pem' }), { mode: 0o600, flag: 'wx' });
  const spki = publicKey.export({ type: 'spki', format: 'der' }).toString('base64url');
  console.log(`private key: ${file}`);
  console.log(`public key: ed25519:${spki}`);
}

async function sign(args) {
  const root = path.resolve(args[0] ?? '.');
  const manifest = await readManifest(root);
  const files = await payloadFiles(root);
  const digest = await checksums(root);
  if (!manifest.checksums || Object.keys(manifest.checksums).length !== files.length)
    fail('checksums 未覆盖全部文件，请先 pack');
  for (const file of files) {
    if (manifest.checksums[file] !== digest[file]) fail(`checksum 不匹配，请先 pack: ${file}`);
  }
  const keyFile = path.resolve(option(args, '--key') ?? DEFAULT_KEY);
  const pem = await readFile(keyFile, 'utf8');
  manifest.signature = signManifest(manifest, pem);
  await writeFile(path.join(root, 'extension.json'), `${JSON.stringify(manifest, null, 2)}\n`);
  console.log(`signed ${manifest.id}@${manifest.version}`);
}

async function pack(args) {
  const root = path.resolve(args[0] ?? '.');
  const result = await packInto(root);
  console.log(result.file);
  console.log(JSON.stringify(result.entry, null, 2));
  return result;
}

async function packInto(root) {
  const manifest = await readManifest(root);
  const files = await payloadFiles(root);
  const digest = await checksums(root);
  manifest.checksums = digest;
  if (manifest.signature && !verifyManifestSignature(manifest)) fail('签名无效，请重新 sign');
  await writeFile(path.join(root, 'extension.json'), `${JSON.stringify(manifest, null, 2)}\n`);
  const payload = files.map(async (file) => [file, await readFile(path.join(root, file))]);
  const entries = await Promise.all(payload);
  entries.push(['extension.json', Buffer.from(`${JSON.stringify(manifest, null, 2)}\n`)]);
  const zip = createZip(entries);
  const out = path.join(root, 'dist');
  await mkdir(out, { recursive: true });
  const filename = `${manifest.id}-${manifest.version}.zip`;
  const file = path.join(out, filename);
  await writeFile(file, zip);
  const sha256 = createHash('sha256').update(zip).digest('hex');
  const entry = {
    id: manifest.id, name: manifest.name, version: manifest.version, apiVersion: manifest.apiVersion,
    platforms: manifest.platforms, permissions: manifest.permissions ?? [], sha256, size: zip.length,
    description: manifest.description, publisher: manifest.publisher, minGamepilot: manifest.engines.gamepilot,
    download: `https://github.com/PandaTestGrid/gamepilot-extensions/releases/download/v${manifest.version}/${filename}`,
  };
  await writeFile(path.join(out, `${manifest.id}-${manifest.version}.json`), `${JSON.stringify(entry, null, 2)}\n`);
  return { file, entry, manifest };
}

function hasFlag(args, name) {
  return args.includes(name);
}

export function mergeRegistry(index, entry) {
  if (!index || index.schemaVersion !== 1 || !Array.isArray(index.extensions)) fail('registry/index.json 格式无效');
  const previous = index.extensions.find((item) => item.id === entry.id);
  let next = entry;
  if (previous && Array.isArray(entry.platforms) && entry.platforms.length === 1 && entry.download) {
    const platform = entry.platforms[0];
    const assets = Array.isArray(previous.assets)
      ? previous.assets.filter((asset) => asset.platform !== platform)
      : previous.platforms?.length === 1 && previous.download
        ? [{ platform: previous.platforms[0], download: previous.download, sha256: previous.sha256, size: previous.size }]
        : [];
    const updated = { platform, download: entry.download, sha256: entry.sha256, size: entry.size };
    next = {
      ...entry,
      platforms: [...new Set([...(previous.platforms ?? []), platform])],
      assets: [...assets, updated],
    };
  }
  const items = index.extensions.filter((item) => item.id !== entry.id);
  items.push(next);
  if (items.length > 256) fail('registry 条目过多');
  return { schemaVersion: 1, extensions: items };
}

async function publish(args) {
  const root = path.resolve(args[0] ?? '.');
  const result = await packInto(root);
  const filename = path.basename(result.file);
  const repo = option(args, '--repo') ?? 'PandaTestGrid/gamepilot-extensions';
  const tag = option(args, '--tag') ?? `v${result.manifest.version}`;
  const registryFile = path.resolve(option(args, '--registry') ?? 'registry/index.json');
  const dryRun = hasFlag(args, '--dry-run');
  const download = `https://github.com/${repo}/releases/download/${tag}/${filename}`;
  const entry = { ...result.entry, download };
  let index;
  try {
    index = JSON.parse(await readFile(registryFile, 'utf8'));
  } catch (error) {
    fail(`无法读取 registry: ${registryFile} (${error.message})`);
  }
  const merged = mergeRegistry(index, entry);
  if (dryRun) {
    console.log(`gh release create ${tag} ${result.file} --repo ${repo} --title "${result.manifest.name} ${result.manifest.version}"`);
    console.log(`registry: ${registryFile}`);
    console.log(JSON.stringify(entry, null, 2));
    return;
  }
  execFileSync('gh', ['auth', 'status'], { stdio: 'ignore' });
  let created = true;
  try {
    execFileSync('gh', ['release', 'view', tag, '--repo', repo], { stdio: 'ignore' });
    created = false;
  } catch {
    // 标签不存在时创建新 Release
  }
  const ghArgs = created
    ? ['release', 'create', tag, result.file, '--repo', repo, '--title', `${result.manifest.name} ${result.manifest.version}`, '--notes', `发布 ${result.manifest.name} ${result.manifest.version}`]
    : ['release', 'upload', tag, result.file, '--repo', repo, '--clobber'];
  execFileSync('gh', ghArgs, { stdio: 'inherit' });
  await writeFile(registryFile, `${JSON.stringify(merged, null, 2)}\n`);
  console.log(`published ${result.manifest.id}@${result.manifest.version} -> ${tag}`);
}

function contentType(file) {
  if (file.endsWith('.json')) return 'application/json; charset=utf-8';
  if (file.endsWith('.zip')) return 'application/zip';
  return 'application/octet-stream';
}

async function serveDirectory(root, port) {
  const server = createServer(async (request, response) => {
    try {
      const pathname = decodeURIComponent((request.url ?? '/').split('?')[0]);
      const relative = pathname === '/' ? 'index.json' : pathname.replace(/^\/+/, '');
      const file = path.resolve(root, relative);
      if (file !== root && !file.startsWith(`${root}${path.sep}`)) {
        response.writeHead(403).end('forbidden');
        return;
      }
      const body = await readFile(file);
      response.writeHead(200, { 'content-type': contentType(file), 'cache-control': 'no-store' });
      response.end(body);
    } catch {
      response.writeHead(404).end('not found');
    }
  });
  await new Promise((resolve, reject) => {
    server.once('error', reject);
    server.listen(port, '127.0.0.1', resolve);
  });
  const url = `http://127.0.0.1:${port}/index.json`;
  console.log(`local registry: ${url}`);
  console.log(`GAMEPILOT_EXTENSION_DEV=1 GAMEPILOT_EXTENSION_REGISTRY=${url} pnpm --filter @gamepilot/desktop tauri dev`);
}

async function dev(args) {
  const root = path.resolve(args[0] ?? '.');
  const port = Number(option(args, '--port') ?? 17890);
  if (!Number.isInteger(port) || port < 1024 || port > 65535) fail('端口必须在 1024-65535 之间');
  const result = await packInto(root);
  const directory = path.join(path.dirname(root), '.gamepilot-dev', result.manifest.id);
  await mkdir(directory, { recursive: true });
  const filename = path.basename(result.file);
  await cp(result.file, path.join(directory, filename));
  const download = `http://127.0.0.1:${port}/${filename}`;
  const entry = { ...result.entry, download };
  await writeFile(
    path.join(directory, 'index.json'),
    `${JSON.stringify({ schemaVersion: 1, extensions: [entry] }, null, 2)}\n`,
  );
  await serveDirectory(directory, port);
}

export async function run(argv) {
  const [command, ...args] = argv;
  if (command === 'create') return create(args);
  if (command === 'validate') return validate(args);
  if (command === 'pack' || command === 'build') return pack(args);
  if (command === 'dev') return dev(args);
  if (command === 'publish') return publish(args);
  if (command === 'keygen') return keygen(args);
  if (command === 'sign') return sign(args);
  usage();
  if (command && command !== '--help' && command !== '-h') process.exitCode = 1;
}
