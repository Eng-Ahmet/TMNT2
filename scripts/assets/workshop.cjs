// Run from the repository root with Node 22+ on Windows. Local maintenance only.
'use strict';
const fs = require('node:fs');
const path = require('node:path');
const assert = require('node:assert/strict');
const crypto = require('node:crypto');
const {execFileSync} = require('node:child_process');
const gallery = require('./workshop-gallery.cjs');
const read = file => fs.readFileSync(file, 'utf8').replace(/^\uFEFF/, '');
const sha = data => crypto.createHash('sha256').update(data).digest('hex');
const pad = (i, n = 2) => String(i).padStart(n, '0');
const unique = items => Array.from(new Set(items));
const slug = name => name.replace(/[^A-Za-z0-9_-]+/g, '_').slice(0, 64);
const linkKey = (file, offset) => file + ':' + offset;
const exists = fs.existsSync;
function csv(file) {
    // All source tables here use one physical line per record.
    const fields = line => Array.from((line + ',').matchAll(/(?:"((?:[^"]|"")*)"|([^,"]*)),/g),
        m => m[1] !== undefined ? m[1].replace(/""/g, '"') : m[2]);
    const [head, ...lines] = read(file).trimEnd().split(/\r?\n/);
    const keys = fields(head);
    return lines.map(line => {
        const values = fields(line);
        assert.equal(values.length, keys.length, 'Unexpected columns in ' + file + ': ' + line.slice(0, 80));
        return Object.fromEntries(keys.map((key, i) => [key, values[i]]));
    });
}
const dir = path.resolve('AssetWorkshop');
const checkOnly = process.argv[2] === '--verify';
const brief = !checkOnly && process.argv[2];
if (!checkOnly && exists(dir)) throw Error('AssetWorkshop exists. Keep your edits and rename the folder before a new export.');
assert(exists('remaster/inventory.csv') && exists('archives/previews.zip'), 'Run from the audited PC checkout');
const work = checkOnly ? dir : path.resolve('build', 'workshop-' + crypto.randomUUID());
function resolve(name) {
    const file = path.resolve(work, name);
    assert(file.startsWith(work + path.sep) && !name.includes(':'), 'Invalid output: ' + name);
    return file;
}
function output(name) {
    const file = resolve(name);
    fs.mkdirSync(path.dirname(file), {recursive:true});
    return file;
}
function write(name, data) {
    fs.writeFileSync(output(name), data, {flag:'wx'});
}
function copy(file, dest) {
    fs.copyFileSync(file, output(dest), fs.constants.COPYFILE_EXCL);
}
function table(file, rows) {
    const keys = Object.keys(rows[0]);
    const line = fields => fields.map(v => '"' + String(v ?? '').replace(/"/g, '""') + '"').join(',');
    write(file, '\uFEFF' + [line(keys), ...rows.map(row => line(keys.map(key => row[key])))].join('\r\n') + '\r\n');
}
function verify() {
    const files = csv(resolve('06-Reference/Files.csv'));
    for (const f of files) {
        const file = resolve(f.path);
        assert.equal(sha(fs.readFileSync(file)), f.sha256, 'Changed file ' + f.path);
        if (file.endsWith('.html')) {
            for (const [, url] of read(file).matchAll(/(?:href|src)="([^"]+)"/g)) {
                if (url.startsWith('#')) continue;
                const target = path.resolve(path.dirname(file), decodeURIComponent(url.split('#')[0]));
                assert(target.startsWith(work + path.sep) && exists(target), 'Broken link in ' + f.path + ': ' + url);
            }
        }
    }
    console.log('Verified ' + files.length + ' files and static gallery links.');
}
if (checkOnly) { verify(); process.exit(0); }
fs.mkdirSync(work, {recursive:true});
console.log('Staging at ' + work);
const sources = csv('remaster/inventory.csv').filter(r =>
    ['game/TMNT.DAT','game/TMNTE.DAT'].includes(r.file) || /^data\/Common\/[\w/]+\.lpac$/i.test(r.file));
const roster = JSON.parse(read('remaster/entities.json')).filter(e => e.rig);
const picks = Array.from(read('.agent/skills/tmnt-maintenance/references/ALL_CHARACTER_ROSTER.md')
    .matchAll(/^\| (\d+) \| ([^|]+) \| (\d+) \|/gm), m => ({id:+m[1], name:m[2], family:+m[3]}));
const venues = Array.from(read('src/Game/Component/GameMain/TrainingMaps.hpp')
    .matchAll(/STAGEID::ID_(ST\w+),\s*"([^"]+)"/g), (m, i) => ({id:m[1], name:m[2], cell:i}));
const stages = csv('remaster/links.csv').filter(r => r.type === 'Stage' && r.packages);
assert.equal(roster.length, 87);
assert.equal(picks.length, roster.length);
assert.equal(venues.length, 68);
assert.equal(stages.length, 107);
const audit = file => csv('UltraAudit/qhdart/' + file + '.csv');
const refs = new Map(audit('references').map(r => [linkKey(r.archive, r.offset), r]));
const images = new Map(audit('images').map(r => [r.png, r]));
const cards = audit('cards');
const archive = new Map(csv('archives/previews.csv').map(r => [r.Path, r]));
const plan = {entries:[], cells:[]};
function archived(source, dest, hash) {
    const entry = archive.get(source);
    assert(entry && entry.Hash.toLowerCase() === (hash || entry.Hash.toLowerCase()), 'Image audit mismatch ' + source);
    plan.entries.push({source, dest, bytes:+entry.Length, sha256:entry.Hash.toLowerCase()});
    return dest;
}
function cell(source, dest, width, height, x, y, w, h) {
    plan.cells.push({source, dest, width, height, x, y, w, h});
    return dest;
}
const portraits = new Map();
for (const [i, actor] of roster.entries()) {
    assert.equal(picks[i].id, i);
    const folder = '01-Characters/' + actor.role + '/' + pad(i) + '-' + slug(picks[i].name);
    const preview = folder + '/Preview.png';
    const views = [];
    if (i < 12) {
        const card = cards.find(c => +c.id === i);
        assert.equal(card.name.toUpperCase(), picks[i].name);
        const [left, top, right, bottom] = card.rect.split(' ').map(Number);
        if (i < 4) {
            // SelectionArt::cells and PortraitFrame::full. Keep original texels.
            const [x, y] = [[36,191],[35,170],[34,186],[36,177]][i];
            const [w,h] = card.source.split('x').map(Number);
            cell(card.path, preview, 512, 512, x, y, w/4, h/4);
        } else cell(card.path, preview, 1254, 1254, left, top, right-left, bottom-top);
        views.push(archived(card.live, folder + '/Views/Selection.png'));
        for (const view of ['body','front','angle','game']) {
            const src = 'UltraAudit/portrait2/qa/after-9989-9455/row' + Math.floor(i/4) + '-id' + pad(i) + '-' + view + '.png';
            views.push(archived(src, folder + '/Views/' + view + '.png'));
        }
        const extra = ['elite_guard','hun','shredder','usagi'].find(key => slug(picks[i].name).toLowerCase() === key);
        for (const src of [card.path, ...(extra ? ['assets/portraits/' + extra + '.png','data/portraits/' + extra + '.jpg'] : [])]) {
            const dest = folder + '/Portraits/' + path.basename(src);
            copy(src, dest);
            views.push(dest);
        }
    } else {
        const n = i-12;
        cell('assets/training/roster.png', preview, 3840, 3584, n%10*384, Math.floor(n/10)*448, 384, 448);
        const capture = 'build/roster-results/' + i + '.bmp';
        const dest = folder + '/Views/Model.bmp';
        copy(capture, dest);
        views.push(dest);
    }
    portraits.set(actor.id, {folder, preview, views});
}
for (const stage of stages) {
    const match = venues.find(v => v.id === (stage.id.startsWith('ST60X_') ? 'ST60X_A01' : stage.id));
    assert(match, stage.id);
    stage.folder = '02-Maps/' + stage.id + '-' + slug(match.name);
    stage.venue = match;
    stage.preview = cell('assets/training/maps.png', stage.folder + '/Preview.png', 3072, 1944,
        match.cell%8*384, Math.floor(match.cell/8)*216, 384, 216);
}
const textures = new Map();
for (const ref of refs.values()) {
    if (textures.has(ref.png)) continue;
    const image = images.get(ref.png);
    assert.equal(path.basename(ref.png), image.filename);
    const file = archived(ref.png, '04-Images/' + image.filename, image.pngSha256);
    textures.set(ref.png, {file, image, records:[]});
}
assert.equal(textures.size, 2982);
write('ImageSources.json', JSON.stringify(plan, null, 2));
execFileSync('powershell.exe', ['-NoProfile','-ExecutionPolicy','Bypass','-File','scripts/assets/workshop-images.ps1',
    '-JobFile', resolve('ImageSources.json')], {stdio:'inherit', windowsHide:true});
for (const entry of plan.entries) assert.equal(sha(fs.readFileSync(resolve(entry.dest))), entry.sha256, entry.source);
console.log('Archived PNGs verified. Reading package and model ranges.');
const inventory = [], packages = new Map(), models = [], occurrences = [];
const archives = new Map();
function sourceBytes(r) {
    if (!archives.has(r.file)) archives.set(r.file, fs.readFileSync(r.file));
    const data = archives.get(r.file).subarray(+r.offset, +r.offset + +r.bytes);
    assert.equal(data.length, +r.bytes);
    assert.equal(sha(data), r.sha256, 'Source differs from inventory: ' + linkKey(r.file, r.offset));
    return data;
}
for (const r of sources.filter(r => r.usage === 'LPAC' || (r.usage === 'FILE' && r.file.endsWith('.lpac')))) {
    const data = sourceBytes(r);
    assert.equal(data.toString('ascii', 0, 4), 'LPAC');
    const folder = '03-Packages/' + r.package.replace(/\.lpac$/, '');
    const file = folder + '/' + path.basename(folder) + '.lpac';
    write(file, data);
    assert(!packages.has(r.package));
    packages.set(r.package, {folder, file, name:r.package, sha256:r.sha256, bytes:r.bytes,
        offset:r.offset, source:r.file, models:[], textures:[], id:pad(packages.size + 1, 3)});
}
assert.equal(packages.size, 232);
for (const r of sources) {
    if (!['MODEL','MODEL_TOON','MAP_MODEL','MODEL_BSP','RW_IMAGE'].includes(r.usage)) continue;
    const pkg = packages.get(r.package);
    const data = sourceBytes(r);
    assert(pkg && pkg.source === r.file && +r.offset >= +pkg.offset && +r.offset + +r.bytes <= +pkg.offset + +pkg.bytes);
    const item = {archive:r.file, package:r.package, kind:r.usage, set:r.set_or_rig, name:r.name,
        offset:r.offset, bytes:r.bytes, originalSHA256:r.sha256, dimensions:r.dimensions, file:'', uniqueImage:''};
    const stem = slug(r.set_or_rig) + '_' + slug(r.name);
    if (r.usage === 'RW_IMAGE') {
        const ref = refs.get(linkKey(r.file, r.offset));
        assert(ref && ref.sha256 === r.sha256 && ref.package === r.package, 'Unmatched texture ' + r.name);
        const t = textures.get(ref.png);
        assert.equal(t.image.width + 'x' + t.image.height, r.dimensions);
        item.file = pkg.folder + '/Textures/' + pad(pkg.textures.length + 1, 4) + '_' + stem + '.png';
        item.uniqueImage = t.file;
        copy(resolve(t.file), item.file);
        t.records.push(item);
        pkg.textures.push(item);
        occurrences.push(item);
    } else {
        const bsp = r.usage === 'MODEL_BSP';
        assert.equal(data.readUInt32LE(0), bsp ? 11 : 16);
        assert.equal(data.readUInt32LE(4) + 12, data.length);
        item.file = pkg.folder + '/Models/' + pad(pkg.models.length + 1, 3) + '_' + stem + (bsp ? '.bsp' : '.dff');
        write(item.file, data);
        pkg.models.push(item);
        models.push(item);
    }
    inventory.push(item);
}
assert.equal(occurrences.length, refs.size);
assert.equal(occurrences.length, 10322);
assert.equal(models.length, 2376);
assert([...textures.values()].every(t => t.records.length));
table('06-Reference/Textures.csv', occurrences);
table('06-Reference/Models.csv', models);
table('06-Reference/Packages.csv', Array.from(packages.values(), p => ({
    id:p.id, package:p.name, archive:p.source, offset:p.offset, bytes:p.bytes, sha256:p.sha256, file:p.file,
    models:p.models.length, textures:p.textures.length
})));
console.log('Verified LPAC, RenderWare and image data. Organizing by owner.');
const sections = [], copies = [];
// Keep the physical working copies independent, including repeated uses of a rig.
function populate(info, sources, accept) {
    const local = {models:[], textures:[], packages:[]};
    for (const name of unique(sources)) {
        const pkg = packages.get(name);
        assert(pkg, 'Unknown package ' + name);
        function duplicate(src, category) {
            const dest = info.folder + '/' + category + '/' + pkg.id + '_' + path.basename(src);
            copy(resolve(src), dest);
            copies.push({owner:info.id, file:dest, from:src, package:name});
            return dest;
        }
        local.packages.push({name, file:duplicate(pkg.file, 'LPAC'), index:pkg.folder + '/index.html'});
        for (const field of ['models','textures']) {
            for (const item of pkg[field].filter(accept)) {
                const file = duplicate(item.file, field === 'models' ? 'Models' : 'Textures');
                local[field].push({...item, file});
            }
        }
    }
    sections.push({...info, ...local});
}
const names = Array.from(packages.keys());
for (const [i, actor] of roster.entries()) {
    const base = i < 8, key = ['leo','rap','mic','don','sla','cas','kar','spl'][i];
    const enbu = ({sla:'sls',kar:'kri'})[key] || key;
    const related = names.filter(p => base && (p.startsWith('ride/' + actor.rig + '/') ||
        p.startsWith('enbu/' + enbu + '/') || p.startsWith('menu/database/character/db_' + key)));
    const extras = {enemy090:'shredder',enemy085:'miyamoto',enemy083:'hun',enemy091:'dorako'};
    if (extras[actor.rig]) related.push('menu/database/enemy/db_' + extras[actor.rig] + '.lpac');
    const match = r => base || related.includes(r.package) || r.set === actor.rig || r.set.startsWith(actor.rig + '_');
    populate({...portraits.get(actor.id), type:actor.role, id:actor.id, number:pad(i), title:picks[i].name,
        rig:actor.rig, family:picks[i].family, note:'Training slot ' + i + ' · ' + actor.rig + ' · family ' + picks[i].family},
        [...actor.packages, ...related], match);
    const section = sections.at(-1);
    assert(section.models.some(r => r.set === actor.rig) && section.textures.length, 'Incomplete actor ' + actor.id);
}
const utrom = models.filter(m => /^utrom\d$/.test(m.set));
if (utrom.length) {
    populate({folder:'01-Characters/Additional/Utrom', type:'Additional', id:'utrom', number:'+', title:'UTROM 0–4',
        rig:'utrom', note:'Five additional stage models · shared texture set · no Training slot', views:[]},
        utrom.map(m => m.package), r => /^utrom\d?$/.test(r.set));
    sections.at(-1).preview = sections.at(-1).textures[0].file;
}
for (const stage of stages) {
    const shared = stage.id.startsWith('ST60X_') ? ' · shared tournament arena' : '';
    populate({folder:stage.folder, type:'Map', id:stage.id, number:stage.id, title:stage.venue.name,
        preview:stage.preview, views:[], cell:stage.venue.cell, note:stage.id + ' · ' + stage.key_or_count + shared},
        [stage.packages], () => true);
}
table('06-Reference/WorkingCopies.csv', copies);
for (const [label, group] of [['Characters',sections.filter(s => s.type !== 'Map')], ['Maps',sections.filter(s => s.type === 'Map')]]) {
    table('06-Reference/' + label + '.csv', group.map(s => ({id:s.id, name:s.title, role:s.type, slotOrCell:s.cell ?? s.number,
        rig:s.rig, family:s.family, folder:s.folder, preview:s.preview, models:s.models.length,
        textures:s.textures.length, packages:s.packages.map(p => p.name).join(' | ')})));
}
const overrides = [];
for (const folder of ['assets','data/portraits']) {
    for (const sub of fs.readdirSync(folder, {recursive:true}).sort()) {
        if (!/\.(?:png|jpe?g|bmp|tga|dds)$/i.test(sub)) continue;
        const source = folder + '/' + sub.replace(/\\/g, '/');
        const file = '05-Overrides/' + source;
        copy(source, file);
        overrides.push({source, file});
    }
}
if (brief) {
    assert.equal(path.extname(brief), '.txt');
    copy(brief, '06-Reference/Original-Design.txt');
}
copy('.agent/skills/tmnt-maintenance/references/EXPANDED_EDITION_DESIGN.md','06-Reference/Expanded-Edition.md');
copy('.agent/rules/asset-workshop.md','06-Reference/Workshop.md');
gallery({write, sections, packages:[...packages.values()], textures:[...textures.values()], overrides});
const files = fs.readdirSync(work, {recursive:true, withFileTypes:true}).filter(f => f.isFile()).map(f => {
    const file = path.join(f.parentPath, f.name);
    return {path:path.relative(work, file).replace(/\\/g,'/'), bytes:fs.statSync(file).size, sha256:sha(fs.readFileSync(file))};
});
table('06-Reference/Files.csv', files);
verify();
// Keep generated documentation separate from the original asset snapshot.
require('./workshop-guides.cjs')(work);
assert(!exists(dir));
fs.renameSync(work, dir);
console.log('Ready ' + dir + ' · ' + files.reduce((total, f) => total + f.bytes, 0) + ' bytes before manifest.');
