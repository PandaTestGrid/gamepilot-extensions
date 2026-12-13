import { cp, mkdir, readFile, writeFile } from 'node:fs/promises';
import { createHash } from 'node:crypto';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { checksums, payloadFiles, readManifest } from './manifest.mjs';
import { createZip } from './zip.mjs';

const here = path.dirname(fileURLToPath(import.meta.url));
const templates = path.resolve(here, '../../../templates');

function usage() {
  console.log(`gamepilot-plugin <command>

  create <dir> --id <id> --name <name>   创建插件
  validate <dir>                         校验清单和文件
  pack <dir>                             构建 dist/<id>-<version>.zip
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
  console.log(`valid ${manifest.id}@${manifest.version} (${files.length} files)`);
}

async function pack(args) {
  const root = path.resolve(args[0] ?? '.');
  const manifest = await readManifest(root);
  const files = await payloadFiles(root);
  const digest = await checksums(root);
  manifest.checksums = digest;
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
  console.log(file);
  console.log(JSON.stringify(entry, null, 2));
}

export async function run(argv) {
  const [command, ...args] = argv;
  if (command === 'create') return create(args);
  if (command === 'validate') return validate(args);
  if (command === 'pack' || command === 'build') return pack(args);
  usage();
  if (command && command !== '--help' && command !== '-h') process.exitCode = 1;
}
