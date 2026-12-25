import struct
def sections(e):
    shoff=struct.unpack_from("<Q",e,0x28)[0]; se,sn,ss=struct.unpack_from("<HHH",e,0x3A)
    raw=[struct.unpack_from("<IIQQQQIIQQ",e,shoff+i*se) for i in range(sn)]
    no=raw[ss][4]; out=[]
    for (nm,t,fl,a,o,sz,lk,*_) in raw:
        out.append(dict(name=e[no+nm:e.index(b"\0",no+nm)].decode(),type=t,addr=a,offset=o,size=sz,link=lk))
    return out
def dynsyms(e,secs):
    ds=next(s for s in secs if s["type"]==11); st=secs[ds["link"]]
    r=[]
    for p in range(ds["offset"],ds["offset"]+ds["size"],24):
        n,info,oth,shn,val,sz=struct.unpack_from("<IBBHQQ",e,p)
        nm=e[st["offset"]+n:e.index(b"\0",st["offset"]+n)].decode(errors="replace")
        r.append(dict(name=nm,type=info&15,bind=info>>4,shn=shn,value=val,size=sz))
    return r
def relocs(e,secs):
    out=[]
    for s in secs:
        if s["type"]!=4: continue
        for p in range(s["offset"],s["offset"]+s["size"],24):
            o,i,a=struct.unpack_from("<QQq",e,p); out.append((o,i&0xffffffff,i>>32,a))
    return out
