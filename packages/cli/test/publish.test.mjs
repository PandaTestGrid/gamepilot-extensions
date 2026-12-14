import { test } from 'node:test';
import assert from 'node:assert/strict';
import { mergeRegistry } from '../src/cli.mjs';

test('mergeRegistry replaces the same extension and keeps others', () => {
  const index = { schemaVersion: 1, extensions: [{ id: 'a', version: '1.0.0' }, { id: 'b', version: '1.0.0' }] };
  const merged = mergeRegistry(index, { id: 'a', version: '1.1.0' });
  assert.equal(merged.schemaVersion, 1);
  assert.deepEqual(merged.extensions.map((item) => [item.id, item.version]), [['b', '1.0.0'], ['a', '1.1.0']]);
});

test('mergeRegistry rejects an invalid index', () => {
  assert.throws(() => mergeRegistry({ schemaVersion: 2, extensions: [] }, { id: 'a', version: '1.0.0' }));
});

test('mergeRegistry keeps other platform assets when publishing one platform', () => {
  const index = {
    schemaVersion: 1,
    extensions: [{
      id: 'demo',
      version: '1.0.0',
      platforms: ['macos-arm64'],
      download: 'https://example.test/mac.zip',
      sha256: 'a'.repeat(64),
      size: 10,
    }],
  };
  const merged = mergeRegistry(index, {
    id: 'demo',
    version: '1.0.1',
    platforms: ['windows-x64'],
    download: 'https://example.test/win.zip',
    sha256: 'b'.repeat(64),
    size: 20,
  });
  const entry = merged.extensions.find((item) => item.id === 'demo');
  assert.deepEqual(entry.platforms, ['macos-arm64', 'windows-x64']);
  assert.deepEqual(entry.assets, [
    { platform: 'macos-arm64', download: 'https://example.test/mac.zip', sha256: 'a'.repeat(64), size: 10 },
    { platform: 'windows-x64', download: 'https://example.test/win.zip', sha256: 'b'.repeat(64), size: 20 },
  ]);
});

test('mergeRegistry replaces the asset for the same platform', () => {
  const index = {
    schemaVersion: 1,
    extensions: [{
      id: 'demo',
      version: '1.0.0',
      platforms: ['macos-arm64', 'windows-x64'],
      assets: [
        { platform: 'macos-arm64', download: 'old-mac', sha256: 'a'.repeat(64), size: 10 },
        { platform: 'windows-x64', download: 'old-win', sha256: 'b'.repeat(64), size: 20 },
      ],
    }],
  };
  const merged = mergeRegistry(index, {
    id: 'demo',
    version: '1.0.1',
    platforms: ['windows-x64'],
    download: 'new-win',
    sha256: 'c'.repeat(64),
    size: 30,
  });
  const entry = merged.extensions.find((item) => item.id === 'demo');
  assert.deepEqual(entry.assets.map((asset) => asset.download), ['old-mac', 'new-win']);
  assert.equal(entry.version, '1.0.1');
});
