"""Scores each mapped PS1 sound against its Android HCA (decoded with ffmpeg): loudness envelope correlation and
band-spectrum agreement. Usage: survey.py <disc1.bin> <disc2.bin> <soundData.cpk> <libMyGame.so> <workdir>"""
import sys, os, struct, subprocess, json
import numpy as np
sys.path.insert(0, os.path.dirname(__file__))
from vptoc import toc, entries
from spuadpcm import decode
from cpk import itoc

disc1, disc2, cpk_path, so_path, work = sys.argv[1:6]

def sound_pairs(so_path):
    so = open(so_path, 'rb').read()
    phoff = struct.unpack('<Q', so[0x20:0x28])[0]; n = struct.unpack('<H', so[0x38:0x3a])[0]
    for j in range(n):
        t, fl, o, v, pa, fs, ms, al = struct.unpack('<IIQQQQQQ', so[phoff + j * 56:phoff + j * 56 + 56])
        if t == 1 and v <= 0x8f6e78 < v + fs: off = o + 0x8f6e78 - v
    return [struct.unpack('<ii', so[off + j * 8:off + j * 8 + 8]) for j in range(0x9c7)]

def stream_of(data):
    """(data offset, ADPCM length) from the two-part header, or None."""
    h = struct.unpack('<I', data[:4])[0]
    if h + 0x20 > len(data): return None
    doff = h + struct.unpack('<H', data[h + 4:h + 6])[0]
    alen = struct.unpack('<I', data[h + 0x1c:h + 0x20])[0]
    if doff + 16 > len(data) or data[doff:doff + 16] != b'\0' * 16: return None
    return doff, min(alen, len(data) - doff)

def env(x, w=512):
    n = len(x) // w
    return np.sqrt((x[:n * w].reshape(n, w) ** 2).mean(1) + 1e-9)

def bands(x):
    X = np.abs(np.fft.rfft(x * np.hanning(len(x))))
    e = np.linspace(0, len(X), 9).astype(int)
    return np.array([X[e[i]:e[i + 1]].sum() for i in range(8)])

def main():
    d1, (w1, b1) = toc(disc1); d2, (w2, b2) = toc(disc2)
    E1, E2 = entries(w1, b1), entries(w2, b2)
    ent = itoc(cpk_path); cf = open(cpk_path, 'rb')
    results = {}
    for k, v in sound_pairs(so_path):
        if v in (8888, 9999) or k >= 5120 or v not in ent: continue
        src = (d1, E1[k]) if E1[k] else ((d2, E2[k]) if E2[k] else None)
        if src is None: continue
        data = src[0].sec(*src[1])
        r = {'file': k, 'id': v, 'hdr': struct.unpack('<I', data[:4])[0]}
        st = stream_of(data)
        o, fs, es = ent[v]; cf.seek(o); hca = cf.read(fs)
        if len(hca) < 16 or hca[:3] != b'HCA':
            r['status'] = 'nohca'; results[v] = r; continue
        rate = int.from_bytes(hca[13:16], 'big'); r['rate'] = rate; r['ch'] = hca[12]
        p = os.path.join(work, 't.hca'); open(p, 'wb').write(hca)
        raw = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-i', p, '-f', 's16le', '-ac', '1', '-'],
                             capture_output=True).stdout
        ref = np.frombuffer(raw, '<i2').astype(float)
        if st is None or r['ch'] != 1 or len(ref) < 2048:
            r['status'] = 'skip'; results[v] = r; continue
        doff, alen = st
        ps = np.array(decode(data[:doff + alen], doff, len(ref))[0], float)
        # align by envelope (the HCA starts later by its encoder delay)
        best = (-2, 0)
        for lag in range(0, 1600, 16):
            a = env(ps); b = env(ref[lag:])
            m = min(len(a), len(b))
            if m < 3: break
            c = np.corrcoef(a[:m], b[:m])[0, 1]
            if c > best[0]: best = (c, lag)
        r['env_corr'] = float(best[0]); r['lag'] = best[1]
        m = min(len(ps), len(ref) - best[1])
        ba, bb = bands(ps[:m]), bands(ref[best[1]:best[1] + m])
        mask = bb > bb.sum() * 0.02
        r['band_ratio'] = float(np.median(bb[mask] / (ba[mask] + 1e-9))) if mask.any() else 0
        r['status'] = 'ok' if best[0] > 0.9 and 0.7 < r['band_ratio'] < 1.4 else 'diff'
        results[v] = r
    json.dump(results, open(os.path.join(work, 'survey.json'), 'w'), indent=0)
    from collections import Counter
    print(Counter(r['status'] for r in results.values()))
    print(Counter((r['hdr'], r['status']) for r in results.values()).most_common(20))

main()
