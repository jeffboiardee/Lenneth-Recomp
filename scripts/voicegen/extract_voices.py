#!/usr/bin/env python3
"""Step 1: decode the game's voice clips (soundData.cpk HCA) to 24 kHz mono WAV in the work folder.

The voice list is the game's voice table (CNV_FNo2VoiceIndex, 0x8fe2a8: 0x4da rows of 6 int16 PS1 file numbers;
column 0 the main file, 2-5 alternates, column 1 an index) plus the other files CCD::fileNoToSoundCpkIdx's table (0x8f6e78, 0x9c7
{file number, soundData.cpk index} pairs) gives each file's archive entry.
Output: <work>/voices/f<file>.wav and <work>/voices.tsv (file, cpk index, table row, column, seconds).
"""
import argparse, os, struct, subprocess, sys
from multiprocessing import Pool

HERE = os.path.dirname(os.path.abspath(__file__))
VOICE_TABLE, VOICE_ROWS = 0x8fe2a8, 0x4da
FNO_TABLE, FNO_ROWS = 0x8f6e78, 0x9c7


def voice_files(so):
    rows = [struct.unpack_from('<6h', so, VOICE_TABLE + 12 * i) for i in range(VOICE_ROWS)]
    fno = {}
    for i in range(FNO_ROWS):
        k, v = struct.unpack_from('<2i', so, FNO_TABLE + 8 * i)
        fno[k] = v
    out = {}
    for r, row in enumerate(rows):
        for c, f in enumerate(row):
            if c == 1 or f <= 0 or f in out or f not in fno:
                continue
            out[f] = (fno[f], r, c)
    # Event voices the field scripts name directly (the \x0bvr ids) are not all in the voice table: take every other
    # mapped file too, except the music (2212-2291, CCD::changeBGMNo's files) and sound effect banks; clips that are
    # not speech are dropped later by duration / transcript.
    for f, idx in fno.items():
        if f not in out and not 2212 <= f <= 2291:
            out[f] = (idx, -1, -1)
    return out


def decode(job):
    cpk_path, off, size, dst = job
    if os.path.exists(dst):
        return dst, True
    with open(cpk_path, 'rb') as f:
        f.seek(off)
        d = f.read(size)
    p = subprocess.run(['ffmpeg', '-v', 'error', '-y', '-f', 'hca', '-i', '-', '-ac', '1', '-ar', '24000', dst],
                       input=d, capture_output=True)
    return dst, p.returncode == 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', default=os.path.abspath(os.path.join(HERE, '..', '..')))
    ap.add_argument('--work', required=True)
    ap.add_argument('--jobs', type=int, default=os.cpu_count())
    a = ap.parse_args()
    sys.path.insert(0, os.path.join(a.repo, 'matching', 'ps1_disc'))
    import cpk
    so = open(os.path.join(a.repo, 'extracted/lib/arm64-v8a/libMyGame.so'), 'rb').read()
    cpk_path = os.path.join(a.repo, 'extracted/assets/soundData.cpk')
    toc = cpk.itoc(cpk_path)
    files = voice_files(so)
    os.makedirs(os.path.join(a.work, 'voices'), exist_ok=True)
    jobs, meta = [], []
    for f, (idx, r, c) in sorted(files.items()):
        if idx not in toc or toc[idx][1] == 0:
            continue
        off, size, _ = toc[idx]
        dst = os.path.join(a.work, 'voices', f'f{f}.wav')
        jobs.append((cpk_path, off, size, dst))
        meta.append((f, idx, r, c, dst))
    with Pool(a.jobs) as p:
        ok = dict(p.map(decode, jobs))
    import wave
    with open(os.path.join(a.work, 'voices.tsv'), 'w') as w:
        w.write('file\tcpk\trow\tcol\tseconds\n')
        for f, idx, r, c, dst in meta:
            if not ok.get(dst):
                continue
            with wave.open(dst) as wv:
                sec = wv.getnframes() / wv.getframerate()
            w.write(f'{f}\t{idx}\t{r}\t{c}\t{sec:.2f}\n')
    print(f'{sum(ok.values())} of {len(jobs)} voice clips decoded')


if __name__ == '__main__':
    main()
