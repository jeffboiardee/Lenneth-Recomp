# Part of the PS1 sound-effect renderer used by make_undub.py (Lenneth's Japanese voice effects); see driver.py.
# Minimal R3000 interpreter for running the PS1 sound driver out of a RAM snapshot.
import struct
M32=0xffffffff
def s32(x): x&=M32; return x-(1<<32) if x&0x80000000 else x
def s16(x): x&=0xffff; return x-0x10000 if x&0x8000 else x
def s8(x): x&=0xff; return x-0x100 if x&0x80 else x
MAGIC=0x80ffff00
class CPU:
    def __init__(s, ram, spuram):
        s.ram=bytearray(ram); s.sp=bytearray(1024); s.r=[0]*32; s.hi=s.lo=0
        s.spu=[0]*256          # halfword regs 0x1f801c00..0x1f801dff
        s.spuram=bytearray(spuram); s.xfer=0
        s.log=[]               # (tag, reg_off, value)
        s.bios=[]; s.hooks={}
    def rd(s,a,n):
        p=a&0x1fffffff
        if p<0x800000:
            p&=0x1fffff; return int.from_bytes(s.ram[p:p+n],'little')
        if 0x1f800000<=p<0x1f800400:
            p-=0x1f800000; return int.from_bytes(s.sp[p:p+n],'little')
        if 0x1f801c00<=p<0x1f801e00:
            o=(p-0x1f801c00)>>1; v=s.spu[o]
            if o==0x1ae>>1: v=s.spu[0x1aa>>1]&0x3f   # SPUSTAT mirrors SPUCNT
            if n==4: v|=s.spu[o+1]<<16
            return v
        return 0
    def wr(s,a,n,v):
        p=a&0x1fffffff
        if p<0x800000:
            p&=0x1fffff; s.ram[p:p+n]=(v&((1<<(8*n))-1)).to_bytes(n,'little'); return
        if 0x1f800000<=p<0x1f800400:
            p-=0x1f800000; s.sp[p:p+n]=(v&((1<<(8*n))-1)).to_bytes(n,'little'); return
        if 0x1f801c00<=p<0x1f801e00:
            o=p-0x1f801c00
            for k in range(0,max(n,2),2):
                hv=(v>>(8*k))&0xffff; oo=o+k
                s.spu[oo>>1]=hv; s.log.append((s.tick,oo,hv))
                if oo==0x1a6: s.xfer=hv*8
                if oo==0x1a8:
                    s.spuram[s.xfer&0x7ffff]=hv&0xff; s.spuram[(s.xfer+1)&0x7ffff]=hv>>8; s.xfer+=2
            return
    def call(s,pc,args=(),limit=3000000):
        r=s.r
        for i,a in enumerate(args): r[4+i]=a&M32
        r[31]=MAGIC; r[29]=0x801ffe00 if r[29]==0 else r[29]
        npc=pc+4; n=0
        while pc!=MAGIC:
            n+=1
            if n>limit: raise RuntimeError('step limit at %08x'%pc)
            if pc in (0xa0,0xb0,0xc0,0x800000a0,0x800000b0,0x800000c0):
                s.bios.append((pc&0xff,r[9])); r[2]=0; pc=r[31]; npc=pc+4; continue
            if pc in s.hooks:
                r[2]=s.hooks[pc](s)&M32; pc=r[31]; npc=pc+4; continue
            ins=s.rd(pc,4); cpc=pc; pc=npc; npc=pc+4
            op=ins>>26; rs=(ins>>21)&31; rt=(ins>>16)&31; imm=ins&0xffff
            if op==0:
                rd=(ins>>11)&31; sh=(ins>>6)&31; f=ins&63
                if f==0: v=(r[rt]<<sh)&M32
                elif f==2: v=r[rt]>>sh
                elif f==3: v=(s32(r[rt])>>sh)&M32
                elif f==4: v=(r[rt]<<(r[rs]&31))&M32
                elif f==6: v=r[rt]>>(r[rs]&31)
                elif f==7: v=(s32(r[rt])>>(r[rs]&31))&M32
                elif f==8: npc=r[rs]; continue
                elif f==9: t=r[rs]; r[rd]=cpc+8; npc=t; r[0]=0; continue
                elif f in (12,13): continue
                elif f==16: v=s.hi
                elif f==17: s.hi=r[rs]; continue
                elif f==18: v=s.lo
                elif f==19: s.lo=r[rs]; continue
                elif f==24: p=s32(r[rs])*s32(r[rt]); s.lo=p&M32; s.hi=(p>>32)&M32; continue
                elif f==25: p=r[rs]*r[rt]; s.lo=p&M32; s.hi=(p>>32)&M32; continue
                elif f==26:
                    a,b=s32(r[rs]),s32(r[rt])
                    if b==0: s.lo=1 if a<0 else M32; s.hi=a&M32
                    else:
                        q=abs(a)//abs(b); q=-q if (a<0)!=(b<0) else q; s.lo=q&M32; s.hi=(a-q*b)&M32
                    continue
                elif f==27:
                    a,b=r[rs],r[rt]
                    if b==0: s.lo=M32; s.hi=a
                    else: s.lo=a//b; s.hi=a%b
                    continue
                elif f in (32,33): v=(r[rs]+r[rt])&M32
                elif f in (34,35): v=(r[rs]-r[rt])&M32
                elif f==36: v=r[rs]&r[rt]
                elif f==37: v=r[rs]|r[rt]
                elif f==38: v=r[rs]^r[rt]
                elif f==39: v=~(r[rs]|r[rt])&M32
                elif f==42: v=int(s32(r[rs])<s32(r[rt]))
                elif f==43: v=int(r[rs]<r[rt])
                else: raise RuntimeError('special %d at %08x'%(f,cpc))
                if rd: r[rd]=v
                continue
            if op==1:
                c=s32(r[rs])<0 if rt&1==0 else s32(r[rs])>=0
                if rt&0x10: r[31]=cpc+8
                if c: npc=(pc+(s16(imm)<<2))&M32
                continue
            if op==2: npc=(pc&0xf0000000)|((ins&0x3ffffff)<<2); continue
            if op==3: r[31]=cpc+8; npc=(pc&0xf0000000)|((ins&0x3ffffff)<<2); continue
            if op in (4,5,6,7):
                a=r[rs]
                c=(a==r[rt]) if op==4 else (a!=r[rt]) if op==5 else (s32(a)<=0) if op==6 else (s32(a)>0)
                if c: npc=(pc+(s16(imm)<<2))&M32
                continue
            if op in (8,9): v=(r[rs]+s16(imm))&M32
            elif op==10: v=int(s32(r[rs])<s16(imm))
            elif op==11: v=int(r[rs]<(s16(imm)&M32))
            elif op==12: v=r[rs]&imm
            elif op==13: v=r[rs]|imm
            elif op==14: v=r[rs]^imm
            elif op==15: v=imm<<16
            elif op==16:
                if rs==0: v=0x10000000 if ((ins>>11)&31)==12 else 0   # mfc0
                else: continue
            elif op>=32:
                a=(r[rs]+s16(imm))&M32
                if op==32: v=s8(s.rd(a,1))&M32
                elif op==33: v=s16(s.rd(a,2))&M32
                elif op==35: v=s.rd(a,4)
                elif op==36: v=s.rd(a,1)
                elif op==37: v=s.rd(a,2)
                elif op==34:  # lwl
                    w=s.rd(a&~3,4); k=a&3; v=(r[rt]&(0x00ffffff>>(8*k))) | ((w<<(24-8*k))&M32)
                elif op==38:  # lwr
                    w=s.rd(a&~3,4); k=a&3; v=(r[rt]&((0xffffff00<<(24-8*k))&M32 if k else 0)) | (w>>(8*k))
                elif op==40: s.wr(a,1,r[rt]); continue
                elif op==41: s.wr(a,2,r[rt]); continue
                elif op==43: s.wr(a,4,r[rt]); continue
                elif op==42:  # swl
                    w=s.rd(a&~3,4); k=a&3; v=(w&((0xffffff00<<(8*k))&M32)) | (r[rt]>>(24-8*k)); s.wr(a&~3,4,v); continue
                elif op==46:  # swr
                    w=s.rd(a&~3,4); k=a&3; v=(w&(0x00ffffff>>(24-8*k) if k else 0)) | ((r[rt]<<(8*k))&M32); s.wr(a&~3,4,v); continue
                elif op in (50,58): continue
                else: raise RuntimeError('op %d at %08x'%(op,cpc))
            else:
                raise RuntimeError('op %d at %08x'%(op,cpc))
            if rt: r[rt]=v
        return r[2]
