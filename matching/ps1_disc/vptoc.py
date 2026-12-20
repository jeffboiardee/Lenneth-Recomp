import sys,struct
sys.path.insert(0, __import__('os').path.dirname(__file__))
from psxiso import Disc
M=0xffffffff
def decrypt(raw):
    w=list(struct.unpack('<5120I',raw[:0x5000])); b=bytearray(raw[0x5000:0x6400])
    k=0x64283921
    for i in range(5120):
        w[i]^=k; k=(k^(k<<1))&M
        b[i]^=k&0xff; k=((~k)&M)^0x64283921
    return w,b
def toc(path):
    d=Disc(path); raw=d.sec(150,0x6400//2048+1)
    return d,decrypt(raw)
if __name__=='__main__':
    d,(w,b)=toc(sys.argv[1])
    print([hex(x) for x in w[:16]]); print(list(b[:32]))
    print('last nonzero', max(i for i in range(5120) if w[i]))

def bcd(x): return (x>>4)*10+(x&15)
def entries(w,b):
    out=[]
    for i in range(5120):
        e=w[i]
        if e==0: out.append(None); continue
        m,s,f,hi=e&0xff,(e>>8)&0xff,(e>>16)&0xff,(e>>24)&0xff
        lba=(bcd(m)*60+bcd(s))*75+bcd(f)-150
        out.append((lba,(hi<<8)|b[i]))
    return out
