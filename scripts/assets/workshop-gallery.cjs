'use strict';
// Entirely offline. Keep the gallery usable without a local HTTP server.
const path = require('node:path').posix;
const esc = s => String(s).replaceAll('&', '&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;');
const style = `
*{box-sizing:border-box}body{margin:0;color:#e6eeed;background:#0d1418;font:15px/1.5 "Segoe UI",sans-serif}
main{width:min(94%,1500px);margin:0 auto 60px}a{color:inherit;text-decoration:none}a:hover{color:#bcfa7c}
header{display:flex;align-items:center;gap:22px;flex-wrap:wrap;border-bottom:1px solid #293638;padding:22px 0}
.logo{color:#bcfa7c;font-size:17px;font-weight:800;letter-spacing:1.5px}header b{font-weight:500;color:#aabdbf}
section{padding:34px 0 18px;display:flex;gap:25px;align-items:center;flex-wrap:wrap}
h1{font-size:clamp(30px,4vw,50px);line-height:1.08;letter-spacing:-.03em;margin:8px 0 12px;overflow-wrap:anywhere}
h2{font-size:20px;margin-top:30px}small{font-size:12px;display:block;color:#9eb3b7;overflow-wrap:anywhere}
p{margin:6px 0;color:#b5c5c6}.kicker{color:#bcfa7c;font:600 12px Consolas,monospace;letter-spacing:2px}
.tools,.links{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin:15px 0 22px}
input,button,.links a{background:#19262c;border:1px solid #35464d;border-radius:7px;color:inherit;padding:10px 15px;font:inherit}
input{flex:1;min-width:215px}input::placeholder{color:#9ba9b3}button{cursor:pointer}
button[aria-pressed=true],button:hover{background:#bcfa7c;color:#14220b;border-color:#bcfa7c}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(min(204px,100%),1fr));gap:14px}
.card{background:#182328;border:1px solid #2a393d;border-radius:10px;overflow:hidden}
.card:hover{border-color:#bcfa7c}.card div{padding:12px 14px;overflow-wrap:anywhere}.card strong{display:block;font-size:15px;margin:4px 0}
.tag{color:#bcfa7c;font:12px Consolas,monospace}.card img,.hero{display:block;width:100%;height:166px;object-fit:contain;background:#10191d}
.hero{max-width:290px;height:228px;border-radius:8px}.map img{aspect-ratio:16/9;height:auto;object-fit:cover}
.art img{background-color:#243238;background-image:conic-gradient(#2c3b42 25%,transparent 0 50%,#2c3b42 0 75%,transparent 0);background-size:20px 20px}
.rows{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(368px,100%),1fr));gap:7px}
.row{background:#182328;padding:10px 14px;border-radius:6px;overflow-wrap:anywhere}.row a{color:#bcfa7c}
[hidden]{display:none!important}:focus-visible{outline:3px solid #bbf981;outline-offset:2px}
`;
const script = `
const list = Array.from(document.querySelectorAll('[data-text]'));
const field = document.querySelector('input');
const filters = document.querySelectorAll('button[data-kind]');
let chosen = '';
function show() {
  const keys = field.value.trim().toLowerCase().split(/\\s+/);
  let count = 0;
  for (const card of list) {
    card.hidden = (chosen && card.dataset.type !== chosen) || !keys.every(key=>card.dataset.text.includes(key));
    if (!card.hidden) count++;
  }
  for(const button of filters) button.setAttribute('aria-pressed',String(button.dataset.kind === chosen));
  document.querySelector('output').textContent = count + ' / ' + list.length;
}
if(field){field.addEventListener('input',show);for(const button of filters)button.onclick=()=>{chosen=button.dataset.kind;show()};show()}
`;
module.exports = ({write, sections, packages, textures, overrides}) => {
    write('gallery.css', style);
    write('gallery.js', script);
    const pages = [['index.html','Characters'],['maps.html','Maps'],['packages.html','LPAC'],['images.html','All textures'],
        ['overrides.html','Overrides'],['reference.html','Reference']];
    function page(file, title, caption, note, render, preview) {
        const url = target => path.relative(path.dirname(file), target).split('/').map(encodeURIComponent).join('/');
        const link = (href, label) => '<a href="' + url(href) + '">' + esc(label) + '</a>';
        const image = (src,label) => '<img loading="lazy" decoding="async" src="' + url(src) + '" alt="' + esc(label) + '">';
        const search = (hint, groups=[]) => '<div class="tools"><input type="search" aria-label="Search" placeholder="' + esc(hint)
            + '">' + (groups.length ? ['',...groups].map(g => '<button data-kind="' + esc(g) + '">' + esc(g||'All') + '</button>').join('') : '')
            + '<output aria-live="polite"></output></div>';
        const attrs = (text,type='') => ' data-text="' + esc(text.toLowerCase()) + '" data-type="' + esc(type) + '"';
        function tile(href,src,name,tag,detail,keys='',type='',cls='art') {
            return '<a class="card ' + cls + '" href="' + url(href) + '"' + attrs([name,tag,detail,keys].join(' '),type) + '>'
                + (src ? image(src,name) : '') + '<div><span class="tag">' + esc(tag) + '</span><strong>' + esc(name)
                + '</strong><small>' + esc(detail) + '</small></div></a>';
        }
        const nav = pages.map(([url,name]) => link(url, name)).join('');
        write(file, '<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">'
            + '<title>' + esc(title) + ' · TMNT 2 Workshop</title><link rel="stylesheet" href="' + url('gallery.css') + '">'
            + '<main><header><a class="logo" href="' + url('index.html') + '">TMNT 2 <b>/ WORKSHOP</b></a>' + nav + '</header><section>'
            + (preview ? '<a href="' + url(preview) + '"><img class="hero" src="' + url(preview) + '" alt="Preview"></a>' : '')
            + '<div><div class="kicker">' + esc(caption) + '</div><h1>' + esc(title) + '</h1><p>' + esc(note) + '</p></div></section>'
            + render({link,tile,search,attrs}) + '</main><script src="' + url('gallery.js') + '"></script></html>');
    }
    const grid = content => '<div class="grid">' + content.join('') + '</div>';
    const rows = content => '<div class="rows">' + content.join('') + '</div>';
    const links = content => '<div class="links">' + content.join('') + '</div>';
    for (const isMap of [false,true]) {
        const list = sections.filter(s => (s.type === 'Map') === isMap);
        page(isMap ? 'maps.html':'index.html', isMap ? 'Maps & arenas':'Character library',
            isMap ? '107 STAGE PACKAGES   /   68 DISTINCT ARENAS':'87 TRAINING SLOTS   /   5 ADDITIONAL STAGE MODELS',
            isMap ? 'Battle Nexus has 40 scripts sharing one arena preview. Each stage has its own files.'
                :'Browse portraits, model views, meshes and textures. These are local working copies.',
            ({tile,search}) => search(isMap ? 'Find a map, stage ID or package…':'Find a name, rig, player ID or stage…',
                isMap ? []:['Player','Boss','Enemy','NPC','Additional'])
            + grid(list.map(s => tile(s.folder + '/index.html',s.preview,s.title,s.number + '  /  ' + s.type,
                (s.rig || s.id) + ' · ' + s.models.length + ' models · ' + s.textures.length + ' textures',
                s.id + ' ' + s.packages.map(p=>p.name).join(' '),s.type,isMap ? 'map':''))));
    }
    page('packages.html','LPAC archive','232 PACKAGES','Includes stage, player, ride, menu, database, effects and language resources.',
        ({search,tile}) => search('Find a package by path or number…') + grid(packages.map(p =>
            tile(p.folder+'/index.html',p.textures[0]?.file,p.name,'LPAC  /  ' + p.id,p.models.length + ' models · ' + p.textures.length + ' textures'))));
    page('images.html','Texture library','2,982 UNIQUE IMAGES   /   10,322 USES','Search by texture name, set or package. Open an image to see the full PNG.',
        ({search,tile}) => search('Try maptex, enemy002, db_leo, st01t…') + grid(textures.map(t =>
            tile(t.file,t.file,t.image.filename,t.image.width+' × '+t.image.height,t.records.length+' uses · '+t.records[0].package,
                t.records.map(r=>[r.package,r.name,r.set].join(' ')).join(' ')))));
    page('overrides.html','Project images','LOOSE FILES','These working copies preserve each source path under 05-Overrides.',
        ({search,tile}) => search('Find a sheet, portrait or HUD asset…') + grid(overrides.map(r =>
            tile(r.file,r.file,path.basename(r.source),'PROJECT',r.source))));
    page('reference.html','Working with the export','LOCAL WORKSPACE','Edits here stay separate from the installed game. Keep original packages for comparison.',
        ({link}) => links(['Workshop.md','Expanded-Edition.md','Characters.csv','Maps.csv','Packages.csv','Models.csv','Textures.csv','WorkingCopies.csv','Files.csv']
            .map(f=>link('06-Reference/'+f,f))) + '<p>Models are RenderWare clumps (.dff) or worlds (.bsp). Some meshes contain collision or camera geometry. A texture sheet can hold several drawings.</p>');
    for (const s of [...sections,...packages]) {
        const sources = s.packages || [s];
        page(s.folder+'/index.html',s.title||s.name,s.type || ('LPAC  /  '+s.id),s.note||s.source,
            ({link,search,tile,attrs}) => (s.views?.length ? '<h2>Views & portraits</h2>' + links(s.views.map(f=>link(f,path.basename(f)))) : '')
            + '<h2>Source packages</h2>' + rows(sources.map(p=>'<div class="row">'+link(p.file,p.name)
                +(p.index ? ' · '+link(p.index,'Full contents'):'')+'</div>'))
            + (s.models.length || s.textures.length ? search('Filter models and textures…'): '<p>This package has no indexed models or textures.</p>')
            + (s.models.length ? '<h2>Models · '+s.models.length+'</h2>'+rows(s.models.map(m=>
                '<div class="row"'+attrs(m.file+' '+m.kind+' '+m.package)+'>'+link(m.file,path.basename(m.file))+
                '<small>'+esc(m.kind+' · '+m.package+' · '+m.bytes+' bytes')+'</small></div>')):'')
            + (s.textures.length ? '<h2>Textures · '+s.textures.length+'</h2>'+grid(s.textures.map(t =>
                tile(t.file,t.file,t.name,t.dimensions+' · '+t.set,t.package,t.file+' '+t.uniqueImage))):''), s.preview);
    }
};
