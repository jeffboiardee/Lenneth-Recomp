import sys,json
sys.path.insert(0,''+__import__('os').path.dirname(__import__('os').path.dirname(__import__('os').path.abspath(__file__)))+'')
from vptoc import toc,entries
S=sys.argv[1]; discs=sys.argv[2:4]
out=open(S+'/unp/flat.bin','wb'); idx=[]; pos=0; seen=set()
for di,p in enumerate(discs):
    d,(w,b)=toc(p); E=entries(w,b)
    for k,e in enumerate(E):
        if e is None or k in seen: continue
        seen.add(k); data=d.sec(*e); out.write(data); idx.append((di,k,pos,len(data))); pos+=len(data)
json.dump(idx,open(S+'/unp/flat_idx.json','w')); print(pos)
