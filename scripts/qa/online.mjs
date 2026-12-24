// Launch only a disposable runtime. The guest is a second, loopback WebSocket client.
import {spawn} from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import assert from 'node:assert/strict';
const work=path.resolve('build/training-test/UltraAudit/game');
const coop=process.argv.includes('--story'), qhd=process.argv.includes('--qhd');
const logPath=path.join(work,'tmnt2_debug.log');
assert(fs.existsSync(path.join(work,'TMNT.DAT')));
const child=spawn(path.resolve('build/kora-target/release/tmnt-session.exe'),
 ['127.0.0.1','-wnd','-noeval','-dbg','-qhd','-msaa4','-detail2x','-sceneqa','-trainingqa',
 coop?'-coopqa':'-localqa',...(qhd?['-guestqhd']:[])],{cwd:work,stdio:['ignore','pipe','inherit']});
let frames=0,ws,guest=false,rejected=false,busy=false,first=0,last=0;
let log='',keys=0,joined=false,ready=false,interval,select=0,start=0;
function send(n){if(ws?.readyState===1&&guest)ws.send(String(n))}
function tap(n,ms=120){keys=n;send(keys);setTimeout(()=>{keys=0;send(0)},ms)}
function connect(token){
 const addr='ws://127.0.0.1:7582/play';
 const bad=new WebSocket(addr);
 bad.onopen=()=>bad.send('not-an-invite');
 bad.onclose=()=>rejected=true;
 ws=new WebSocket(addr);
 ws.onopen=()=>ws.send(token);
 ws.binaryType='arraybuffer';
 ws.onmessage=e=>{
  if(e.data==='ready'){
   guest=true;send(0);
   const other=new WebSocket(addr);
   other.onopen=()=>other.send(token);
   other.onmessage=ev=>{busy=ev.data==='busy';other.close()};
   interval=setInterval(()=>{
    if(fs.existsSync(logPath))log=fs.readFileSync(logPath,'utf8');
    if(coop && !joined && log.includes('[OnlineQA] P1 selected 2')){
      joined=true;select=Date.now();tap(512);setTimeout(()=>tap(8),250)
    }
    const elapsed=Date.now()-select;
    if(joined&&elapsed>520&&elapsed<1800&&elapsed%360<70&&!keys)tap(32);
    if(!ready && log.includes(coop?'story ready players=2':'[Training] ready players=2')){
      ready=true;start=Date.now();
      setTimeout(()=>tap(4,350),400);
      setTimeout(()=>tap(32),950);
      setTimeout(()=>tap(128),1800);
    }
    send(keys);
   },50);
  } else if(e.data instanceof ArrayBuffer){
    const bytes=Buffer.from(e.data);
    assert.equal(bytes.readUInt16BE(),0xffd8);
    if(!frames)first=Date.now();
    last=Date.now();frames++;
    if(ready&&last-start>1600&&last-start<1800)
      fs.writeFileSync(path.join(work,coop?'story.jpg':'remote.jpg'),bytes);
  }
 };
}
child.stdout.on('data',d=>{
 const text=d.toString(),ticket=text.match(/#([0-9a-f]{32})/);
 if(ticket&&!ws)connect(ticket[1]);
 console.log(text.replace(/#[0-9a-f]{32}/g,'#private').trim());
});
child.on('close',code=>{
 clearInterval(interval); ws?.close();
 log=fs.readFileSync(logPath,'utf8');
 console.log({code,frames,fps:Math.round(1000*frames/Math.max(1,last-first)),rejected,busy,ready,coop});
 assert(code===0&&frames>20&&rejected&&busy&&ready);
 assert.match(log,/\[State\] P2 .*motion=Run/);
 assert.match(log,/\[State\] P2 .*motion=A/);
 if(!coop) assert.match(log,/HP=\d+\/\d+/);
});
