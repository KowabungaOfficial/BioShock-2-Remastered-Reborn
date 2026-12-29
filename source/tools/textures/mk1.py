import sys; sys.path.insert(0,'/tmp/fit'); from lib import *
def refit(k,name,s,n=2048,form=3):
    uv,f=uvmap(k); o=lay(src(name,s,s,form),uv)[...,:3].astype(np.float32); return fillup(o,f>0),f
rusty=src('WEL_main.rusty_color',1024,1024)[...,:3]; rt=src('EDU_blockout.Rust_Tile',1024,1024)[...,:3]; dirt=src('EDN_Fabric_Materials.EDN_Dirt_Overlay',2048,2048)[...,:3]
conc=src('ABY_GilLab.ABY_concrete_01_D',2048,2048)[200:1300,...,:3]; mar=src('GAL_FloorsWallsCeilings.GAL_Marble_Tile01_dirty_d',2048,2048)[...,:3]; gs=src('ABY_GilLab.ABY_steel_pillar_D',1024,1024)[...,:3]
def finish(k,o,f,soft=2.2):    # what no shape listed uses comes from the clean version, made to look old, in the colors of the rest
    b=raw('/tmp/rem3/%s.raw'%k); a=b[...,3]; b=b[...,:3].astype(np.float32); m=f>0; 
    for c in range(3): b[...,c]=np.clip((b[...,c]-b[...,c].mean())*np.clip(o[...,c][m].std()/max(b[...,c].std(),1),.5,1.4)+o[...,c][m].mean(),0,255)
    w=cv2.dilate(m.astype(np.uint8),np.ones((3,3),np.uint8),iterations=6).astype(np.float32); w=blur(w,2)[...,None]; r=o*w+b*(1-w); save(k,r,a); return r
J=[('columns','GAL_Flood_Aftermath.ExteriorColumns_D',2048,1.2,mar,.55),('arch','GAL_Flood_Aftermath.GAL_Arches_D',1024,2.2,dirt,.75),('counter','GAL_Flood_Aftermath.StraightCornerEndcapBroken_D',2048,1.05,None,0),('counter_broken','GAL_Flood_Aftermath.StraightCornerEndcapBroken_D',2048,1.6,mar,.6),
 ('fence','GAL_Stairs.gate_01_fence_dirty_d',512,6,rt,1.),('peephole','GEN_Doorways.GAL_peepholedoor_d',1024,3.3,rt,1.),('wall_a','GEN_WallMachinery.WallTech_dirty_d',1024,1.2,None,0),('wall_i','GEN_WallMachinery.WallTech_dirty_d',1024,1,None,0),('wall_anim','GEN_WallMachinery.WallTech_dirty_d',1024,1,None,0),('stairs','RED_Industrial.RED_Stairs_open_diffuse',512,5.5,conc,1.),('steel','ABY_GilLab.ABY_steel_pillar_D',1024,1.85,rusty,.7)]
if __name__=='__main__':
    for k,n,s,up,T,amp in J:
        if len(sys.argv)>1 and k not in sys.argv[1:]: continue
        o,f=refit(k,n,s); 
        if T is not None: o=crisp(o,T,up,amp,seed=3)
        finish(k,o,f); print(k,flush=True)
