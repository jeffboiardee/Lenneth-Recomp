import sys,json,numpy as np
sys.argv=[sys.argv[0]]
exec(open(__import__('os').path.join(__import__('os').path.dirname(__import__('os').path.abspath(__file__)),'xsearch.py')).read().split("if __name__")[0])
H=np.load(S+'/unp/hca.npz'); res={}
ids=sorted(int(k) for k in H.files if not k.startswith('r'))
for c,i in enumerate(ids):
    res[i]=search(H[str(i)])
    if c%50==0: print(c,i,res[i][:1],flush=True); json.dump(res,open(S+'/unp/xres.json','w'))
json.dump(res,open(S+'/unp/xres.json','w')); print('done')
