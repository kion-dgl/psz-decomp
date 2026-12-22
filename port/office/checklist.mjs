// Run with node after exporting the local review clips. No server required.
import {readFileSync, writeFileSync, existsSync} from 'node:fs';
const local = path => new URL(path, import.meta.url);
const output = local('../dist/dairon/animation-checklist.html');
const source = readFileSync(local('ANIMATION_CHECKLIST.md'), 'utf8');
const rows = [];
for (const match of source.matchAll(/^- \[([ x])\] \*\*(\d+) · (.+?)\*\* — (.+?) (`.+)$/gm)) {
  const [, state, number, title, note, scripts] = match;
  const ids = scripts.replaceAll('`','').split(' ');
  const chapters = 'storylines/scenes/'+number+'.mp4';
  const video = existsSync(new URL(chapters, output)) ? chapters :
    [null,'snowball.mp4','cast-awakening.mp4','wrong-kai.mp4'][+number] ?? 'actions/'+number+'.mp4';
  if (+number !== rows.length+1 || !existsSync(new URL(video, output)))
    throw Error('Check scene '+number+' and its local clip '+video);
  rows.push({number,title,note,ids,video,done:state==='x'});
}
if (!rows.length) throw Error('No review rows');
let page = readFileSync(local('checklist.html'), 'utf8');
if (existsSync(new URL('storylines/index.html', output)))
  page = page.replace('<!--BATCH-->','<a href="storylines/index.html">Watch batch ↗</a>');
writeFileSync(output,page.replace('/*ROWS*/[]',JSON.stringify(rows).replaceAll('<','\\u003c')));
console.log('Wrote',rows.length,'scenes');
