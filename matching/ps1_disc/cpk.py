import struct
def utf(b):
    assert b[:4]==b'@UTF', b[:4]
    size=struct.unpack('>I',b[4:8])[0]; t=b[8:8+size]
    rows_off,str_off,data_off,name_off,ncol,rowlen,nrows=struct.unpack('>IIIIHHI',t[0:24])
    rows_off+=0; strs=t[str_off:data_off]; data=t[data_off:]
    def s(o): return strs[o:strs.index(b'\0',o)].decode()
    cols=[];p=24
    fmt={0:'B',1:'b',2:'H',3:'h',4:'I',5:'i',6:'Q',7:'q',8:'f',0xa:'S',0xb:'D'}
    for _ in range(ncol):
        fl=t[p]; nm=struct.unpack('>I',t[p+1:p+5])[0]; p+=5
        typ=fl&0xf; st=fl&0xf0; val=None
        def rd(q,typ):
            if typ==0xa: return s(struct.unpack('>I',t[q:q+4])[0]),4
            if typ==0xb: o,l=struct.unpack('>II',t[q:q+8]); return data[o:o+l],8
            f='>'+fmt[typ]; n=struct.calcsize(f); return struct.unpack(f,t[q:q+n])[0],n
        if st==0x30: val,n=rd(p,typ); p+=n
        cols.append((s(nm),st,typ,val))
    out=[]
    for r in range(nrows):
        q=rows_off+r*rowlen; row={}
        for nm,st,typ,val in cols:
            if st==0x50:
                if typ==0xa: v=s(struct.unpack('>I',t[q:q+4])[0]); q+=4
                elif typ==0xb: o,l=struct.unpack('>II',t[q:q+8]); v=data[o:o+l]; q+=8
                else:
                    f='>'+fmt[typ]; n=struct.calcsize(f); v=struct.unpack(f,t[q:q+n])[0]; q+=n
            else: v=val
            row[nm]=v
        out.append(row)
    return out
def itoc(path):
    f=open(path,'rb'); hdr=utf(f.read(0x10+0x4000)[0x10:])[0]
    f.seek(hdr['ItocOffset']); sec=f.read(16); f.seek(hdr['ItocOffset']+16); it=utf(f.read(1<<24))[0]
    rows=[]
    for key in ('DataL','DataH'):
        if it.get(key): rows+= [(r['ID'],r['FileSize'],r.get('ExtractSize',r['FileSize'])) for r in utf(it[key])]
    rows.sort(); align=hdr.get('Align',1) or 1; off=hdr['ContentOffset']; ent={}
    for i,fs,es in rows:
        ent[i]=(off,fs,es); off+=fs; off=(off+align-1)//align*align
    return ent
