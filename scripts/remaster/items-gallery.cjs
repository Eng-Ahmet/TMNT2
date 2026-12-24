const fs=require('fs'),assert=require('assert')
const rows=JSON.parse(fs.readFileSync('assets/hd/manifest.json'))
const refs=JSON.parse(fs.readFileSync('UltraAudit/images.js','utf8').slice(14))
const groups=new Set(rows.map(r=>r.set))
let count=0
for(const [f,n,set] of refs){
 assert(fs.existsSync('UltraAudit/'+f))
 if(groups.has(set)){assert(rows.some(r=>r.file===f&&r.name===n&&r.set===set));count++}
}
console.log(refs.length,count)
const labels={shuriken:'نجوم الرمي',soda:'مشروب',pizza:'بيتزا',muteki:'الحصانة',deku:'دمية',d_laser:'سلاح الليزر',cry_white:'بلورة بيضاء',cry_red:'بلورة حمراء',cry_orange:'بلورة برتقالية',cry_green:'بلورة خضراء',antique:'صندوق',gg_guage_guage:'حلقة الطاقة',gg_icon_shuriken:'رمز الذخيرة',gg_chara_dame_num:'أرقام الضرر',gg_chara_shuri_num:'عدد النجوم',gg_chara_p:'رموز اللاعبين'}
const priority=Object.keys(labels)
const rank=r=>priority.includes(r.name)?priority.indexOf(r.name):99
rows.sort((a,b)=>rank(a)-rank(b))
function card(r){
 const pane=(url,label,w,h)=>'<a target="_blank" href="'+url+'"><img loading="lazy" src="'+url+'" alt="'+r.name+'"><span>'+label+' · <bdi>'+w+' × '+h+'</bdi></span></a>'
 return '<article data-set="'+r.set+'"><h2>'+(labels[r.name]||r.name)+'</h2><small>'+r.set+' / '+r.name+'</small><section>'+pane(r.file,'الأصل',r.w,r.h)+pane('../'+r.output,'المحسّن',r.W,r.H)+'</section></article>'
}
fs.writeFileSync('UltraAudit/Items.html',`<!doctype html><html lang="ar" dir="rtl"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>الأدوات والعدادات • TMNT 2</title>
<style>body{background:#0e151b;color:#f8f9fa;font:16px Tahoma,Arial;margin:4vw}main{display:grid;grid-template-columns:repeat(auto-fit,minmax(min(520px,100%),1fr));gap:18px}article{background:#19262e;padding:20px;border-radius:20px}h2{font-size:20px;margin:0 0 7px}small{display:block;color:#aabdc8;direction:ltr;text-align:right}section{display:flex;gap:8px;margin-top:18px}a{color:#bcf28c;text-decoration:none}section a{flex:1;min-width:0;text-align:center}section a:first-child{color:#dee7ef}img{background:repeating-conic-gradient(#394247 0 25%,#30393d 0 50%) 0/24px 24px;width:100%;height:clamp(148px,20vw,300px);object-fit:contain;display:block;margin-bottom:12px;border-radius:10px}p{line-height:1.9;color:#b9c9d1}button{background:#243643;color:white;border:0;border-radius:9px;padding:12px 18px;font:inherit;cursor:pointer;margin:0 0 20px 6px}button.on{background:#bcf28c;color:#162120}</style>
<a href="Gallery.html">معرض الصور الأصلية ←</a><h1>الأدوات والعدادات</h1><p>مقارنة ملفات الصور المستخدمة في اللعبة. اضغط على الصورة لرؤيتها بدقتها الكاملة. تعرض كل بطاقة الصورتين بالحجم نفسه للمقارنة.</p>
<nav><button class="on" value="">الكل · ٣٨</button><button value="item">الأدوات · ١١</button><button value="gg_status">حالة اللاعب · ١٥</button><button value="gg_guage">الطاقة · ١٠</button><button value="gg_e_guage">الأعداء · ٢</button></nav>
<main>${rows.map(card).join('')}</main><script>for(const b of document.querySelectorAll('button'))b.onclick=()=>{document.querySelector('.on').classList.remove('on');b.classList.add('on');for(const a of document.querySelectorAll('article'))a.hidden=!!b.value&&a.dataset.set!==b.value}</script></html>`)
