import numpy as np,json,sys,bisect,subprocess,os
S=__import__('os').environ['WORK']
D=4
PH=[]
for ph in (0,4,8,12):
    env=np.fromfile(S+f'/unp/env{ph}.f32',np.float32)
    n=len(env)//D; x=np.log1p(env[:n*D].reshape(n,D).mean(1).astype(np.float64))
    N=1<<int(np.ceil(np.log2(n+1)))
    PH.append((ph,n,N,np.fft.rfft(x,N),np.concatenate([[0],np.cumsum(x)]),np.concatenate([[0],np.cumsum(x*x)])))
idx=json.load(open(S+'/unp/flat_idx.json')); starts=[i[2] for i in idx]
def qenv(pcm):
    m=len(pcm)//(28*D); p=pcm[:m*28*D].astype(float).reshape(m,28*D)
    return np.log1p(np.sqrt((p*p).mean(1)))
def search(pcm,top=3):
    q=qenv(pcm); m=len(q)
    if m<8: return []
    q=q-q.mean(); qn=np.sqrt((q*q).sum())
    if qn==0: return []
    out=[]
    for ph,n,N,X,c1,c2 in PH:
        r=np.fft.irfft(X*np.conj(np.fft.rfft(q,N)),N)[:n-m+1]
        s=c1[m:]-c1[:-m]; ss=c2[m:]-c2[:-m]
        var=ss-s*s/m; var[var<1e-6]=np.inf
        ncc=r/(np.sqrt(var)*qn)
        for _ in range(top):
            j=int(np.argmax(ncc)); v=float(ncc[j])
            pos=ph+j*D*16; f=bisect.bisect_right(starts,pos)-1
            out.append((round(v,3),idx[f][0],idx[f][1],pos-idx[f][2]))
            ncc[max(0,j-m):j+m]=-1
    return sorted(out,reverse=True)[:top]
if __name__=='__main__':
    for i in sys.argv[1:]:
        p=S+'/unp/q.hca'
        import struct
        sys.path.insert(0,''+__import__('os').path.dirname(__import__('os').path.dirname(__import__('os').path.abspath(__file__)))+'')
        from cpk import itoc
        cp=__import__('os').environ['SOUND_CPK']
        o,fs,es=itoc(cp)[int(i)]; f=open(cp,'rb'); f.seek(o); open(p,'wb').write(f.read(fs))
        raw=subprocess.run(['ffmpeg','-hide_banner','-loglevel','error','-i',p,'-f','s16le','-ac','1','-'],capture_output=True).stdout
        print(i,search(np.frombuffer(raw,'<i2')))
