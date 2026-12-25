"""Map the Crunchyroll libMyGame.so onto the Square Enix one and rebuild the SE data image from it.

usage: crmap.py SE.so CR.so OUTDIR
"""
import bisect, difflib, struct, sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elfsyms import sections, dynsyms, relocs

KEEP = [".text", ".rodata", ".init_array", ".fini_array", ".data.rel.ro", ".got", ".data", ".bss"]


class Elf:
    def __init__(self, path):
        self.e = e = open(path, "rb").read()
        self.secs = sections(e)
        self.syms = dynsyms(e, self.secs)
        self.sec = {s["name"]: s for s in self.secs}
        self.slots = {}  # addr -> target (int) or None (external)
        self.ext = {}  # addr -> external symbol name
        for o, t, si, a in relocs(e, self.secs):
            if t == 0x403:
                self.slots[o] = a
            elif t in (0x101, 0x401, 0x402):
                s = self.syms[si]
                self.slots[o] = (s["value"] + a) if s["shn"] else None
                if not s["shn"]:
                    self.ext[o] = s["name"]
        self.named = {}
        for s in self.syms:
            if s["shn"] and s["type"] in (1, 2) and s["value"]:
                self.named[s["name"]] = s

    def secof(self, a):
        for n in KEEP:
            s = self.sec[n]
            if s["addr"] <= a < s["addr"] + s["size"]:
                return n
        return None

    def byte(self, a, n):
        nm = self.secof(a)
        s = self.sec[nm]
        if s["type"] == 8:
            return bytes(n)
        o = s["offset"] + a - s["addr"]
        return self.e[o:o + n]

    def u32(self, a):
        return struct.unpack_from("<I", self.e, self.sec[".text"]["offset"] + a - self.sec[".text"]["addr"])[0]


def sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def insn_refs(el, start, size):
    """(insn_index, target) for pc-relative references in a function."""
    out = []
    page = {}
    for i in range(size // 4):
        pc = start + 4 * i
        w = el.u32(pc)
        if (w & 0x9F000000) == 0x90000000:  # ADRP
            imm = sext(((w >> 29) & 3) | (((w >> 5) & 0x7FFFF) << 2), 21)
            page[w & 31] = ((pc & ~0xFFF) + (imm << 12), i)
            continue
        if (w & 0x9F000000) == 0x10000000:  # ADR
            imm = sext(((w >> 29) & 3) | (((w >> 5) & 0x7FFFF) << 2), 21)
            out.append((i, pc + imm))
        elif (w & 0x7C000000) == 0x14000000:  # B / BL
            out.append((i, pc + 4 * sext(w & 0x3FFFFFF, 26)))
        elif (w & 0xFF800000) == 0x91000000:  # ADD x imm
            rn = (w >> 5) & 31
            if rn in page and ((w >> 22) & 1) == 0:
                out.append((i, page[rn][0] + ((w >> 10) & 0xFFF)))
        elif (w & 0x3B000000) == 0x39000000:  # LDR/STR unsigned imm
            rn = (w >> 5) & 31
            if rn in page:
                sz = w >> 30
                if (w & 0x04800000) == 0x04800000:  # 128-bit q
                    sz = 4
                out.append((i, page[rn][0] + (((w >> 10) & 0xFFF) << sz)))
        rd = w & 31
        if rd in page and not ((w & 0x3B000000) == 0x39000000 and ((w >> 22) & 1) == 0):
            # register overwritten by most instructions (stores keep it)
            if (w & 0xFF800000) != 0x91000000 or rd != ((w >> 5) & 31):
                page.pop(rd, None)
    return out


def norm_code(el, a, n):
    """Words with pc-relative immediates masked, for aligning code."""
    out = []
    for i in range(n // 4):
        w = el.u32(a + 4 * i)
        if (w & 0x9F000000) in (0x90000000, 0x10000000):
            w &= 0x9F00001F
        elif (w & 0x7C000000) == 0x14000000:
            w &= 0xFC000000
        elif (w & 0xFF800000) == 0x91000000:
            w &= 0xFFC003FF
        elif (w & 0x3B000000) == 0x39000000:
            w &= 0xFFC003FF
        out.append(w)
    return out


def norm_data(el, a, n):
    """8-byte tokens with pointer slots replaced by a marker, for aligning data (a and n 8-aligned)."""
    out = []
    for i in range(0, n, 8):
        if a + i in el.slots:
            out.append(b"PTR")
        else:
            out.append(el.byte(a + i, 8))
    return out


def main():
    se, cr = Elf(sys.argv[1]), Elf(sys.argv[2])
    outdir = sys.argv[3]
    pairs = {}  # se addr -> cr addr (point anchors)
    ranges = []  # (se, cr, len) known-equal ranges

    def anchor(s, c):
        if se.secof(s) is None or cr.secof(c) is None or se.secof(s) != cr.secof(c):
            return
        pairs.setdefault(s, c)

    same_funcs = []
    for n, s in se.named.items():
        c = cr.named[n]
        anchor(s["value"], c["value"])
        if s["size"] == c["size"] and s["size"]:
            ranges.append((s["value"], c["value"], s["size"]))
            if s["type"] == 2:
                same_funcs.append((s["value"], c["value"], s["size"]))
    print("named anchors", len(pairs))
    nref = 0
    for sa, ca, size in same_funcs:
        r1, r2 = insn_refs(se, sa, size), insn_refs(cr, ca, size)
        d2 = dict(r2)
        for i, t in r1:
            if i in d2:
                anchor(t, d2[i])
                nref += 1
    print("insn refs", nref, "anchors", len(pairs))

    def slot_pass(segs):
        k = 0
        for s0, c0, ln in segs:
            for s in range(s0 - s0 % 8 + (8 if s0 % 8 else 0), s0 + ln - 7, 8):
                if s in se.slots:
                    c = c0 + (s - s0)
                    t1, t2 = se.slots[s], cr.slots.get(c)
                    if t1 is not None and t2 is not None:
                        if t1 not in pairs:
                            k += 1
                        anchor(t1, t2)
        return k

    print("slot anchors from named ranges", slot_pass([r for r in ranges if se.secof(r[0]) != ".text"]))

    def build_segments():
        # monotone filter per section: keep anchors forming the longest increasing chain
        segs = []
        by_sec = collections.defaultdict(list)
        for s, c in pairs.items():
            by_sec[se.secof(s)].append((s, c))
        for r in ranges:
            by_sec[se.secof(r[0])].append((r[0], r[1]))
            by_sec[se.secof(r[0])].append((r[0] + r[2], r[1] + r[2]))
        for name in KEEP:
            pts = sorted(set(by_sec.get(name, [])))
            S, C = se.sec[name], cr.sec[name]
            pts = [(S["addr"], C["addr"])] + pts + [(S["addr"] + S["size"], C["addr"] + C["size"])]
            # longest increasing subsequence on c (weighted equally)
            tails, prev, idx = [], [-1] * len(pts), []
            for i, (s, c) in enumerate(pts):
                j = bisect.bisect_left(tails, c)
                if j == len(tails):
                    tails.append(c); idx.append(i)
                else:
                    tails[j] = c; idx[j] = i
                prev[i] = idx[j - 1] if j else -1
            chain, i = [], idx[-1]
            while i >= 0:
                chain.append(pts[i]); i = prev[i]
            chain.reverse()
            dropped = len(pts) - len(chain)
            nlin = ndiff = 0
            for (s1, c1), (s2, c2) in zip(chain, chain[1:]):
                if s2 <= s1:
                    continue
                if s2 - s1 == c2 - c1:
                    segs.append((s1, c1, s2 - s1)); nlin += 1
                    continue
                ndiff += 1
                if c2 <= c1:
                    continue
                al = 4 if name == ".text" else (8 if name != ".rodata" else 1)
                if (s1 % al) or (c1 % al) or (s2 - s1) > 4_000_000 or (c2 - c1) > 4_000_000:
                    al = 1
                if S["type"] == 8:
                    continue
                if al == 4:
                    A, B = norm_code(se, s1, s2 - s1), norm_code(cr, c1, c2 - c1)
                elif al == 8:
                    A, B = norm_data(se, s1, s2 - s1), norm_data(cr, c1, c2 - c1)
                else:
                    A, B = se.byte(s1, s2 - s1), cr.byte(c1, c2 - c1)
                if len(A) * len(B) > 4e10:
                    print("  skip huge gap", name, hex(s1), s2 - s1, c2 - c1)
                    continue
                sm = difflib.SequenceMatcher(None, A, B, autojunk=False)
                for blk in sm.get_matching_blocks():
                    if blk.size:
                        segs.append((s1 + blk.a * al, c1 + blk.b * al, blk.size * al))
            print(f"  {name}: anchors {len(chain)} dropped {dropped} linear {nlin} diffed {ndiff}")
        segs.sort()
        return segs

    for it in range(3):
        segs = build_segments()
        k = slot_pass([g for g in segs if se.secof(g[0]) != ".text"])
        print("pass", it, "segments", len(segs), "new slot anchors", k)
        if k == 0:
            break

    # .got: slot by slot, matched by target
    G = se.sec[".got"]
    segs = [g for g in segs if se.secof(g[0]) != ".got"]
    bycr = sorted((c, s, n) for s, c, n in segs)
    cst = [x[0] for x in bycr]

    def cr2se(v):
        i = bisect.bisect_right(cst, v) - 1
        if i >= 0 and bycr[i][0] <= v < bycr[i][0] + bycr[i][2]:
            return bycr[i][1] + (v - bycr[i][0])
        return None
    crgot = {}
    C = cr.sec[".got"]
    for a in range(C["addr"], C["addr"] + C["size"], 8):
        if a in cr.ext:
            crgot.setdefault(("e", cr.ext[a]), a)
        elif cr.slots.get(a) is not None:
            t = cr2se(cr.slots[a])
            if t is not None:
                crgot.setdefault(("t", t), a)
    ng = miss = 0
    for a in range(G["addr"], G["addr"] + G["size"], 8):
        key = ("e", se.ext[a]) if a in se.ext else (("t", se.slots[a]) if se.slots.get(a) is not None else None)
        if key in crgot:
            segs.append((a, crgot[key], 8)); ng += 1
        elif key is not None:
            miss += 1
        else:
            pass
    print("got slots mapped", ng, "unmatched", miss)
    segs.sort()

    # merge adjacent segments
    merged = []
    for s, c, n in segs:
        if merged and merged[-1][0] + merged[-1][2] == s and merged[-1][1] + merged[-1][2] == c:
            merged[-1] = (merged[-1][0], merged[-1][1], merged[-1][2] + n)
        elif merged and s < merged[-1][0] + merged[-1][2]:
            continue  # overlap: keep the first
        else:
            merged.append((s, c, n))
    segs = merged
    print("final segments", len(segs))
    with open(os.path.join(outdir, "segments.txt"), "w") as f:
        for s, c, n in segs:
            f.write(f"{s:x} {c:x} {n:x}\n")


if __name__ == "__main__":
    main()
