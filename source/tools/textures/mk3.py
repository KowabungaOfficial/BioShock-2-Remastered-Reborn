import sys; sys.path.insert(0,'/tmp/fit'); from lib import *; from mk2 import grade,rel,normal,fibers,veneer,cracks,F
rt=src('EDU_blockout.Rust_Tile',1024,1024)[...,:3]; rusty=src('WEL_main.rusty_color',1024,1024)[...,:3]; dirt=src('EDN_Fabric_Materials.EDN_Dirt_Overlay',2048,2048)[...,:3]
def tile(x,n,m=None,y0=0,x0=0):
    m=m or n; t=np.vstack([np.hstack([x,x[:,::-1]]),np.hstack([x[::-1],x[::-1,::-1]])]); t=np.tile(t,(n//t.shape[0]+2,m//t.shape[1]+2)+(1,)*(x.ndim-2)); return t[y0:y0+n,x0:x0+m]
def edgy(x,up,rounds=4):      # drawn shapes at more points: the steps between the colors stay steps, and are not smeared
    x=cv2.resize(x.astype(np.float32),None,fx=up,fy=up,interpolation=cv2.INTER_LANCZOS4); k=np.ones((3,3),np.uint8)
    for i in range(rounds*up//2):
        l=lum(blur(x,up*.35)); q=cv2.Laplacian(l,cv2.CV_32F); d=cv2.dilate(x,k); e=cv2.erode(x,k); t=np.clip(np.abs(q)*.8,0,.7)[...,None]; x=x*(1-t)+np.where(q[...,None]<0,d,e)*t
    return np.clip(x,0,255)
def el(r): return cv2.getStructuringElement(cv2.MORPH_ELLIPSE,(2*r+1,2*r+1))
def furniture(k,name,seed,paint,flake,brass,soft=0):      # painted metal that flakes, off the picture of its shine: what does not shine is rust, what shines yellow is brass
    s=src(name,512,512)[...,:3]; u=edgy(s,2,2) if not soft else blur(cv2.resize(s.astype(np.float32),(1024,1024),interpolation=cv2.INTER_CUBIC).clip(0,255),.7); L=lum(u); n=1024; B=cv2.morphologyEx(L,cv2.MORPH_CLOSE,el(17)); B=blur(np.minimum(B,cv2.morphologyEx(B,cv2.MORPH_OPEN,el(5))),1.2); ye=smooth(.42,.62,blur((u[...,0]-u[...,2])/(u.max(2)+6),1.5))*smooth(20,34,blur(B,2))
    nz=noise(n,n,150,seed,3); dk=np.clip(rel(tile(dirt,n),9),.75,1.3); rf=tile(rt,n).astype(np.float32); rr=np.clip(rel(rf,24),.6,1.5); q=L/np.maximum(B,6); fl=smooth(.47-soft*.12,.37-soft*.12,q+(nz-.5)*.12)*smooth(14,24,B)*(1-.45*soft); fl=np.minimum(fl,blur(cv2.dilate(cv2.morphologyEx(fl,cv2.MORPH_OPEN,el(2)),el(3)),.6))
    lit=np.clip(B/52,0,1.25)**1.05; gray=np.array(paint,np.float32)*(lit*np.clip(q,.30,1.6)**.50*(1+(dk-1)*.22))[...,None]; bra=np.array(brass,np.float32)*(np.clip(q,.4,1.5)**.7*(1+(dk-1)*.35))[...,None]; c=gray*(1-ye[...,None])+bra*ye[...,None]
    ochre=np.array(flake,np.float32)*(rr*np.clip(.62+.9*q,.5,1.15))[...,None]; brown=np.array([104,76,36],np.float32)*(rr*np.clip(.62+.9*q,.5,1.15))[...,None]; ru=ochre*(1-ye[...,None])+brown*ye[...,None]
    rim=np.clip(fl-cv2.erode(fl,el(1)),0,1); sh=np.clip(np.roll(fl,(2,1),(0,1))-fl,0,1); c=c*(1-fl[...,None])+ru*fl[...,None]; c*=(1-.35*rim*fl)[...,None]; c*=(1+.10*sh)[...,None]; w=noise(n,n,4,seed+1,5); c*=(1-.10*smooth(.5,.9,w))[...,None]*(1+(w[...,None]-.5)*np.array([.02,0,-.06])); return c
def cabinet(): save('cabinet',furniture('cabinet','GUL_Furniture.Cabinet_Spec',5,(150,148,147),(108,90,54),(150,130,76),.5))
def shelf():      # smooth paint with few chips, and handles of dark brass on the drawers
    c=furniture('shelf','GUL_Furniture.shelf_spec',8,(152,150,149),(104,88,56),(156,130,66),1.)
    h=np.zeros((1024,1024),np.float32)
    for x0,x1 in ((680,750),(803,873),(924,994)): cv2.rectangle(h,(x0+6,612),(x1-6,619),1,-1); cv2.circle(h,(x0+6,615),6,1,-1); cv2.circle(h,(x1-6,615),6,1,-1)
    h=blur(h,1.1)[...,None]; l=lum(c)[...,None]; save('shelf',(c*(1-h)+h*l*np.array([.56,.50,.33]))*.95)
def bench():
    s=src('GTO_decor.bench_specular',1024,1024)[...,:3].astype(np.float32); L=lum(s); O=cv2.morphologyEx(L,cv2.MORPH_OPEN,el(6)); O=blur(O,2.); Lc=np.minimum(L,O*1.22+6)+np.clip(L-(O*1.22+6),0,90)*.34
    teal=smooth(6,30,blur(s[...,2]-s[...,0],1.2)); sat=(s.max(2)-s.min(2))/(s.max(2)+10); scuff=smooth(.50,.30,blur(sat,1.2))*(1-teal)*smooth(16,30,blur(O,3)); scuff=blur(smooth(.35,.65,scuff),.7)
    wood=np.array([106,58,24],np.float32)*(np.clip(Lc/84,0,1.5)**.85)[...,None]; te=np.array([27,82,94],np.float32)*(np.clip(Lc/92,0,1.75)**.80)[...,None]; gr=np.array([72,68,54],np.float32)*(np.clip(Lc/50,.3,1.5)**.7)[...,None]
    c=wood*(1-teal[...,None])+te*teal[...,None]; c=c*(1-.88*scuff[...,None])+gr*.88*scuff[...,None]; w=noise(1024,1024,5,3,5); c*=(1-.16*smooth(.55,.95,w))[...,None]; f=fibers(1024,1024,31); c*=(1+(f-1)*.20*(1-teal))[...,None]; c=c*np.array([50,35,21])/c.reshape(-1,3).mean(0); save('bench',c)
def frame():      # the frame of the big signs: copper with a green film in its joints, off the picture of its shine
    s=src('GUL_Signs.Frame_spec',256,256)[...,:3]; u=edgy(edgy(s,2,3),2,3); n=1024; L=lum(u); bg=smooth(34,16,L); t=smooth(150,250,L); d=smooth(150,80,L); r1=np.clip(rel(tile(rt,n),40),.55,1.5); r2=np.clip(rel(tile(dirt,n),30),.7,1.35)
    v=noise(n,n,5,2,6); w=noise(n,n,16,3,5); base=np.array([150,93,64],np.float32); hi=np.array([182,160,140],np.float32); c=base*(1-t[...,None])+hi*t[...,None]; c=c*(1-.55*d[...,None]); c*=(1+(r1-1)*.34)[...,None]*(1+(r2-1)*.30)[...,None]*(1+(v[...,None]-.5)*np.array([.20,.18,.15]))
    l2=cv2.morphologyEx(L,cv2.MORPH_BLACKHAT,el(7)); joint=blur(smooth(12,60,l2),3.5); pat=np.clip(joint*.9+smooth(.66,.95,w)*.42+smooth(.8,1,v)*.3,0,1)*(1-bg); c=c*(1-.52*pat[...,None])+np.array([118,124,98],np.float32)*(.70+.5*(L/255))[...,None]*.52*pat[...,None]; dk=smooth(.965,1,noise(n,n,70,9,4)); c*=(1-.30*dk)[...,None]; c=c*(1-bg[...,None]); save('frame',c)
def suitcase():
    s=src('Gen_Decor.suitcase_diffuse',2048,2048)[...,:3].astype(np.float32); L=lum(s); big=blur(L,70); warm=(s[...,0]-s[...,2])/(L+8); trim=smooth(.92,1.15,blur(warm,1.5))*smooth(118,96,blur(L,2)); met=smooth(.16,.05,blur(np.abs(warm),2)); fine_=np.clip(L/(blur(L,14)+3),.45,1.6); wide=np.clip(blur(L,14)/(big+3),.5,1.35)
    g=136*fine_*wide**.9; g=g*(1-trim)+92*fine_*wide*trim; g=g*(1-met)+(L*1.05)*met; n=2048; X=np.arange(n); weave=1+.045*np.sin(X/3*np.pi)[None]*np.sin(X/3*np.pi)[:,None]+(noise(n,n,700,5,1)-.5)*.10; g=g*(1+(weave-1)*(1-trim)*(1-met)); g*=1-.12*smooth(.6,.95,noise(n,n,5,6,5)); save('suitcase',np.repeat(g[...,None],3,2))
def pillar():
    n=2048; a=src('GEN_FloorsWallsCeilings.concrete_03_RW_Diffuse',2048,2048)[...,:3]; b=src('ABY_GilLab.ABY_concrete_01_D',2048,2048)[...,:3]; g=(1+(np.clip(rel(a,70),.6,1.5)-1)*.8)*(1+(np.clip(rel(b,16),.6,1.4)-1)*.7); v=noise(n,n,4,3,6); w=noise(n,n,8,4,7,.62); k=smooth(.80,.88,w)*.9; pits=smooth(.93,.985,noise(n,n,120,8,3))
    c=np.array([84,63,53],np.float32)*(g*(1-.45*pits))[...,None]*(1+(v[...,None]-.5)*np.array([.20,.25,.30])); hole=np.array([40,29,34],np.float32)*np.clip(rel(tile(rusty,n),12),.4,1.8)[...,None]; edge=np.clip(blur(k,5)-k,0,1); c=c*(1-.45*edge[...,None])*(1-k[...,None])+hole*k[...,None]; save('pillar',c*np.array([74,55,47])/c.reshape(-1,3).mean(0))
def door():
    s=src(*DOOR)[...,:3].astype(np.float32); n=2048; s=size(s,n) if s.shape[0]!=n else s; L=lum(s); gap=((blur(L,1.2)<30)|(blur(L,1.2)/(blur(L,24)+3)<.74)).astype(np.uint8); num,lab,st,_=cv2.connectedComponentsWithStats((1-gap).astype(np.uint8),connectivity=4); r=np.random.default_rng(12); tone=r.choice([.74,.84,.95,1.04,1.12,1.18],num).astype(np.float32); hue=r.normal(0,.011,(num,3)).astype(np.float32); big=st[:,4]>400; tone[~big]=1; bg=blur(L,3)<20; q=fillup(np.dstack([tone[lab],hue[lab][...,0],hue[lab][...,2]]),(gap==0)&big[lab]); T=blur(q[...,0],1.); HU=np.dstack([q[...,1],q[...,1]*0,q[...,2]])
    det=np.clip(L/(blur(L,20)+4),.45,1.12); a=np.clip(rel(tile(dirt,n),45),.55,1.5); b=np.clip(rel(tile(src(F+'concrete_03_Diffuse',2048,2048)[...,:3],n),14),.7,1.35); f=fibers(n,n,5); v=noise(n,n,7,31,6); sp=smooth(.86,.98,noise(n,n,64,32,4))*smooth(.45,.8,noise(n,n,8,33,4)); wh=smooth(.86,.99,noise(n,n,30,34,4))
    c=np.array([112,104,97],np.float32)*(T*det**.8*(1+(a-1)*.60)*(1+(b-1)*.5)*(1+(f-1)*.35)*(1.10-.26*smooth(.35,.9,v)))[...,None]*(1+HU); c*=(1-.55*sp)[...,None]; c=c*(1-.18*wh[...,None])+np.array([168,163,158])*.18*wh[...,None]; c=fillup(c,~cv2.dilate(bg.astype(np.uint8),el(2)).astype(bool)); save('door',c)
def lamp():      # hammered metal with a crust, and glass that is green with dirt
    s=src('GEN_LightFixtures.LightWall_diffuse',2048,2048)[...,:3].astype(np.float32); n=2048; L=lum(s); O=cv2.morphologyEx(L,cv2.MORPH_CLOSE,el(5)); glass=blur(smooth(150,185,cv2.morphologyEx(L,cv2.MORPH_OPEN,el(9))),2.); gap=smooth(26,12,blur(L,2)); d=src('GEN_LightFixtures.Light_ceiling_dirty_d',1024,1024)[...,:3]; cr=d[640:1000,30:560].astype(np.float32); g=lum(cr); g=np.clip(g/(blur(g,26)+4),.35,2.4); g=np.clip(tile(g,n),0,3)
    g2=noise(n,n,190,3,3); sp=.55*g+.45*(.45+1.1*g2**1.6*1.6); shape=np.clip(L/(blur(L,60)+6),.35,1.6); v=noise(n,n,6,7,5); c=np.array([108,84,62],np.float32)*(shape**.9*sp**.72)[...,None]*(1+(v[...,None]-.5)*np.array([.25,.30,.40])); hi=smooth(1.35,1.9,sp); c=c*(1+hi[...,None]*np.array([.10,.10,.08]))
    gl=np.array([52,55,41],np.float32)*(shape**.7*(.55*g+.45*(.4+1.2*g2**2*1.7)))[...,None]; c=c*(1-glass[...,None])+gl*glass[...,None]; c=fillup(c,~cv2.dilate((gap>.5).astype(np.uint8),el(3)).astype(bool)); save('lamp',c)
def piston():      # old brass, brushed and stained
    n=1024; f=fibers(n,n,9).T; st=noise(n,n,18,4,5,asp=8).astype(np.float32); st2=noise(n,n,5,14,5,asp=6); t=np.clip(rel(tile(rusty,n),18),.65,1.5); c=np.array([124,101,57],np.float32)*(1+(f-1)*.55)[...,None]*(1+(t-1)[...,None]*.30)*(1+(st[...,None]-.5)*np.array([.26,.29,.40])); dk=smooth(.60,1,st2)[...,None]; c=c*(1-dk*np.array([.26,.33,.40])); X=np.arange(n)/n
    for a,w,k in((.165,.020,.55),(.985,.012,.5)): c*=(1-k*np.exp(-((X-a)/w)**2))[None,:,None]
    c*=(1-.4*np.exp(-((np.arange(n)/n-.595)/.006)**2))[:,None,None]; save('piston',c*np.array([112,91,51])/c.reshape(-1,3).mean(0))
def shelving():
    s=src('Rec_Stores.sf_shelving02',2048,2048)[...,:3].astype(np.float32); L=lum(s); gap=smooth(16,5,blur(L,2)); r=np.clip(L/(blur(L,45)+3),.45,1.7); hue=s/(lum(s)[...,None]+4); hue=blur(hue,3); w=noise(2048,2048,5,4,6)
    for k,m,sd in(('shelving',(70,42,15),1.),('shelving_low',(68,39,13),.9),('shelving_old',(68,41,15),1.15)):
        c=np.array(m,np.float32)*(r**(.95*sd))[...,None]*(1+(w[...,None]-.5)*np.array([.18,.22,.22])); c=c*(1-gap[...,None])+np.array(m)*.45*gap[...,None]; save(k,c)
DOOR=('Gen_Doors.Med_Door_new_diffuse',2048,2048)
def match(k):      # the colors on the whole as they were in 2010: three numbers
    y=raw('/tmp/pt/out/%s.raw'%k)[...,:3].astype(np.float32); a=raw('/tmp/new/%s.raw'%k); m=a[...,:3].astype(np.float32); uv,f=uvmap(k); fy=cv2.resize((f==2).astype(np.uint8),(y.shape[1],y.shape[0]),interpolation=cv2.INTER_NEAREST)>0; fm=cv2.resize((f==2).astype(np.uint8),(m.shape[1],m.shape[0]),interpolation=cv2.INTER_NEAREST)>0
    t=y[fy].mean(0); h=m[fm].mean(0); g=np.clip(t/h,.6,1.6); save(k,m*g,a[...,3]); print('   ',k,'from',h.round(),'to',t.round(),'spread',m[fm].std(0).round(),'was',y[fy].std(0).round())
def vending():
    a=raw('/tmp/rem3/vending.raw'); c=a[...,:3].astype(np.float32); n=c.shape[0]; v=noise(n,n,5,61,6); st=noise(n,n,60,62,5,asp=.10); red=smooth(.45,.9,v)[...,None]; l=lum(c); prot=np.zeros((n,n),np.float32); 
    for x0,y0,x1,y1 in((.655,.41,.835,.645),(.905,.03,.975,.31),(.465,.045,.635,.215)): prot[int(y0*n):int(y1*n),int(x0*n):int(x1*n)]=1
    prot=blur(prot,3)[...,None]; o=c*(1+red*np.array([.12,-.07,-.12]))*(1-.16*smooth(.6,.95,st))[...,None]; gray=smooth(.55,.15,v)[...,None]; o=o*(1-gray*.45)+(lum(o)[...,None]*np.array([1.02,1.,.96]))*gray*.45; save('vending',o*(1-prot)+c*prot,a[...,3])
def gurney():      # the Remaster has this one still. It gets sharper grain, nothing else
    s=src('ABY_GilLab.ABY_gurney_Dirty_diffuse',1024,1024)[...,:3].astype(np.float32); save('gurney',np.clip(s*(1+(np.clip(rel(tile(rusty,1024),5),.8,1.25)-1)[...,None]*.35),0,255))
if __name__=='__main__':
    import time
    for k in sys.argv[1:]: t=time.time(); globals()[k](); print(k,'%.1f s'%(time.time()-t),flush=True)
