// Portal connectivity sampled at 25 cm. The Chrome test independently walks the stairs.
import fs from 'node:fs';
import {runInNewContext} from 'node:vm';
import assert from 'node:assert/strict';
const html=fs.readFileSync('index.html','utf8');
const code=html.split('<script>').pop().split('</script>')[0];
const {graph,views,through}=runInNewContext(code+`
build();
function verifyGuards(){
 const close=(a,b)=>Math.abs(a-b)<.016;
 const check=(v,desc)=>{if(!v)throw Error('Missing or obstructed rail at '+desc)};
 const rails=(d)=>guards.filter(g=>g.deck===d&&g.b<.1&&g.h>=.99);
 for(let edge of [fore,b1,b2,poop]){
  let parts=rails(2).filter(g=>g.solid&&close(g.x,edge)&&close(g.X,edge));
  let openings=ramps.filter(g=>g.d===2&&g.high===edge);
  check(openings.length===2,edge);
  for(let z=-beam(edge)+.06;z<beam(edge)-.06;z+=.025){
   let gap=openings.some(r=>Math.abs(r.z-z)<r.w-1e-6);
   let bar=parts.some(g=>z>=g.z-1e-6&&z<=g.Z+1e-6);
   check(gap!==bar,edge+' / '+z);
   if(bar)check(blocked(2,edge,z),'collision '+edge+' / '+z);
  }
 }
 for(let r of ramps){
  if(r.d===2&&(r.low<60||r.low>220))continue;
  const start=r.d===1?Math.max(BX,r.low):r.low;
  for(let s of signs){
   let z=r.z+s*r.w;
   check(rails(r.d).some(g=>g.solid&&close(g.x,start)&&close(g.X,r.high)&&close(g.z,z)&&close(g.Z,z)),r.d+' / '+start+' / '+z);
  }
  if(r.skip===2)for(let x of [r.low,r.high]){
   check(rails(r.d+1).some(g=>g.solid&&close(g.x,x)&&close(g.X,x)&&close(g.z,r.z-r.w)&&close(g.Z,r.z+r.w)),'intermediate deck '+x);
  }
 }
 // Test both sides of the hull and each exposed length independently.
 for(let [d,a,b] of [[0,helm.face,EX],[1,BX+58.52,EX],[2,0,fore],[2,poop,L],[2,b1,BX],[2,EX,b2],[3,fore,b1],[3,b2,poop]]){
  const sections=rails(d);
  for(let s of signs)for(let x=a+.014;x<b;x+=.089){
   check(sections.some(g=>g.x<=x&&g.X>=x&&g.X>g.x&&Math.abs(mix(g.z,g.Z,(x-g.x)/(g.X-g.x))-s*safeBeam(d,x))<.26),d+' / '+x+' / '+s);
  }
 }
 for(const s of signs){
  const perimeter=rails(0);
  const closed=(x,z,X,Z)=>perimeter.some(g=>g.solid&&close(x,g.x)&&close(X,g.X)&&close(z,g.z)&&close(Z,g.Z));
  check(closed(helm.face,helm.half*s,helm.cab,helm.inboard*s),'swept steel wing');
  check(closed(helm.cab,helm.inboard*s,helm.cab,helm.outboard*s),'wing cab forward');
  check(closed(helm.aft,helm.inboard*s,helm.aft,helm.outboard*s),'wing cab aft');
  check(closed(helm.cab,helm.outboard*s,helm.aft,helm.outboard*s),'wing cab outboard');
  for(let x=helm.face+.019;x<helm.aft;x+=.041){
   const z=safeBeam(0,x);
   check(Number.isFinite(z)&&blocked(0,x,(z-.02)*s),'wing edge '+x)
  }
  check(helm.outboard-widthAt(1,helm.cab)>.43,'cab must project past A deck');
 }
 check(helm.windows===9&&helm.houseWindows===5,'bridge fenestration');
 check(helm.orders.length===5&&helm.orders.filter(z=>z>0).length===3,'telegraph arrangement');
 check(cranes.length===4&&cranes.filter(c=>c[1]<134).length===1&&cranes.some(c=>c[0]===1&&c[2]>5&&c[1]>200),'crane pairs');
 for(let g of guards)check([g.x,g.z,g.X,g.Z,g.b,g.h].every(Number.isFinite),'invalid dimensions');
 for(let p of packs){
  if(!p.data.every(Number.isFinite)||![...p.lo,...p.span].every(Number.isFinite)||p.span.some(s=>s<=0))throw Error('Invalid mesh coordinates on deck '+p.d);
  // Positions and local UV offsets are packed into 16-bit integers by flush().
  if(p.n%36)throw Error('Incomplete triangle on deck '+p.d);
  const a=p.data;
  for(let k=9;k<=10;k++)for(let i=k;i<p.n;i+=36){
   const u=a[i],v=a[i+12],w=a[i+24];
   const start=Math.floor(Math.min(u,v,w));
   if(Math.round((Math.max(u,v,w)-start)*512)>65535)throw Error('UV overflow on deck '+p.d+' at '+i+' / '+[u,v,w]);
  }
 }
}
verifyGuards();
// Axis-aligned rays go through the mesh, not a second representation of
// the floor plan. Both directions must intersect exactly one glass triangle
// and zero opaque triangles from the jamb all the way through the plating.
function verifyGlass(){
 function check(axis,point,from,to){
  let glassHits=0;
  const u=(axis+1)%3,v=(axis+2)%3,x=point[u],y=point[v];
  const lo=Math.min(from,to),hi=Math.max(from,to);
  for(const p of packs){
   if(p.hi[axis]<lo||p.lo[axis]>hi||p.lo[u]>x||p.hi[u]<x||p.lo[v]>y||p.hi[v]<y)continue;
   const a=p.data;
   for(let i=0;i<p.n;i+=36){
    const U=i+u,V=i+v,t=x-a[U],r=y-a[V];
    const b=a[U+12]-a[U],c=a[V+12]-a[V],d=a[U+24]-a[U],e=a[V+24]-a[V];
    const det=b*e-c*d;
    if(Math.abs(det)<1e-10)continue;
    const s=(t*e-r*d)/det,w=(b*r-c*t)/det;
    if(s<0||w<0||s+w>1)continue;
    const k=i+axis,depth=a[k]*(1-s-w)+a[k+12]*s+a[k+24]*w;
    if(depth<lo||depth>hi)continue;
    if(p.zone!==glazing||Math.floor(a[i+11]+.01)!==70)
     throw Error('Solid through window '+point+' depth '+depth+' material '+a[i+11]);
    glassHits++
   }
  }
  if(glassHits!==1)throw Error('Found '+glassHits+' glass hits at '+point);
 }
 if(shellOpenings.length<290||lights.length<1200)throw Error('Missing openings');
 for(const f of shellOpenings){
  const x=f.x+.069,y=f.y+f.h*.453+Y[f.d]+sheer(x);
  const a=f.inside.reduce((sum,p)=>sum+p[2],0)/f.inside.length;
  check(2,[x,y,a],a-.064*f.s,(beam(x)+.11)*f.s);
  if(!blocked(f.d,f.x,a))throw Error('Can walk through glazing at '+[f.d,f.x,a])
 }
 for(const [x,w,n] of [[helm.face,helm.half,9],[helm.aft,2.52,5]]){
  for(let i=0;i<n;i++)check(0,[x,Y[0]+sheer(x)+1.62,w*((2*i+1)/n-1)+.042],x-.08,x+.08)
 }
 for(const [x,X,z,Z,n,m] of skylights)for(let i=0;i<n;i++)for(let j=0;j<m;j++){
  const u=x+(X-x)*(i+.41)/n,v=z+(Z-z)*(j+.54)/m,y=Y[0]+sheer(u);
  check(1,[u,y,v],y+2.52,y+3.51)
 }
 return shellOpenings.length
}
const through=verifyGlass();
// Walk the new aisles with the actual collision code. Verify both mirror-image
// cabins and make sure the washstands and café tables stop the visitor.
function walkLine(d,points){
 const [[x,z]]=points;
 let p=startAt({x,z,d});
 for(const [u,v] of points){
  p=moveBy(p,u-p.x,v-p.z);
  if(p.d!==d||p.r||Math.hypot(p.x-u,p.z-v)>.001)throw Error('Blocked at '+[d,u,v]+' near '+[p.x,p.z]);
 }
 return p;
}
for(const s of [-1,1]){
 const p=walkLine(3,[[101.65,5.25],[101.65,8.5],[102.38,8.5],[102.38,9.3],[101.7,9.3],[101.7,8.5]].map(([x,z])=>[x,z*s]));
 if(moveBy(p,-1.2,0).x<100.95)throw Error('Walked into the washstand');
 walkLine(1,[[189.79,5.68*s],[194.45,5.68*s],[196.81,5.68*s],[196.81,6.27*s],[198.42,6.27*s]]);
}
walkLine(2,[[167.56,-7.59],[167.56,-9.6],[185.08,-9.6],[185.08,-7.59]]);
walkLine(2,[[165.29,-10.43],[166.76,-10.43],[166.76,-9.66],[186.39,-9.66],[186.39,-10.24],[187.44,-10.24]]);
const tableEdge=moveBy(startAt({x:167.475,z:-9.75,d:2}),0,-2.36);
if(tableEdge.z< -11.02)throw Error('Walked into a window table');
// From the bridge to both lookouts, wheelhouse side doors and the boat deck.
for(const s of signs){
 if(!blocked(0,58.72,5.16*s))throw Error('Missing pelorus stand');
 if(!blocked(0,59.7,10.97*s))throw Error('Walked into the binocular box');
 const cabin=walkLine(0,[[60.89,1.31],[60.628,1.31],[60.628,12.58*s]]);
 if(moveBy(cabin,0,3*s).z*s>helm.outboard-.304||moveBy(cabin,-3,0).x<helm.cab+.2||
    moveBy(cabin,3,0).x>helm.aft-.2)throw Error('Escaped a wing cab');
 walkLine(0,[[60.628,12.58*s],[60.628,5.82*s],[63.42,5.82*s],[63.42,1.55*s],[64.103,1.55*s],[64.103,0]]);
 walkLine(0,[[60.628,5.82*s],[60.628,9.34*s],[61.94,9.34*s],[61.94,9.101*s],[75,9.101*s]]);
 const p=moveBy(startAt({x:60.39,z:s*8,d:0}),-4,0);
 if(p.x<58.7||!Number.isFinite(p.x))throw Error('Went through a wing bulwark');
}
if(!blocked(0,61.35,0))throw Error('Door cut through central wheelhouse window');
console.log('Bridge checks passed for glazing, wing routes, guard walls, wheelhouse and cranes');
// Take the port passage all the way from the bridge to the wireless desk.
const wireless=walkLine(0,[[60.628,5.82],[66,5.82],[66,5.89],[76.1,5.89],[76.1,5.74],
 [83.22,5.74],[83.22,0],[81.48,0],[80.016,.724]]);
if(label(wireless)!=='Radiohuone')throw Error('Missing wireless office');
for(const [id,z,name] of [[41,3.615,'Lähetinhuone'],[42,-2.837,'Sähköttäjien hytti']]){
 const sideRoom=walkLine(0,[[80.016,.724],[81.48,.724],[81.48,z],[pins[id].x,z]]);
 if(label(sideRoom)!==name||label(startAt(pins[id]))!==name)throw Error('Incorrect side room '+id);
 walkLine(0,[[pins[id].x,z],[81.48,z],[81.48,0],[83.22,0]]);
}
for(const [x,z] of [[78.24,-.58],[79.045,.187],[77.97,3.54],[78.32,-3.95],[78.24,-2.17]])
 if(!blocked(0,x,z))throw Error('Missing radio equipment collision '+x+' / '+z);
console.log('Wireless office, both doorways and port passage are open');
// Both lanes beside the A-deck bronze must be open. One may cross
// between lanes on the landing, never through the centre post or handrail.
const stair=flights.find(r=>r.centreRail);
if(!stair || stair.d!==0 || !blocked(1,stair.x1+.119,0))throw Error('Missing central newel');
for(let sign of [-1,1]){
 const base=startAt({x:stair.x1+.85,z:0,d:1});
 if(moveBy(base,-2,0).x<stair.x1+.5)throw Error('Walked through the bronze');
 const lane=moveBy(base,0,.78*sign);
 const halfway=moveBy(lane,-2.36,0);
 if(halfway.r!==stair||moveBy(halfway,0,-1.56*sign).z*sign<.28)throw Error('Crossed central handrail');
 const landing=moveBy(halfway,-2.4,0);
 const across=moveBy(landing,0,-1.56*sign);
 const back=moveBy(across,4.76,0);
 if(back.r||back.d!==1||Math.hypot(back.x-base.x,back.z+.78*sign)>.001)throw Error('Blocked at landing');
}
// A visitor arriving from the deck map can walk straight to the clock.
{
 const start=pins[6],dir=start.ang*pi/180;
 let visitor=startAt(start);
 for(let i=0;i<60;i++)visitor=moveBy(visitor,.108*C(dir),.108*S(dir));
 if(visitor.r!==stair||visitor.d!==0||visitor.x>=stair.x+stair.landing)throw Error('Obstructed approach to the clock');
 visitor=moveBy(visitor,0,-2.36-visitor.z);
 visitor=moveBy(visitor,6,0);
 if(visitor.d!==0||visitor.r||visitor.x<stair.x1+.8)throw Error('Obstructed exit to boat deck');
}
let graph=[];
for(let d=0;d<9;d++){
 const n=4,W=270*n,H=30*n,grid=new Int32Array(W*H),q=new Int32Array(W*H);
 let count=0;
 const index=(x,z)=>Math.round(n*x)+(Math.round(n*z)+H/2)*W;
 for(let j=0;j<H;j++)for(let i=0;i<W;i++){
  const x=i/n,z=(j-H/2)/n;
  if(!bounds(d,x)||Math.abs(z)>safeBeam(d,x)-.305||d===3&&(x<fore+.19||x>259.68))grid[i+j*W]=-1;
 }
 function bar(a,b,z,Z){
  for(let j=Math.ceil(z*n)+H/2;j<=Z*n+H/2;j++)for(let i=Math.ceil(a*n);i<=b*n;i++)grid[i+j*W]=-1;
 }
 for(let [a,b,z,Z] of coll[d])bar(a-.206,b+.206,z-.206,Z+.206);
 for(let [a,b,z,Z] of holes[d])bar(a,b,z,Z);
 for(let r of flights)if(r.d+1===d)bar(r.x,r.x1,-r.w,r.w);
 for(let r of ramps)if(r.d+r.skip===d)bar(Math.min(r.low,r.high),Math.max(r.low,r.high),r.z-r.w,r.z+r.w);
 let locs=pins.map((k,i)=>({...k,i})).filter(t=>t.d===d);
 flights.forEach((r,i)=>{
  if(r.d===d||r.d+1===d)locs.push({x:r.x1+.85,z:r.d===d?2.45:r.centreRail?.78:0,i:'G'+i})
 });
 ramps.forEach((r,i)=>{
  let s=Math.sign(r.high-r.low);
  if(r.d===d||r.d+r.skip===d)locs.push({x:r.d===d?r.high+s*.48:r.low-s*.48,z:r.z,i:'R'+i})
 });
 let groups={};
 for(let {i,x,z} of locs){
  let c=index(x,z);
  if(grid[c]===0){
   let head=0,end=1;q[0]=c;grid[c]=++count;
   while(head<end){
    let p=q[head++];
    for(let j of [p-1,p+1,p-W,p+W]){
     if(grid[j]===0){grid[j]=count;q[end++]=j}
    }
   }
  }
  if(grid[c]===-1)throw Error('Blocked point '+i+' on deck '+d);
  (groups[grid[c]]??=[]).push(i);
 }
 graph.push(...Object.values(groups))
}
// Count the main-pass submissions. This deliberately does not estimate fps.
const views=[];
for(const aspect of [1.95,393/852]){
 let total=0,peak=0;
 for(let i=-1;i<pins.length;i++){
  walking=i>=0;
  if(walking){
   const h=pins[i];player=startAt(h);yaw=h.ang*pi/180;pitch=h.up*pi/180
  }
  cam=camera(aspect);
  const scene=packs.filter(p=>visible(p,0));
  const n=scene.reduce((a,p)=>a+p.count/3,0);
  if(!Number.isInteger(n)||n<=0||n>numTriangles)throw Error('Invalid render batch count at '+i);
  if(walking&&!scene.some(p=>p.d===player.d))throw Error('Active deck culled at '+i);
  total+=n;peak=Math.max(peak,n)
 }
 views.push({aspect,mean:Math.round(total/(pins.length+1)),peak})
}
// Analytic projection check for mouse wheel, pinch and free two-finger movement.
walking=false;
view={getBoundingClientRect:()=>({left:20,top:15,width:900,height:460})};
zoom=1;panX=panY=0;angle=0;elev=.08;
changeZoom(4,290,245,350,236);
let projected=camera(900/460).offset;
if(Math.abs((-.4*zoom-projected[0])-(330/450-1))>1e-6 ||
   Math.abs(-projected[1]-(1-221/230))>1e-6)throw Error('Incorrect pinch anchor');
changeZoom(100,470,245);
if(zoom!==22)throw Error('Zoom limit');
walking=true;
if(camera(900/460).offset.some(x=>x!==0))throw Error('Pan leaked into walk mode');
walking=false;changeZoom(1/zoom);
if(panX||panY||zoom!==1)throw Error('Failed to reset orbit');
;({graph,views,through})
`,{requestAnimationFrame:()=>0},{timeout:30000});
const found=new Set([0]);
let last=0;
while(found.size>last){
 last=found.size;
 for(let g of graph)if(g.some(x=>found.has(x)))for(let x of g)found.add(x)
}
for(let i=0;i<36;i++)assert(found.has(i),'No continuous route from the boat deck to point '+i);
for(let i of [39,40,41,42])assert(found.has(i),'No continuous route from the boat deck to point '+i);
for(let i=36;i<39;i++)assert(!found.has(i),'Machinery space is separated by bulkheads');
console.log('Clear glass and solid collision at',through,'hull openings, clear bridge screens and skylights.');
console.log('Connected boat deck to all 39 other stops by walking.');

console.log('Verified rails at open deck edges and stairwells, B deck gaps, and finite mesh data.');
for(const v of views)console.log('Main pass at aspect',v.aspect.toFixed(3),'mean triangles',v.mean,'peak',v.peak);
