# Part of the PS1 sound-effect renderer used by make_undub.py (Lenneth's Japanese voice effects); see driver.py.
# PS1 SPU reverb after psx-spx "SPU Reverb Formula"; runs at 22.05 kHz on a private work buffer.
import numpy as np, struct
NAMES='dAPF1 dAPF2 vIIR vCOMB1 vCOMB2 vCOMB3 vCOMB4 vWALL vAPF1 vAPF2 mLSAME mRSAME mLCOMB1 mRCOMB1 mLCOMB2 mRCOMB2 dLSAME dRSAME mLDIFF mRDIFF mLCOMB3 mRCOMB3 mLCOMB4 mRCOMB4 dLDIFF dRDIFF mLAPF1 mRAPF1 mLAPF2 mRAPF2 vLIN vRIN'.split()
def sv(x): return (x-0x10000 if x&0x8000 else x)/32768.0
def reverb(wet44, regs, mbase, vlout, vrout):
    from scipy.signal import resample_poly  # only effects with reverb need scipy
    P=dict(zip(NAMES,regs))
    x=resample_poly(wet44,1,2,axis=0)
    base=mbase*4; size=0x40000-base; buf=np.zeros(size)
    def A(off, cur): return (cur+off)%size
    o={k:P[k]*4 for k in NAMES if k[0] in 'md'}
    vIIR,vWALL,vAPF1,vAPF2=sv(P['vIIR']),sv(P['vWALL']),sv(P['vAPF1']),sv(P['vAPF2'])
    vC=[sv(P['vCOMB%d'%i]) for i in (1,2,3,4)]; vLIN,vRIN=sv(P['vLIN']),sv(P['vRIN'])
    n=len(x)+22050*3; out=np.zeros((n,2)); cur=0
    clip=lambda v: max(-32768.0,min(32767.0,v))
    for i in range(n):
        Lin=(x[i,0] if i<len(x) else 0)*vLIN; Rin=(x[i,1] if i<len(x) else 0)*vRIN
        g=lambda k,d=0: buf[A(o[k]+d,cur)]
        def put(k,v): buf[A(o[k],cur)]=clip(v)
        put('mLSAME',(Lin+buf[A(o['dLSAME'],cur)]*vWALL-g('mLSAME',-1))*vIIR+g('mLSAME',-1))
        put('mRSAME',(Rin+buf[A(o['dRSAME'],cur)]*vWALL-g('mRSAME',-1))*vIIR+g('mRSAME',-1))
        put('mLDIFF',(Lin+buf[A(o['dRDIFF'],cur)]*vWALL-g('mLDIFF',-1))*vIIR+g('mLDIFF',-1))
        put('mRDIFF',(Rin+buf[A(o['dLDIFF'],cur)]*vWALL-g('mRDIFF',-1))*vIIR+g('mRDIFF',-1))
        Lo=sum(c*g('mLCOMB%d'%j) for j,c in zip((1,2,3,4),vC))
        Ro=sum(c*g('mRCOMB%d'%j) for j,c in zip((1,2,3,4),vC))
        for side,val in (('L',Lo),('R',Ro)):
            for ap,d,v in (('APF1','dAPF1',vAPF1),('APF2','dAPF2',vAPF2)):
                m=o['m'+side+ap]; t=buf[A(m-o[d],cur)]
                val=val-v*t; buf[A(m,cur)]=clip(val); val=val*v+t
            if side=='L': Lo=val
            else: Ro=val
        out[i]=(Lo*sv(vlout),Ro*sv(vrout))
        cur=(cur+1)%size
    y=resample_poly(out,2,1,axis=0)
    return y
