import sys; sys.path.insert(0,'/tmp/fit'); from lib import *
F='Gen_FloorsWallsAndCeilings.'
def grade(x,mean,std,lo=.3,hi=3):
    x=x.astype(np.float32); o=np.empty_like(x)
    for c in range(3): s=x[...,c].std(); o[...,c]=(x[...,c]-x[...,c].mean())*np.clip(std[c]/max(s,.5),lo,hi)+mean[c]
    return np.maximum(o,0)
def rel(x,s): l=lum(x.astype(np.float32))+4; return l/blur(l,s)
def normal(h,k):     # a height picture to a normal map as the game has them (blue, the green one down)
    gx=(np.roll(h,-1,1)-np.roll(h,1,1))*k; gy=(np.roll(h,-1,0)-np.roll(h,1,0))*k; n=1/np.sqrt(gx*gx+gy*gy+1); return np.dstack([(-gx*n*.5+.5)*255,(-gy*n*.5+.5)*255,(n*.5+.5)*255])
def boards(sheet,want):   # the boards of a floor picture: where the dark gaps between them are
    l=lum(sheet.astype(np.float32)).mean(0); d=l-blur(l[None],40)[0]; g=[i for i in range(4,len(l)-4) if d[i]==d[max(0,i-22):i+23].min() and d[i]<-3]; return g
def wood(W,H,cuts,tones,sheet,gaps,seed,arch=(),contrast=.5,gap=.75):   # boards side by side: grain from the sheet's own boards, colors by hand
    r=np.random.default_rng(seed); o=np.zeros((H,W,3),np.float32); hgt=np.ones((H,W),np.float32); sp=[(a+7,b-7) for a,b in zip(gaps[:-1],gaps[1:]) if b-a>60]
    for i in range(len(cuts)-1):
        x0,x1=int(round(cuts[i]*W)),int(round(cuts[i+1]*W)); w=x1-x0; a,b=sp[int(r.integers(len(sp)))]; s=sheet[:,a:b].astype(np.float32); s=np.roll(s,int(r.integers(s.shape[0])),0)
        if r.random()<.5: s=s[:,::-1]
        if w<=s.shape[1]: q=int(r.integers(s.shape[1]-w+1)); s=s[:,q:q+w]
        else: s=np.hstack([s,s[:,::-1]]*((w//s.shape[1])+1))[:,:w]
        s=np.vstack([s,s[::-1]])[:H] if H>s.shape[0] else s[:H]
        g=np.clip(rel(s,30),.55,1.6)*.8+np.clip(rel(s,6),.7,1.4)*.2; Y,X=np.mgrid[0:H,0:w].astype(np.float32)
        t=np.array(tones[i],np.float32); v=noise(w*4,H,2,seed*31+i,4)[:,:w]; col=t[None,None]*(1+(v[...,None]-.5)*np.array([.10,.13,.17]))
        if i in arch:   # the pointed arches a trunk shows when it is cut flat
            cx=w*(.42+.16*r.random()); y0=H*(.25+.3*r.random()); wob=noise(w*3,H,3,seed*7+i,4)[:,:w]-.5; ph=(Y-y0)/H*9-((X-cx)/w*2)**2*3.4*(1+.6*wob)+wob*1.6; rings=.5+.5*np.sin(ph*6.283*1.15); k=np.exp(-((Y-y0)/H*3.2)**2); g=g*(1+(rings**2-.4)*.16*k)
        c=col*(1+(g-1)*contrast*2)[...,None]; e=np.minimum(X,w-1-X); c*=(1-gap*np.exp(-(e/1.6)**2)*.55-.10*np.exp(-(e/9)**2))[...,None]; o[:,x0:x1]=c; hgt[:,x0:x1]=g*.35+np.clip(e/4,0,1)
    return o,hgt
def fibers(w,h,seed,wide=1.):      # the grain of planed wood: long thin hairs, about 1
    o=np.zeros((h,w),np.float32)
    for k,(n,a,q) in enumerate(((26,.012,.30),(70,.016,.30),(190,.028,.26),(420,.05,.22))): o+=(noise(w,h,max(2,n*wide),seed+k*7,2,.5,a)-.5)*q
    return 1+o*1.25
def veneer(W,H,cuts,tones,seed,arch=(),grain=1.,edge=.5):      # light boards side by side
    r=np.random.default_rng(seed); o=np.zeros((H,W,3),np.float32); hgt=np.ones((H,W),np.float32)
    for i in range(len(cuts)-1):
        x0,x1=int(round(cuts[i]*W)),int(round(cuts[i+1]*W)); w=x1-x0; Y,X=np.mgrid[0:H,0:w].astype(np.float32); big=1024
        f=fibers(big,H,seed*13+i*101)[:,:w]; bend=(noise(big,H,2,seed*17+i,3,asp=.6)[:,:w]-.5); q=np.arange(w)[None]+bend*w*.5; f=cv2.remap(np.hstack([f,f[:,::-1]]),np.clip(np.abs(q),0,2*w-1).astype(np.float32),Y,cv2.INTER_CUBIC)
        fl=noise(big,H,6,seed*23+i,4,asp=.35)[:,:w]; c=np.array(tones[i],np.float32)[None,None]*(1+(fl[...,None]-.5)*np.array([.10,.15,.20])); g=1+(f-1)*grain
        if i in arch:
            cx=w*(.40+.2*r.random()); y0=H*(.2+.35*r.random()); wob=bend; u=(X-cx)/w*2; ph=(Y-y0)/H*17-u*u*4.2*(1+.8*wob)+wob*2.4; k=np.exp(-(np.maximum(0,(y0-Y))/H*7)**2)*np.exp(-(np.maximum(0,(Y-y0))/H*2.6)**2); ring=(.5+.5*np.sin(ph*6.283))**3; g=g*(1-.17*(ring-.25)*k)
        e=np.minimum(X,w-1-X); g=g*(1-edge*.55*np.exp(-(e/1.3)**2)-.07*np.exp(-(e/8)**2)); o[:,x0:x1]=c*g[...,None]; hgt[:,x0:x1]=g*.5+np.clip(e/3,0,1)*.6
    return o,hgt
def shelves():
    cuts=[0,.121,.246,.352,.497,.622,.741,.878,1]; tones=[(156,121,101),(146,103,74),(151,117,79),(157,121,99),(138,96,74),(143,98,75),(153,117,86),(166,133,112)]
    o,h=veneer(1024,2048,cuts,tones,11,arch=(2,3,6),grain=.75); cab=src('Gen_Office.CabinetWood_Diffuse',1024,1024)[570:1000,380:1010,:3]; t=np.clip(rel(cab,8),.8,1.2); t=np.hstack([t,t[:,::-1]]); t=np.vstack([t,t[::-1],t,t[::-1],t]); o*=(1+(t[:2048,:1024]-1)*.8)[...,None]
    d=noise(1024,2048,5,5,5); fade=noise(1024,2048,2,6,3); o*=(1-.13*smooth(.62,.95,d))[...,None]*(1+(fade[...,None]-.5)*np.array([.14,.17,.20])); w=smooth(.93,.99,noise(1024,2048,120,8,3,asp=.12)); o*=(1-.22*w)[...,None]; o=o*np.array([143,106,78])/o.reshape(-1,3).mean(0); save('shelves',o)
    save('shelves_s',grade(np.repeat(lum(o)[...,None],3,2),(142,106,78),(17,17,17))); save('shelves_n',normal(blur(h,.8),1.5))
def chewed():      # narrow strips of old wood, worn and splintered along the grain. All rims fit
    n=2048; r=np.random.default_rng(4); w=r.uniform(.8,1.25,14); cuts=np.concatenate([[0],np.cumsum(w)/w.sum()]); s=src(F+'floor_walnut_diffuse',2048,2048)[...,:3].astype(np.float32); det=np.clip(rel(blur(s,.7),14),.6,1.5); det=det/cv2.blur(det,(61,1)); det=np.roll(det,37,1); f=fibers(n,n,71); st=noise(n,n,75,4,4,asp=.045); st2=noise(n,n,34,41,4,asp=.06); v=noise(n,n,9,9,5,asp=.10)
    c=np.zeros((n,n,3),np.float32); hg=np.ones((n,n),np.float32); X=np.arange(n)
    for i in range(14):
        a,b=int(cuts[i]*n),int(cuts[i+1]*n); t=np.array([(81,54,30),(74,49,28),(88,58,31),(78,53,31)][int(r.integers(4))],np.float32)*r.uniform(.90,1.10); c[:,a:b]=t; e=np.minimum(X[a:b]-a,b-1-X[a:b]).astype(np.float32); wob=(noise(n,n,40,50+i,3,asp=.1)[:,a:b]-.5)*7; ee=np.maximum(0,e[None]+wob); k=1-.42*np.exp(-(ee/3.2)**2)-.12*np.exp(-(ee/14)**2); hg[:,a:b]=np.clip(ee/7,0,1); c[:,a:b]*=k[...,None]
    g=(1+(f-1)*1.0)*(1+(det-1)*.45); c*=g[...,None]*(1+(v[...,None]-.5)*np.array([.24,.21,.14])); hi=smooth(.84,.97,st)*smooth(.3,.8,v)*.9+smooth(.93,.99,st2)*.55; lo=smooth(.10,.02,st)*.6; c*=(1+hi[...,None]*np.array([.62,.46,.22]))*(1-lo[...,None]*.35); gr=smooth(.7,.95,noise(n,n,7,13,5,asp=.3)); c*=(1+gr[...,None]*np.array([-.16,-.07,.02])); c=c*np.array([81,54,30])/c.reshape(-1,3).mean(0); save('chewed',c)
    save('chewed_n',normal(blur(hg*1.6+f*1.2+det*.4+hi*.35-lo*.5,.9),2.6)); save('chewed_s',grade(np.repeat(lum(c)[...,None],3,2),(39,39,38),(20,20,20)))
def cracks(n,seeds,wide,seed):   # cracks that run over the rims and go on at the other side
    r=np.random.default_rng(seed); m=np.zeros((n,n),np.float32)
    def run(x,y,a,l,w,depth):
        p=[(x,y)]; a0=a
        for i in range(int(l/11)):
            a0=a0*.995+r.normal(0,.035); a=a0+r.normal(0,.42)+(.7*r.choice([-1,1]) if r.random()<.12 else 0); x+=11*np.cos(a); y+=11*np.sin(a); p.append((x,y))
            if depth<2 and r.random()<.022: run(x,y,a0+r.choice([-1,1])*r.uniform(.6,1.2),l*r.uniform(.08,.28),w*.55,depth+1)
        for i in range(len(p)-1):
            t=i/len(p); ww=max(1,w*(1-.8*t)*r.uniform(.35,1.35))
            for dx in(-n,0,n):
                for dy in(-n,0,n): cv2.line(m,(int((p[i][0]%n+dx)*16),int((p[i][1]%n+dy)*16)),(int((p[i][0]%n+dx+p[i+1][0]-p[i][0])*16),int((p[i][1]%n+dy+p[i+1][1]-p[i][1])*16)),1.,int(round(ww)),cv2.LINE_AA,4)
    for x,y,a,l in seeds: run(x*n,y*n,a,l*n,wide,0)
    return m
def ceilingb():
    n=2048; a=src('ABY_GilLab.ABY_concrete_01_D',2048,2048)[...,:3].astype(np.float32); b=src(F+'concrete_03_Diffuse',2048,2048)[...,:3].astype(np.float32)
    ra=np.clip(rel(a,50),.6,1.5); rb=np.clip(rel(b,20),.7,1.35)
    def tileable(x):   # its rims fit
        y=np.roll(x,(n//2,n//2),(0,1)); t=np.abs(np.arange(n)-n/2)/(n/2); w=smooth(.70,.97,np.maximum(t[None],t[:,None])); return x*(1-w)+y*w
    ra,rb=tileable(ra),tileable(rb); v=noise(n,n,4,21,6); w=noise(n,n,11,22,5); k=noise(n,n,60,23,3)
    m=cracks(n,[(.20,0,1.85,.95),(.98,.36,2.5,.62),(.33,.55,.15,.72),(.0,.84,.4,.3),(.24,.57,1.6,.5)],7,6); soft=blur(m,1.1); deep=blur(m,7)
    g=(1+(ra-1)*.95)*(1+(rb-1)*.55)*(1.10-.34*smooth(.42,.86,v))*(1.06-.20*smooth(.60,.92,w))*(1-.18*smooth(.9,1,k)); g=g*(1-.80*np.clip(soft*1.25,0,1))*(1-.35*np.clip(deep*2,0,1))*(1+.30*np.clip(np.roll(soft,(-4,-4),(0,1))-soft,0,1))
    c=np.array([66,62,52],np.float32)*g[...,None]; brown=smooth(.55,.9,noise(n,n,6,24,5))[...,None]; c*=(1+brown*np.array([.07,.0,-.05])); c=c*np.array([66,62,52])/c.reshape(-1,3).mean(0); save('ceilingb',c); save('ceilingb_s',grade(np.repeat(lum(c)[...,None],3,2),(65,62,51),(18,18,16)))
    h=blur(ra*rb,1.)*1.3-np.clip(soft*1.3,0,1)*2.2-deep*1.2; save('ceilingb_n',normal(h,2.0))
if __name__=='__main__':
    for k in sys.argv[1:]: globals()[k](); print(k,flush=True)
