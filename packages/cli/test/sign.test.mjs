import { test } from 'node:test';
import assert from 'node:assert/strict';
import { generateKeyPairSync } from 'node:crypto';
import { signManifest, verifyManifestSignature } from '../src/manifest.mjs';

test('signManifest signs the manifest without the signature field', () => {
  const { privateKey } = generateKeyPairSync('ed25519');
  const pem = privateKey.export({ type: 'pkcs8', format: 'pem' });
  const manifest = { schemaVersion: 2, id: 'demo', version: '1.0.0', checksums: { 'ui/index.html': 'a'.repeat(64) } };
  const signed = { ...manifest, signature: signManifest(manifest, pem) };
  assert.equal(verifyManifestSignature(signed), true);
  assert.equal(verifyManifestSignature({ ...signed, version: '1.0.1' }), false);
  assert.equal(verifyManifestSignature({ ...signed, signature: 'ed25519:bad:bad' }), false);
});

test('unsigned manifests remain valid for local packages', () => {
  assert.equal(verifyManifestSignature({ id: 'demo', version: '1.0.0' }), true);
});
