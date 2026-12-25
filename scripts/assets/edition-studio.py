"""Blender background studio. Run from the repository root with a new output directory."""
import bpy
import csv
import json
import re
import struct
import sys
import hashlib
from pathlib import Path
import numpy as np

root = Path.cwd()
library = root / 'AssetWorkshop'
work = Path(sys.argv[sys.argv.index('--') + 1]).resolve()
if not work.is_relative_to(root / 'build'):
    raise ValueError('Choose a new build folder')
work.mkdir(parents=True, exist_ok=False)
for part in ['Portraits', 'Materials', 'LPAC', 'Blender']:
    (work / part).mkdir()
bpy.ops.wm.read_factory_settings(use_empty=True)

def rows(name):
    with (library / '06-Reference' / (name + '.csv')).open(encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f))

def pixels(path):
    im = bpy.data.images.load(str(path), check_existing=False)
    im.colorspace_settings.name = 'Non-Color'
    im.alpha_mode = 'CHANNEL_PACKED'
    w, h = im.size
    buf = np.empty(h*w*4, np.float32)
    im.pixels.foreach_get(buf)
    bpy.data.images.remove(im)
    return buf.reshape(h, w, 4)[::-1].copy()

def save(path, values):
    h, w, _ = values.shape
    im = bpy.data.images.new(path.stem, w, h, alpha=True)
    im.alpha_mode = 'CHANNEL_PACKED'
    im.colorspace_settings.name = 'Non-Color'
    im.pixels.foreach_set(np.ascontiguousarray(values[::-1].clip(0, 1), dtype=np.float32).ravel())
    im.filepath_raw = str(path)
    im.file_format = 'PNG'
    im.save()
    bpy.data.images.remove(im)

def resize(src, w, h):
    # Filter premultiplied samples so the surrounding paper cannot bleed into a silhouette.
    data = src.copy()
    data[:,:,:3] *= data[:,:,3:]
    for dim, count in [(0,h),(1,w)]:
        data = np.swapaxes(data, 0, dim)
        pos = np.clip((np.arange(count, dtype=np.float32)+.5)*len(data)/count-.5, 0, len(data)-1)
        lo = pos.astype(np.int32)
        hi = np.minimum(lo+1, len(data)-1)
        t = (pos-lo).astype(np.float32)[:,None,None]
        data = np.swapaxes(data[lo]*(1-t)+data[hi]*t, 0, dim)
    data[:,:,:3] /= np.maximum(data[:,:,3:],.0001)
    return data

def rollmax(a, r):
    # All subjects are padded before outlining.
    return np.maximum.reduce([np.roll(np.roll(a,x,1),y,0)
        for x in range(-r,r+1) for y in range(-r,r+1) if x*x+y*y<=r*r])

def over(dst, rgb, a):
    alpha = np.asarray(a)[:,:,None]
    tail = dst[:,:,3:] * (1-alpha)
    dst[:,:,3:] = alpha + tail
    dst[:,:,:3] = (rgb*alpha+dst[:,:,:3]*tail)/np.maximum(dst[:,:,3:],.0001)

actors = rows('Characters')
images = rows('Textures')
models = rows('Models')
packs = rows('Packages')
palette = ['4ba5ff','ff454a','ff912a','b580ff','ec5852','f5a647','e76e94','e3ac68','ed5267','78c5f6','ea4c3b','ffbf61']
# The legacy database uses non-square texels. The workshop already stores the
# exact cell for each selection. Full-body positions are independent of pose.
paths = []
y,x = np.mgrid[0:896,0:512].astype('f')
for i, actor in enumerate(actors[:12]):
    art = pixels(library / actor['preview'])
    if i < 4:
        rgb = art[:,:,:3]
        low, high = rgb.min(axis=2), rgb.max(axis=2)
        ey,ex = [(25,58),(41,40),(26,52),(25,53)][i]
        yy,xx=np.indices(low.shape)
        paper = np.clip((low-.17)/.68,0,1)
        paper[(abs(xx-ex)<8)&(abs(yy-ey)<5)&(high-low<.27)] = 0
        paper[(yy>art.shape[0]*.85)&(high-low<.035)&(low>.24)] = 1
        art[:,:,3] *= (1-paper)
        rgb[:] = np.clip((rgb-paper[:,:,None])/np.maximum(.01,1-paper[:,:,None]),0,1)
        rgb[:] += .65*rgb*(1-rgb)
    ay,ax = np.where(art[:,:,3]>.3)
    art = art[ay.min():ay.max()+1,ax.min():ax.max()+1]
    aspect = art.shape[1]/art.shape[0] * (640/524 if i < 4 else 1)
    h = min(830,round(474/aspect))
    w = round(h*aspect)
    pose = np.zeros((896,512,4),np.float32)
    px, py = (512-w)//2, (896-h)//2
    figure=resize(art,w,h)
    if i < 4:
        # Match the face landmarks used in SelectionArt::DetailFace. The
        # selection sheets have sharper expressions than the database cells.
        spec=[(46.3,9.5,27,27.5,42.6,13.4,68.5,55),(26.3,24,26.8,33,40.1,6.2,58.4,60),
              (37,10,26.6,32,54,6.6,64,59.7),(39.5,9.5,26.5,32,54,3.2,59.6,58.5)][i]
        left,top,fw,fh,sx,sy,sw,sh=spec
        key='chsel_chara_'+['leo','rap','mic','don'][i]
        detail=pixels(library/next(r['uniqueImage'] for r in images if r['name']==key))
        iy,ix=np.indices((h,w))
        u=((ix+.5)*art.shape[1]/w+ax.min()-left)/fw
        v=((iy+.5)*art.shape[0]/h+ay.min()-top)/fh
        p=detail[np.clip((sy+v*sh).astype(int),0,255),np.clip((sx+u*sw).astype(int),0,127)]
        edge=np.minimum.reduce([u,v,1-u,1-v])
        rim=(p[:,:,:3].min(axis=2)>.34)&((v<.27)|((v<.58)&(u>.77))|(u<.095))
        weight=(np.clip((edge-.04)*9,0,1)*p[:,:,3]*(~rim))[:,:,None]
        figure[:,:,:3]+=weight*(np.clip(1.07*p[:,:,:3],0,1)-figure[:,:,:3])
        # Restore the outlines after scaling the small source cells.
        colour=figure[:,:,:3]
        blur=sum(np.roll(colour,j,axis) for j in (-2,2) for axis in (0,1))*.25
        colour[:]=np.clip(colour+.85*(colour-blur),0,1)
    pose[py:py+h,px:px+w]=figure
    alpha=pose[:,:,3]
    accent = np.array(list(bytes.fromhex(palette[i])),np.float32)/255
    board=np.zeros_like(pose)
    frame=(x>31)&(x<481)&(y>75)&(y<830)&(x+y>191)&(x+y<1220)
    ink=np.array([.032,.053,.085],dtype='f')
    light=np.clip(1-((x-217)/345)**2-((y-292)/593)**2,0,1)
    screen=((x%10-5)**2+(y%10-5)**2 < 5) & (x+y*.6>410)
    over(board,ink+(.07+.23*light+.065*screen)[:,:,None]*accent, frame*.93)
    slash=(y+x*.46)
    over(board,accent,frame*((slash>337)&(slash<383))*.44)
    over(board,accent,frame*((slash>391)&(slash<399))*.72)
    over(board,accent,frame*((x<=36)|(x>=476))*.85)
    over(board,accent,rollmax(alpha,7)*.9)
    over(board,ink,rollmax(alpha,5))
    # A single ink and highlight response for every card.
    rgb = pose[:,:,:3]
    value = rgb @ np.array([.24,.66,.10],dtype='f')
    shade = (.94+.10*value)[:,:,None]
    over(board,np.clip(rgb*shade+ink*.24,0,1),alpha)
    assert board[:8,:,3].max()==0 and board[-8:,:,3].max()==0
    name = f'{i:02d}-'+actor['name'].lower().replace(' ','-')+'.png'
    save(work/'Portraits'/name,board)
    paths.append(name)
print('Studio cards', paths,flush=True)

# RenderWare retains its original UVs. Enhance the existing five sheets inside
# each 627x627 quadrant, with a quiet seam guard and controlled microcontrast.
material_files = ['guard','turtles','allies','surfaces','nature']
lookups = []
for k,name in enumerate(material_files):
    a=pixels(root/'assets'/'materials'/(name+'.png'))
    assert a.shape==(1254,1254,4)
    for n in range(4):
        u,v=n%2*627,n//2*627
        region=a[v:v+627,u:u+627,:3]
        intensity=region @ np.array([.24,.66,.1],dtype='f')
        blurred=sum(np.roll(intensity,j,axis) for axis in (0,1) for j in (-2,2))*.25
        contrast=np.clip((intensity-blurred)*.42,-.07,.07)
        micro=(np.sin(x[:627,:1]*0+np.arange(627,dtype='f')*(.71+.1*n)+y[:627,:1]*.65)
            *np.cos(y[:627,:1]*1.77))*(.005 if k<3 else .014)
        adjusted=np.clip(region+(contrast+micro)[:,:,None],0,1)
        region[5:-5,5:-5]=adjusted[5:-5,5:-5]
        # Tone curve per material. Keep endpoints and all alpha values exact.
        detail=float(np.std(contrast))
        strength=(.19 if k<3 else .13)+min(.09,detail*2)
        q=np.arange(256,dtype='f')/255
        lift=(.065 if k<3 else .043)*4*q*(1-q)
        curve=q+lift+strength*(2*q-1)*q*(1-q)
        lookups.append(np.rint(255*curve.clip(0,1)).astype('u1'))
    save(work/'Materials'/(name+'.png'),a)
print('Material quadrants',len(lookups),flush=True)

def slot(r):
    s=r['set']
    t=r['name'].lower()
    if s=='player' or s.endswith('_ship'):
        for index,keys in enumerate([('foot_elt',),('s_shr',),('leo',),('hun',),('don',),('mic',),('rap',),('usagi',),('cas',),('slu','sla'),('spl',),('kar',)]):
            if any(k in t or k in s for k in keys):
                return index
        return 12
    if re.fullmatch('enemy[0-9]{3}',s):
        return {76:0,77:0,78:0,79:0,82:3,83:3,85:7,88:1,89:1,90:1,96:10,84:11,87:9}.get(int(s[5:]),14)
    if s in ('utrom','ride'): return 12
    if s in ('common_ef','toon','toonPC','Home','logo_mini','EnemyRadar','item','invisiblewall','ride_2d') or s.startswith(('gg_','enbu2d')): return None
    if any(w in t for w in ('shadow','light','flare','screen','alpha','cloud','sky','glass','mist','water','mask','suimen','nami','enkei')): return None
    for index,keys in enumerate([('metal','iron','pipe','fence'),('wall','concrete','kabe'),('cloth','flag'),('rubber',),('wood','tree','bamboo'),('rock','stone','iwa'),('grass','leaf'),('snow','ice')]):
        if any(k in t for k in keys): return index+12
    return 13

# Format LP01, 20 byte-valued RGB curves, then hash-bound ranges for each
# package. Each range is (relative byte offset, RGBA entries, material slot).
patch = bytearray(b'LP01'+b''.join(a.tobytes() for a in lookups))
summary = []
for p in packs:
    package=p['package']
    if not package.startswith(('stage/','player/','ride/','enbu/')): continue
    records=[(r,slot(r)) for r in images if r['package']==package]
    records=[(r,i) for r,i in records if i is not None]
    if not records: continue
    data=bytearray((library/p['file']).read_bytes())
    original=hashlib.sha256(data).digest()
    assert original.hex()==p['sha256']
    changes=[]
    for r,i in records:
        start=int(r['offset'])-int(p['offset'])
        w,h,bpp,stride=struct.unpack_from('<4I',data,start+24)
        assert bpp in (4,8,32)
        pos=start+40+(0 if bpp==32 else h*stride)
        count=w*h if bpp==32 else 1<<bpp
        assert pos+count*4==start+int(r['bytes'])
        pixels32=np.frombuffer(data,dtype='u1',count=count*4,offset=pos).reshape(-1,4)
        visible=(pixels32[:,3]>0)
        mapped=lookups[i][pixels32[visible,:3]]
        if np.array_equal(mapped,pixels32[visible,:3]): continue
        pixels32[visible,:3]=mapped
        changes.append((pos,count,i))
    if not changes: continue
    assert len(data)==int(p['bytes'])
    dest=work/'LPAC'/package
    dest.parent.mkdir(parents=True,exist_ok=True)
    dest.write_bytes(data)
    updated=hashlib.sha256(data).hexdigest()
    patch.extend(struct.pack('<II',len(data),len(changes))+original)
    for change in changes: patch.extend(struct.pack('<III',*change))
    summary.append([package,len(changes),len(data),p['sha256'],updated])
(work/'Materials'/'edition.lut').write_bytes(patch)
with (work/'LPAC'/'Changes.csv').open('w',newline='',encoding='utf-8') as f:
    writer=csv.writer(f)
    writer.writerow(['package','updatedTextures','bytes','sourceSHA256','editionSHA256'])
    writer.writerows(summary)
print('LPAC changes',len(summary),sum(x[1] for x in summary),len(patch),flush=True)

# Read only the largest non-native geometry of each main clump as an inspection
# mesh. Keep its UVs and vertex order. Bone weights and animation remain in DFF.
def chunks(b,begin,end):
    while begin<end:
        tag,length,version=struct.unpack_from('<III',b,begin)
        last=begin+12+length
        assert last<=end
        yield tag,begin+12,last
        begin=last
def largest_mesh(b):
    def children(tag,a,z):
        return [(s,e) for t,s,e in chunks(b,a,z) if t==tag]
    a,z=children(26,12,len(b))[0]
    geometries=[]
    for start,stop in children(15,a,z):
        s,e=children(1,start,stop)[0]
        flags,triangles,points,morphs=struct.unpack_from('<4I',b,s)
        if not triangles or not points or flags&0x01000000: continue
        uv_count=(flags>>16)&255 or (2 if flags&128 else int(bool(flags&4)))
        v=s+16+(points*4 if flags&8 else 0)
        uv=np.frombuffer(b,dtype='<f4',count=points*2,offset=v).reshape(-1,2).copy() if uv_count else None
        v+=points*8*uv_count
        triangles_data=np.frombuffer(b,dtype='<u2',count=triangles*4,offset=v).reshape(-1,4)[:,[1,0,3]]
        v+=triangles*8
        has_vertices,has_normals=struct.unpack_from('<II',b,v+16)
        assert has_vertices and v+24+points*12<=e and triangles_data.max()<points
        xyz=np.frombuffer(b,dtype='<f4',count=points*3,offset=v+24).reshape(-1,3)
        assert np.isfinite(xyz).all() and (uv is None or np.isfinite(uv).all())
        geometries.append((xyz,triangles_data,uv,b[start:stop]))
    return max(geometries,key=lambda g:len(g[0]))
scene=bpy.context.scene
inspections=[]
for i,actor in enumerate(actors):
    if not actor['rig']: continue
    rigs=[actor['rig']] if actor['rig']!='utrom' else ['utrom'+str(j) for j in range(5)]
    for rig in rigs:
        choices=[m for m in models if m['package']==actor['packages'].split(' | ')[0] and m['set']==rig and m['kind']=='MODEL_TOON']
        if not choices: choices=[m for m in models if m['set']==rig and m['kind']=='MODEL_TOON']
        if not choices: raise ValueError('Missing rig '+rig)
        record=choices[0]
        raw=(library/record['file']).read_bytes()
        assert hashlib.sha256(raw).hexdigest()==record['originalSHA256']
        xyz,tris,uv,blob=largest_mesh(raw)
        label=actor['slotOrCell']+' '+actor['name']+' / '+rig
        # Rotate from Y up to Blender Z up, keeping the data in bind space.
        coords=xyz[:,[0,2,1]].copy()
        coords[:,1]*=-1
        mesh=bpy.data.meshes.new(label)
        mesh.from_pydata(coords.tolist(),[],tris.tolist())
        mesh.update()
        if uv is not None:
            layer=mesh.uv_layers.new(name='SourceUV')
            uv[:,1]=1-uv[:,1]
            layer.data.foreach_set('uv',np.ascontiguousarray(uv[tris.ravel()],dtype='f').ravel())
        obj=bpy.data.objects.new(label,mesh)
        role=actor['role']
        coll=bpy.data.collections.get(role)
        if not coll:
            coll=bpy.data.collections.new(role)
            scene.collection.children.link(coll)
        coll.objects.link(obj)
        index=len(inspections)
        scale=2.3/max(.001,float(np.ptp(coords,axis=0).max()))
        obj.scale=(scale,)*3
        obj.location=((index%12)*3, (index//12)*4, -float(coords[:,2].min())*scale)
        obj['package']=record['package']
        obj['source']=record['file']
        obj['source_hash']=record['originalSHA256']
        matches=[r for r in images if r['package']==record['package'] and r['name'].isascii() and r['name'].lower().encode('ascii')+b'\0' in blob.lower()]
        if not matches and rig=='enemy033':
            # The NA audit replaced the multibyte suffix with two U+FFFD.
            matches=[r for r in images if r['package']==record['package'] and r['set']==rig and
                     r['name'].lower().startswith('kfoot_') and b'kfoot_' in blob.lower()]
            assert len(matches)==1
        matches.sort(key=lambda r:r['set'] not in (rig,'player','utrom'))
        if matches and uv is not None:
            r=matches[0]
            mat=bpy.data.materials.new(r['name']+' / '+rig)
            if not mat.node_tree: mat.use_nodes=True
            nodes=mat.node_tree.nodes
            tex=nodes.new('ShaderNodeTexImage')
            im=bpy.data.images.load(str(library/r['uniqueImage']),check_existing=True)
            if not im.packed_file: im.pack()
            tex.image=im
            tex.location=(-500,240)
            bsdf=nodes.get('Principled BSDF')
            bsdf.inputs['Roughness'].default_value=.73
            mat.node_tree.links.new(tex.outputs['Color'],bsdf.inputs['Base Color'])
            obj.data.materials.append(mat)
            obj['source_texture']=r['uniqueImage']
        inspections.append([label,record['package'],len(xyz),len(tris),obj.get('source_texture','')])
with (work/'Blender'/'Meshes.csv').open('w',newline='',encoding='utf-8') as f:
    writer=csv.writer(f)
    writer.writerow(['label','package','vertices','triangles','texture'])
    writer.writerows(inspections)
# Include the material sheets for side-by-side inspection in the Image Editor.
for name in material_files:
    image=bpy.data.images.load(str(work/'Materials'/(name+'.png')))
    image.pack()
    image.use_fake_user=True
for area in bpy.context.screen.areas if bpy.context.screen else []:
    if area.type=='VIEW_3D':
        space=area.spaces.active
        space.shading.color_type='TEXTURE'
        space.region_3d.view_distance=23
        space.region_3d.view_location=(15,0,1.3)
        from mathutils import Euler
        space.region_3d.view_rotation=Euler((1.28,0,0)).to_quaternion()
        space.region_3d.view_perspective='ORTHO'
bpy.ops.wm.save_as_mainfile(filepath=str(work/'Blender'/'Character-Study.blend'),compress=True)
print('Inspection meshes',len(inspections),'texture bindings',sum(bool(r[-1]) for r in inspections),flush=True)
