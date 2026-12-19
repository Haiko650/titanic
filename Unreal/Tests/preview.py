"""Inspect the actual mesh buffers and HLSL using SPIRV-Cross + EGL.
No Unreal runtime, UI, device texture compression or GPU performance claims.
"""
from pathlib import Path
import math, json, struct, os, subprocess, sys
import moderngl as gl
import numpy as np
from PIL import Image
from bridge_views import marks, order

root=Path(__file__).resolve().parents[1]
src=root/'BuildData'
out=src/'preview'
out.mkdir(exist_ok=True)
W,H=int(os.getenv("WIDTH",1080)),int(os.getenv("HEIGHT",564))
# Render six matched camera directions for the phone viewer. These are true
# 90-degree views of the same native input meshes, not reprojected stills.
cube="--cube" in sys.argv
if cube:
    sys.argv.remove("--cube")
    W=H=int(os.getenv("FACE",1024))
    if W & (W-1) or W<256:
        raise ValueError("use a power-of-two face")
info=json.loads((src/'Report.json').read_text())
ctx=gl.create_standalone_context(backend='egl')
# Apply multisampling offline, where it adds no cost to the phone's viewer.
# Keep the same centre of projection on adjacent faces of the cube.
samples=4 if ctx.max_samples>=4 else 0
resolved=ctx.simple_framebuffer((W,H),components=4)
fbo=ctx.simple_framebuffer((W,H),components=4,samples=samples) if samples else resolved
fbo.use()
ctx.enable(gl.DEPTH_TEST)
tex=[]
for name in ['Atlas','Wood','Steel','Noise']:
    a=(src/(name+'.bgra')).read_bytes()
    size=struct.unpack('<II',a[:8])
    array=np.frombuffer(a[8:],np.uint8).reshape(-1,4)[:,[2,1,0,3]]
    t=ctx.texture(size,4,array.tobytes());t.build_mipmaps();t.anisotropy=4
    t.use(len(tex));tex.append(t)

vs="""#version 330
in vec3 position,normal;
in vec2 a,b,c,d,e;
uniform vec3 eye,front,rightv,up;
uniform vec2 lens;
uniform float timeOfDay,reduced;
out vec2 Tex0,Tex1,Tex2,Tex3,Tex4;
out vec3 ToEye,FacingNormal;
out float Dusk,Clock,Economy;
void main(){
    vec3 dp=position*.01-eye;
    float z=dot(dp,front), n=.04;
    gl_Position=vec4(vec2(dot(dp,rightv),dot(dp,up))*lens,z+2.*n*(z-11000.)/(11000.-n),z);
    ToEye=-dp;FacingNormal=normal;
    Tex0=a;Tex1=b;Tex2=c;Tex3=d;Tex4=e;
    Dusk=timeOfDay;Clock=6.;Economy=reduced;
}
"""
def compile_shader(name):
    source=subprocess.check_output(['spirv-cross',str(src/(name+'.spv')),'--version','330'],text=True)
    source=source.replace('void main()', 'void shade()')
    source+="""
void main(){
    shade();
    if(abs(Tex2.y-70.)>.25 && _entryPointOutput.w<.405)discard;
    _entryPointOutput.rgb=pow(_entryPointOutput.rgb,vec3(1./2.2));
}
"""
    program=ctx.program(vertex_shader=vs,fragment_shader=source)
    for i,k in enumerate(['Atlas','Wood','Steel','NoiseTex']):
        uniform='SPIRV_Cross_Combined'+k+k+'Sampler'
        if uniform in program:program[uniform].value=i
    return program

surface=compile_shader('Surface')
ocean=compile_shader('Ocean')
extra=''.join(f"{n} {p['d']} {p['x']} {p['z']}\n" for n,p in marks.items())
selection=np.loadtxt(subprocess.check_output([str(src/'selection')],input=extra,text=True).splitlines(),dtype=int)
elevations=[17.6784,14.7828,12.0396,9.2964,6.096,3.3528,.762,-1.6764,-8.8]
def render(label, face=None):
    evening='e' in label
    lean='l' in label
    i=int(label.replace('l','').replace('e',''))
    if i==-1:
        if face is not None:raise ValueError("use a stationary camera for cube capture")
        azi,pitch=-55,-5
    else:
        p=marks[i] if i<0 else info['stops'][i]
        x=p['x'];y=p['z']
        z=elevations[p['d']]+1.623+3.21*(max(0.,66-x)/66)**2+1.38*(max(0.,x-199)/70)**2
        eye=np.array([x,y,p.get('height',z)])
        azi,pitch=p['ang'],p['up']
    if face is not None:
        azi,pitch=[(0,0),(90,0),(180,0),(270,0),(0,90),(0,-90)][face]
    radians=math.radians
    a,b=radians(azi),radians(pitch)
    f=np.array([math.cos(a)*math.cos(b),math.sin(a)*math.cos(b),math.sin(b)])
    r=np.array([-math.sin(a),math.cos(a),0])
    u=np.cross(f,r)
    ratio=W/H
    if i==-2:
        tx=max(.269*ratio,.493)
    elif i==-1:
        mid=268.986*.5
        for _ in range(10):mid=268.986*.5-mid*(268.986-mid)*f[0]/253.
        eye=np.array([mid,0,15.9])-253*f
        tx=.12
        for x,width in [(0,.05),(12,3.4),(55,12.4),(76,13.85),(120,14.097),(191,13.92),(221,12.12),(255,7.9),(268.986,.08)]:
            for y in [-width,width]:
                for z in [0,46 if 55<=x<=221 else 17]:
                    dp=np.array([x,y,z])-eye
                    tx=max(tx,abs(r@dp)/(.88*(f@dp)),abs(u@dp)*ratio/(.65*(f@dp)))
    else:
        tx=ratio*math.tan(.5*max(1.077,min(1.57,1.695-.34*ratio)))
    if face is not None:tx=1.
    for prog in [surface,ocean]:
        prog['eye'].value=tuple(eye);prog['front'].value=tuple(f)
        prog['rightv'].value=tuple(r);prog['up'].value=tuple(u)
        prog['lens'].value=(1./tx,ratio/tx);prog['timeOfDay'].value=float(evening);prog['reduced'].value=float(lean)
    fbo.clear(.02,.04,.06,1)
    visible=[(j,lod) for n,l,j,lod in selection if n==i and l==int(lean)]
    def order_key(item):
        c=info['chunks'][item[0]]
        if c[1]!=6:return (0,0.)
        centre=(np.array(c[3:6])+c[6:9])*.5
        return (1,-float(centre[[0,2,1]]@f))
    for j,lod in sorted(visible,key=order_key):
        zone=info['chunks'][j][1]
        if zone==6:
            ctx.enable(gl.BLEND)
            ctx.blend_func=gl.SRC_ALPHA,gl.ONE_MINUS_SRC_ALPHA
            fbo.depth_mask=False
        prog=ocean if zone in (4,5) else surface
        data=np.fromfile(src/f'S{j}_{lod}.mesh',dtype='<f4',offset=8).reshape(-1,16)
        data[:,6:]=data[:,6:].astype(np.float16)
        buf=ctx.buffer(data.tobytes())
        layout=[(buf,'3f 3f 2f 2f 2f 2f 2f','position','normal','a','b','c','d','e')]
        va=ctx.vertex_array(prog,layout,skip_errors=True)
        va.render(mode=gl.TRIANGLES);va.release();buf.release()
    fbo.depth_mask=True
    ctx.disable(gl.BLEND)
    if samples:ctx.copy_framebuffer(resolved,fbo)
    result=Image.frombytes("RGB",(W,H),resolved.read(components=3)).transpose(Image.Transpose.FLIP_TOP_BOTTOM)
    if face is None:
        result.save(out/(label+'.jpg'),quality=87)
    else:
        result.save(out/f'{label}_{face}.webp',quality=84,method=4)

for label in sys.argv[1:] or (list(map(str,order)) if cube else ['-1','-2','1','40','39','2','41','42','0','6','11','15','20','e6']):
    if cube:
        for period in ('','e'):
            for face in range(6):
                render(period+label,face)
    else:
        render(label)
    print(label,flush=True)
