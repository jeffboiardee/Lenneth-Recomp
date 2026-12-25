import sys,collections
sys.path.insert(0,sys.argv[3]); from elfsyms import *
F={}
for tag,p in (("se",sys.argv[1]),("cr",sys.argv[2])):
    e=open(p,"rb").read(); s=sections(e); F[tag]=(e,s,dynsyms(e,s),relocs(e,s))
for tag in F:
    e,s,d,r=F[tag]
    c=collections.Counter((x["type"],x["shn"]!=0) for x in d)
    print(tag,"syms",len(d),dict(c),"relocs",collections.Counter(t for _,t,_,_ in r))
def bysec(tag):
    e,s,d,r=F[tag]; out=collections.defaultdict(dict)
    for x in d:
        if x["shn"] and x["shn"]<len(s) and x["type"] in (1,2) : out[x["name"]]=x
    return out
se,cr=bysec("se"),bysec("cr")
common=set(se)&set(cr); print("named defined se",len(se),"cr",len(cr),"common",len(common))
for typ,lab in ((2,"FUNC"),(1,"OBJECT")):
    c=[n for n in common if se[n]["type"]==typ]; same=sum(se[n]["size"]==cr[n]["size"] for n in c)
    print(lab,len(c),"same size",same, "bytes", sum(se[n]["size"] for n in c))
    onlyse=[n for n in se if n not in cr and se[n]["type"]==typ]; print("  only in se",len(onlyse),onlyse[:5])
# coverage of se data sections by named objects
e,s,d,r=F["se"]
for sec in (".rodata",".data.rel.ro",".data",".bss",".got"):
    S=next(x for x in s if x["name"]==sec); cov=sum(se[n]["size"] for n in common if se[n]["type"]==1 and S["addr"]<=se[n]["value"]<S["addr"]+S["size"])
    print(sec,hex(S["size"]),"named-common coverage %.1f%%"%(100*cov/S["size"]))
