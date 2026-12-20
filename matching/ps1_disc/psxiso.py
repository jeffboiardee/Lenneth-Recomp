import sys,struct
class Disc:
    def __init__(s,path): s.f=open(path,'rb')
    def sec(s,lba,n=1):
        out=b''
        for i in range(n):
            s.f.seek((lba+i)*2352); raw=s.f.read(2352); out+=raw[24:24+2048]
        return out
    def walk(s,lba,size,prefix='',out=None):
        out=[] if out is None else out
        d=s.sec(lba,(size+2047)//2048); p=0
        while p<len(d):
            l=d[p]
            if l==0: p=(p//2048+1)*2048; continue
            elba=struct.unpack('<I',d[p+2:p+6])[0]; esz=struct.unpack('<I',d[p+10:p+14])[0]
            fl=d[p+25]; nl=d[p+32]; name=d[p+33:p+33+nl]
            if name not in (b'\0',b'\1'):
                nm=name.decode('ascii','replace').split(';')[0]
                if fl&2: s.walk(elba,esz,prefix+nm+'/',out)
                else: out.append((prefix+nm,elba,esz))
            p+=l
        return out
    def files(s):
        pvd=s.sec(16); root=pvd[156:156+34]
        return s.walk(struct.unpack('<I',root[2:6])[0],struct.unpack('<I',root[10:14])[0])
if __name__=='__main__':
    for n,l,z in Disc(sys.argv[1]).files(): print(f"{n:40s} lba={l:7d} size={z}")
