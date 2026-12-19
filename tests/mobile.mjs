// Run from the repository root with Node 20+ and a local Chrome installation.
import fs from 'node:fs';
import {spawn} from 'node:child_process';
import {pathToFileURL} from 'node:url';
import os from 'node:os';
import path from 'node:path';
import assert from 'node:assert/strict';
assert.ok(fs.existsSync('index.html'),'Missing index.html');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'titanic-browser-'));
fs.mkdirSync('screenshots',{recursive:true});
const chrome=spawn(process.env.CHROME_PATH||'google-chrome',[
 '--headless=new','--no-first-run','--disable-dev-shm-usage','--disable-background-networking',
 '--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader',
 '--user-data-dir='+dir,'--remote-debugging-pipe','about:blank'
],{stdio:['ignore','ignore','pipe','pipe','pipe']});
chrome.stderr.on('data',d=>{if(/ERROR|FATAL|GL_INVALID|WARNING:.*webgl/i.test(d))console.log('chrome',String(d).slice(-600))});
let pending=new Map(),num=0,buf='',sessionId,errors=[];
function send(method,params={},session=sessionId){
 return new Promise((ok,fail)=>{
 const id=++num;pending.set(id,{ok,fail});
 chrome.stdio[3].write(JSON.stringify({id,method,params,sessionId:session})+'\0')
 })
}
chrome.stdio[4].setEncoding('utf8');
chrome.stdio[4].on('data',d=>{
 buf+=d;let i;
 while((i=buf.indexOf('\0'))>=0){
 const s=buf.slice(0,i);buf=buf.slice(i+1);if(!s)continue;
 const m=JSON.parse(s);
 if(m.method==='Runtime.exceptionThrown'||m.method==='Runtime.consoleAPICalled'&&m.params.type==='error'){
 errors.push(m.params);console.log('page error',JSON.stringify(m.params).slice(0,1500))}
 const p=pending.get(m.id);if(!p)continue;
 pending.delete(m.id);if(m.error)p.fail(Error(m.error.message));else p.ok(m.result)
 }
});
chrome.on('exit',code=>{for(let p of pending.values())p.fail(Error('Chrome exited '+code))});
const timeout=setTimeout(()=>{chrome.kill();process.exitCode=1;console.log('Time limit reached')},510000);
const wait=n=>new Promise(r=>setTimeout(r,n));
async function js(expression){
 const r=await send('Runtime.evaluate',{expression,returnByValue:true,awaitPromise:true});
 if(r.exceptionDetails)throw Error(JSON.stringify(r.exceptionDetails));return r.result.value
}
async function size(width,height){
 await send('Emulation.setDeviceMetricsOverride',{width,height,mobile:true,deviceScaleFactor:1});
 await wait(340);
}
async function capture(name){
 await wait(370);
 const {data}=await send('Page.captureScreenshot',{format:'jpeg',quality:81,fromSurface:true});
 fs.writeFileSync('screenshots/'+name+'.jpg',Buffer.from(data,'base64'));
 console.log('Captured '+name+'.jpg');
}
// Simulate asymmetric cutouts without reducing the WebGL canvas area.
async function safeArea(left,top,right){
 const bounds=await js(`(()=>{
  const doc=document.documentElement;
  const rect=q=>document.querySelector(q).getBoundingClientRect();
  const edges=[${left},${top},${right}];
  ['left','top','right'].forEach((side,i)=>doc.style.setProperty('--native-'+side,edges[i]+'px'));
  const box=rect('#view');
  const hits=['header','#loc','#joy'].map(q=>rect(q));
  $('map').click();
  hits.push(rect('#atlas'));
  const result=[
    box.top===0 && box.left===0 && box.width===innerWidth && box.height===innerHeight,
    hits.every(r=>r.width>0 && r.left>=edges[0]-.5 && r.top>=edges[1]-.5 && r.right<=innerWidth-edges[2]+.5)
  ];
  $('atlas').close();
  ['left','top','right'].forEach(side=>doc.style.removeProperty('--native-'+side));
  return result
 })()`);
 assert.deepEqual(bounds,[true,true],'Safe area '+[left,top,right]);
}
async function touch(type,x,y){
 await send('Input.dispatchTouchEvent',{type,touchPoints:type==='touchEnd'?[]:[{x,y,id:1}]})
}
async function fingers(type,points){
 await send('Input.dispatchTouchEvent',{type,touchPoints:points.map(([x,y],id)=>({x,y,id:id+11}))});
 await wait(230)
}
try{
 const {targetInfos}=await send('Target.getTargets');
 const targetId=targetInfos.find(x=>x.type==='page').targetId;
 sessionId=(await send('Target.attachToTarget',{targetId,flatten:true})).sessionId;
 await send('Runtime.enable');await send('Page.enable');await send('Emulation.setTouchEmulationEnabled',{enabled:true,maxTouchPoints:5});
 await size(393,852);
 await send('Page.navigate',{url:pathToFileURL(path.resolve('index.html')).href});
 for(let i=0;i<185;i++){
 await wait(270);
 if(await js("!!document.querySelector('#wait')?.hidden")||errors.length)break}
 const ready=await js("document.querySelector('#wait')?.hidden");
 if(!ready)throw Error(await js("document.querySelector('#status')?.innerText")||'Page did not load');
 console.log('Built',await js('[numTriangles,pins.length,packs.length,gl.getError()]'));
 await capture('portrait');
 await js("$('walk').click()");await wait(300);
 const x=await js('player.x');
 const pos=await js("(()=>{let r=joy.getBoundingClientRect();return [r.left+r.width*.5,r.top+r.height*.22]})()");
 await touch('touchStart',...pos);await wait(1220);await touch('touchEnd',...pos);await wait(270);
 const moved=await js('player.x');console.log('Touch movement',x,moved);
 await js("$('map').click();$('bridgeView').click();render(1.25)");
 assert.deepEqual(await js('[walking,bridgeView,atlasDialog.open,gl.getError()]'),[false,true,false,0]);
 await capture('bridge-exterior');
 await js("$('map').click();$('list').children[1].click();render(1.25)");
 assert.deepEqual(await js('[walking,bridgeView,visit,label(player)]'),[true,false,1,'Komentosilta']);
 await capture('bridge-interior');
 for(const [id,title] of [[39,'Ruorihuone'],[40,'Siltasiipi · paapuuri'],[41,'Lähetinhuone'],[42,'Sähköttäjien hytti'],[2,'Radiohuone']]){
   await js(`$('map').click();[...$('list').children].find(b=>b.textContent.includes('${title}')).click()`);
   assert.deepEqual(await js('[walking,bridgeView,visit,label(player),gl.getError()]'),[true,false,id,title,0]);
 }
 assert.equal(await js('pins.length'),43);
 assert.deepEqual(await js("[$('mgy').hidden,signal===null,muted,callNotes]"),
   [false,true,true,[[0,3,0],[4,7,0],[10,13,1],[14,17,1],[18,19,1],[22,25,2],[26,27,2],[28,31,2],[32,35,2]]]);
 await capture('wireless-office');
 const listen=await js("(()=>{const r=$('mgy').getBoundingClientRect();return [r.x+r.width/2,r.y+r.height/2]})()");
 await touch('touchStart',...listen);await touch('touchEnd',...listen);
 for(let i=0;i<20&&!await js('!!signal');i++)await wait(80);
 assert.deepEqual(await js(`(()=>{
   if(!signal)return [];
   const v=signal.buffer.getChannelData(0),rate=signal.buffer.sampleRate;
   return [signal.buffer.duration,muted,v.some(x=>Math.abs(x)>.1),v.slice(Math.round(.71*rate),Math.round(.98*rate)).every(x=>x===0)]
 })()`),[3.5,false,true,true],'MGY sound and inter-letter silence');
 await js("$('map').click()");
 assert.equal(await js("signal===null"),true);
 await js("$('atlas').close();$('audio').click();go(41)");
 assert.equal(await js("$('mgy').hidden"),true);
 await js("$('map').click();mapDeck(1)");await capture('map');
 await js("$('list').querySelector('button').click()");await wait(250);
 assert.equal(await js("player.d"),1);
 const result=await js(`(()=>{
 const failures=[];
 for(let [i,k] of pins.entries()){
 let p=startAt(k),w=foot(p.x,p.z,p);if(!w||w.r)failures.push('spawn '+i)
 }
 for(let r of ramps){
 let s=Math.sign(r.high-r.low);
 for(let j of [1,-1]){
 let a=j>0?r.low:r.high,b=j>0?r.high:r.low,d=r.d+(j===1?r.skip:0);
 let p=startAt({x:a-s*j*.45,z:r.z,d}),q=moveBy(p,b-a+s*j*.91,0);
 if(q.d===d||q.r||Math.abs(q.x-b-s*j*.46)>.1||!foot(p.x,p.z,p))failures.push('steps '+a+' '+r.z)
 }}
 for(let {d,x1,centreRail} of flights)for(let s of [-1,1]){
 let z=centreRail?s*.78:0;
 let p=startAt({x:x1+.86,z,d:d+1}),v=moveBy(p,-4.76,0);v=moveBy(v,0,s*2.35-z);v=moveBy(v,4.76,0);
 let q=moveBy(v,-4.76,0);q=moveBy(q,0,z-s*2.35);q=moveBy(q,4.76,0);
 if(v.d!==d||q.d!==d+1||Math.hypot(q.x-p.x,q.z-p.z)>.1)failures.push('grand '+d+' '+s)
 }
 return failures})()`);
 console.log('Route failures',result);
 await capture('grand-portrait');
 await safeArea(0,84,0);
 await size(852,393);await safeArea(66,0,0);await safeArea(0,0,66);
 console.log('Portrait and both landscape camera cutouts passed');
 await js("$('map').click();mapDeck(0);$('bridgeView').click();render(1.25)");
 await capture('bridge-landscape');
 await js("$('orbit').click()");
 assert.deepEqual(await js('[bridgeView,zoom,panX,panY]'),[false,1,0,0]);
 await capture('ship');
 assert.equal(await js("domeShadow.ready && gl.getError()===0"),true);
 // Keep the feature under the midpoint of the fingers while zooming and panning.
 await fingers('touchStart',[[245,185],[325,185]]);
 await fingers('touchMove',[[141,185],[436,185]]);
 const before=await js('[zoom,panX,panY]');
 await fingers('touchMove',[[239,185],[534,185]]);
 await fingers('touchEnd',[]);
 const after=await js('[zoom,panX,panY,points.size]');
 assert.ok(before[0]>2.5 && after[1]<before[1]-.02 && after[3]===0,'Pinch followed by pan');
 const anchor=285/426-1;
 assert.ok(Math.abs((anchor-before[1])*before[0]-(288.5/426-1))<.035,'Pinch midpoint');
 assert.ok(Math.abs((anchor-after[1])*after[0]-(386.5/426-1))<.035,'Drag midpoint');
 console.log('Touch zoom and pan passed',before,after);
 await js('angle=0;elev=.04;zoom=11;panX=-.804;panY=-.062;dirty=1;render(1.3)');
 await capture('hull-detail');
 await js('mode(false)');
 assert.deepEqual(await js('[zoom,panX,panY]'),[1,0,0]);
 for(let i of [0,6,1,2,41,42,4,3,7,9,13,17,18,22,23,24,25,11,12,14,15,20,30,31,32,38]){
 await js("go("+i+");$('hint').style.opacity=0;render(1.3)");
 await capture('place-'+i)
 }
 // Compare a live view with the exact same camera and clock but without
 // glass. Water must keep moving behind the translucent layer. Read at
 // the centre of a café pane, clear of the horizontal and vertical bars.
 const glazingResult=await js(`(()=>{
  go(15);player.x=174.575;player.z=-10.15;yaw=-pi/2;pitch=-.071;
  const old=visible;
  function sample(t){
   render(t);
   const p=new Uint8Array(32*32*4);
   gl.readPixels((V().width>>1)-16,(V().height>>1)-16,32,32,gl.RGBA,gl.UNSIGNED_BYTE,p);
   return p
  }
  const difference=(a,b)=>a.reduce((n,val,i)=>n+Math.abs(val-b[i]),0)/(32*32*3);
  const a=sample(1),b=sample(7);
  let bare;
  try{visible=(p,pass)=>p.zone!==glazing&&old(p,pass);bare=sample(1)}
  finally{visible=old}
  return [difference(a,b),difference(a,bare),gl.isEnabled(gl.BLEND),gl.getParameter(gl.DEPTH_WRITEMASK),gl.getError()]
 })()`);
 console.log('Live sea and glass pixel differences',glazingResult);
 assert(glazingResult[0]>.4&&glazingResult[1]>.4&&glazingResult[1]<55);
 assert.deepEqual(glazingResult.slice(2),[false,true,0]);
 // The vanity must update for a change of position and use the same buffer
 // for the opposite wall after a turn in place.
 await js('go(20);player.x=101.7;player.z=8.5;yaw=pi;pitch=-.13;render(1.3)');
 assert.equal(await js("gl.getError()"),0);
 const mirrorKey=await js("vanityKey");
 assert.ok(mirrorKey,'Cabin mirror was rendered');
 await capture('vanity');
 await js('yaw+=.14;render(1.4)');
 assert.equal(await js('vanityKey'),mirrorKey);
 await js('player.z+=.37;render(1.6)');
 assert.notEqual(await js('vanityKey'),mirrorKey);
 await js("mode(false);$('light').click()");await capture('evening');
 assert.equal(await js('gl.getError()'),0);assert.ok(moved>x+.01,'Joystick moved the visitor');
 assert.deepEqual(result,[]);assert.deepEqual(errors,[]);
 console.log('Mobile WebGL, 43 locations, 40 straight and 28 split stair paths passed');
}finally{
 clearTimeout(timeout);chrome.kill();
 setTimeout(()=>fs.rmSync(dir,{recursive:true,force:true,maxRetries:3}),700)
}

