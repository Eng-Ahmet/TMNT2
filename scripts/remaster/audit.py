"""Run with python -B scripts/remaster/audit.py. Reads the supplied PC build."""
import csv, hashlib, mmap, re, struct, sys, math
from collections import Counter, defaultdict
from pathlib import Path


root = Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'scripts/lpacview'))
from lpacview import LpacChunkType
out = root/'remaster'
out.mkdir(exist_ok=True)
groups = 'Character Enemy Boss Stage Environment Background UI Animation Effects Audio 3D Miscellaneous'.split()
rows = []
errors = []
source = root/'src/Game/Component'
def load(path):
    return (source/path).read_text(encoding='utf8',errors='replace')

def write(name, header, values):
    with (out/name).open('w',newline='',encoding='utf-8-sig') as file:
        writer=csv.writer(file)
        writer.writerow(header.split())
        for row in values:
            writer.writerow(["'"+s if isinstance(s,str) and s.startswith(('=','+','-','@')) else s for s in row])

def category(path,kind,key,name):
    if kind.startswith(('MOTION','UVANIM','ANIM2D')): return 'Animation'
    if kind=='EFFECT': return 'Effects'
    if kind in ('MODEL','MAP_MODEL','MODEL_BSP','MODEL_TOON'): return '3D'
    if kind in ('FONT','ICONS_NGC','ICONS_PS2','TEXT') or path.lower().startswith(('fonts/','menu/','area/','result/','nexus/','data/common/')): return 'UI'
    if path.startswith('data/portraits/'): return 'UI'
    if key.endswith('_ef'): return 'Effects'
    if path.startswith('assets/materials/'): return 'Environment' if name in ('nature.png','surfaces.png') else 'Character'
    if kind=='KSS': return 'Audio'
    enemy=re.match(r'enemy(\d+)',key,re.I)
    if enemy:
        num=int(enemy[1])
        return 'Boss' if 70<=num<=96 else 'Character' if num==98 else 'Enemy'
    if key=='player' or path.startswith(('player/','enbu/','ride/')): return 'Character'
    if path.startswith('stage/'):
        if re.search('sky|enkei|cloud|backgr',name.lower()): return 'Background'
        return 'Stage' if kind in ('LPAC','MAP_INFO','CAMERA') or key=='maptex' else 'Environment'
    return 'Miscellaneous'

def add(file,path,kind,key,name,p,n,digest,dim='',info='',quality='unrated',review='pending'):
    rows.append([file,path,kind,key,name,p,n,dim,info,category(path,kind,key,name)+' Assets',quality,review,digest,'',''])

def parse(file):
    with (root/file).open('rb') as f, mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as data:
        def read(p,fmt='I'):
            return struct.unpack_from('<'+fmt,data,p)
        def sha(p,n):
            return hashlib.sha256(data[p:p+n]).hexdigest()
        def string(p,n):
            return data[p:p+n].split(b'\0')[0].decode('ascii','replace')
        if data[:4]==b'AFS\0':
            paths=re.findall('"([^"]+)"',(root/'scripts/afsview/fname_na_common.txt').read_text()) if file=='game/TMNT.DAT' else ['language']
            assert read(4)[0]==len(paths)
            entries=[(path,*read(8+i*8,'II')) for i,path in enumerate(paths)]
        else:
            entries=[(file,0,len(data))]
        for path,start,total in entries:
            assert start+total<=len(data)
            lpac=data[start:start+4]==b'LPAC'
            if file!=path:
                add(file,path,'LPAC' if lpac else 'AFS member','',Path(path).name,start,total,sha(start,total),info=data[start:start+4].hex())
            if not lpac: continue
            pos=start+64
            rig=''
            for j in range(read(start+4)[0]):
                code,n=read(pos,'II')
                key=string(pos+16,16)
                pos+=64
                end=pos+n
                assert end<=start+total
                kind='TEXT' if code==18 else LpacChunkType(code).name
                if kind=='MOTION_SET': rig=key
                add(file,path,kind,rig if kind=='MOTION' else key,key,pos,n,sha(pos,n),info='LPAC '+str(code))
                p=pos
                try:
                    if kind=='MOTION':
                        k,size=read(p,'II')
                        frames=read(p+20)[0]
                        seconds=read(p+28,'f')[0]
                        assert k==27 and size+12<=n and frames and math.isfinite(seconds) and seconds>=0
                        rows[-1][8]=f'{frames} keys {seconds:.6g}s'
                    if 'TEXTURE_DICTIONARY' in kind:
                        assert read(p)[0]==35
                        count=read(p+12,'H')[0]
                        p+=16
                        for i in range(count):
                            levels=read(p)[0]
                            assert levels
                            p+=4
                            begin=p
                            for level in range(levels):
                                k,size=read(p,'II')
                                assert k==24 and p+12+size<=end
                                w,h,b,stride=read(p+24,'IIII')
                                assert w*h and stride*h<=size
                                if level==0: width,height,bits=w,h,b
                                p+=12+size
                            k,size=read(p,'II')
                            assert k==6 and p+12+size<=end
                            name=string(p+40,min(32,max(0,size-28)))
                            small=max(width,height)<=128
                            add(file,path,'RW_IMAGE',key,name,begin,p-begin,sha(begin,p-begin),
                                f'{width}x{height}',f'{bits}bpp {levels} levels',
                                'small' if small else 'unrated','check purpose' if small else 'pending')
                            p+=12+size
                        assert p==end
                except (AssertionError,struct.error) as error:
                    errors.append([file,path,pos,key,type(error).__name__])
                pos=(end+63)//64*64
            assert pos==start+total,(file,path,pos,start+total)

progress=root/'.agent/skills/tmnt-maintenance/references/remaster-progress.md'
files=sorted(p for p in root.rglob('*') if p.relative_to(root).parts[0] not in {'.git','Phase1','UltraAudit','AssetWorkshop'} and p.is_file())
outputs={'inventory.csv','errors.csv','links.csv'}
for p in files:
    if p.parent==out and p.name in outputs: continue
    file=p.relative_to(root).as_posix()
    digest=hashlib.sha256()
    with p.open('rb') as f:
        head=f.read(32)
        digest.update(head)
        for block in iter(lambda:f.read(1048576),b''): digest.update(block)
    kind='KSS' if head.startswith(b'KSS ') else 'FILE'
    dim=''
    if p.suffix.lower()=='.ico':
        dim='directory '+str(head[6] or 256)+'x'+str(head[7] or 256)
    if p.suffix.lower() in ('.png','.jpg','.jpeg','.bmp'):
        from PIL import Image
        with Image.open(p) as im: dim='%dx%d'%im.size
    add(file,file,kind,'',p.name,0,p.stat().st_size,digest.hexdigest(),dim,
        head.split(b'\0')[0].decode('ascii') if kind=='KSS' else p.suffix or 'unspecified')
    if head.startswith((b'AFS\0',b'LPAC')): parse(file)

first={}
best={}
for i,r in enumerate(rows,2):
    if r[6]:
        ref=first.setdefault(r[12],i)
        if ref!=i:r[13]=ref
    if r[2]=='RW_IMAGE' and r[4]:
        w,h=map(int,r[7].split('x'))
        key=(r[3],r[4],w/math.gcd(w,h),h/math.gcd(w,h))
        best[key]=max(best.get(key,(0,0)),(w*h,i))
for r in rows:
    if r[2]=='RW_IMAGE' and r[4]:
        w,h=map(int,r[7].split('x'))
        area,index=best[r[3],r[4],w/math.gcd(w,h),h/math.gcd(w,h)]
        if area>w*h:r[14]=index

write('errors.csv','file package offset key error',errors)

images=[r for r in rows if r[2]=='RW_IMAGE']
by_set=defaultdict(set)
for r in images: by_set[r[3]].add(r[1])
entities=[]
def entity(group,label,packages,detail=''):
    entities.append([group,label,'INSPECTED' if packages else 'NOT INSPECTED',detail,len(packages),'' if group=='Group' else ' '.join(sorted(packages))])

players=re.findall(r'^\s*ID_(\w+)',load('Player/PlayerID.hpp'),re.M)
players=[p for p in players if p not in ('START','MAX','INVALID')]
bases='leonardo raphael michelangero donatello slashuur casey karai splinter enemy090 enemy085 enemy076 enemy083'.split()
assert len(players)==len(bases)
for label,key in zip(players,bases):
    packages=by_set[key] if key.startswith('enemy') else {r[1] for r in images if r[1].startswith('player/'+key+'/')}
    entity('Player',label,packages,key)
value=-1
for key,number in re.findall(r'^\s*(ID_\w+|BOSSBEGIN|BOSSEND|NEUTRALBEGIN|NEUTRALEND)\s*(?:=\s*(\w+))?,',load('Enemy/EnemyID.hpp'),re.M):
    if key=='ID_MAX':break
    if number:value=int(number,0) if number[0].isdigit() else value
    else:value+=1
    if key.startswith('ID_') and key!='ID_START':
        code=f'enemy{value:03d}'
        entity('NPC' if value>=98 else 'Boss' if 70<=value<=96 else 'Enemy',key[3:],by_set[code],code)
stage_data={s:(p.lower(),m) for s,p,m in re.findall(r'\{\s*"(ST\w+)",\s*FPATH\("Common/([^"]+)"\),\s*MAPID::ID_(\w+)',load('GameMain/StageInfo.cpp'),re.I)}
for stage in re.findall(r'^\s*ID_(ST\w+),',load('GameMain/StageID.hpp'),re.M):
    path,m=stage_data.get(stage,('','unresolved'))
    if stage=='STTEST': path,m='','debug only'
    entity('Stage',stage,{r[1] for r in rows if r[1]==path},m)
for group in groups:
    kind=group+' Assets'
    entity('Group',kind,{r[1] for r in rows if r[9]==kind},str(sum(r[9]==kind for r in rows)))
write('links.csv','type id status key_or_count package_count packages',entities)
table=['|Type|ID|Audit|Key / count|Packages|','|---|---|---|---|---|']
for group,key,status,detail,count,paths in entities:
    table.append(f'|{group}|{key}|{status}|{detail}|{count}|')
marker='<!-- generated audit -->'
progress.parent.mkdir(parents=True,exist_ok=True)
intro=progress.read_text(encoding='utf8').split(marker)[0] if progress.exists() else '# Remaster\n\n'
progress.write_text(intro+marker+'\n'+'\n'.join(table)+'\n',encoding='utf8')
for r in rows:
    if r[0]==progress.relative_to(root).as_posix():
        data=progress.read_bytes()
        r[6],r[12]=len(data),hashlib.sha256(data).hexdigest()
write('inventory.csv','file package usage set_or_rig name offset bytes dimensions format group quality upgrade sha256 duplicate_row larger_candidate_row',rows)
for sets,name in [('076 077 078 079 092 093 094 095','foot_elt'),('082 083','hun'),('096 player','Splinter')]:
    hashes=[]
    for key in sets.split():
        key='enemy'+key if key.isdigit() else key
        matches=[r for r in images if r[3]==key and r[4]==name]
        assert matches and all(r[7]=='256x256' for r in matches)
        hashes.extend(r[12] for r in matches)
    assert len(set(hashes))==1,name
    print(name,len(hashes),hashes[0])
print(Counter(r[0] for r in entities),[r[1] for r in entities if not r[4]])
print(len(rows),Counter(r[2] for r in rows),len(errors))
print('small, duplicates, larger',sum(r[10]=='small' for r in images),sum(bool(r[13]) for r in images),sum(bool(r[14]) for r in images))
print('changed',[(r[1],r[3]) for r in images if r[3] in ('enemy077','enemy078','enemy079','enemy093','enemy094','enemy095','enemy082','enemy096')])
if errors: sys.exit(1)
