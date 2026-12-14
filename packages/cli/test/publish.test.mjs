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
