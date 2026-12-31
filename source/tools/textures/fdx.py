# unpacks DXT1 and DXT5 pictures
import numpy as np
def dxfast(b,w,h,five,alpha=False):
    bw,bh=(w+3)//4,(h+3)//4; s=16 if five else 8; a=np.frombuffer(b[:bw*bh*s],'u1').reshape(bw*bh,s); c=a[:,8:] if five else a
    q=c[:,:4].copy().view('<u2').astype(np.int32); c0,c1=q[:,0],q[:,1]
    ex=lambda v:np.stack([((v>>11)&31)*255//31,((v>>5)&63)*255//63,(v&31)*255//31],1).astype(np.float32)
    e0,e1=ex(c0),ex(c1); P=np.empty((len(a),4,3),np.float32); P[:,0]=e0; P[:,1]=e1; four=(c0>c1)|bool(five); four=four[:,None]; P[:,2]=np.where(four,(2*e0+e1)/3,(e0+e1)/2); P[:,3]=np.where(four,(e0+2*e1)/3,0)
    ix=c[:,4:8].copy().view('<u4')[:,0]; sh=(np.arange(16)*2).astype(np.uint32); I=((ix[:,None]>>sh)&3).astype(np.int64); px=np.take_along_axis(P,I[...,None],1).reshape(bh,bw,4,4,3).transpose(0,2,1,3,4).reshape(bh*4,bw*4,3)[:h,:w]
    px=px.round().astype(np.uint8)
    if not alpha: return px
    A=a[:,:8]; a0,a1=A[:,0].astype(np.float32),A[:,1].astype(np.float32); T=np.empty((len(a),8),np.float32); T[:,0]=a0; T[:,1]=a1; g=a0>a1
    for i in range(2,8): T[:,i]=np.where(g,((8-i)*a0+(i-1)*a1)/7,((6-i)*a0+(i-1)*a1)/5 if i<6 else (0 if i==6 else 255))
    bits=np.zeros(len(a),np.uint64)
    for i in range(6): bits|=A[:,2+i].astype(np.uint64)<<np.uint64(8*i)
    J=((bits[:,None]>>(np.arange(16,dtype=np.uint64)*np.uint64(3)))&np.uint64(7)).astype(np.int64); al=np.take_along_axis(T,J,1).reshape(bh,bw,4,4).transpose(0,2,1,3).reshape(bh*4,bw*4)[:h,:w].round().astype(np.uint8); return px,al
