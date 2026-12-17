// Portal connectivity sampled at 25 cm. The Chrome test independently walks the stairs.
import fs from 'node:fs';
import {runInNewContext} from 'node:vm';
import assert from 'node:assert/strict';
const html=fs.readFileSync('index.html','utf8');
const code=html.split('<script>').pop().split('</script>')[0];
const graph=runInNewContext(code+`
build();
let graph=[];
for(let d=0;d<9;d++){
 const n=4,W=270*n,H=30*n,grid=new Int32Array(W*H),q=new Int32Array(W*H);
 let count=0;
 const index=(x,z)=>Math.round(n*x)+(Math.round(n*z)+H/2)*W;
 for(let j=0;j<H;j++)for(let i=0;i<W;i++){
  const x=i/n,z=(j-H/2)/n;
  if(!bounds(d,x)||Math.abs(z)>widthAt(d,x)-.305||d===3&&(x<fore+.19||x>259.68))grid[i+j*W]=-1;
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
  if(r.d===d||r.d+1===d)locs.push({x:r.x1+.85,z:r.d===d?2.45:0,i:'G'+i})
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
graph
`,{requestAnimationFrame:()=>0},{timeout:30000});
const found=new Set([0]);
let last=0;
while(found.size>last){
 last=found.size;
 for(let g of graph)if(g.some(x=>found.has(x)))for(let x of g)found.add(x)
}
for(let i=0;i<36;i++)assert(found.has(i),'No continuous route from the boat deck to point '+i);
for(let i=36;i<39;i++)assert(!found.has(i),'Machinery space is separated by bulkheads');
console.log('Connected boat deck to all 35 other passenger stops via the stairs.');

