const fs=require('fs'),path=require('path'),z=require('zlib'),assert=require('assert')
process.chdir(path.resolve(__dirname,'../..'))
const catalog=JSON.parse(fs.readFileSync('UltraAudit/images.js','utf8').slice(14))
const groups=new Set(['item','gg_status','gg_guage','gg_e_guage'])
const entries=new Map()
for(const [file,name,set] of catalog){
 if(!groups.has(set))continue
 const key=set+'/'+name
 assert(/^[a-z0-9_]+\/[a-z0-9_]+$/i.test(key))
 if(entries.has(key))assert.equal(entries.get(key).file,file)
 else entries.set(key,{file,name,set})
}
const be=n=>{let b=Buffer.alloc(4);b.writeUInt32BE(n);return b}
function chunk(type,b){const data=Buffer.concat([Buffer.from(type),b]);return Buffer.concat([be(b.length),data,be(z.crc32(data))])}
function save(file,w,h,raw){
 const png=Buffer.concat([Buffer.from('89504e470d0a1a0a','hex'),chunk('IHDR',Buffer.concat([be(w),be(h),Buffer.from([8,6,0,0,0])])),chunk('IDAT',z.deflateSync(raw,{level:8})),chunk('IEND',Buffer.alloc(0))])
 fs.mkdirSync(path.dirname(file),{recursive:true});fs.writeFileSync(file,png)
}
const clamp=(v,lo=0,hi=255)=>Math.max(lo,Math.min(v,hi))
function raster(file){
 const png=fs.readFileSync('UltraAudit/'+file),w=png.readUInt32BE(16),h=png.readUInt32BE(20)
 // The archive extractor emits RGBA8, a single IDAT and filter 0.
 assert.equal(png.toString('ascii',37,41),'IDAT')
 let raw=z.inflateSync(png.subarray(41,41+png.readUInt32BE(33)))
 assert.equal(raw.length,(4*w+1)*h)
 const p=new Float32Array(w*h*4)
 for(let y=0;y<h;y++){
  assert.equal(raw[(4*w+1)*y],0)
  for(let x=0;x<w;x++){
   const j=4*(y*w+x),k=j+y+1,a=raw[k+3]
   for(let c=0;c<3;c++)p[j+c]=raw[k+c]*a/255
   p[j+3]=a
  }
 }
 return {w,h,p}
}
// Cubic reconstruction in associated alpha, with bounded edge contrast.
function weights(t){return [-.5*t*(1-t)**2,1-2.5*t*t+1.5*t**3,.5*t+2*t*t-1.5*t**3,-.5*t*t*(1-t)]}
function resize({w,h,p},s,item){
 const W=w*s,H=h*s,out=Buffer.alloc((4*W+1)*H)
 const taps=Array.from({length:s},(_,i)=>weights(((i+.5)/s+.5)%1))
 const line=new Float32Array(w*4)
 for(let y=0;y<H;y++){
  let iy=Math.floor((y+.5)/s-.5)
  for(let j=0;j<w*4;j++){
   let f=0;for(let t=0;t<4;t++)f+=p[clamp(iy+t-1,0,h-1)*w*4+j]*taps[y%s][t]
   line[j]=f
  }
  for(let x=0;x<W;x++){
   const ix=Math.floor((x+.5)/s-.5),o=(4*W+1)*y+1+4*x
   let a=0
   for(let c=3;c>=0;c--){
    let v=0
    for(let t=0;t<4;t++)v+=line[4*clamp(ix+t-1,0,w-1)+c]*taps[x%s][t]
    if(c===3){a=clamp(v);out[o+3]=Math.round(a);if(a<.5)break}
    else{
     const color=v*255/a
     out[o+c]=Math.round(clamp(item ? (color-105)*1.09+105 : color))
    }
   }
  }
 }
 return out
}
// Three overlapping four-blade pickups. Use facets in local blade space so
// the rim, bevel, shadows and centre bore stay sharp at close range.
function stars(W,H,hud){
 const out=Buffer.alloc((4*W+1)*H)
 const stars=hud?[[14,7,6,-.84,1]]:[[46,19,17,.12,.58],[35,26,19,.14,.8],[23,37,23,.16,1]]
 const blades=stars.map(([cx,cy,r,t,l])=>[cx,cy,r,Math.cos(t),Math.sin(t),l])
 function shade(x,y){
  let col=null
  for(const [cx,cy,r,co,si,l] of blades){
   const u=((x-cx)*co+(y-cy)*si)/r,v=((y-cy)*co-(x-cx)*si)/r
   const a=Math.abs(u),b=Math.abs(v),m=Math.max(a,b),n=Math.min(a,b)
   const d=Math.hypot(u,v),edge=(1-m)*.315-n
   if(edge<-.025||m>1||d<.081)continue
   const side=a>b?v:u,glint=.5+.5*Math.cos((m-.18)*7)
   let k=side<0 ? 140+94*glint : 38+65*glint
   if(edge<.02||d<.108)k=10
   else if(edge<.054)k=side<0?248:155
   else if(d<.136)k=side<0?88:239
   else if(n<.012)k=234
   k*=l
   col=hud?[k*.59,k*.89,k*1.25]:[k*.90,k*.97,k*1.09]
  }
  return col
 }
 const samples=hud?4:2
 for(let y=0;y<H;y++)for(let x=0;x<W;x++){
  const sum=[0,0,0];let count=0
  for(let i=0;i<samples;i++)for(let j=0;j<samples;j++){
   const c=shade((x+(i+.5)/samples)*(hud?32:64)/W,(y+(j+.5)/samples)*(hud?16:64)/H)
   if(c){count++;for(let k=0;k<3;k++)sum[k]+=c[k]}
  }
  if(!count)continue
  let o=(4*W+1)*y+1+x*4
  for(let k=0;k<3;k++)out[o+k]=clamp(Math.round(sum[k]/count))
  out[o+3]=Math.round(255*count/(samples*samples))
 }
 return out
}
// Match the fractional cell origins in GaugeStatus::DrawNumber.
function counters(raw,W,H,step,width,minus){
 raw.fill(0)
 const digits=['abcdef','bc','abged','abgcd','fgbc','afgcd','afgecd','abc','abcdefg','abcdfg','g']
 const segments=[[.17,.12,.83,.12],[.85,.13,.85,.49],[.85,.51,.85,.87],[.17,.88,.83,.88],[.15,.51,.15,.87],[.15,.13,.15,.49],[.17,.5,.83,.5]]
 for(let i=0;i<(minus?11:10);i++){
  const left=i*step*4, span=width*4
  for(let y=0;y<H;y++)for(let x=0;x<span;x++){
   const u=(x+.5)/span,v=(y+.5)/H
   let d=99
   for(const letter of digits[i]){
    const [x0,y0,x1,y1]=segments[letter.charCodeAt(0)-97]
    d=Math.min(d,Math.hypot((u-clamp(u,x0,x1))*span,(v-clamp(v,y0,y1))*H))
   }
   const alpha=clamp(.5+(minus?5.8:4.7)-d,0,1)
   if(alpha){let idx=y*(4*W+1)+1+4*(left+x);raw.fill(255,idx,idx+3);raw[idx+3]=Math.round(255*alpha)}
  }
 }
}
function meter(raw,W,H){
 for(let y=0;y<H;y++)for(let x=0;x<W;x++){
  const u=x+.5-W/2,v=y+.5-H/2,r=Math.hypot(u,v)
  const i=y*(4*W+1)+1+x*4
  if((u>=0&&v>=0)||r<126||r>174){raw[i+3]=0;continue}
  const t=(Math.atan2(-v,u)+Math.PI*2)%(Math.PI*2)/(Math.PI*1.5)
  const shine=1-.12*Math.pow((r-150)/24,2)
  raw[i]=Math.round(255*clamp((1-t)*2.1,0,1)*shine)
  raw[i+1]=Math.round(255*clamp(.35+t*1.55,0,1)*shine)
  raw[i+2]=0
  raw[i+3]=Math.round(255*clamp(24.5-Math.abs(r-150),0,1))
 }
}
let manifest=[]
for(const [key,{file,name,set}] of entries){
 const input=raster(file),s=set==='item'||name==='gg_icon_shuriken'?8:4
 const W=input.w*s,H=input.h*s,output='assets/hd/'+key+'.png'
 let raw=name==='shuriken'||name==='gg_icon_shuriken'?stars(W,H,set!=='item'):resize(input,s,set==='item')
 if(name==='gg_chara_dame_num')counters(raw,W,H,20.5,16,true)
 if(name==='gg_chara_shuri_num')counters(raw,W,H,14,12,false)
 if(name==='gg_guage_guage')meter(raw,W,H)
 save(output,W,H,raw)
 manifest.push({set,name,file,output,w:input.w,h:input.h,W,H})
}
fs.writeFileSync('assets/hd/manifest.json',JSON.stringify(manifest,null,2))
fs.writeFileSync('src/Game/System/Texture/HDSprites.inc',manifest.map(r=>'    {"'+r.set+'","'+r.name+'","../'+r.output+'",'+[r.w,r.h,r.W,r.H].join(',')+'},').join('\n')+'\n')
console.log(manifest.length,manifest.reduce((n,r)=>n+4*r.W*r.H,0),'bytes')
