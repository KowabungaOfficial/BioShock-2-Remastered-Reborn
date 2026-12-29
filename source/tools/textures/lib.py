import numpy as np, cv2, subprocess, os, re
S='/tmp/fit/src/'; os.makedirs(S,exist_ok=True)
SIZES={}
def src(name,w,h,form=3):
    p=S+name.lower()+'.raw'
    if not os.path.exists(p):
        r=subprocess.run(['/tmp/pt/dump',name,str(w),str(h),str(form),p],capture_output=True,text=True)
        assert os.path.exists(p),(name,r.stdout,r.stderr)
    d=np.fromfile(p,np.uint8); h2=np.frombuffer(d[:8].tobytes(),np.int32); return d[8:].reshape(h2[1],h2[0],4)
def uvmap(k):
    d=open('/tmp/fit/%s.uv'%k,'rb').read(); N=int.from_bytes(d[:4],'little'); a=np.frombuffer(d,np.float32,N*N*3,4).reshape(N,N,3); f=np.frombuffer(d,np.uint8,N*N,4+N*N*12).reshape(N,N); return a,f
def lay(img,uv):   # sampled with care for shrinking: 2x2 points a texel
    h,w=img.shape[:2]; u=(uv[...,0]*w-.5).astype(np.float32); v=(uv[...,1]*h-.5).astype(np.float32); return cv2.remap(img,u,v,cv2.INTER_CUBIC,borderMode=cv2.BORDER_WRAP)
import sys
def save(k,rgb,a=None):   # float or uint8 rgb(a) -> raw as the packer reads it
    o=np.clip(rgb,0,255).astype(np.uint8); 
    if o.shape[2]==3: o=np.dstack([o,np.full(o.shape[:2],255,np.uint8) if a is None else np.clip(a,0,255).astype(np.uint8)])
    os.makedirs('/tmp/new',exist_ok=True)
    with open('/tmp/new/%s.raw'%k,'wb') as f: f.write(np.int32([o.shape[1],o.shape[0]]).tobytes()); f.write(o.tobytes())
def raw(p):
    d=np.fromfile(p,np.uint8); n=np.frombuffer(d[:8].tobytes(),np.int32); return d[8:].reshape(n[1],n[0],4)
def blur(x,s): return cv2.GaussianBlur(x,(0,0),s)
def lum(x): return x[...,0]*.3+x[...,1]*.59+x[...,2]*.11
def fine(x,s,lo=.6,hi=1.5):     # the fine grain of a picture, as a factor
    l=lum(x.astype(np.float32))+6; return np.clip(l/blur(l,s),lo,hi)
def size(x,n,m=None): m=m or n; return cv2.resize(x,(n,m),interpolation=cv2.INTER_AREA if n<x.shape[1] else cv2.INTER_CUBIC)
def smooth(a,b,x): t=np.clip((x-a)/(b-a),0,1); return t*t*(3-2*t)
def noise(w,h,n,seed,oct=6,gain=.55,asp=1.):     # clouds by chance, 0 to 1, about even; they fit together at the rims
    r=np.random.default_rng(seed); o=np.zeros((h,w),np.float32); a=1;
    for i in range(oct):
        nx=max(1,int(n*2**i)); ny=max(1,int(n*2**i*h/w*asp)); 
        if nx>w or ny>h: break
        g=r.random((ny,nx)).astype(np.float32); g=np.pad(g,2,mode='wrap'); X=(np.arange(w)+.5)/w*nx+1.5; Y=(np.arange(h)+.5)/h*ny+1.5; mx,my=np.meshgrid(X.astype(np.float32),Y.astype(np.float32)); o+=a*cv2.remap(g,mx,my,cv2.INTER_CUBIC); a*=gain
    s=np.sort(o[::7,::7].ravel()); return (np.searchsorted(s,o)/len(s)).astype(np.float32)
def fillup(x,m):       # what nothing covers gets the color of what is next to it
    x=x.astype(np.float32); w=m.astype(np.float32); L=[(x*w[...,None],w)]
    while min(L[-1][1].shape)>1: a,b=L[-1]; h,v=a.shape[0]//2,a.shape[1]//2; L.append((cv2.resize(a,(v,h),interpolation=cv2.INTER_AREA),cv2.resize(b,(v,h),interpolation=cv2.INTER_AREA)))
    c=L[-1][0]/max(1e-6,L[-1][1].max())
    for a,b in L[-2::-1]:
        u=cv2.resize(c.reshape(c.shape[0],c.shape[1],3) if c.ndim==3 else c,(a.shape[1],a.shape[0]),interpolation=cv2.INTER_LINEAR).reshape(a.shape); t=np.clip(b*4,0,1)[...,None]; c=np.where(b[...,None]>1e-4,a/np.maximum(b,1e-4)[...,None],0)*t+u*(1-t)
    return c
def see(name,rows,w=640):
    import math
    H=[]
    for r in rows:
        ims=[]
        for im in r:
            im=np.clip(im[...,:3],0,255).astype(np.uint8); s=w/im.shape[1]; ims.append(cv2.resize(im,(w,int(im.shape[0]*s)),interpolation=cv2.INTER_AREA if s<1 else cv2.INTER_NEAREST))
        h=max(i.shape[0] for i in ims); ims=[np.pad(i,((0,h-i.shape[0]+4),(0,4),(0,0))) for i in ims]; H.append(np.hstack(ims))
    W=max(i.shape[1] for i in H); H=[np.pad(i,((0,0),(0,W-i.shape[1]),(0,0))) for i in H]; cv2.imwrite(name,np.vstack(H)[...,::-1],[cv2.IMWRITE_JPEG_QUALITY,90])
def crisp(b,T,up,amp=.8,seed=0,top=None):   # b: float rgb, soft because its source had 'up' times fewer points; T: a sharp material (rgb) of the Remaster's. The new picture gets grain that is finer than what the source could hold, as strong as the source's own finest grain is at each place
    n=b.shape[0]; s=max(.6,up*.55); L=lum(b); m=blur(b,s*1.6); d=L-lum(m); sd=np.sqrt(blur(d*d,s*4)+.2)
    t=lum(T.astype(np.float32)); r=np.random.default_rng(seed); y,x=r.integers(0,T.shape[0]),r.integers(0,T.shape[1]); t=np.tile(np.hstack([np.vstack([t,t[::-1]]),np.vstack([t,t[::-1]])[:,::-1]]),(1+n//T.shape[0]//2+1,1+n//T.shape[1]//2+1)); t=t[y:y+n,x:x+n] if t.shape[0]>=y+n and t.shape[1]>=x+n else t[:n,:n]
    h=t-blur(t,s); h=h/np.sqrt(blur(h*h,s*10)+1e-3); h=np.clip(h,-2.6,2.6)
    # which color the light and dark grains have there
    C=[]; vv=blur(d*d,s*6)+1.
    for k in range(3): C.append(blur((b[...,k]-m[...,k])*d,s*6)/vv)
    C=np.clip(np.dstack(C),0,2.2); o=b+C*(h*sd*amp)[...,None]
    return np.maximum(o,0)
