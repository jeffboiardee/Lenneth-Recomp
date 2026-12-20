"""Finds PS1 sources for the soundData.cpk HCAs that CCD::fileNoToSoundCpkIdx does not map.

Step 1 (hca): decodes every unmapped mono HCA with ffmpeg -> <work>/hca.npz (id -> PCM, rate).
Step 2 (scan): scans every VALKYRIE.BIN file of both discs for SPU ADPCM streams (a zero block, then valid blocks up
to an end flag) -> <work>/streams.json [(disc, file, offset, blocks, loop?)].
Step 3 (match): pairs each HCA with streams of the same sample count (or, for loops, the HCA longer), checked like
survey.py (loudness envelope and band spectrum) -> <work>/matches.json.

Usage: unpaired.py <step> <disc1.bin> <disc2.bin> <soundData.cpk> <libMyGame.so> <work>"""
import sys, os, struct, subprocess, json
import numpy as np
sys.path.insert(0, os.path.dirname(__file__))
from vptoc import toc, entries
from spuadpcm import decode
from cpk import itoc

step, disc1, disc2, cpk_path, so_path, work = sys.argv[1:7]


def sound_pairs():
    so = open(so_path, 'rb').read()
    phoff = struct.unpack('<Q', so[0x20:0x28])[0]; n = struct.unpack('<H', so[0x38:0x3a])[0]
    for j in range(n):
        t, fl, o, v, pa, fs, ms, al = struct.unpack('<IIQQQQQQ', so[phoff + j * 56:phoff + j * 56 + 56])
        if t == 1 and v <= 0x8f6e78 < v + fs: off = o + 0x8f6e78 - v
    return [struct.unpack('<ii', so[off + j * 8:off + j * 8 + 8]) for j in range(0x9c7)]


def env(x, w=512):
    n = len(x) // w
    return np.sqrt((x[:n * w].reshape(n, w) ** 2).mean(1) + 1)


def bands(x):
    s = np.abs(np.fft.rfft(x[:1 << int(np.log2(max(len(x), 2)))])) ** 2
    e = np.array_split(s, 16)
    return np.array([b.sum() for b in e])


def step_hca():
    paired = {v for k, v in sound_pairs() if v not in (8888, 9999)}
    ent = itoc(cpk_path); cf = open(cpk_path, 'rb')
    out = {}
    p = os.path.join(work, 't.hca')
    for i, (o, fs, es) in sorted(ent.items()):
        if i in paired: continue
        cf.seek(o); h = cf.read(fs)
        if h[:3] != b'HCA' or h[12] != 1: continue
        rate = int.from_bytes(h[13:16], 'big')
        open(p, 'wb').write(h)
        raw = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-i', p, '-f', 's16le', '-ac', '1', '-'],
                             capture_output=True).stdout
        out[f'{i}'] = np.frombuffer(raw, '<i2')
        out[f'r{i}'] = np.array([rate])
    np.savez(os.path.join(work, 'hca.npz'), **out)
    print(len(out) // 2, 'HCAs')


def valid_blocks(a):
    """a: (n,16) uint8. Mask of plausible ADPCM blocks."""
    sf, fl = a[:, 0], a[:, 1]
    return ((sf >> 4) <= 4) & ((sf & 15) <= 12) & ((fl & 0xf8) == 0) & (fl != 5)


def step_scan():
    found = []
    seen = set()
    for di, path in enumerate((disc1, disc2)):
        d, (w, b) = toc(path); E = entries(w, b)
        for k, e in enumerate(E):
            if e is None or (k in seen and di == 1): continue
            seen.add(k)
            data = d.sec(*e)
            n = len(data) // 16
            if n < 3: continue
            a = np.frombuffer(data[:n * 16], np.uint8).reshape(n, 16)
            zero = ~a.any(1)
            ok = valid_blocks(a)
            end = (a[:, 1] & 1).astype(bool) & ok
            ends = np.nonzero(end)[0]
            # stream: a zero block z, then blocks z+1..e all valid, e = first end flag after z
            for z in np.nonzero(zero)[0]:
                j = np.searchsorted(ends, z + 1)
                if j >= len(ends): break
                e2 = ends[j]
                if e2 - z < 4 or not ok[z + 1:e2 + 1].all(): continue
                if zero[z + 1]: continue  # runs of zeros: take the last one
                loop = bool(a[e2, 1] & 2)
                found.append((di, k, int(z) * 16, int(e2 - z + 1), loop))
        print(path, len(found), flush=True)
    json.dump(found, open(os.path.join(work, 'streams.json'), 'w'))


def step_match():
    H = np.load(os.path.join(work, 'hca.npz'))
    streams = json.load(open(os.path.join(work, 'streams.json')))
    by_len = {}
    for s in streams: by_len.setdefault(s[3] * 28, []).append(s)
    discs = []
    for path in (disc1, disc2):
        d, (w, b) = toc(path); discs.append((d, entries(w, b)))
    cache = {}

    def data_of(di, k):
        if (di, k) not in cache: cache[(di, k)] = discs[di][0].sec(*discs[di][1][k])
        return cache[(di, k)]

    def score(ps, ref):
        best = (-2, 0)
        for lag in range(0, 1600, 16):
            a = env(ps); b2 = env(ref[lag:])
            m = min(len(a), len(b2))
            if m < 3: break
            c = np.corrcoef(a[:m], b2[:m])[0, 1]
            if c > best[0]: best = (c, lag)
        m = min(len(ps), len(ref) - best[1])
        ba, bb = bands(ps[:m]), bands(ref[best[1]:best[1] + m])
        mask = bb > bb.sum() * 0.02
        ratio = float(np.median(bb[mask] / (ba[mask] + 1e-9))) if mask.any() else 0
        return float(best[0]), ratio

    results = {}
    ids = sorted(int(k) for k in H.files if not k.startswith('r'))
    for i in ids:
        ref = H[str(i)].astype(float)
        if len(ref) < 2048: results[i] = {'status': 'short'}; continue
        # candidates: same sample count (allow the encoder's few-sample slack), else looping streams shorter
        cands = []
        for L in range(len(ref) - 56, len(ref) + 57, 28): cands += by_len.get(L, [])
        best = None
        for s in cands[:40]:
            di, k, off, nb, loop = s
            data = data_of(di, k)
            ps = np.array(decode(data[:off + nb * 16], off, len(ref))[0], float)
            c, r = score(ps, ref)
            if best is None or c > best[0]: best = (c, r, s)
        if best is None:
            results[i] = {'status': 'nolen', 'n': len(ref)}
        else:
            ok = best[0] > 0.9 and 0.5 < best[1] < 2
            results[i] = {'status': 'ok' if ok else 'diff', 'corr': best[0], 'ratio': best[1], 'src': best[2],
                          'n': len(ref), 'ncand': len(cands)}
    json.dump(results, open(os.path.join(work, 'matches.json'), 'w'))
    from collections import Counter
    print(Counter(r['status'] for r in results.values()))


{'hca': step_hca, 'scan': step_scan, 'match': step_match}[step]()
