// Check catalog registration and the actual resource bytes in the compiled PE.
// --local additionally replays all color ranges on independent LPAC copies.
const assert=require('node:assert/strict');
const fs=require('node:fs');
const crypto=require('node:crypto');
const read=f=>fs.readFileSync(f);
const hash=b=>crypto.createHash('sha256').update(b).digest('hex');
const exe=read('bin/win/d3d9/release/TMNT2.exe');
const input=read('src/System/PC/EditionAssets.rc2').toString();
const files=[...input.matchAll(/^(\d+) RCDATA "\.\.\/\.\.\/\.\.\/(assets\/[^"]+\.png)"/gm)];
assert.equal(files.length,17);
const menu=read('src/Game/Sequence/Menu/SelectionArt.inl').toString();
for (const [i,[,rid,path]] of files.entries()) {
    const png=read(path);
    assert.equal(+rid,i<12?110+i:130+i-12);
    assert.equal(png.readUInt32BE(16),i<12?512:1254);
    assert.equal(png.readUInt32BE(20),i<12?896:1254);
    if(i<12) {
        assert(menu.includes('"'+path.split('/').pop()+'"'));
        assert.equal(png[25],6,'Expected RGBA card');
    }
    assert(exe.includes(png),'Resource missing in executable: '+path);
}
const table=read('assets/materials/edition/edition.lut');
assert(exe.includes(table));
assert.equal(table.toString('ascii',0,4),'LP01');
const local=process.argv.includes('--local');
const lib='AssetWorkshop/';
const dir=lib+'07-Edition-v1.0.6/LPAC/';
const sources=new Map();
if(local){
    const original=read(lib+'06-Reference/Packages.csv').toString().trim().split(/\r?\n/).slice(1);
    for(const line of original) {
        const [,name,,,,digest,file]=line.slice(1,-1).split('","');
        sources.set(digest,{name,file});
    }
}
let cursor=4+20*256, packages=0, ranges=0;
while(cursor<table.length) {
    const size=table.readUInt32LE(cursor);
    const count=table.readUInt32LE(cursor+4);
    const id=table.subarray(cursor+8,cursor+40).toString('hex');
    cursor+=40;
    const source=sources.get(id);
    const data=local?read(lib+source.file):null;
    if(local) {
        assert.equal(hash(data),id);
        assert.equal(data.length,size);
    }
    let previous=64;
    for(let i=0;i<count;i++,cursor+=12) {
        const pos=table.readUInt32LE(cursor);
        const length=table.readUInt32LE(cursor+4);
        const slot=table.readUInt32LE(cursor+8);
        assert(pos>=previous && length>0 && pos+length*4<=size && slot<20,'Bad range in '+id);
        previous=pos+length*4;
        if(!local)continue;
        const lut=table.subarray(4+slot*256,4+(slot+1)*256);
        for(let off=pos;off<previous;off+=4) if (data[off+3])
            for(let channel=0;channel<3;channel++) data[off+channel]=lut[data[off+channel]];
    }
    if(local) assert(data.equals(read(dir+source.name)),'LPAC reconstruction mismatch '+source.name);
    packages++;
    ranges+=count;
}
assert.equal(cursor,table.length);
assert.equal(packages,167);
assert.equal(ranges,4455);
console.log('PASS 12 portraits, 5 material sheets, '+packages+' LPACs, '+ranges+' texture ranges. Compared local bytes: '+local);
