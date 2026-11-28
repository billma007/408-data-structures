import { mkdir, readFile, writeFile } from 'node:fs/promises';

const chapters = JSON.parse(await readFile('source/_data/chapters.json', 'utf8'));
const links = [];
const fullLinks = [];
const fullChapters = [];
for (const [index, chapter] of chapters.entries()) {
  const name = chapter.slug + '.md';
  const markdown = await readFile(`source/downloads/markdown/${name}`, 'utf8');
  const folder = `source/chapters/${chapter.slug}`;
  await mkdir(folder, { recursive: true });
  const body = markdown.replace(/^# [^\n]+\n+/, '').replaceAll('](../code/', '](../../downloads/code/');
  const fields = ['---', `title: ${JSON.stringify(chapter.title)}`, 'layout: chapter', `slug: ${chapter.slug}`, '---', ''];
  await writeFile(`${folder}/index.md`, fields.join('\n') + body, 'utf8');
  links.push(`- [${chapter.title}](${name})`);
  const anchor = 'chapter-' + String(index).padStart(2, '0');
  fullLinks.push(`- [${chapter.title}](#${anchor})`);
  fullChapters.push(`---\n\n<a id="${anchor}"></a>\n\n${markdown.trimEnd()}`);
}
await writeFile('source/downloads/markdown/README.md', `# 408 数据结构 C++ 教程\n\n[完整 Markdown](full-guide.md)\n\n${links.join('\n')}\n`, 'utf8');
await writeFile('source/downloads/markdown/full-guide.md',
  `# 数据结构 C++：按讲义从零写算法\n\n## 本册目录\n\n${fullLinks.join('\n')}\n\n${fullChapters.join('\n\n')}\n`,
  'utf8');
