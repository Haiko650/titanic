'use strict';
const fs=require('node:fs'),path=require('node:path');
const assert=require('node:assert/strict');
const root=path.resolve(__dirname,'..');
const read=f=>fs.readFileSync(path.join(root,'BuildData',f));
const r=JSON.parse(read('Report.json'));
assert.equal(Number(read('Count.txt')),r.chunks.length);
assert.equal(r.stops.length,43);
assert.deepEqual(r.callNotes,[[0,3,0],[4,7,0],[10,13,1],[14,17,1],[18,19,1],[22,25,2],[26,27,2],[28,31,2],[32,35,2]]);
assert.equal(r.stops[2].name,'Radiohuone');
assert.equal(r.stops[41].name,'Lähetinhuone');
assert.equal(r.stops[42].name,'Sähköttäjien hytti');
assert.equal(r.stops[39].name,'Ruorihuone');
assert.equal(r.stops[40].name,'Siltasiipi · paapuuri');
assert.equal(r.full+r.dropped,1252552);
assert.equal(r.guards,224);
assert.equal(r.obstacles,2792);
assert(r.apertures>=1200&&r.paired>=290);
assert.deepEqual([...new Set(r.chunks.filter(c=>c[1]===6).map(c=>c[0]))].sort(),[0,1,2,3,4,5,6]);
assert.equal(r.bridge.windows,9);
assert.equal(r.bridge.houseWindows,5);
assert.equal(r.bridge.orders.length,5);
assert.equal(r.cranes.length,4);
assert(r.bridge.outboard>13.5);
assert(r.lite<r.full*.67);
assert.equal(r.chunks.filter(c=>c[1]===4||c[1]===5).length,2);
let count=0,files=0;
for(let i=0;i<r.chunks.length;i++)for(let lod=0;lod<2;lod++){
    const c=r.chunks[i],tri=c[9+lod];
    if(!tri)continue;
    const raw=read('S'+i+'_'+lod+'.mesh');
    assert.equal(raw.toString('ascii',0,4),'RMS2');
    assert.equal(raw.readUInt32LE(4),tri);
    assert.equal(raw.length,tri*192+8);
    let alpha=false,solid=false;
    const v=new Float32Array(raw.buffer,raw.byteOffset+8,tri*48);
    for(let k=0;k<v.length;k+=16) {
        for(let l=k;l<k+16;l++)if(!Number.isFinite(v[l]))throw Error('Nonfinite coordinate '+i);
        const len=v[k+3]**2+v[k+4]**2+v[k+5]**2;
        if(Math.abs(len-1.)>.005)throw Error('Nonunit normal '+i+' '+k+' '+len);
        const m=v[k+11];
        if(!Number.isInteger(m)||m<0||m>90||m!==v[k-k%48+11])throw Error('Bad material code '+i);
        if((m===70)!==(c[1]===6))throw Error('Mixed glass and solid materials');
        if([13,39,43].includes(m)&&!v[k+15])throw Error('Missing openwork cutout');
        if(v[k+15])alpha=true;else solid=true;
        const x=v[k]*.01,y=v[k+2]*.01,z=v[k+1]*.01;
        if(x<c[3]-.001||x>c[6]+.001||y<c[4]-.001||y>c[7]+.001||z<c[5]-.001||z>c[8]+.001)
            throw Error('Bounds mismatch '+i);
    }
    assert.equal(+alpha,c[11]);assert.equal(+solid,c[12]);
    files++;count+=tri;
}
for(const f of ['Atlas','Noise','Steel','Wood']){
    const b=read(f+'.bgra'),w=b.readUInt32LE(0),h=b.readUInt32LE(4);
    assert.equal(b.length,w*h*4+8);
    assert(w<=2048&&h<=2048&&w>=256&&h>=256);
}
console.log(files,'mesh files checked,',count,'triangles in source levels, 4 material maps');
console.log(r.full,'high and',r.lite,'low triangles on ship excluding sky and water');
