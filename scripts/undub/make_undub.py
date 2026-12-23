#!/usr/bin/env python3
"""Undub: writes the Japanese voice lines from the player's own Japanese PS1 discs (Valkyrie Profile, SLPM-86379 /
SLPM-86380) into custom-undub/ as vo-<soundData ID>.flac, for the game's audio.undub switch (vp-settings.ini).
Nothing from the discs is kept anywhere else.

    make_undub.py <disc 1 image> [<disc 2 image>] [--out DIR] [--jobs N] [--format flac|ogg] [--force]

Images: .cue, .bin (raw 2352-byte sectors) or .iso (2048-byte sectors). Most lines are on both discs; give both for
every line (disc 1 alone has 87 % of them, disc 2 alone 90 %).

Each Android voice line (a soundData.cpk ID) is paired with a file of the Japanese VALKYRIE.BIN by jp_voice_map.tsv
(made by matching/ps1_disc/undub_align.py from the US discs' file numbers, which the Android table
CCD::fileNoToSoundCpkIdx uses, aligned with the Japanese discs' file table). A voice file is one PS1 SPU ADPCM
sample with a short header; it is decoded at its SPU pitch (22642, 15999 or 11315 Hz) and written as FLAC (or Ogg
Vorbis) with ffmpeg, which must be on PATH.

It also writes se-373.wav to se-376.wav: Lenneth's own grunts and cries in the field and in battle are system sound
effects 201-204, which differ between the releases. They are rendered by running the disc's own sound driver
(jp_sfx/, needs numpy; scipy too if an effect uses reverb); --no-sfx leaves them out."""
import argparse, os, struct, subprocess, sys, time
from multiprocessing import Pool

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..'))
MAP = os.path.join(HERE, 'jp_voice_map.tsv')
JP_EXES = ('SLPM_863.79', 'SLPM_863.80')

# ---- disc images --------------------------------------------------------------------------------------------------


class Disc:
    """User data (2048 bytes) of the sectors of a MODE2/2352 .bin, or of a 2048-byte .iso; a .cue names its .bin."""

    def __init__(self, path):
        if path.lower().endswith('.cue'):
            path = self._bin_of_cue(path)
        self.path = path
        self.f = open(path, 'rb')
        size = os.fstat(self.f.fileno()).st_size
        head = self.f.read(16)
        self.raw = size % 2352 == 0 and head[:12] == b'\x00' + b'\xff' * 10 + b'\x00'
        self.ssize, self.skip = (2352, 24) if self.raw else (2048, 0)

    @staticmethod
    def _bin_of_cue(cue):
        for line in open(cue, encoding='utf-8', errors='replace'):
            line = line.strip()
            if line.upper().startswith('FILE'):
                name = line[4:].strip()
                name = name[1:name.rindex('"')] if name.startswith('"') else name.rsplit(' ', 1)[0]
                return os.path.join(os.path.dirname(os.path.abspath(cue)), name)
        raise ValueError('%s: no FILE line' % cue)

    def sec(self, lba, n=1):
        if not self.raw:
            self.f.seek(lba * 2048)
            return self.f.read(n * 2048)
        self.f.seek(lba * 2352)
        raw = self.f.read(n * 2352)
        return b''.join(raw[i * 2352 + 24:i * 2352 + 24 + 2048] for i in range(len(raw) // 2352))

    def root_files(self):
        """Names -> (lba, size) of the files in the ISO9660 root directory."""
        pvd = self.sec(16)
        if pvd[1:6] != b'CD001':
            raise ValueError('%s: not a PlayStation data disc (no ISO9660 volume)' % self.path)
        lba, size = struct.unpack_from('<I', pvd, 158)[0], struct.unpack_from('<I', pvd, 166)[0]
        d = self.sec(lba, (size + 2047) // 2048)
        out, p = {}, 0
        while p < len(d):
            n = d[p]
            if n == 0:
                p = (p // 2048 + 1) * 2048
                continue
            name = d[p + 33:p + 33 + d[p + 32]].decode('ascii', 'replace').split(';')[0]
            out[name] = struct.unpack_from('<I', d, p + 2)[0], struct.unpack_from('<I', d, p + 10)[0]
            p += n
        return out


def bcd(x):
    return (x >> 4) * 10 + (x & 15)


def file_table(disc):
    """VALKYRIE.BIN's file table (0x6400 bytes at LBA 150, scrambled; same key on the US and Japanese discs):
    index -> (lba, sectors)."""
    raw = disc.sec(150, 13)
    w = list(struct.unpack_from('<5120I', raw, 0))
    b = bytearray(raw[0x5000:0x6400])
    k, M = 0x64283921, 0xffffffff
    for i in range(5120):
        w[i] ^= k
        k = (k ^ (k << 1)) & M
        b[i] ^= k & 0xff
        k = ((~k) & M) ^ 0x64283921
    out = {}
    for i, e in enumerate(w):
        if e:
            m, s, f, hi = e & 0xff, (e >> 8) & 0xff, (e >> 16) & 0xff, e >> 24
            out[i] = ((bcd(m) * 60 + bcd(s)) * 75 + bcd(f) - 150, (hi << 8) | b[i])
    return out


# ---- voice files ----------------------------------------------------------------------------------------------------

FILTERS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))
# SPU pitch by the tone's note byte (the three the voice files use; others by semitones from 0xf4).
PITCH = {0xf4: 0x837, 0xee: 0x5ce, 0xe8: 0x41b}


def parse_voice(data):
    """(sample rate, ADPCM bytes) of a voice file: u32 header size h (0x1c-0x28, the sequence that plays the tone),
    u32 0x80000004; at h a tone record: u16 +4 offset of the ADPCM data from h, +0x1c ADPCM length, +0x21 note."""
    if len(data) < 0x60:
        return None
    h, magic = struct.unpack_from('<II', data, 0)
    if magic != 0x80000004 or h not in (0x1c, 0x20, 0x24, 0x28):
        return None
    start = h + struct.unpack_from('<H', data, h + 4)[0]
    length = struct.unpack_from('<I', data, h + 0x1c)[0]
    note = data[h + 0x21]
    pitch = PITCH.get(note, round(0x837 * 2 ** (((note - 0xf4 + 128) % 256 - 128) / 12)))
    adpcm = data[start:start + length]
    if not adpcm:
        return None
    return round(pitch * 44100 / 4096), adpcm


def decode_adpcm(adpcm):
    """PS1 SPU ADPCM -> 16-bit mono PCM (bytes), played straight through to the first end flag."""
    out = bytearray()
    s1 = s2 = 0
    pack = struct.Struct('<h').pack
    for o in range(0, len(adpcm) - 15, 16):
        sf, fl = adpcm[o], adpcm[o + 1]
        shift = sf & 15
        shift = shift if shift <= 12 else 9
        flt = sf >> 4
        f0, f1 = FILTERS[flt if flt <= 4 else 0]
        for i in range(28):
            nib = (adpcm[o + 2 + (i >> 1)] >> ((i & 1) << 2)) & 15
            v = ((nib << 12) - ((nib & 8) << 13)) >> shift
            v += (s1 * f0 + s2 * f1 + 32) >> 6
            v = -32768 if v < -32768 else 32767 if v > 32767 else v
            out += pack(v)
            s2, s1 = s1, v
        if fl & 1:
            break
    return bytes(out)


# ---- main ----------------------------------------------------------------------------------------------------------


def read_map(path=MAP):
    rows = []
    for line in open(path):
        if line.strip() and not line.startswith('#'):
            p = line.split()
            rows.append((int(p[0]), int(p[1])))
    return rows


G = {}


def init(paths, out, fmt, force):
    G['discs'] = []
    for p in paths:
        d = Disc(p)
        G['discs'].append((d, file_table(d)))
    G.update(out=out, fmt=fmt, force=force)


def one(job):
    cpk_id, n = job
    out = os.path.join(G['out'], 'vo-%d.%s' % (cpk_id, G['fmt']))
    if os.path.exists(out) and not G['force']:
        return cpk_id, 'kept', 0.0
    for d, toc in G['discs']:
        if n in toc:
            lba, sectors = toc[n]
            v = parse_voice(d.sec(lba, sectors))
            break
    else:
        return cpk_id, 'missing', 0.0
    if v is None:
        return cpk_id, 'bad', 0.0
    rate, adpcm = v
    pcm = decode_adpcm(adpcm)
    codec = ['-c:a', 'libvorbis', '-q:a', '6'] if G['fmt'] == 'ogg' else ['-c:a', 'flac', '-compression_level', '8']
    tmp = out + '.tmp.' + G['fmt']
    subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 's16le', '-ar', str(rate), '-ac', '1', '-i', '-'] + codec +
                   ['-metadata', 'comment=Valkyrie Profile (PS1, Japan) VALKYRIE.BIN file %d' % n, tmp],
                   input=pcm, check=True)
    os.replace(tmp, out)
    return cpk_id, 'written', len(pcm) / 2 / rate


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('discs', nargs='+', help='Japanese disc images (.cue / .bin / .iso), disc 1 and/or disc 2')
    ap.add_argument('--out', default=os.path.join(REPO, 'custom-undub'))
    ap.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument('--format', choices=('flac', 'ogg'), default='flac')
    ap.add_argument('--force', action='store_true', help='rewrite files that exist')
    ap.add_argument('--no-sfx', action='store_true', help="leave out Lenneth's voice effects (se-373 to se-376)")
    a = ap.parse_args()

    for p in a.discs:
        d = Disc(p)
        names = d.root_files()
        exe = [n for n in names if n in JP_EXES]
        if 'VALKYRIE.BIN' not in names or not exe:
            other = [n for n in names if n.startswith(('SLUS', 'SLES', 'SLPM', 'SCPS'))]
            sys.exit('%s: not a Japanese Valkyrie Profile disc (%s)' % (p, ', '.join(other) or 'no game executable'))
        print('%s: %s, %d files' % (os.path.basename(d.path), exe[0], len(file_table(d))))
    rows = read_map()
    os.makedirs(a.out, exist_ok=True)
    t0 = time.time()
    counts, secs = {}, 0.0
    with Pool(a.jobs, initializer=init, initargs=(a.discs, a.out, a.format, a.force)) as pool:
        for i, (cpk_id, status, s) in enumerate(pool.imap_unordered(one, rows, chunksize=8)):
            counts[status] = counts.get(status, 0) + 1
            secs += s
            if (i + 1) % 250 == 0:
                print('  %d / %d' % (i + 1, len(rows)), flush=True)
    print('%s: %s (%.0f s of audio written, %.0f s)' % (a.out, ', '.join('%d %s' % (v, k) for k, v in
                                                       sorted(counts.items())), secs, time.time() - t0))
    if counts.get('missing'):
        print('missing: those lines are on the other disc; run again with both discs')
    if not a.no_sfx:
        write_voice_sfx(a.discs[0], a.out, a.force)


# Lenneth's voice in the system sound effects: effect number -> soundData ID 172 + n.
VOICE_SFX = (201, 202, 203, 204)
SFX_PEAK = 0.966  # the level the custom-sfx renders are normalised to


def write_voice_sfx(disc_path, out, force):
    """Renders effects 201-204 from a Japanese disc into out/se-<ID>.wav (16-bit stereo 44.1 kHz)."""
    import wave
    try:
        import numpy as np
        sys.path.insert(0, HERE)
        from jp_sfx.driver import Renderer
    except ImportError as e:
        print("sound effects: skipped (%s); Lenneth's grunts stay English. pip install numpy, then run again" % e)
        return
    todo = [n for n in VOICE_SFX if force or not os.path.exists(os.path.join(out, 'se-%d.wav' % (172 + n)))]
    if not todo:
        print('sound effects: se-%d to se-%d already there' % (172 + VOICE_SFX[0], 172 + VOICE_SFX[-1]))
        return
    r = Renderer(Disc(disc_path))
    for n in todo:
        y = r.render(n)
        if y is None:
            print('sound effects: effect %d plays nothing; se-%d left out' % (n, 172 + n))
            continue
        y = np.round(y / np.abs(y).max() * SFX_PEAK * 32767).astype('<i2')
        path = os.path.join(out, 'se-%d.wav' % (172 + n))
        with wave.open(path + '.part', 'wb') as w:
            w.setnchannels(2); w.setsampwidth(2); w.setframerate(44100); w.writeframes(y.tobytes())
        os.replace(path + '.part', path)
        print('sound effects: %s (%.2f s)' % (path, len(y) / 44100))


if __name__ == '__main__':
    main()
