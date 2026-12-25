import sys, os, bisect, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from crmap import Elf
se = Elf(sys.argv[1]); cr = Elf(sys.argv[2])
img = open("rebuilt.bin","rb").read(); ref = open("ref.bin","rb").read()
lo = se.sec[".text"]["addr"]
syms = sorted((s["value"], s["name"], s["size"]) for s in se.named.values())
sv = [x[0] for x in syms]
def near(a):
    i = bisect.bisect_right(sv, a) - 1
    return f"{syms[i][1][:60]}+{a-syms[i][0]:#x}(sz {syms[i][2]:#x})" if i >= 0 else "?"
for name in sys.argv[3].split(","):
    S = se.sec[name]; a, b = S["addr"]-lo, S["addr"]+S["size"]-lo
    runs = []; i = a
    while i < b:
        if img[i] != ref[i]:
            j = i
            while j < b and (img[j] != ref[j] or (j+1 < b and img[j+1] != ref[j+1]) or (j+8<b and img[j+8]!=ref[j+8])): j += 1
            runs.append((i, j)); i = j
        i += 1
    tot = sum(j-i for i,j in runs)
    print(name, "runs", len(runs), "bytes", tot)
    for i, j in sorted(runs, key=lambda r: r[0]-r[1])[:int(sys.argv[4])]:
        print(f"  {i+lo:#x} len {j-i:#x} {near(i+lo)}  ref {ref[i:i+16].hex()} got {img[i:i+16].hex()}")
