"""Read-only inventory of this PC archive. Only metadata leaves the archive."""
import csv, mmap, sys, struct
from pathlib import Path
out=Path(__file__).resolve().parent
repo=out.parents[1]
out=repo/'build'/'reports'
out.mkdir(parents=True,exist_ok=True)
sys.path.insert(0,str(repo/'scripts/lpacview'))
from lpacview import LpacChunkType
paths=[s.split('"')[1] for s in (repo/'scripts/afsview/fname_na_common.txt').read_text().splitlines() if '"' in s]
rows=[]
with (repo/'game/TMNT.DAT').open('rb') as f, mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as data:
    assert data[:4]==b'AFS\0' and struct.unpack_from('<I',data,4)[0]==len(paths)==237
    for i,path in enumerate(paths):
        off,size=struct.unpack_from('<II',data,8+8*i)
        assert off+size<=len(data)
        if data[off:off+4]!=b'LPAC':
            continue
        p=off+64
        for j in range(struct.unpack_from('<I',data,off+4)[0]):
            kind,n=struct.unpack_from('<II',data,p)
            name=data[p+16:p+32].split(b'\0')[0].decode('ascii','replace')
            if name.startswith(('=','+','-','@')): name="'"+name
            p+=64
            assert p+n<=off+size
            dims=''
            if kind in (7,16) and n>=60 and data[p:p+4]==b'#\0\0\0' and data[p+20:p+24]==b'\x18\0\0\0':
                dims='x'.join(map(str,struct.unpack_from('<III',data,p+44)))
            rows.append((f'{i}:{j}',path,LpacChunkType(kind).name,name,p,n,dims))
            p+=(n+63)//64*64
        assert p==off+size
print(len(rows),len(set(r[1] for r in rows)))
with (out/'inventory.csv').open('w',newline='',encoding='utf-8-sig') as file:
    writer=csv.writer(file)
    writer.writerow(['afs:chunk','NA_path','type','name','offset','bytes','first_image_WxHxBPP'])
    writer.writerows(rows)


# Index dependencies by package, since a name alone can occur in multiple maps.
from collections import Counter, defaultdict
groups=defaultdict(Counter)
entities=defaultdict(set)
for key,path,kind,name,*rest in rows:
    if path.lower().startswith('stage/'):
        groups[path][kind]+=1
        if kind in ('MODEL','MODEL_TOON','MOTION_SET') and name.startswith('enemy'):
            entities[path].add(name)
columns=['MAP_MODEL','MODEL_BSP','MAP_INFO','CAMERA','GIMMICK','MODEL','MODEL_TOON',
         'TEXTURE_DICTIONARY','ADD_TEXTURE_DICTIONARY','MOTION','EFFECT']
with (out/'stages.csv').open('w',newline='',encoding='utf-8-sig') as file:
    writer=csv.writer(file)
    writer.writerow(['package','chunks',*columns,'enemy_assets'])
    for path,counts in sorted(groups.items()):
        writer.writerow([path,sum(counts.values()),*(counts[k] for k in columns),
                         ' '.join(sorted(entities[path]))])
print(len(groups),'stage packages')
