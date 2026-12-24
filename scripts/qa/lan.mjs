// Two to four complete game processes on an isolated loopback network.
import {spawn} from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import assert from 'node:assert/strict';
import {createHash} from 'node:crypto';
import {once} from 'node:events';
import {setTimeout as delay} from 'node:timers/promises';
const coopZip=process.argv.includes('--bundle');
const story=process.argv.includes('--story'), packaged=coopZip || process.argv.includes('--full');
const count=Number(process.argv.find(arg=>arg.startsWith('--players='))?.split('=')[1]??2);
const race=process.argv.includes('--race');
const roster=process.argv.includes('--roster');
assert(!roster || (!story && !race && count===2));
const fullRace=race && process.argv.includes('--complete');
assert([2,3,4].includes(count) && (!packaged||count===2) && (count===2||story||race));
const course=Number(process.argv.find(arg=>arg.startsWith('--course='))?.split('=')[1]??1);
assert([1,2,3,4,5].includes(course) && (course===1 || (race && count>2)));
const track=[8,13,24,35,50][course-1];
const mask=(1<<count)-1;
const paths=packaged
  ? ['Portable copy','Installed copy'].map(dir=>path.resolve(coopZip?(process.env.TMNT_QA_BUNDLE_ROOT||'build/coop-qa'):'build/full-qa',dir,'UltraAudit/game'))
  : [1,2,3,4].slice(0,count).map(n=>path.resolve('build/training-test/lan'+n+'/UltraAudit/game'));
if (process.argv.includes('--swap')) paths.reverse();
async function installationHash(cwd,exe) {
 const parts=[];
 for(const name of [exe,'TMNT2_HD.exe','TMNT.DAT','TMNTE.DAT']){
   const file=path.resolve(cwd,name);
   const hash=createHash('sha256');
   for await (const chunk of fs.createReadStream(file)) hash.update(chunk);
   parts.push(hash.digest('hex').toUpperCase());
 }
 return createHash('sha256').update(parts.join('|'),'ascii').digest('hex').toUpperCase();
}
const kids=[],exits=[];
try{
 for(const [i,cwd] of paths.entries()){
   assert(fs.existsSync(path.join(cwd,'TMNT.DAT')));
   const exe=path.resolve(packaged?path.dirname(cwd):'.','build/kora-target/release/tmnt-lan.exe');
   const build=await installationHash(cwd,exe);
   const proc=spawn(exe,[story?'-coopqa':race?'-raceqa':'-localqa',i?'guest':'host',String(count)],{cwd,env:{...process.env,TMNT_LAN_BUILD:build,TMNT_QA_ROSTER:roster?'1':undefined,TMNT_QA_COURSE:String(course),TMNT_QA_FULL_RACE:fullRace?"1":undefined},stdio:['ignore','pipe','inherit']});
   kids.push(proc);exits.push(once(proc,'exit'));
   proc.stdout.on('data',data=>console.log('P'+(i+1),data.toString().trim()));
   if(!i) await delay(350);
 }
 const limit=AbortSignal.timeout(fullRace?400000:105000);
 await Promise.race([Promise.all(exits),once(limit,'abort').then(()=>{throw Error('LAN timed out')})]);
 const results=await Promise.all(exits);
 assert(results.every(([code])=>code===0));
 const logs=paths.map(d=>fs.readFileSync(path.join(d,'tmnt2_debug.log'),'utf8'));
 assert.match(logs[0],/lobby phase=1 role=1/);
 assert.match(logs[1],/lobby phase=0 .*rooms=1 command=2/);
 assert(logs[0].includes(`ready=${mask} rooms=0 command=4`));
 for(const [n,log] of logs.entries()){
    assert(log.includes('local renderer P'));
    assert(log.includes(`phase=4`) && log.includes(`ready=${mask}`));
    if (race) {
      assert(log.includes(`[Race] started players=${count}`) && log.includes('[Race] returned to title'));
      assert(log.includes(`[Race] track=${track} seats=${count}`));
      const finish=log.match(/\[Race\] finish coins=(\d+),(\d+),(\d+),(\d+) winner=(\d+)/);
      assert(finish && logs[0].includes(finish[0]));
      const coins=finish.slice(1,1+count).map(Number);
      const high=Math.max(...coins);
      assert.equal(Number(finish[5]),coins.filter(c=>c===high).length===1?coins.indexOf(high)+1:0);
      if (fullRace)assert(log.includes('[LAN] frame=9600 '));
      if(!n)console.log('Track',track,finish[0]);
      assert(!log.includes('[Training] ready') && !log.includes('Checkpoint local='));
      continue;
    }
    assert(log.includes(story?`story ready players=${count}`:'[Training] ready players=2'));
    if(n) assert(log.includes('[Pad] QA guest attack buttons=20'));
    assert.match(log,/\[State\] P2 .*motion=Run/);
    assert.match(log,/\[State\] P2 .*motion=A/);
    if(roster){
      assert(log.includes('roster sheet loaded=1'));
      assert(log.includes('P1=FOOT NINJA SWORD P2=FOOT NINJA STAFF'));
      assert(log.includes('ready rig=enemy002') && log.includes('ready rig=enemy003'));
    }
    if(story){
      assert.equal(log.match(/Checkpoint local=1 all=1/g)?.length,2);
      if(process.argv.includes('--resume'))assert(log.includes('Story loaded, continue=1'));
      if(process.argv.includes('--fresh'))assert(log.includes('Story loaded, continue=0'));
      const save=fs.readFileSync(path.join(paths[n],'coop/tmntlan.dat'));
      assert.equal(save.length,1412);
      assert.deepEqual(save.subarray(288),fs.readFileSync(path.join(paths[0],'coop/tmntlan.dat')).subarray(288));
    }
    assert.match(log,/\[LAN\] frame=480 /);
    if(!story)assert.match(log,/\[Training\] returned to title/);
 }
 const seats=new Set(logs.map(s=>s.match(/local renderer P(\d)/)?.[1]));
 assert.equal(seats.size,count);
 const snapshots=logs.map(s=>s.match(/state=[a-f0-9]{8} P1=\w+ P2=\w+ P3=\w+ P4=\w+/g));
 assert(snapshots[0]?.length>0);
 for(const other of snapshots.slice(1))assert.deepEqual(other,snapshots[0]);
 console.log('All native simulations match.');
}finally{

 for(const child of kids)if(child.exitCode===null)child.kill();
}
