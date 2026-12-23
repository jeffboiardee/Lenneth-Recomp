# Part of the PS1 sound-effect renderer used by make_undub.py (Lenneth's Japanese voice effects); see driver.py.
# SPU voice model after psx-spx (ADPCM decode, pitch counter, 4-tap gaussian, ADSR, fixed/sweep volume).
import os, re, numpy as np
_GAUSS=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','..','native_port','audio','spu_gauss.inc')
G=[int(x,0) for x in re.findall(r'-?0x[0-9a-fA-F]+|-?\d+', open(_GAUSS).read().split('{',1)[-1])][:512]
assert len(G)==512
POS=[0,60,115,98,122]; NEG=[0,0,-52,-55,-60]
def clamp16(x): return -32768 if x<-32768 else 32767 if x>32767 else x
class Voice:
    def __init__(v,ram): v.ram=ram; v.on=False; v.regs=[0]*8; v.env=0; v.phase='off'; v.wait=0
    def key_on(v):
        v.addr=v.regs[3]*8; v.rep=v.regs[7]*8; v.cnt=0; v.hist=[0,0,0,0]; v.p1=v.p2=0
        v.buf=[]; v.pos=0; v.decode(); v.env=0; v.phase='a'; v.wait=0; v.on=True
    def key_off(v):
        if v.on: v.phase='r'; v.wait=0
    def decode(v):
        b=v.ram[v.addr:v.addr+16]; sh=b[0]&15; f=(b[0]>>4)&7; fl=b[1]
        if sh>12: sh=9
        f=min(f,4); out=[]
        for i in range(28):
            byte=b[2+i//2]; n=(byte>>((i&1)*4))&15
            if n&8: n-=16
            s=(n<<12)>>sh
            s+= (v.p1*POS[f]+v.p2*NEG[f]+32)>>6
            s=clamp16(s); v.p2=v.p1; v.p1=s; out.append(s)
        if fl&4: v.rep=v.addr
        v.flags=fl; v.buf=out
    def next_block(v):
        if v.flags&1:
            v.addr=v.rep
            if not v.flags&2: v.phase='r'; v.env=0; v.on=False
        else: v.addr=(v.addr+16)&0x7ffff
        v.decode()
    def adsr_step(v):
        a1,a2=v.regs[4],v.regs[5]
        if v.phase=='a': exp=a1>>15; shift=(a1>>10)&31; step=7-((a1>>8)&3); inc=True
        elif v.phase=='d': exp=1; shift=(a1>>4)&15; step=-8; inc=False
        elif v.phase=='s':
            exp=a2>>15; inc=not (a2>>14)&1; shift=(a2>>8)&31; st=(a2>>6)&3; step=(7-st) if inc else (-8+st)
        else: exp=(a2>>5)&1; shift=a2&31; step=-8; inc=False
        if v.wait>0: v.wait-=1; return
        cyc=1<<max(0,shift-11); stp=step<<max(0,11-shift)
        if exp and inc and v.env>0x6000: cyc*=4
        if exp and not inc: stp=stp*v.env>>15
        v.env=max(0,min(0x7fff,v.env+stp)); v.wait=cyc-1
        if v.phase=='a' and v.env>=0x7fff: v.phase='d'
        elif v.phase=='d' and v.env<=((a1&15)+1)*0x800: v.phase='s'
    def vol(v,r):
        x=v.regs[r]
        if x&0x8000: return 0x3fff  # sweep: not used by these SE (checked by caller)
        x=(x&0x7fff)<<1
        return x-0x10000 if x&0x8000 else x
    def sample(v):
        if not v.on and v.phase!='r': return 0,0
        if v.phase=='r' and v.env==0: v.on=False; v.phase='off'; return 0,0
        i=(v.cnt>>4)&0xff; h=v.hist
        s=(G[0xff-i]*h[0]>>15)+(G[0x1ff-i]*h[1]>>15)+(G[0x100+i]*h[2]>>15)+(G[i]*h[3]>>15)
        s=s*v.env>>15
        v.adsr_step()
        v.cnt+=min(v.regs[2],0x3fff)
        while v.cnt>=0x1000:
            v.cnt-=0x1000
            h.pop(0); h.append(v.buf[v.pos]); v.pos+=1
            if v.pos==28:
                v.pos=0
                if v.on: v.next_block()
                else: v.buf=[0]*28
        return s*v.vol(0)>>15, s*v.vol(1)>>15
def render(log, spuram, spt, voices_mask, tail=44100*3, rate=44100):
    ram=bytearray(spuram); V=[Voice(ram) for _ in range(24)]
    ev={}
    for t,o,val in log: ev.setdefault(t,[]).append((o,val))
    last=max(ev) if ev else 0
    n=int((last+1)*spt)+tail; out=np.zeros((n,2)); wet=np.zeros((n,2)); tk=0; nxt=0; eon=0
    for k in range(n):
        while k>=nxt and tk<=last:
            for o,val in ev.get(tk,[]):
                if o<0x180: 
                    vi=o>>4
                    if voices_mask>>vi&1: V[vi].regs[(o&15)>>1]=val
                elif o==0x198: eon=(eon&~0xffff)|val
                elif o==0x19a: eon=(eon&0xffff)|val<<16
                elif o in (0x188,0x18a):
                    bits=val<<(16 if o==0x18a else 0)
                    for vi in range(24):
                        if bits>>vi&1 and voices_mask>>vi&1: V[vi].key_on()
                elif o in (0x18c,0x18e):
                    bits=val<<(16 if o==0x18e else 0)
                    for vi in range(24):
                        if bits>>vi&1 and voices_mask>>vi&1: V[vi].key_off()
            tk+=1; nxt=int(tk*spt)
        l=r=wl=wr=0
        for vi,vv in enumerate(V):
            if vv.phase!='off':
                a,b=vv.sample(); l+=a; r+=b
                if eon>>vi&1: wl+=a; wr+=b
        out[k]=(l,r); wet[k]=(wl,wr)
    return out,wet
