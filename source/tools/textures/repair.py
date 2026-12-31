# The hard line across the arm of the splicer in the evening dress (four dresses: BJ_Diffuse, BJ_Diffuse_A, _B, _C and the maps
# of her light rim, BJ_Rim ...). Her upper arm and her forearm are two pieces of one picture, and just above the elbow, where they
# meet, the colors and above all the light at the edge of the arm changed at a stroke, in 2010 as in the Remaster.
#
#   field   what to add on both sides so that the pieces meet in the middle, fading out over a hand's breadth. It works on the body,
#           not on the picture: posmap says where on the body each point of the picture is
#   fray    the burn on her arm ends in tongues, not in a straight line
#   enc     packs the changed blocks (DXT). All others stay as the game has them
#   main    writes repairs.fix: for each picture its size, a checksum, and the changed blocks. original.cpp lays them over the
#           game's own picture while it is read
#
# In: body.npz (pos, uv, ix: the body's points and triangles), and the pictures as the game keeps them (all sizes, one after the other),
# <name>.big for the large ones and <name>.small for those from 64 points down.
import sys,struct,zlib,numpy as np,cv2
from fdx import dxfast      # unpacks DXT1 and DXT5
def edges(l,uveps=1e-3):
    ix=l['ix'].reshape(-1,3).astype(int); P=np.round(l['pos'],3); U=l['uv']; key={}
    ids={}; pid=np.array([ids.setdefault(tuple(p),len(ids)) for p in P])
    for t,(a,b,c) in enumerate(ix):
        for x,y,z in((a,b,c),(b,c,a),(c,a,b)):
            i,j=pid[x],pid[y]
            if i==j: continue
            k=(i,j) if i<j else (j,i); xx,yy=(x,y) if i<j else (y,x); key.setdefault(k,[]).append((xx,yy,z,t))
    out=[]
    for k,v in key.items():
        if len(v)==2:
            (a,b,c,_),(d,e,g,_)=v
            if np.hypot(*(U[a]-U[d]))>uveps or np.hypot(*(U[b]-U[e]))>uveps: out.append((a,b,c,d,e,g))
    return out,pid
def samp(T,uv):
    n=len(uv); k=(n+999)//1000; q=np.zeros((k*1000,2)); q[:n]=uv; h,w=T.shape[:2]; x=(q[:,0]%1)*w-.5; y=(q[:,1]%1)*h-.5; return cv2.remap(T.astype(np.float32,copy=False),x.astype(np.float32).reshape(k,1000),y.astype(np.float32).reshape(k,1000),cv2.INTER_LINEAR,borderMode=cv2.BORDER_WRAP).reshape(k*1000,-1)[:n]
def posmap(l,n):
    # for each point of an n x n picture: where on the body it is, and which piece of the picture it belongs to
    ix=l['ix'].reshape(-1,3).astype(int); U=l['uv']; P=l['pos'].astype(np.float32); par=list(range(l['n']))
    def fi(x):
        while par[x]!=x: par[x]=par[par[x]]; x=par[x]
        return x
    for a,b,c in ix:
        ra,rb,rc=fi(a),fi(b),fi(c); par[rb]=ra; par[fi(rc)]=ra
    # vertices with the same place in both
    seen={}
    for v in range(l['n']):
        k=(tuple(np.round(P[v],3)),tuple(np.round(U[v],4))); 
        if k in seen: par[fi(v)]=fi(seen[k])
        else: seen[k]=v
    X=np.full((n,n,3),np.nan,np.float32); I=np.full((n,n),-1,np.int32)
    for t in ix:
        u=U[t]*n-.5; x0,x1=int(np.floor(u[:,0].min()))-2,int(np.ceil(u[:,0].max()))+2; y0,y1=int(np.floor(u[:,1].min()))-2,int(np.ceil(u[:,1].max()))+2; x0,y0=max(x0,0),max(y0,0); x1,y1=min(x1,n-1),min(y1,n-1)
        if x0>x1 or y0>y1: continue
        d=(u[1,1]-u[2,1])*(u[0,0]-u[2,0])+(u[2,0]-u[1,0])*(u[0,1]-u[2,1])
        if abs(d)<1e-9: continue
        gx,gy=np.meshgrid(np.arange(x0,x1+1),np.arange(y0,y1+1)); w0=((u[1,1]-u[2,1])*(gx-u[2,0])+(u[2,0]-u[1,0])*(gy-u[2,1]))/d; w1=((u[2,1]-u[0,1])*(gx-u[2,0])+(u[0,0]-u[2,0])*(gy-u[2,1]))/d; w2=1-w0-w1
        inn=(w0>=0)&(w1>=0)&(w2>=0); e=1.5/np.sqrt(abs(d)); near=(w0>=-e)&(w1>=-e)&(w2>=-e)&~inn       # a little over the rim, for the filtering
        q=(w0[...,None]*P[t[0]]+w1[...,None]*P[t[1]]+w2[...,None]*P[t[2]]).astype(np.float32); sx=X[y0:y1+1,x0:x1+1]; si=I[y0:y1+1,x0:x1+1]; m=inn|(near&(si<0)); sx[m]=q[m]; si[m]=fi(t[0])
    return X,I,fi
def field(l,T,pick,R,sig,depth):
    # what to add to each point so that both sides of the picked borders meet; T float n x n x 3. A border can lie between two pieces, or a piece can be wound around (an arm) and meet itself
    n=T.shape[0]; X,I,fi=posmap(l,n); E,_=edges(l); P=l['pos']; U=l['uv']; S=[]
    ts=np.linspace(.05,.95,9)[:,None]
    for a,b,c,d,e,g in E:
        if not pick((P[a]+P[b])/2): continue
        def side(a,b,c):
            q=U[a]*(1-ts)+U[b]*ts; t=(U[b]-U[a])*n; v=(U[c]-U[a])*n; t/=max(np.linalg.norm(t),1e-9); v=v-t*(v@t); L=np.linalg.norm(v); v/=max(L,1e-9); return np.mean([samp(T,q+v*k/n) for k in np.linspace(depth[0],min(depth[1],L*.9),4)],0),q
        (A,qa),(B_,qb)=side(a,b,c),side(d,e,g); p=P[a]*(1-ts)+P[b]*ts; w=np.linalg.norm(P[a]-P[b])
        for j in range(len(ts)): S.append((p[j],fi(a),fi(d),B_[j]-A[j],w,qa[j],qb[j]))
    F=np.zeros((n,n,3),np.float32)
    if not S: return F,I
    pt=np.array([s[0] for s in S],np.float32); ia=np.array([s[1] for s in S]); ib=np.array([s[2] for s in S]); D=np.array([s[3] for s in S],np.float32); W=np.array([s[4] for s in S],np.float32); QA=np.array([s[5] for s in S],np.float32); QB=np.array([s[6] for s in S],np.float32); print('   ',len(S)//9,'borders, mean step',np.abs(D).mean(0).round(1),'most',np.abs(D).max().round())
    for piece in set(ia)|set(ib):
        k=(ia==piece)|(ib==piece); s1=np.where(ia==piece,1,-1)[k]; both=((ia==piece)&(ib==piece))[k]; ys,xs=np.where(I==piece); q=X[ys,xs]; lo,hi=pt[k].min(0)-R,pt[k].max(0)+R; m=((q>lo)&(q<hi)).all(1); ys,xs,q=ys[m],xs[m],q[m]; uv=np.stack([(xs+.5)/n,(ys+.5)/n],1).astype(np.float32); qa,qb,Dk,Wk,pk_=QA[k],QB[k],D[k],W[k],pt[k]
        for i in range(0,len(q),8000):
            d2=((q[i:i+8000,None]-pk_[None])**2).sum(2); dm=np.sqrt(d2.min(1)); w=np.exp(-(d2-d2.min(1)[:,None])/(2*sig*sig))*Wk
            u=uv[i:i+8000,None]; s=np.where(both[None],np.where(((u-qa[None])**2).sum(2)<((u-qb[None])**2).sum(2),1,-1),s1[None])
            c=((w*s)[...,None]*Dk[None]).sum(1)/w.sum(1)[:,None]; f=np.clip(1-dm/R,0,1); f=f*f*(3-2*f); F[ys[i:i+8000],xs[i:i+8000]]=c*.5*f[:,None]
    return F,I
Y0,X0=1380,820
def edge(T):
    g=cv2.GaussianBlur(T[...,1],(0,0),4); e=np.zeros(600,np.float32)
    for y in range(600): r=g[Y0+y,X0+150:X0+225]; e[y]=150+np.argmax(np.gradient(r))
    s=e[195:362].copy(); f=np.polyfit(np.arange(195,362),s,3); e=np.polyval(f,np.arange(600)); return e
def noise(h,w,cells,seed):
    r=np.random.RandomState(seed); o=np.zeros((h,w),np.float32); a=1.; t=0
    for c in cells: o+=a*cv2.resize(r.rand(int(h/c)+3,int(w/c)+3).astype(np.float32),(w,h),interpolation=cv2.INTER_CUBIC); t+=a; a*=.6
    o/=t; return (o-o.mean())/o.std()
def fray(T,k,seed):       # the burn ends in tongues instead of in a line. k: how many points of the large picture one of this is
    h,w=600//k,300//k; O=T.copy(); y=np.arange(h)[:,None]*k; xe=(np.interp(y[:,0],np.arange(600),XE)/k)[:,None]; x=np.arange(w)[None].astype(np.float32); d=x-xe; S=T[Y0//k:Y0//k+h,X0//k:X0//k+w].astype(np.float32); yy=np.repeat(np.arange(h)[:,None],w,1).astype(np.float32)
    mir=cv2.remap(S,(2*xe-x).astype(np.float32).clip(0,(228//k)),yy,cv2.INTER_LINEAR); B=np.where(d[...,None]<0,S,mir); P=np.where(d[...,None]>=0,S,mir)
    n=noise(h,w,(46/k,20/k,9/k),seed); t=np.clip((d*k+62+n*17)/(62+48),0,1); m=1-t*t*(3-2*t); win=np.clip((y-172)/34,0,1)*np.clip((392-y)/34,0,1); win=win*win*(3-2*win); 
    new=B*m[...,None]+P*(1-m[...,None]); wide=np.clip(1-(np.abs(d)*k-66)/16,0,1)*win; out=S+(new-S)*wide[...,None]; O=O.astype(np.float32); O[Y0//k:Y0//k+h,X0//k:X0//k+w]=out; return O
def enc(b):      # blocks n x 16 x 3 float -> 8 bytes each, always with four colors
    n=len(b); mean=b.mean(1); d=b-mean[:,None]; cov=np.einsum('nik,nil->nkl',d,d); w,v=np.linalg.eigh(cov); ax=v[:,:,2]; t=np.einsum('nik,nk->ni',d,ax); e0=mean+ax*t.max(1)[:,None]; e1=mean+ax*t.min(1)[:,None]
    q=lambda c:np.stack([np.clip(c[:,0]*31/255+.5,0,31).astype(np.int64),np.clip(c[:,1]*63/255+.5,0,63).astype(np.int64),np.clip(c[:,2]*31/255+.5,0,31).astype(np.int64)],1); ex=lambda c:np.stack([c[:,0]*255//31,c[:,1]*255//63,c[:,2]*255//31],1).astype(np.float64)
    best=np.full(n,1e18); B0=np.zeros((n,3),np.int64); B1=B0.copy(); BI=np.zeros((n,16),np.int64); W=np.array([[1,0],[0,1],[2/3,1/3],[1/3,2/3]])
    for it in range(6):
        c0,c1=q(e0),q(e1); a,c=ex(c0),ex(c1); P=W[:,0][None,:,None]*a[:,None]+W[:,1][None,:,None]*c[:,None]; D=((b[:,:,None]-P[:,None])**2*np.array([.9,1.2,.9])).sum(3); I=D.argmin(2); err=np.take_along_axis(D,I[...,None],2).sum((1,2)); m=err<best; best[m]=err[m]; B0[m]=c0[m]; B1[m]=c1[m]; BI[m]=I[m]
        w0=W[I,0]; w1=W[I,1]; aa=(w0*w0).sum(1); bb=(w1*w1).sum(1); ab=(w0*w1).sum(1); ax_=(w0[...,None]*b).sum(1); bx=(w1[...,None]*b).sum(1); det=aa*bb-ab*ab; ok=abs(det)>1e-6; dd=np.where(ok,det,1)[:,None]; e0=np.where(ok[:,None],(ax_*bb[:,None]-bx*ab[:,None])/dd,e0).clip(0,255); e1=np.where(ok[:,None],(bx*aa[:,None]-ax_*ab[:,None])/dd,e1).clip(0,255)
    v0=(B0[:,0]<<11)|(B0[:,1]<<5)|B0[:,2]; v1=(B1[:,0]<<11)|(B1[:,1]<<5)|B1[:,2]; sw=v0<v1; v0,v1=np.where(sw,v1,v0),np.where(sw,v0,v1); BI=np.where(sw[:,None],np.array([1,0,3,2])[BI],BI); eq=v0==v1; BI[eq]=0; one=eq&(v1>0); v1=np.where(one,v1-1,v1); v0=np.where(eq&~one,1,v0); BI=np.where((eq&~one)[:,None],1,BI)
    bits=(BI<<(np.arange(16)*2)).sum(1); out=np.zeros((n,8),np.uint8); out[:,0]=v0&255; out[:,1]=v0>>8; out[:,2]=v1&255; out[:,3]=v1>>8
    for i in range(4): out[:,4+i]=(bits>>(8*i))&255
    return out,np.sqrt(best/48)
def outward(F,I,n,far):      # the points next to a piece go with it
    m=(I<0).astype(np.uint8); d,lab=cv2.distanceTransformWithLabels(m,cv2.DIST_L2,5,labelType=cv2.DIST_LABEL_PIXEL); ys,xs=np.where(m==0); lut=np.zeros((lab.max()+1,2),int); lut[lab[ys,xs]]=np.stack([ys,xs],1); s=lut[lab]; G=F.copy(); q=(m==1)&(d<far); G[q]=F[s[q][:,0],s[q][:,1]]; return G
ring=lambda m:m[1]<-17 and 117<m[2]<126
left=lambda m:m[1]>14 and m[0]<12 and 95<m[2]<126
under=lambda m:m[1]<-17 and 101<m[2]<=117
def main():
    global XE; z=np.load('body.npz'); l=dict(pos=z['pos'],uv=z['uv'],ix=z['ix'],n=len(z['pos'])); rd=lambda n:open(n,'rb').read(); recs=[]
    XE=edge(dxfast(rd('BJ_Diffuse.big'),2048,2048,True).astype(np.float32))
    for base,n,five,form in(('BJ_Diffuse',2048,True,8),('BJ_Rim',1024,False,3)):
        _,I,_=posmap(l,n); k=2048//n; bs=16 if five else 8; deep=(3/k,14/k+.5)
        for v in('','_A','_B','_C'):
            raw,small=rd(base+v+'.big'),rd(base+v+'.small'); T=dxfast(raw,n,n,five).astype(np.float32); N=fray(T,k,5) if v!='_B' else T
            for where,far in((ring,11.),(left,7.),(under,6.)): N=N+field(l,N,where,far,1.6,deep)[0]
            F=outward(np.clip(N,0,255)-T,I,n,26//k); runs=[]; at=0; w=n; level=0; every=raw+small
            while w>=4 and at+(w//4)**2*bs<=len(every):
                ln=(w//4)**2*bs; src=every[at:at+ln]; D=dxfast(src,w,w,five).astype(np.float32); f=F if w==n else cv2.resize(F,(w,w),interpolation=cv2.INTER_AREA); cut=lambda q:q.reshape(w//4,4,w//4,4,3).transpose(0,2,1,3,4).reshape(-1,16,3); idx=np.where(np.abs(cut(f)).max((1,2))>.9)[0]
                if len(idx):
                    a=np.frombuffer(src,'u1').reshape(-1,bs).copy(); a[idx,bs-8:]=enc(cut(np.clip(D+f,0,255))[idx].astype(np.float64))[0]; i=0
                    while i<len(idx):
                        j=i
                        while j+1<len(idx) and idx[j+1]==idx[j]+1: j+=1
                        runs.append((level,int(idx[i])*bs,a[idx[i]:idx[j]+1].tobytes())); i=j+1
                at+=ln; w//=2; level+=1
            recs.append(('BJ_Shader.'+base+v,n,form,len(raw),zlib.crc32(raw),len(small),zlib.crc32(small),runs))
    o=b'BSF1'+struct.pack('<I',len(recs))
    for nm,n,form,big,c1,sm,c2,runs in recs: o+=struct.pack('<64s8I',nm.encode(),n,n,form,big,c1,sm,c2,len(runs))+b''.join(struct.pack('<III',*(r[0],r[1],len(r[2])))+r[2] for r in runs)
    open('repairs.fix','wb').write(o)
if __name__=='__main__': main()
