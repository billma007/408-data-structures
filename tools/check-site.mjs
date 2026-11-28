import { access, readFile } from 'node:fs/promises';
import assert from 'node:assert/strict';

const root = '/408-data-structures/';
const read = path => readFile(`public/${path}`, 'utf8');
const chapters = JSON.parse(await readFile('source/_data/chapters.json', 'utf8'));
const home = await read('index.html');
assert.ok(home.includes(`href="${root}reader.css"`));
assert.ok(home.includes('https://billma.top/408-data-structures/'));
await access('public/reader.css');
await access('public/reader.js');
assert.ok((await read('downloads/markdown/full-guide.md')).startsWith('# 数据结构'));

let codeCount = 0;
for (const chapter of chapters) {
  const path = `chapters/${chapter.slug}/`;
  assert.ok(home.includes(`href="${root}${path}"`), `missing chapter link: ${path}`);
  const html = await read(`${path}index.html`);
  assert.ok(html.includes(`<h1>${chapter.title}</h1>`), `missing title: ${path}`);
  assert.ok(html.includes('aria-current="page"'), `missing chapter selection: ${path}`);
  assert.ok(html.includes(`href="${root}downloads/markdown/${chapter.slug}.md"`));
  assert.ok(!html.includes(root + root.slice(1)), `double root: ${path}`);
  assert.ok(!/[A-Z]:[/\\]考研ppt/i.test(html), `local path: ${path}`);
  const markdown = await read(`downloads/markdown/${chapter.slug}.md`);
  if (chapter.code) {
    const code = await read(`downloads/code/${chapter.code}`);
    assert.ok(markdown.includes('```cpp\n' + code.trimEnd() + '\n```'), `embedded/source code mismatch: ${chapter.code}`);
    assert.ok(html.includes(`href="${root}downloads/code/${chapter.code}"`));
    assert.ok(html.includes('<figure') || html.includes('<pre'), `missing code: ${chapter.slug}`);
    codeCount++;
  }
}
assert.equal(chapters.length, 19);
assert.equal(codeCount, 17);
console.log(`Checked ${chapters.length} published chapters and ${codeCount} matching C++ downloads.`);
