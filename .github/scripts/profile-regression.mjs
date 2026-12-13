import assert from 'node:assert/strict';
import { existsSync, readFileSync } from 'node:fs';
import { dirname, resolve, sep } from 'node:path';
import { fileURLToPath } from 'node:url';
import { test } from 'node:test';

const root = fileURLToPath(new URL('../../', import.meta.url));
const markdownFiles = [
  'README.md',
  'docs/engineering-and-open-source-evidence.md',
  'docs/jan-drishti/README.md',
  'docs/vigilens/verification.md',
];

test('markdown links to versioned files and images resolve in the checkout', () => {
  for (const file of markdownFiles) {
    const markdown = readFileSync(resolve(root, file), 'utf8');
    for (const [, target] of markdown.matchAll(/\]\(([^)\s]+)\)/g)) {
      if (/^(?:[a-z][a-z0-9+.-]*:|#|\/\/)/i.test(target)) continue;
      const relative = decodeURIComponent(target.split(/[?#]/)[0]);
      if (!relative) continue;
      const resolved = resolve(root, dirname(file), relative);
      assert.ok(resolved.startsWith(root.endsWith(sep) ? root : root + sep), `${file}: link escapes repository: ${target}`);
      assert.ok(existsSync(resolved), `${file}: missing local target: ${target}`);
    }
  }
});
