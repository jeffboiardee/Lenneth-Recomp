"""Rebuild the SE data image from CR + segments.txt and compare it with the image from the SE file.

usage: verify.py SE.so CR.so segments.txt REPO
"""
import bisect, re, struct, sys, os, collections, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from crmap import Elf, KEEP


def image(el):
    lo = el.sec[".text"]["addr"]
    hi = max(s["addr"] + s["size"] for s in el.secs if s["addr"] >= lo and s["addr"] and s["name"] in KEEP + [".eh_frame_hdr", ".eh_frame", ".gcc_except_table", ".note.android.ident", ".dynamic"])
    return lo, hi


def main():
    se, cr = Elf(sys.argv[1]), Elf(sys.argv[2])
    segs = [tuple(int(x, 16) for x in l.split()) for l in open(sys.argv[3])]
    repo = sys.argv[4]
    lo, hi = se.sec[".text"]["addr"], se.sec[".bss"]["addr"] + se.sec[".bss"]["size"]
    # true SE image
    ref = bytearray(hi - lo)
    for s in se.secs:
        if s["addr"] >= lo and s["addr"] and s["type"] != 8 and s["size"]:
            ref[s["addr"] - lo:s["addr"] - lo + s["size"]] = se.e[s["offset"]:s["offset"] + s["size"]]
    for a, t in se.slots.items():
        if lo <= a < hi - 7 and t is not None:
            ref[a - lo:a - lo + 8] = struct.pack("<Q", t)
    # rebuilt image
    img = bytearray(hi - lo)
    covered = bytearray(hi - lo)
    for s, c, n in segs:
        img[s - lo:s - lo + n] = cr.byte(c, n)
        covered[s - lo:s - lo + n] = b"\1" * n
    bycr = sorted((c, s, n) for s, c, n in segs)
    cstarts = [x[0] for x in bycr]

    def cr2se(v):
        i = bisect.bisect_right(cstarts, v) - 1
        if i >= 0 and bycr[i][0] <= v < bycr[i][0] + bycr[i][2]:
            return bycr[i][1] + (v - bycr[i][0])
        return None

    bad_ptr = 0
    seg_se = sorted(segs)
    sstarts = [x[0] for x in seg_se]
    for c, v in cr.slots.items():
        s = cr2se(c)
        if s is None or v is None:
            continue
        t = cr2se(v)
        if t is None:
            # end-of-object pointers: try v-1
            t1 = cr2se(v - 1)
            t = t1 + 1 if t1 is not None else 0
            if t == 0:
                bad_ptr += 1
        img[s - lo:s - lo + 8] = struct.pack("<Q", t)
    print("CR pointers with no SE target:", bad_ptr)

    # referenced addresses
    refs = set()
    for p in glob.glob(repo + "/native_port/lift/*.h") + glob.glob(repo + "/native_port/lift/*.cpp") + glob.glob(repo + "/native_port/src/*.cpp"):
        for m in re.finditer(r"LIFT_DATA_AT\((0x[0-9a-fA-F]+)\)", open(p, encoding="utf-8", errors="ignore").read()):
            refs.add(int(m.group(1), 16))
    print("referenced data addresses:", len(refs))

    for name in KEEP:
        S = se.sec[name]
        a0, a1 = S["addr"] - lo, S["addr"] + S["size"] - lo
        if S["type"] == 8:
            unc = a1 - a0 - sum(covered[a0:a1])
            print(f"{name:14s} size {S['size']:8x} uncovered {unc}")
            continue
        diff = sum(1 for i in range(a0, a1) if img[i] != ref[i])
        unc = a1 - a0 - sum(covered[a0:a1])
        print(f"{name:14s} size {S['size']:8x} uncovered {unc:8d} differing bytes {diff:8d}")
    # referenced addresses that differ (8 bytes window)
    badrefs = collections.Counter()
    ex = []
    for r in sorted(refs):
        if lo <= r < hi - 8:
            i = r - lo
            if img[i:i + 8] != ref[i:i + 8] or not all(covered[i:i + 8]):
                sec = se.secof(r)
                badrefs[sec] += 1
                if len(ex) < 40:
                    ex.append((hex(r), sec, ref[i:i + 8].hex(), img[i:i + 8].hex()))
    print("referenced addresses differing:", dict(badrefs))
    for x in ex:
        print("  ", *x)
    open(os.path.join(os.path.dirname(sys.argv[3]), "rebuilt.bin"), "wb").write(img)
    open(os.path.join(os.path.dirname(sys.argv[3]), "ref.bin"), "wb").write(ref)


main()
