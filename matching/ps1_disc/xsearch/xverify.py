# Verifies the envelope-search hits with the game's same_sound check and picks the exact start offset.
import sys,json,numpy as np
sys.path.insert(0,''+__import__('os').path.dirname(__import__('os').path.dirname(__import__('os').path.abspath(__file__)))+'')
S=__import__('os').environ['WORK']
flat=np.memmap(S+'/unp/flat.bin',np.uint8,'r'); idx=json.load(open(S+'/unp/flat_idx.json'))
where={(i[0],i[1]):(i[2],i[3]) for i in idx}
F=[(0,0),(60,0),(115,-52),(98,-55),(122,-60)]
import ctypes
_L=ctypes.CDLL(S+'/adpcmlib.dylib')
def decode(b,n):
    out=np.zeros(n,np.float32); _L.dec(b,len(b),n,out.ctypes.data_as(ctypes.POINTER(ctypes.c_float))); return out.astype(float)
def envl(x,fr,n,bl):
    m=(n)//bl; y=x[fr:fr+m*bl]; m=len(y)//bl; y=y[:m*bl].reshape(m,bl); return np.sqrt((y*y).mean(1))
def corr(a,b):
    n=min(len(a),len(b))
    if n<3: return 0
    a=a[:n]-a[:n].mean(); b=b[:n]-b[:n].mean(); d=np.sqrt((a*a).sum()*(b*b).sum())
    return float((a*b).sum()/d) if d>0 else 0
def zc(x): return np.mean((x[:-1]<0)!=(x[1:]<0)) if len(x)>1 else 0
def same(ps,h):
    n=min(len(ps),len(h)); bl=int(np.clip(n//32,64,512)); e=envl(ps,0,n,bl); best=(-2,0)
    for lag in range(0,min(1025,n//2),16):
        c=corr(e,envl(h,lag,n-lag,bl))
        if c>best[0]: best=(c,lag)
    lag=best[1]; lv=np.sqrt((h[lag:n]**2).mean())/max(np.sqrt((ps[:n]**2).mean()),1e-6)
    zr=zc(ps[:n]); zh=zc(h[lag:n]); br=zh/zr if zr>1e-4 else 1
    return best[0]>0.9 and 0.5<lv<2 and 0.7<br<1.4, best[0], lv, br
H=np.load(S+'/unp/'+sys.argv[1]+'.npz'); X=json.load(open(S+'/unp/'+sys.argv[2]+'.json'))
out={}
for i,hits in X.items():
    h=H[i].astype(float)/32768; n=len(h); best=None
    for v,di,k,off in hits[:3]:
        if v<0.8: continue
        base,size=where[(di,k)]
        for d in range(-96,97,16):
            o=off+d
            if o<0 or o>=size: continue
            nb=min(size-o,(n//28+8)*16)
            b=bytes(flat[base+o:base+o+nb])
            r=same(decode(b,n),h)
            if best is None or r[1]>best[1][1]: best=((di,k,o,nb),r)
    out[i]={'ok':bool(best and best[1][0]),'src':best[0] if best else None,'score':[float(x) for x in best[1][1:]] if best else None}
json.dump(out,open(S+'/unp/'+sys.argv[3]+'.json','w'))
from collections import Counter
print(Counter(v['ok'] for v in out.values()))
