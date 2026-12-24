// Run from the repository root with dedicated disposable UltraAudit/game copies.
import {spawn} from "node:child_process";
import {mkdir,readFile,copyFile,writeFile,rm} from "node:fs/promises";
import {resolve,join} from "node:path";
const out=resolve("build",process.env.TMNT_FULL_SWEEP?"roster-verified":"roster-results");
await mkdir(out,{recursive:true});
const pairs=process.argv.length>2 ? process.argv.slice(2).map(p=>p.split(",").map(Number)) :
    Array.from({length:38},(_,i)=>[12+i*2,i===37 || i===33?0:13+i*2]).concat([[79,0]]);
if(process.env.TMNT_FULL_SWEEP && process.argv.length===2)
    for(let i=0;i<12;i+=2) pairs.push([i,i+1]);
const run=async (index)=>{
 const cwd=resolve("build","roster-worker"+index,"UltraAudit","game");
 while(pairs.length){
    const [a,b]=pairs.shift();
    const prefix="entity-"+String(a).padStart(3,"0")+"-";
    const bmp=f=>join(cwd,prefix+f+".bmp");
    for(const f of ["052","082","138","225"]) await rm(bmp(f),{force:true});
    const p=spawn(join(cwd,"TMNT_Roster.exe"),"-wnd -noeval -dbg -qhd -msaa4 -detail2x -sceneqa -trainingqa -entityqa".split(" "),{cwd,windowsHide:true,env:{...process.env,TMNT_QA_FIRST:String(a),TMNT_QA_SECOND:String(b)}});
    const timer=setTimeout(()=>p.kill(),62000);
    const code=await new Promise(r=>p.once("exit",r));
    clearTimeout(timer);
    const log=await readFile(join(cwd,"tmnt2_debug.log"),"utf8").catch(()=>"");
    const ok=code===0&&log.includes("[Roster] QA complete") && log.includes("[Training] reset") && log.includes("[Training] ready players=2");
    await writeFile(join(out,a+".log"),log);
    let status={a,b,code,ok,rigs:log.match(/\[Roster\] ready rig=\w+/g),attacks:log.match(/\[Roster\] \w+ attack=\S+/g),hits:log.match(/\[Training\] hit P\d damage=\d+/g)};
    try{
       for(const [f,id] of [["052",a],["082",b],["138",a+"v"+b],["225",a+"v"+b+"end"]])
          if(id!==0 || a===0) await copyFile(bmp(f),join(out,id+".bmp"));
    }catch(e){status.error=e.message;status.ok=false;}
    await writeFile(join(out,a+".json"),JSON.stringify(status));
    if(!status.ok)process.exitCode=1;
    console.log(a,b,status.ok,code);
 }
};
const workers=Number(process.env.TMNT_SWEEP_WORKERS||3);
if (!Number.isInteger(workers) || workers<1 || workers>6) throw Error("Set 1 to 6 isolated copies");
await Promise.all(Array.from({length:workers},(_,n)=>run(n+Number(process.env.TMNT_SWEEP_BASE||1))));
