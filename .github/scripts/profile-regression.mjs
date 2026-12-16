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

// These are GitHub-flavored ATX headings in the profile README. Keep navigation
// targets stable as the profile grows, including headings with linked text.
function headingAnchors(markdown) {
  const anchors = new Set();
  const counts = new Map();
  let fence = null;
  for (const line of markdown.split(/\r?\n/)) {
    const marker = line.match(/^ {0,3}(\x60{3,}|~{3,})/);
    if (marker) {
      if (!fence) fence = marker[1];
      else if (fence[0] === marker[1][0] && marker[1].length >= fence.length) fence = null;
      continue;
    }
    if (fence) continue;
    const heading = line.match(/^ {0,3}#{1,6}\s+(.+?)\s*#*\s*$/);
    if (!heading) continue;
    const slug = heading[1].replace(/\[([^\]]+)\]\([^)]*\)/g, '$1')
      .replace(/<[^>]+>/g, '')
      .toLowerCase()
      .replace(/[^\p{L}\p{N}\p{M}\s_-]/gu, '')
      .replace(/ /g, '-');
    const duplicate = counts.get(slug) ?? 0;
    counts.set(slug, duplicate + 1);
    anchors.add(duplicate ? slug + '-' + duplicate : slug);
  }
  return anchors;
}

test('profile navigation targets existing headings', () => {
  const markdown = readFileSync(resolve(root, 'README.md'), 'utf8');
  const anchors = headingAnchors(markdown);
  const links = [...markdown.matchAll(/\]\((#[^)\s]+)\)/g)];
  assert.ok(links.length >= 6, 'profile navigation is missing');
  for (const [, target] of links) {
    assert.ok(anchors.has(decodeURIComponent(target.slice(1))), 'Missing heading: ' + target);
  }
});

test('core engineering sections remain visible without expanding menus', () => {
  const markdown = readFileSync(resolve(root, 'README.md'), 'utf8');
  const visible = markdown.replace(/<details\b[^>]*>[\s\S]*?<\/details>/gi, '');
  const headings = headingAnchors(visible);
  for (const required of [
    'selected-projects',
    'engineering-evidence',
    'technical-focus',
    'open-source-contributions',
    'additional-verified-work-in-my-forks',
    'how-i-work',
    'get-in-touch',
  ]) {
    assert.ok(headings.has(required), 'Core section is hidden or missing: ' + required);
  }
  for (const prefix of ['merged-upstream', 'open-upstream-prs', 'recent-reproducible-bug-fixes']) {
    assert.ok([...headings].some(h => h === prefix || h.startsWith(prefix + '-')), 'Core section is hidden or missing: ' + prefix);
  }
});

test('primary SDE résumé, portfolio and contact links remain easy to find', () => {
  const markdown = readFileSync(resolve(root, 'README.md'), 'utf8');
  const intro = markdown.split(/^## /m, 1)[0];
  for (const target of [
    'https://krahul70248.github.io/Rahul_Kumar_SDE_Resume_Updated.pdf',
    'https://krahul70248.github.io/',
    'mailto:krahul70249@gmail.com',
  ]) {
    assert.ok(intro.includes('](' + target + ')'), 'Missing primary link: ' + target);
  }
});

test('contributor gates are recorded independently of upstream acceptance', () => {
  const markdown = readFileSync(resolve(root, 'README.md'), 'utf8');
  assert.match(markdown, /Microsoft CLA[^\n]*5\/5 passed/);
  assert.match(markdown, /AboutCode DCO[^\n]*8\/8 passed/);
  assert.match(markdown, /Later submissions and hosted CI must be checked separately/);
  assert.match(markdown, /The new PRs' CLA\/DCO state was not reverified/);
  assert.match(markdown, /Review and merge decisions remain with maintainers/);
  assert.match(markdown, /not accepted or merged/);
  assert.doesNotMatch(markdown, /Open · DCO sign-off pending|Open · Microsoft CLA pending/);
});
