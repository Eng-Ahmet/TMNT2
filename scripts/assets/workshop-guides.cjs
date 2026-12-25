'use strict';
// Add local folder guides and the data for assets/index.html without touching
// the original exports, working copies or their existing integrity manifest.
const fs = require('node:fs');
const path = require('node:path');
const posix = path.posix;
const assert = require('node:assert/strict');
const group = (rows, key) => Object.groupBy(rows, r => r[key]);
function build(work, check = false) {
    work = path.resolve(work);
    function file(name) {
        const f = path.resolve(work, name);
        assert(f.startsWith(work + path.sep) && !name.includes(':'),name);
        return f;
    }
    const read = name => fs.readFileSync(file(name), 'utf8').replace(/^\uFEFF/, '');
    function table(name) {
        const [heading,...lines] = read('06-Reference/' + name + '.csv').trimEnd().split(/\r?\n/);
        const parse = row => row.slice(1,-1).split('","').map(s=>s.replaceAll('""','"'));
        const keys = parse(heading);
        return lines.map(row => {
            const values=parse(row);
            assert.equal(values.length,keys.length);
            return Object.fromEntries(keys.map((k,i)=>[k,values[i]]));
        });
    }
    const actors=table('Characters'), stages=table('Maps'), owners=[...actors,...stages];
    const packs=table('Packages'), images=table('Textures'), objects=table('Models');
    const copies=group(table('WorkingCopies'),'owner');
    const bySource=new Map([...images,...objects].map(r=>[r.file,r]));
    const allPacks=new Map(packs.map(p=>[p.package,p]));
    const mesh=group(objects,'package'), skins=group(images,'package'), uses=group(images,'uniqueImage');
    const entities=new Map(require('../../remaster/entities.json').map(e=>[e.id,e]));
    const output=new Map(), browser={characters:[],maps:[],models:[],packages:[],textures:[]};
    function doc(folder, title, content) {
        const name=posix.join(folder,'README.md');
        const link=(target,label)=>'[' + label + '](' + posix.relative(folder,target).split('/').map(encodeURIComponent).join('/') + ')';
        const nav=[link('index.html','Characters'),link('maps.html','Map gallery'),link('packages.html','LPAC gallery'),
            link('images.html','All textures'),link('06-Reference/README.md','Lookup tables')];
        if (folder!=='.') nav.unshift(link('README.md','Library home'));
        const text=['# '+title,'',nav.join(' · '),'',...content(link),''].join('\n');
        assert(!output.has(name));
        output.set(name,text);
    }
    function resources(link,models,textures) {
        const result=[];
        if (models.length) {
            result.push('## Geometry','','DFF files are RenderWare clumps. BSP files are worlds. Inspect collision and camera meshes separately from visible surfaces. The offset is measured in the original source file.','',
                '| Model | Kind | Set or rig | Offset | Bytes |','| --- | --- | --- | ---: | ---: |');
            for (const r of models) result.push('| '+link(r.file,posix.basename(r.file))+' | '+r.kind+' | '+r.set+' | '+r.offset+' | '+r.bytes+' |');
        }
        if(textures.length) {
            result.push('','## Texture sheets','','The first link opens this occurrence. The last column opens the shared image reference and counts matching occurrences across the export. Keep the existing size and alpha when preparing an edit.','',
                '| Texture | Dictionary | Pixels | Offset | Shared reference |','| --- | --- | --- | ---: | --- |');
            for (const r of textures) result.push('| '+link(r.file,posix.basename(r.file))+' | '+r.set+' | '+r.dimensions+' | '+r.offset+' | '+link(r.uniqueImage,uses[r.uniqueImage].length+' uses')+' |');
        }
        if (!models.length && !textures.length) result.push('The audit has no standalone models or textures for this package. Inspect the complete LPAC for its remaining resource types.');
        return result;
    }
    function working(rows, groupName) {
        return rows.filter(r=>r.file.includes('/'+groupName+'/')).map(c=>{
            const original=bySource.get(c.from);
            assert(original && original.package===c.package, c.file);
            return {...original,file:c.file};
        });
    }
    for (const s of owners) {
        const isMap=s.role==='Map', actor=entities.get(s.id);
        const owned=copies[s.id];
        const models=working(owned,'Models'), textures=working(owned,'Textures');
        const source=owned.filter(r=>r.file.includes('/LPAC/'));
        assert.equal(models.length,+s.models);
        assert.equal(textures.length,+s.textures);
        const extras=['Portraits','Views'].flatMap(d=>{
            const folder=s.folder+'/'+d;
            return fs.existsSync(file(folder)) ? fs.readdirSync(file(folder)).filter(f=>/\.(?:png|bmp|jpg)$/i.test(f)).sort().map(f=>folder+'/'+f):[];
        });
        const preview=extras.find(f=>f.endsWith('/body.png')) || s.preview;
        const info={title:s.name, tag:isMap?s.id:s.role+' '+s.slotOrCell, detail:(s.rig||s.id)+' · '+s.models+' models · '+s.textures+' textures',
            image:s.preview, page:s.folder+'/index.html', folder:s.folder, key:[s.id,s.rig,s.packages].join(' ')};
        browser[isMap?'maps':'characters'].push(info);
        if (!isMap && actor) browser.models.push({...info,image:preview,full:extras.find(f=>f.endsWith('/Model.bmp'))||preview});
        doc(s.folder, s.name+' · '+s.id, link=>{
            const body=[link(info.page,'Open gallery')+' · '+link(s.preview,s.role==='Additional'?'Texture sample':'Preview'),''];
            if (isMap) {
                body.push('This stage uses cell '+s.slotOrCell+' in the Training map atlas. The preview starts at pixel ('+
                    (+s.slotOrCell%8*384)+', '+(Math.floor(+s.slotOrCell/8)*216)+') and measures 384 × 216. Stage models can include visiting actors and interactive objects.','');
                if(s.id.startsWith('ST60X_')) body.push('All 40 tournament scripts reuse one arena preview. Use the script ID '+s.id+' when selecting this package or comparing opponents.','');
                const related=actors.filter(a=>a.packages.split(' | ').includes(s.packages));
                if (related.length) body.push('**Actor folders sharing the package**','',...related.map(a=>'- '+link(a.folder+'/README.md',a.name+' · '+a.id)),'');
            } else if (actor) {
                body.push('Training slot '+s.slotOrCell+' uses rig `'+s.rig+'` and selection family '+s.family+'. The source ID is `'+s.id+'`. Check the rig before switching variants.','',
                    'The entity inventory identifies '+actor.ai+' and '+Object.keys(actor.motions||{}).length+' indexed motions. Motion names are lookup keys. An action can require separate timing data, an effect or a supporting arena.','');
                const names=Object.keys(actor.motions||{});
                if(names.length) body.push('**Indexed motion names**','',names.map(n=>'`'+n+'`').join(', '),'');
                if(extras.length) body.push('## Views and portrait sources','',...extras.map(f=>'- '+link(f,posix.basename(f))),'');
            } else body.push('These five Utrom clumps share a texture dictionary in the stage package. This entry uses a sample texture because there is no separate Training pick.','');
            body.push('## Package copies','','Each link on the left opens the independent working copy. Browse the full package to see other sets in the same container.','');
            for (const c of source) {
                const p=allPacks.get(c.package);
                assert.equal(p.file,c.from);
                body.push('- '+link(c.file,posix.basename(c.file))+' · '+link(posix.dirname(p.file)+'/README.md',p.package));
            }
            return [...body,'',...resources(link,models,textures)];
        });
    }
    for (const p of packs) {
        const folder=posix.dirname(p.file);
        const models=mesh[p.package]||[], textures=skins[p.package]||[];
        const related=owners.filter(s=>s.packages.split(' | ').includes(p.package));
        browser.packages.push({title:p.package,tag:'LPAC '+p.id,detail:p.models+' models · '+p.textures+' textures',
            key:related.map(s=>s.name).join(' '),folder,image:textures[0]?.file,page:folder+'/index.html'});
        doc(folder,'LPAC '+p.id+' · '+p.package,link=>[
            link(folder+'/index.html','Open gallery')+' · '+link(p.file,'Complete LPAC'),'',
            'This copy comes from `'+p.archive+'` at offset '+p.offset+' and spans '+p.bytes+' bytes. The table counts '+p.models+' model records and '+p.textures+' texture occurrences.','',
            'Source SHA-256 `'+p.sha256+'`','',
            ...(related.length ? ['## Related folders','',...related.map(s=>'- '+link(s.folder+'/README.md',s.name+' · '+s.id)),''] : []),
            ...resources(link,models,textures)]);
    }
    for (const [image,list] of Object.entries(uses)) {
        const r=list[0],folder=posix.dirname(allPacks.get(r.package).file);
        browser.textures.push({title:posix.basename(image),tag:r.dimensions,detail:list.length+' uses · '+r.set,
            image,page:folder+'/index.html',folder,key:[...new Set(list.flatMap(s=>[s.package,s.set,s.name]))].join(' ')});
    }
    const areas=[
        ['01-Characters','Character and model copies','Choose a role and slot. The selection family and rig distinguish repeated names. Player, Enemy, Boss and NPC are Training roles. Additional holds five stage models.'],
        ['02-Maps','Stage packages','The IDs select 107 scripts mapped to 68 distinct previews. Tournament variants retain separate records.'],
        ['03-Packages','LPAC sources','Each package keeps its relative source name and original byte-range metadata. Shared resources can occur in several packages.'],
        ['04-Images','Distinct texture sheets','These PNGs represent 2,982 distinct native image records. Textures.csv maps 10,322 uses to their dictionaries and packages.'],
        ['05-Overrides','Project image copies','The folder mirrors source names under assets and data/portraits. Editing a workshop copy leaves the runtime file unchanged.'],
        ['06-Reference','Indexes and provenance','Use the owner, package and archive offset together. Verify file hashes against the original snapshot before comparing edits.']
    ];
    doc('.','Local asset library',link=>['Start with a role or stage to find editable copies. Cross-reference the same asset in its original package when checking dependencies.','','## Directories','',
        ...areas.map(([dir,name,description])=>'- '+link(dir+'/README.md',name)+' — '+description),'',
        'The exported data and local guides are independent of game startup and saves. Changes here require a separate import or runtime replacement step.']);
    function ownerRows(link,list) {
        return ['| Entry | ID | Models | Textures |','| --- | --- | ---: | ---: |',...list.map(s=>'| '+link(s.folder+'/README.md',s.name)+' | '+s.id+' | '+s.models+' | '+s.textures+' |')];
    }
    for (const [role,list] of Object.entries(group(actors,'role'))) {
        doc('01-Characters/'+role,role+' folders', link=>ownerRows(link,list));
    }
    for (const [dir,name,description] of areas) doc(dir,name,link=>{
        const lines=[description,''];
        if(dir==='01-Characters') lines.push(...Object.keys(group(actors,'role')).map(role=>'- '+link(dir+'/'+role+'/README.md',role)),'',...ownerRows(link,actors));
        if(dir==='02-Maps') lines.push(...ownerRows(link,stages));
        if(dir==='03-Packages') lines.push(...packs.map(p=>'- '+link(posix.dirname(p.file)+'/README.md',p.id+' · '+p.package)+' · '+p.models+' models, '+p.textures+' textures'));
        if(dir==='04-Images') lines.push(link('images.html','Browse the image grid')+' · '+link('06-Reference/Textures.csv','Find all uses in the CSV'),'',
            'Use the four-digit prefix to match the uniqueImage column. Compare package, set, dimensions and offset before changing a specific occurrence.');
        if(dir==='05-Overrides') lines.push(link('overrides.html','Browse the sheets'),'',...fs.readdirSync(file(dir),{recursive:true}).map(s=>s.replaceAll('\\\\','/')).filter(s=>/\.(?:png|bmp|jpg|jpeg|tga|dds)$/i.test(s)).sort().map(s=>'- '+link(dir+'/'+s,s)));
        if(dir==='06-Reference') lines.push(...Object.entries({Characters:'Slot, family, source ID and rig',Maps:'Stage ID and atlas cell',Packages:'LPAC offset and original hash',Models:'DFF and BSP byte ranges',Textures:'Image uses and source dictionaries',WorkingCopies:'Owner file to package file',Files:'Hashes of the original export'}).map(([k,v])=>'- '+link(dir+'/'+k+'.csv',k)+' — '+v),
            '- '+link('ImageSources.json','Archive entries and cell coordinates'),'- '+link(dir+'/Expanded-Edition.md','Design brief'),'- '+link(dir+'/Workshop.md','Workshop guide'));
        return lines;
    });
    output.set('library-data.js','window.workshopLibrary = '+JSON.stringify(browser)+';\n');
    let links=0;
    for (const [name,text] of output) {
        if(fs.existsSync(file(name))) assert(read(name)===text,'Keep edited file and review before refreshing: '+name);
        else assert(!check,'Missing '+name);
        if(!name.endsWith('.md')) continue;
        for (const [,url] of text.matchAll(/\]\(([^)]+)\)/g)) {
            const target=posix.join(posix.dirname(name),decodeURIComponent(url));
            assert(output.has(target) || fs.existsSync(file(target)),name+' -> '+target);
            links++;
        }
    }
    for (const records of Object.values(browser)) for (const r of records) {
        for(const target of [r.image,r.page,r.folder,r.full].filter(Boolean)) assert(fs.existsSync(file(target)),target);
    }
    for(const [name,text] of output) if (!fs.existsSync(file(name))) fs.writeFileSync(file(name),text,{flag:'wx'});
    console.log('Checked '+(output.size-1)+' local README files and '+links+' links.');
}
module.exports=build;
if(require.main===module) build('AssetWorkshop', process.argv.includes('--check'));
