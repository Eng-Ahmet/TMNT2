"""Build the training catalog from the retail inventory, stage table and native AI IDs."""
import csv, json, re, struct
from collections import defaultdict
from pathlib import Path
root = Path(__file__).resolve().parents[2]
src = root / 'src/Game/Component'
out = src / 'GameMain'
def table(name):
    with (root / 'remaster' / name).open(encoding='utf-8-sig') as file:
        return list(csv.DictReader(file))
links = table('links.csv')
rows = table('inventory.csv')
packages = defaultdict(list)
for row in rows:
    packages[row['set_or_rig'].lower(),row['package']].append(row)
stageinfo = (out/'StageInfo.cpp').read_text(encoding='utf-8')
stages = {p.lower():(s,a) for s,p,a in re.findall(
    r'\{\s*"(ST\w+)",\s*FPATH\("Common/([^"]+)"\).*?AREAID::ID_AREA(\w+),', stageinfo)}
ids = (src/'Enemy/EnemyID.hpp').read_text(encoding='utf-8')
ai = {}
for group,body in re.findall(r'\*\s*([^\n*]+?) list:\s*\n((?:\s*\*\s+- ID_[^\n]+\n)+)',ids):
    for identifier in re.findall(r'- ID_(\w+)',body): ai[identifier]=group
with (root/'game/TMNT.DAT').open('rb') as f:
    def read(row):
        f.seek(int(row['offset']))
        return f.read(int(row['bytes']))
    def attack_frames(blob,name):
        key=name.encode()+b'\0'
        pos=blob.find(bytes([5,255,len(key)])+key)
        if pos<0:return []
        pos+=3+len(key)
        if blob[pos]==6:pos+=5
        if blob[pos]!=7 or blob[pos+2]!=8:return []
        result=[]
        for i in range(blob[pos+3]):
            bone,x,y,z,r,begin,end=struct.unpack_from('<B6f',blob,pos+4+i*25)
            result.append(dict(bone=bone,start=round(begin,4),end=round(end,4),radius=round(r,4)))
        return result

    registry=[]
    for link in links:
        if link['type'] not in ['Player','Enemy','Boss','NPC']:continue
        rig=link['key_or_count']
        label=link['id']
        paths=link['packages'].split()
        if not paths:
            registry.append(dict(id=rig,label=label,role=link['type'],missing='No independent model or motion package'))
            continue
        def score(path):
            return sum(r['usage']=='MOTION' for r in packages[rig,path])
        prefer={80:'44nb',87:'20fb',90:'58ob1'}
        enemy=int(rig[5:]) if rig.startswith('enemy') else -1
        want='stage/st'+prefer.get(enemy,'-')+'.lpac'
        path=want if want in paths else max(paths,key=score)
        items=packages[rig,path]
        mov={r['name']:r['format'] for r in items if r['usage']=='MOTION'}
        blob=next((read(r) for r in items if r['usage']=='MOTION_PARAMETER'),b'')
        active={m:h for m in mov if (h:=attack_frames(blob,m))}
        registry.append(dict(id=rig if link['type']!='Player' else 'player_'+label,label=label,rig=rig,
          role=link['type'],package=path,packages=paths,stages=[stages[p][0] for p in paths if p in stages],
          ai=ai.get(label,'Player controller' if link['type']=='Player' else 'Check native class'),
          textures=sorted(set(r['name'] for r in items if r['usage']=='RW_IMAGE')),
          motions=mov,attack_spheres=active,area=stages.get(path,('', ''))[1]))

def family(n):
    return {87:4,84:6,96:7,88:8,89:8,90:8,85:9,76:10,92:10,82:11,83:11,93:177,94:178,95:179}.get(n,100+n)
def category(n):
    if n==98:return 'ALLY'
    if n>=70:return 'BOSS' if n<92 or n==96 else 'SHADOW'
    if n in [2,3,4,5,11,12,21,22,30,31,33]:return 'NINJA'
    if n in [32,53,56,57,60,61,62]:return 'MACHINE'
    if 40<=n<=66:return 'CREATURE'
    return 'SOLDIER'
records=[]
stage_ids=[]
for r in registry:
    if 'missing' in r or r['role']=='Player':continue
    n=int(r['id'][5:])
    name=r['label'].replace('_',' ').replace('LARGE FEDERATION SOLDIET','HEAVY FEDERATION').replace('FOOT GUNNER FOOT MECH','FOOT GUNNER').replace('SLASSHUR','SLASHUUR').replace('DUMMY','SHADOW')
    moves=list(r['motions'])
    assert moves and r['textures'] and r['stages'],r
    def choose(*names):
        return next((x for x in names if x in moves),'')
    idle=choose('Idle','Idle1')
    walk=choose('Run','Walk','Fly','Move',idle)
    attacks=[m for m in moves if re.match(r'^([A-F]+[0-9]*|JAttack\d*|DAttack\d*|RunAttack|R|ADown[0-9]+|Swim[1-4]|Nage[12])$',m) or (m in r['attack_spheres'] and not m.startswith(('Y','Nagerare')) and m not in ('J2','Run','Tojo','Backaway'))]
    light=choose('A','AAA','AA','A1','B')
    heavy=choose('B','BB','BBBB','B1','B2','AA','A2','AAA','D','C',light)
    special=choose('C','C1','D','D1','E1','E','JAttack','JAttack1','RunAttack','A3','AAA','F1',heavy)
    hurt=choose('YFront','Yarare','YBack','YFrontFuttobi1','BiriBiri',idle)
    down=choose('Death','YFrontFuttobi3','YBackFuttobi2','Yarare',hurt)
    guard=choose('G2','G1')
    jump=choose('J2','J1')
    flying=n in [37,50,51,52,53,55,56,57]
    rooted=n in [65,66]
    ranged=n in [10,11,12,13,14,15,32,36,37,55,56,57]
    # Treat wind-up, contact and recovery as one command. Preview retains
    # every source clip, including alternate endings and transitions.
    attacks += [m for m in moves if m in ('Shuriken','JShuriken','JKunai','JSyuriken','Ryu1','Warp1') and m not in attacks]
    paths={m:[m] for m in attacks}
    def route(*parts):
        assert all(m in moves for m in parts), (n,parts)
        paths[parts[0]]=list(parts)
        for m in parts[1:]: paths.pop(m,None)
    if ranged and 'A1' in moves:
        route('A1','A2','A3')
        if 'ADown1' in moves: route('ADown1','ADown2','ADown3')
        light='A1'
        heavy=choose('ADown1','B',light)
        special=choose('AUp2','B',light)
    if n in (44,45):route('D1','D2','D3','D4')
    if n in (60,61,62,84):
        if n==84:route('C1','C2','C3')
        else:route('C1','C2')
    if 'Nage1' in moves:route('Nage1','Nage2')
    if 'JAttack1' in moves:route('JAttack1','JAttack2','JAttack3')
    if n==75:
        route('E1','E2','E3')
        route('Swim1','Swim2','Swim3','Swim4')
    if n in (76,79,92,95):
        route('AA','AAA','AAB')
        paths['AAC']=['AA','AAA','AAC']
    if n in (77,78,93,94):route('B1','B2','B3')
    if n in (89,90):route('B1','B2','B3','B4')
    if 76<=n<=79:
        paths['Split']=[idle]
        special='Split'
    if n==80:
        route('Ryu1','Ryu2','Ryu3','Ryu4')
        route('Warp1','Warp2')
        special='Fundou'
    if n==87:
        route('C1','C2','C3','C4','C5')
        route('D1','D2','D3')
        route('E1','E2','E3')
    if n in (90,91):route('F1','F2','F3')
    if n==91:route('D1','D2','D3')
    if n in (70,71,72,73):special='JSyuriken'
    if n in (86,96):special='Shuriken'
    if n==90:special='E'
    if n==91:special='F1'
    if n==81:special='E1'
    if n==85:paths['DAttack1']=['DAttack1','DAttack2','DAttack3']
    assert all(len('+'.join(path))<64 for path in paths.values())
    attacks=list(paths)
    r['sequences']=paths
    r.update(category=category(n),family=family(n),attacks=attacks,display=name,roster=12+len(records))
    r['style']='FLIGHT' if flying else 'ROOTED' if rooted else 'MARKSMAN' if ranged else 'GROUND'
    assert idle and (light or n==98),r['id']
    strings=[name,r['id'],category(n),stages[r['package']][0],r['style'],idle,walk,hurt,down,guard,jump,light,heavy,special,
             '|'.join(attacks),'|'.join(moves),'|'.join(r['attack_spheres']),'|'.join('+'.join(path) for path in paths.values())]
    assert stages[r['package']][0] in r['stages']
    records.append('    {'+','.join([str(n),str(family(n)),str(int(flying)),str(int(rooted)),str(int(ranged))]+[json.dumps(x) for x in strings])+'},')
    stage_ids.append('    STAGEID::ID_'+stages[r['package']][0]+',')
for file,lines in [('EntityData.inl',records),('EntityStages.inl',stage_ids)]:
    (out/file).write_text('// Generated by scripts/remaster/roster.py\n'+'\n'.join(lines)+'\n',encoding='utf-8')
(root/'remaster/entities.json').write_text(json.dumps(registry,indent=2)+'\n',encoding='utf8')
print(len(registry),'records',len(records),'additional rigs',sum(len(r.get('attack_spheres',{})) for r in registry),'native attack clips')
