// Offline conversion of the actual tour. No browser, script VM or OBJ parser ships on the phone.
'use strict';
const fs = require('node:fs'), path = require('node:path'), vm = require('node:vm');
const assert = require('node:assert/strict');
const { createCanvas } = require('@napi-rs/canvas');
const root = path.resolve(__dirname, '..');
const dst = path.join(root, 'BuildData');
fs.mkdirSync(dst, {recursive:true});
const save = (name, data) => fs.writeFileSync(path.join(dst, name), data);
const html = fs.readFileSync(path.resolve(__dirname, '..', '..', 'index.html'), 'utf8');
const js = html.split('<script>').pop().split('</script>')[0];

function compile(low) {
  // Keep the entire object in one cell in both tessellations. Never split the
  // facets of a post or the petals of a lamp across two different LODs.
  const source = low ? js.replace('const bands=m===75||m===76?7:5;', 'const bands=3;').replace('N=f.large?32:16','N=f.large?16:8') : js;
  return vm.runInNewContext(source + `
    let anchor=null;
    const pack=batch, pipe=tube, sphere=ball;
    batch=(x,z)=>anchor?pack(...anchor):pack(x,z);
    tube=function(a,b,r,c,N=6,...more){
      const saved=anchor;anchor=[a[0],a[2]];
      pipe(a,b,r,c,low?Math.max(3,Math.floor(N*.48)):N,...more);
      anchor=saved;
    };
    ball=function(x,y,z,r,c,m=0,ry=r,rz=r,N=9){
      const saved=anchor;anchor=[x,z];
      sphere(x,y,z,r,c,m,ry,rz,low?Math.max(4,Math.floor(N*.5)):N);
      anchor=saved;
    };
    build();
    const partCount=packs.length;
    // A real water plane masks the hull below the waterline in the exterior.
    // Sky and sea use separate, inexpensive shaders. The sky cube is unlit.
    D=0;base=0;zone=4;warm=0;
    function skyQuad(a,b,c,d,mat) {
      const buf=pack(0,0);
      for(const p of [a,b,c,a,c,d]){
        vert(buf,p,[0,1,0],white,mat,p[0]/100,p[2]/100);
        buf.data[buf.n-11]=p[1];
      }
    }
    const R=4000;
    for(const s of [-R,R]){
      skyQuad([s,-R,-R],[s,-R,R],[s,R,R],[s,R,-R],89);
      skyQuad([-R,s,-R],[-R,s,R],[R,s,R],[R,s,-R],89);
      skyQuad([-R,-R,s],[-R,R,s],[R,R,s],[R,-R,s],89);
    }
    flush();zone=5;
    skyQuad([-R,0,-R],[-R,0,R],[R,0,R],[R,0,-R],90);flush();
    ;({packs,partCount,coll,rooms,pins,ramps,flights,holes,st,limits,Y,L,decks,guards,helm,cranes,callNotes,
       sources,lights,shellOpenings,sheer,paint,timberTexture,steelTexture,makeNoise,ambientMap,bakeLights,foot,moveBy,startAt,
       constants:[BX,EX,b1,b2,poop,fore]})
  `, {low, requestAnimationFrame:()=>0, document:{createElement:()=>createCanvas(1,1)}}, {timeout:90000});
}
const a=compile(false), b=compile(true);
const pixels = canvas => canvas.getContext('2d').getImageData(0,0,canvas.width,canvas.height).data;
function texture(canvas, name) {
  const size=Buffer.alloc(8);
  size.writeUInt32LE(canvas.width); size.writeUInt32LE(canvas.height,4);
  const bytes=Buffer.from(pixels(canvas));
  for (let k=0;k<bytes.length;k+=4) {const r=bytes[k]; bytes[k]=bytes[k+2]; bytes[k+2]=r}
  save(name+'.bgra',Buffer.concat([size,bytes]));
}
const atlas=a.paint(); texture(atlas,'Atlas');
const noise=a.makeNoise(); texture(noise,'Noise');
texture(a.timberTexture(),'Wood'); texture(a.steelTexture(),'Steel');
const ambient=pixels(a.ambientMap()), lights=pixels(a.bakeLights());
const clamp=(x,lo=0,hi=1)=>Math.min(hi,Math.max(lo,x));
const cutout=new Set([13,20,26,29,30,34,36,39,43,68,81,82,85]);
const chunks=[];
let dropped=0, full=0, lite=0;

// UE local X = distance aft, Y = port, Z = height. Coordinates become cm.
// Keep the original uv origin, including repetitions over long deck boards.
// One record is position, normal, UV0 and two lighting states in UV1..4.
function writeMesh(p,id,lod) {
  const data=p.data, bytes=Buffer.allocUnsafe(p.n/12 * 64 + 8);
  let o=8, mask=false, opaque=false, skipped=0;
  let min=[Infinity,Infinity,Infinity], max=[-Infinity,-Infinity,-Infinity];
  const out=n=>{if(!Number.isFinite(n))throw Error('Nonfinite mesh value');bytes.writeFloatLE(n,o);o+=4};
  for(let i=0;i<p.n;i+=36) {
    const ux=data[i+12]-data[i], uy=data[i+13]-data[i+1], uz=data[i+14]-data[i+2];
    const vx=data[i+24]-data[i], vy=data[i+25]-data[i+1], vz=data[i+26]-data[i+2];
    const cx=uy*vz-uz*vy, cy=uz*vx-ux*vz, cz=ux*vy-uy*vx, len=Math.sqrt(cx*cx+cy*cy+cz*cz);
    if(len<1e-8){skipped++;continue}
    const m=Math.floor(data[i+11]+.01);
    assert.equal(p.zone===6,m===70,'glass must have an independent draw');
    if(cutout.has(m))mask=true;else opaque=true;
    for(let k=i;k<i+36;k+=12) {
      const x=data[k],y=data[k+1],z=data[k+2];
      for(let j=0;j<3;j++){min[j]=Math.min(min[j],data[k+j]);max[j]=Math.max(max[j],data[k+j])}
      let nx=data[k+3],ny=data[k+4],nz=data[k+5];
      if(nx*nx+ny*ny+nz*nz<.1){nx=cx/len;ny=cy/len;nz=cz/len}
      out(x*100);out(z*100);out(y*100);out(nx);out(nz);out(ny);
      let u=data[k+9],v=data[k+10];
      if(m===78||m===54||m===80){u=x/8.32;v=(y-a.sheer(x)*clamp(y/8)-.408)/2.898}
      if(m===72||m===73||m===76||m===2){
        u=(m===72?x:m===73?z:y)*.42;
        v=(m===72?y+z:m===73?x+y:x+.82*z)*1.34;
      }
      out(u);out(v);
      // Precompute ambient, direct and bounce light from the original fixtures.
      const level=y-a.sheer(x)-a.Y[p.d];
      const pixel=4*(clamp(Math.round(14+3.5*x),0,1023)+1024*clamp(Math.round(56+112*p.d+3.5*z),0,1023));
      const layer=3*p.d+clamp(Math.round((level-.06)/1.32),0,2);
      const li=4*((layer%2)*512+clamp(Math.round(x/.54),0,511)+1024*(60*(layer>>1)+clamp(Math.round(30+z*2),0,59)));
      const power=clamp((lights[li+3]-48)/207);
      const direct=clamp((nx*(lights[li]-128)+ny*(lights[li+1]-128)+nz*(lights[li+2]-128))/125);
      const lamp=.32*Math.sqrt(ambient[pixel+1]/255)+power*(.35+.47*direct);
      const sky=ambient[pixel+2]/255, ao=1-(1-ambient[pixel]/255)*(.07+.51*clamp(1-Math.abs(level)))*(.6+.4*Math.abs(ny));
      const inside=p.zone===1?1:p.zone===3?.56:0;
      const sun=clamp(-nx*.72+ny*.52+nz*.47), up=.78+.22*ny;
      const day0=.64*up+.65*sun, night0=.38*up+.39*sun;
      const dome=p.d<=1?clamp(1-Math.hypot(x-92.1,z)*.158):0;
      const bounce=.54+ny*.064+.36*sky+.43*dome;
      const red=data[k+6],green=data[k+7],blue=data[k+8];
      const lit=m===49||m===63||m===51||m===39||m===43;
      const D=(1-inside)*day0+inside*ao*bounce;
      const N=(1-inside)*night0+inside*ao*(.42+.05*ny+.08*sky);
      const g=lamp*inside*ao;
      out(lit?1.14:red*(D+g));out(lit?1.09:green*(D+.83*g));
      out(lit?.97:blue*(D*1.022+.54*g));out(m);
      out(lit?(m===51?.44:1.13):red*(N+1.18*g));
      out(lit?(m===51?.43:.92):green*(N+.86*g));
      out(lit?(m===51?.54:.64):blue*(1.09*N+.55*g));
      // o now includes 15 floats: the final UV pair starts with night blue.
      out(cutout.has(m)?1:0);
    }
  }
  const triangles=(o-8)/(3*64);
  assert(triangles>0&&Number.isInteger(triangles));
  bytes.write('RMS2'); bytes.writeUInt32LE(triangles,4);
  save('S'+id+'_'+lod+'.mesh',bytes.subarray(0,o));
  return {min,max,triangles,mask,opaque,skipped};
}
assert.equal(a.packs.length,b.packs.length);
for(let i=0;i<a.packs.length;i++){
  const p=a.packs[i], q=b.packs[i];
  for(let field of ['d','zone','decorate']) assert.equal(p[field],q[field]);
  const zero=writeMesh(p,i,0),one=writeMesh(q,i,1);
  assert.equal(zero.mask,one.mask);assert.equal(zero.opaque,one.opaque);
  const min=zero.min.map((v,k)=>Math.min(v,one.min[k]));
  const max=zero.max.map((v,k)=>Math.max(v,one.max[k]));
  const lod=one.triangles<.93*zero.triangles;
  if(!lod)fs.unlinkSync(path.join(dst,'S'+i+'_1.mesh'));
  chunks.push([p.d,p.zone,+p.decorate,...min,...max,zero.triangles,lod?one.triangles:0,+zero.mask,+zero.opaque]);
  if(i<a.partCount){full+=zero.triangles;lite+=lod?one.triangles:zero.triangles;dropped+=zero.skipped}
}
const quote=s=>JSON.stringify(s);
const inline=(t,n,rows)=>'const '+t+' '+n+'[] = {\n'+rows.map(r=>'  {'+r.join(',')+'}').join(',\n')+'\n};\n';
let header='// Generated from the ship, do not edit. All route coordinates are metres.\n';
header+='const double Length='+a.L+';\nconst double Heights[]={'+a.Y.join(',')+'};\n';
header+='const double FwdBreak='+a.constants[2]+', AftBreak='+a.constants[3]+', Poop='+a.constants[4]+', Fore='+a.constants[5]+';\n';
// Keep walking bounds tied to the same visible wing profile on both platforms.
header+='const double FaceX='+a.helm.face+', FaceZ='+a.helm.half+', CabX='+a.helm.cab+', CabEnd='+a.helm.aft+', CabInner='+a.helm.inboard+', CabOuter='+a.helm.outboard+';\n';
header+=inline('KeyPulse','KeyPulses',a.callNotes);
header+=inline('Pair','Limits',a.limits)+inline('Pair','Stations',a.st);
header+=inline('Stop','Places',a.pins.map(p=>[p.d,p.x,p.z,p.ang,p.up,quote(p.name),quote(p.note)]));
header+=inline('Room','Rooms',a.rooms.map(([d,x,X,z,Z,n])=>[d,x,X,z,Z,quote(n)]));
header+=inline('Rect','Obstacles',a.coll.flatMap(deck=>deck.map(r=>r.slice(0,4))));
let at=0;
header+=inline('Range','DeckRange',a.coll.map(r=>[at,at+=r.length]));
header+=inline('Hole','Holes',a.holes.flatMap((deck,d)=>deck.map(r=>[d,...r])));
header+=inline('Stair','Flights',a.flights.map(r=>[r.d,r.x,r.x1,r.w,r.landing,r.split,+r.centreRail]));
header+=inline('Ramp','Ramps',a.ramps.map(r=>[r.d,r.skip,r.low,r.high,r.z,r.w]));
header+=inline('Chunk','Parts',chunks);
save('ShipPlan.inl',header);
save('Count.txt',String(chunks.length));
save('Report.json',JSON.stringify({full,lite,dropped,lamps:a.sources.length,places:a.pins.length,
  apertures:a.lights.length,paired:a.shellOpenings.length,obstacles:at,guards:a.guards.length,bridge:a.helm,cranes:a.cranes,callNotes:a.callNotes,chunks,stops:a.pins},null,1));

// Golden movement cases including every staircase and the new central newel.
const paths=[];
function route(p,moves){
  const first=[p.d,p.x,p.z];
  for(const [x,z] of moves){
    const from=p;
    p=a.moveBy(from,x,z);
    paths.push([...first,x,z,p.d,p.x,p.z,p.y,p.r?1:0]);
    first.splice(0,3,-1,0,0);
  }
}
for(const p of a.pins)route(a.startAt(p),[[0,0]]);
for(const r of a.ramps)for(let s of [-1,1]){
  const dir=Math.sign(r.high-r.low)*s, x=s===1?r.low:r.high, target=s===1?r.high:r.low;
  route(a.startAt({d:r.d+(s===1?0:r.skip),x:x-.45*dir,z:r.z}),[[target-x+.91*dir,0]]);
}
for(const r of a.flights)for(const s of [-1,1]){
  const z=r.centreRail?.78*s:0;
  route(a.startAt({d:r.d+1,x:r.x1+.86,z}),[[-4.76,0],[0,s*2.35-z],[4.76,0],[-4.76,0],[0,z-s*2.35],[4.76,0]]);
}
for(const s of [-1,1]) {
 const r=a.flights.find(r=>r.centreRail);
 route(a.startAt({d:1,x:r.x1+.85,z:0}),[[-2,0]]);
 route(a.startAt({d:1,x:r.x1+.85,z:.78*s}),[[-2.36,0],[0,-s*1.56]]);
}
for(const s of [-1,1]){
 const cab={d:0,x:60.63,z:s*12.58};
 route(a.startAt({d:0,x:60.63,z:0}),[[0,12.58*s],[0,2*s],[0,-7.12*s],[2.79,0],[0,-4*s],[.69,0]]);
 for(const dx of [-3,3])route(a.startAt(cab),[[dx,0]]);
 for(let z=4.5;z<=11;z+=.25)route(a.startAt({d:0,x:60.47,z:s*z}),[[-3,0]]);
}
route(a.startAt({d:0,x:60.628,z:5.82}),[[5.372,0],[0,.07],[10.1,0],[0,-.15],[7.12,0],[0,-5.74],[-1.74,0]]);
for(const side of [-1,1])route(a.startAt({d:0,x:81.48,z:0}),[[0,3.16*side],[-.81,0],[.81,0],[0,-3.16*side]]);
let seed=7281;
const random=()=>((seed=Math.imul(seed,1664525)+1013904223>>>0)/4294967296);
for(const p of a.pins)route(a.startAt(p),Array.from({length:80},()=>[random()*1.8-.9,random()*1.8-.9]));
save('Motion.txt',paths.map(v=>v.join(' ')).join('\n')+'\n');
console.log({full,lite,dropped,parts:chunks.length,obstacles:at,moves:paths.length,lamps:a.sources.length});
