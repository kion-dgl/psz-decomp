// Assemble local muted 30 fps captures. No game assets are distributed here.
// node port/office/storylines.mjs [directory with edits.json and cuts/] [--pages]
import {execFileSync} from 'node:child_process';
import {copyFileSync, existsSync, mkdirSync, readFileSync, writeFileSync, renameSync} from 'node:fs';
import {dirname, join, relative, resolve} from 'node:path';
import {fileURLToPath} from 'node:url';

const here = dirname(fileURLToPath(import.meta.url));
const dist = resolve(here,'../dist/dairon/storylines');
const source = resolve(process.argv.slice(2).find(a=>!a.startsWith('--')) || join(here,'../build/reel'));
const pagesOnly = process.argv.includes('--pages');
const read = file=>readFileSync(file,'utf8');
const scenes = {'00':{title:'Sarisa lands in the valley',note:'Watch the collision, Resta and dusty exit.',ids:['st01h_ev06']}};
const checklist = read(join(here,'ANIMATION_CHECKLIST.md'));
for (const match of checklist.matchAll(/^- \[[ x]\] \*\*(\d+) · (.+?)\*\* — (.+?) (`.+)$/gm))
  scenes[match[1]]={title:match[2],note:match[3],ids:match[4].replaceAll('`','').split(' ')};

const run = (exe,args)=>execFileSync(exe,args,{encoding:'utf8',maxBuffer:2**22});
function inspect(path,uncut=false) {
  const result=JSON.parse(run('ffprobe',['-v','error','-show_streams','-show_chapters','-of','json',path]));
  const video=result.streams.find(t=>t.codec_type==='video');
  if (result.streams.some(t=>t.codec_type==='audio') || video?.codec_name!=='h264' ||
      (!uncut && (video.width!==960 || video.height!==600)) ||
      video.avg_frame_rate!=='30/1' || !(+video.nb_frames>0))
    throw Error('Expected muted 30 fps H.264 (960×600 for review cuts) in '+path);
  return {frames:Number(video.nb_frames),chapters:result.chapters};
}
function assemble(id,title,clips) {
  const list=[], meta=[';FFMETADATA1','title='+title];
  let frame=0;
  for (const cut of clips) {
    const chapter=[cut.route,cut.number,scenes[cut.number].title,cut.label].join(' · ');
    list.push("file 'cuts/"+cut.file+".mp4'",'duration '+(cut.frames/30).toFixed(6));
    meta.push('[CHAPTER]','TIMEBASE=1/30','START='+frame,'END='+(frame+=cut.frames),
              'title='+chapter.replace(/[\\=;#]/g,'\\$&'));
  }
  const path=join(dist,id+'.mp4'), temp=path+'.part.mp4';
  const input=join(source,'list.txt'), chapters=join(source,'chapters.txt');
  writeFileSync(input,list.join('\n')+'\n');
  writeFileSync(chapters,meta.join('\n')+'\n');
  run('ffmpeg',['-y','-v','error','-f','concat','-i',input,'-f','ffmetadata','-i',chapters,
                '-map','0:v:0','-map_metadata','1','-map_chapters','1','-c','copy','-movflags','+faststart',temp]);
  const check=inspect(temp);
  let start=0;
  if (check.frames!==frame || check.chapters.length!==clips.length ||
      clips.some((clip,i)=>{
        const off=Math.abs(Number(check.chapters[i].start_time)-start/30);
        start+=clip.frames;
        return off>.002;
      })) throw Error('Chapter or frame mismatch for '+id);
  renameSync(temp,path);
}
mkdirSync(join(dist,'scenes'),{recursive:true});
const index=join(dist,'chapters.json');
const routes=pagesOnly?JSON.parse(read(index)):JSON.parse(read(join(source,'edits.json')));
const ids=new Set(), files=new Set(), runs=new Set();
for (const route of routes) {
  if (!/^[a-z0-9]+$/.test(route.id) || ids.has(route.id)) throw Error('Invalid route '+route.id);
  ids.add(route.id);
  route.clips=route.clips.map(({file,number,label,script,frames,run})=>{
    if (!/^[a-z0-9-]+$/.test(file) || files.has(file) || !scenes[number]?.ids.includes(script))
      throw Error('Invalid clip '+file+' / '+script);
    files.add(file);
    if (!pagesOnly) frames=inspect(join(source,'cuts',file+'.mp4')).frames;
    if (run!==undefined && !runs.has(run)) {
      if (typeof run!=='string' || !/^[a-z0-9-]+$/.test(run)) throw Error('Invalid run for '+file);
      if (!pagesOnly) {
        const path=join(source,'runs',run+'.mp4');
        inspect(path,true);
        mkdirSync(join(dist,'runs'),{recursive:true});
        copyFileSync(path,join(dist,'runs',run+'.mp4'));
      }
      runs.add(run);
    }
    return {file,number,label,script,frames,run,route:route.label};
  });
}
const all=routes.flatMap(r=>r.clips);
for (const [number,scene] of Object.entries(scenes)) {
  const cuts=all.filter(c=>c.number===number);
  for (const id of scene.ids)
    if (!cuts.some(c=>c.script===id)) throw Error('Missing checklist event '+id);
  if (!pagesOnly && number!=='00') assemble('scenes/'+number,scene.title,cuts);
}
const batch={id:'all',title:'All storylines',clips:all};
if (!pagesOnly) {
  for (const route of [...routes,batch]) assemble(route.id,route.title,route.clips);
  // Keep alternate replies together, then show the uncut transition into
  // battle. The Newman rematch stays in its own storyline and scene 12.
  const handoffs=all.filter(c=>['st01h_ev07','st03h_ev05','sq04_ev03'].includes(c.script) &&
    ['12','32','33'].includes(c.number));
  assemble('boss-handoffs','Reyburn and Octo Diablo',handoffs);
  writeFileSync(index,JSON.stringify(routes,null,2)+'\n');
}
const template=read(join(here,'storylines.html')).replace('<!--BOSSES-->',
  existsSync(join(dist,'boss-audit.html'))
    ? '<a href="boss-audit.html">Boss review ↗</a>'
    : '<a href="boss-handoffs.mp4">Boss reel ↗</a>');
const data=JSON.stringify({routes,scenes}).replaceAll('<','\\u003c');
for(const r of [batch,...routes]) {
  const name=r.id==='all'?'index':r.id;
  writeFileSync(join(dist,name+'.html'),template.replace('/*DATA*/{}',()=>data)
    .replace('data-route="all"','data-route="'+r.id+'"').replace('<title>Story review','<title>'+r.title+' · Story review'));
  console.log(name, r.clips.length, 'chapters', (r.clips.reduce((n,c)=>n+c.frames,0)/30).toFixed(2),'s');
}
console.log('Wrote',files.size,'excerpts to',relative(process.cwd(),dist));
