// Run from the repository root in independent disposable audit folders.
import {spawn} from "node:child_process";
import {createHash} from "node:crypto";
import {mkdir,readFile,writeFile} from "node:fs/promises";
import {resolve,join} from "node:path";
const batch=process.env.TMNT_STRIKE_BATCH || "strikes";
if(!/^[a-z0-9-]+$/.test(batch))throw Error("Invalid batch name");
const out=resolve("build",batch);
await mkdir(out,{recursive:true});
const queue=process.argv.length>2 ? process.argv.slice(2).map(Number) : Array.from({length:87},(_,i)=>(i+59)%87);
const workers=Number(process.env.TMNT_SWEEP_WORKERS||4);
if(!Number.isInteger(workers)||workers<1||workers>6||queue.some(n=>!Number.isInteger(n)||n<0||n>86))throw Error("Bad sweep options");
const run=async index=>{
 const cwd=resolve("build","roster-worker"+index,"UltraAudit","game");
 const exe=join(cwd,"TMNT_Strikes.exe");
 const hash=createHash("sha256").update(await readFile(exe)).digest("hex");
 while(queue.length){
    const a=queue.shift(), b=a===0?1:0;
    const p=spawn(exe,"-wnd -noeval -dbg -qhd -msaa4 -detail2x -sceneqa -trainingqa -entityqa -strikeqa".split(" "),{cwd,windowsHide:true,env:{...process.env,TMNT_QA_FIRST:String(a),TMNT_QA_SECOND:String(b)}});
    const timer=setTimeout(()=>p.kill(),125000);
    const code=await new Promise(r=>p.once("exit",r));
    clearTimeout(timer);
    const log=await readFile(join(cwd,"tmnt2_debug.log"),"utf8").catch(()=>"");
    const count=Number(log.match(new RegExp("\\[Strike\\] complete pick="+a+" count=(\\d+)"))?.[1]);
    const samples=[...log.matchAll(/\[Strike\] (pick=\d+ .*)/g)].map(m=>Object.fromEntries(m[1].trim().split(' ').map(item=>{
        const [k,v]=item.split('=');return [k,isNaN(Number(v))?v:Number(v)];
    })));
    const indexes=new Set(samples.map(s=>s.index));
    const ok=code===0 && count===indexes.size && samples.every(s=>s.pick===a);
    await writeFile(join(out,a+".log"),log);
    await writeFile(join(out,a+".json"),JSON.stringify({a,b,hash,code,ok,count,samples},null,2));
    if(!ok)process.exitCode=1;
    console.log(a,ok?"ok":"FAIL",code,samples.filter(s=>s.damage>0).length+"/"+count);
 }
};
await Promise.all(Array.from({length:workers},(_,i)=>run(i+1)));
