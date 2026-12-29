import sys; sys.path.insert(0,'/tmp/fit'); from mk3 import *
def soften(k,f):
    a=raw('/tmp/new/%s.raw'%k); c=a[...,:3].astype(np.float32); m=blur(c,24); save(k,m+(c-m)*f,a[...,3])
if __name__=='__main__':
    vending(); soften('vending',.78); match('vending')
    shelving()
    for k in ('shelving','shelving_low','shelving_old'): soften(k,.62)
    match('shelving'); match('shelving_low'); a=raw('/tmp/new/shelving.raw'); soften('shelving_old',1); b=raw('/tmp/new/shelving_old.raw'); m=a[...,:3].reshape(-1,3).mean(0)/b[...,:3].reshape(-1,3).mean(0); save('shelving_old',b[...,:3]*m)
    soften('chewed',.55); soften('ceilingb',.85); a=raw('/tmp/new/shelving_low.raw'); save('shelving_low',a[...,:3].astype(np.float32)*np.array([.83,.86,.9]))      # after a look at them in the game
    from PIL import Image
    for k in ('ceilingb_s','chewed_s','shelves_s','shelving_low','shelving_old','suitcase','lamp','fence'):      # these need no more: half the size
        a=raw('/tmp/new/%s.raw'%k); b=np.asarray(Image.fromarray(a.astype(np.uint8),'RGBA').resize((a.shape[1]//2,a.shape[0]//2),Image.LANCZOS)); save(k,b[...,:3].astype(np.float32),b[...,3])
