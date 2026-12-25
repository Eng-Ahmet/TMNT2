'use strict';
// Preserve authored chapter text. Refresh just the source directory tables.
const fs = require('node:fs');
const path = require('node:path').posix;
const {execFileSync} = require('node:child_process');
const assert = require('node:assert/strict');
const root = '.agent/skills/tmnt-maintenance/references/project';
const tree = root + '/tree';
const marker = '<!-- DIRECTORY INDEX -->';
const check = process.argv.includes('--check');
const read = f => fs.readFileSync(f, 'utf8').replace(/\r\n/g, '\n');
const pages = dir => fs.readdirSync(dir,{recursive:true}).map(s => s.replaceAll('\\','/'))
    .filter(s => path.basename(s) === 'README.md').map(s => dir + '/' + s).sort();
const chapters = pages(tree);
const article = d => path.join(tree, d, 'README.md');
const source = f => path.relative(tree, path.dirname(f)) || '.';
const folders = new Set(chapters.map(source));
const title = f => read(f).split('\n')[0].replace(/^# /,'');
const link = (f, dest, label) => '[' + label + '](' + path.relative(path.dirname(f), dest).split('/').map(encodeURIComponent).join('/') + ')';
const plans = pages(root + '/roadmap').filter(f => f !== root + '/roadmap/README.md');
const local = new Set(['AssetWorkshop','Phase1','build','bin','game']);
const files = execFileSync('git',['ls-files','--cached','--others','--exclude-standard','-z'],{encoding:'utf8',maxBuffer:8*1024*1024})
    .split('\0').filter(f => f && !f.startsWith(root+'/') && fs.existsSync(f)).sort();
const sources = new Map();
for (const file of files) {
    const dir = file.startsWith('vendor/') ? file.split('/').slice(0,2).join('/') : path.dirname(file);
    assert(folders.has(dir), 'Add a chapter for ' + dir + ' (' + file + ')');
    if (!sources.has(dir)) sources.set(dir, []);
    sources.get(dir).push(file);
}
function details(f) {
    if (f.endsWith('.png')) {
        const buf=fs.readFileSync(f);
        return buf.readUInt32BE(16) + ' × ' + buf.readUInt32BE(20) + ' px';
    }
    const ext = path.extname(f);
    const patterns = {
        '.cpp':/\b([\w]+::(?:~?\w+))\s*\([^;{}\n]*\)\s*(?:const\s*)?\s*\{/g,
        '.hpp':/^\s*(?:class|struct|namespace|enum(?: class)?)\s+(\w+)/gm,
        '.rs':/^\s*(?:pub\s+)?(?:async\s+)?(?:fn|struct|enum)\s+(\w+)/gm,
        '.cs':/\b(?:class|struct|interface|enum)\s+(\w+)/g,
        '.py':/^\s*(?:def|class)\s+(\w+)/gm,
        '.ps1':/^\s*function\s+([\w-]+)/gmi,
        '.js':/\bfunction\s+(\w+)/g,
        '.inl':/\b(?:namespace|class|struct)\s+(\w+)/g
    };
    if (patterns[ext]) {
        const keys = new Set();
        for (const m of read(f).matchAll(patterns[ext])) {
            keys.add(m[1]);
            if (keys.size === 3) break;
        }
        if (keys.size) return Array.from(keys,k => '`'+k+'`').join(' · ');
    }
    if (ext === '.md') {
        const heading = read(f).match(/^# (.+)/m)?.[1];
        if (heading) return heading.replace(/[|\[\]]/g,' ').slice(0,100);
    }
    return fs.statSync(f).size.toLocaleString('en-US') + ' bytes';
}
let changes = 0;
function save(file, text) {
    if (fs.existsSync(file) && read(file) === text) return;
    if(check) throw Error('Refresh the handbook for ' + file);
    fs.writeFileSync(file, text);
    changes++;
}
for (const file of chapters) {
    const dir = source(file);
    const header = read(file).split(marker);
    assert.equal(header.length,2,'Missing directory index marker in ' + file);
    const child = [...folders].filter(d=>d!=='.' && path.dirname(d)===dir);
    const body = [header[0].trimEnd(),'',marker,''];
    const links = [];
    if(dir!=='.') links.push(link(file,article(path.dirname(dir)),'Parent chapter'));
    if(!local.has(dir)) links.push(link(file,dir,'Source directory'));
    if(links.length) body.push(links.join(' · '),'');
    if(child.length) body.push('## Inside this directory','',...child.map(d => '- '+link(file,article(d),title(article(d)))+' · `'+path.basename(d)+'`'),'');
    const items = sources.get(dir) || [];
    if(items.length) {
        body.push('## File index','','The links open source files. Symbols are a selection of names found in the file.','','| File | Symbols, dimensions or size |','| --- | --- |');
        for(const f of items) body.push('| '+link(file,f,path.relative(dir,f))+' | '+details(f)+' |');
        body.push('');
    }
    save(file,body.join('\n'));
}
const index = root + '/README.md';
const shortcuts = [['Open the offline art library','AssetWorkshop'],['Trace character selection','src/Game/Sequence/Menu'],['Find fighter code','src/Game/Component/Player/ConcretePlayerCharacter'],['Identify an enemy','src/Game/Component/Enemy/ConcreteEnemyCharacter'],['Trace a hit','src/Game/System/Hit'],['Find a map','src/Game/System/Map'],['Check save paths','src/System/PC/SaveLoad'],['Debug LAN rooms','online/src'],['Diagnose setup','scripts/installer'],['Choose a test','scripts/qa']];
const intro = ['# Project handbook','',
    link(index,'README.md','Project home')+' · '+link(index,'AGENTS.md','Agent instructions')+' · '+link(index,root+'/roadmap/README.md','Future plans')+' · '+link(index,'.agent/rules/asset-workshop.md','Local asset guide'),'',
    'This handbook mirrors the source tree. Its '+chapters.length+' directory chapters explain ownership, entry points and checks. The file indexes cover '+files.length.toLocaleString('en-US')+' project files outside this handbook. Ignored builds, retail archives, local artwork and saves have separate location notes.','',
    '## Start with a task','',...shortcuts.map(([name,d])=>'- '+link(index,article(d),name)+' · `'+d+'`'),'',
    '## Local file locations','',
    '| What you need | From the project root |','| --- | --- |',
    '| Searchable local library | `assets/index.html` or `AssetWorkshop/index.html` |',
    '| Actor, rig, portrait and model views | `AssetWorkshop/01-Characters/<role>/<slot-name>/` |',
    '| Stage preview, models and script-specific resources | `AssetWorkshop/02-Maps/<stage-name>/` |',
    '| Original package copies | `AssetWorkshop/03-Packages/` |',
    '| Distinct extracted PNGs | `AssetWorkshop/04-Images/` |',
    '| Copies of active image sources | `AssetWorkshop/05-Overrides/` |',
    '| File hashes and archive offsets | `AssetWorkshop/06-Reference/` |',
    '| Runtime replacement art and source portraits | `assets/` and `data/portraits/` |',
    '| Game data and saved profiles | `game/` |','',
    '## How the parts fit','',
    '1. The installer verifies the payload and prepares a local shortcut. The Windows launcher checks for updates and starts the deployed executable.',
    '2. Platform services open the game directory, initialize display, input and sound, then dispatch the active sequence.',
    '3. The selected character and stage determine resource requests. The loader registers models, textures and motions before gameplay consumes them.',
    '4. Actor states, action parameters and collision determine contact. Effects, sound and the HUD present the result.',
    '5. Stage completion updates the applicable records. Training, campaign and LAN checkpoints have distinct persistence rules.','',
    '## Planned work','',...plans.map(f=>'- '+link(index,f,title(f))),'',
    '## Directory chapters',''];
const buckets = new Map();
for (const f of chapters) {
    const dir=source(f);
    const group = local.has(dir) ? 'Local working folders' : dir.startsWith('src/') ? dir.split('/').slice(0,dir.startsWith('src/Game/')?3:2).join('/') : dir.split('/')[0];
    if(!buckets.has(group)) buckets.set(group, []);
    buckets.get(group).push('- '+link(index,f,title(f))+' · `'+dir+'`');
}
for (const [key,items] of buckets) intro.push('### '+(key==='.'?'Repository root':key),'',...items,'');
intro.push('## Maintaining this handbook','','Edit a chapter above its directory marker. From the repository root run `node scripts/docs/handbook.cjs` to refresh links and file indexes. Run `node scripts/docs/handbook.cjs --check` to check for drift without rewriting files. Changes to the tracked and unignored source tree affect the generated index.','');
save(index,intro.join('\n'));
let links = 0;
for (const f of pages(root)) {
    for(const [,dest] of read(f).matchAll(/\]\(([^)]+)\)/g)) {
        const target = path.join(path.dirname(f), decodeURIComponent(dest.split('#')[0]));
        assert(!target.startsWith('../') && fs.existsSync(target),'Missing target '+target+' in '+f);
        links++;
    }
}
assert(chapters.length >= 100);
console.log({chapters:chapters.length, proposals:plans.length, files:files.length, links, changes});
