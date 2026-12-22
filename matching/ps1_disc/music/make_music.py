#!/usr/bin/env python3
# Renders the game's music from the player's own PS1 disc into a folder of Sound Mode tracks (bgm-NN.flac), for
# the custom soundtrack loader (native_port/audio/custom_ost.h). Nothing from the disc is kept anywhere else.
#
#   make_music.py <disc image (.bin / .cue / .iso)> [--out DIR] [--tracks 1,2,5-9] [--jobs N]
#
# Each track: the song's VALKYRIE.BIN file is played through the game's own sound driver (capture.py, run in a MIPS
# interpreter), the driver's SPU writes are rendered by spu_render (built here with clang++), the level is matched
# to the Android release's version of the track (minus --headroom-db, with a look-ahead limiter for the peaks),
# and the result is written as FLAC (44.1 kHz, 16-bit; --format ogg for Vorbis) with LOOPSTART / LOOPLENGTH tags (in samples) for looping
# songs. Tracks are found from the Android data: Sound Mode's soundTable (75 soundData.cpk IDs) and
# CCD::changeBGMNo's table (entry i is PS1 file 2212 + i; the Android table swaps entries 32 and 46 for PSP files).
import argparse, array, math, os, struct, subprocess, sys, tempfile, time
from multiprocessing import Pool

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.dirname(HERE))

SO = 'extracted/lib/arm64-v8a/libMyGame.so'
CPK = 'extracted/assets/soundData.cpk'
SOUND_TABLE = 0xaccd68      # 75 x {soundData.cpk ID, seconds, play count} (.data)
BGM_TABLE = 0x8f6bf0        # 80 x {file number, soundData.cpk ID} (.rodata)
FIRST_MUSIC_FILE = 2212


def file_offset(so, vaddr):
    """File offset of a vaddr, from the ELF program headers."""
    phoff, = struct.unpack_from('<Q', so, 0x20)
    phentsize, phnum = struct.unpack_from('<HH', so, 0x36)
    for i in range(phnum):
        p_type, _, p_offset, p_vaddr, _, p_filesz = struct.unpack_from('<IIQQQQ', so, phoff + i * phentsize)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return vaddr - p_vaddr + p_offset
    raise ValueError(hex(vaddr))


def track_map(repo):
    so = open(os.path.join(repo, SO), 'rb').read()
    st = [struct.unpack_from('<3i', so, file_offset(so, SOUND_TABLE) + 12 * i) for i in range(75)]
    bt = [struct.unpack_from('<2i', so, file_offset(so, BGM_TABLE) + 8 * i) for i in range(80)]
    index = {cpk: i for i, (_, cpk) in enumerate(bt)}
    out = []
    for k, (cpk, seconds, count) in enumerate(st, 1):
        i = index.get(cpk)
        out.append(dict(track=k, cpk=cpk, file=None if i is None else FIRST_MUSIC_FILE + i, seconds=seconds))
    return out


def hca_info(repo, cpk_id):
    """(RMS, loop length in seconds or None) of the Android track, decoded with ffmpeg."""
    import cpk
    path = os.path.join(repo, CPK)
    r = cpk.itoc(path)
    off, size, _ = r[cpk_id]
    with open(path, 'rb') as f:
        f.seek(off)
        d = f.read(size)
    j = d.find(b'fmt\x00')
    rate = int.from_bytes(d[j + 5:j + 8], 'big')
    k = d.find(b'loop', 0, 0x200)
    loop = None
    if k >= 0:
        a, b = int.from_bytes(d[k + 4:k + 8], 'big'), int.from_bytes(d[k + 8:k + 12], 'big')
        loop = (b - a) * 1024 / rate
    p = subprocess.run(['ffmpeg', '-v', 'error', '-f', 'hca', '-i', '-', '-f', 'f32le', '-ac', '2', '-ar', '44100',
                        '-'], input=d, capture_output=True, check=True)
    x = array.array('f', p.stdout)[::7]
    return math.sqrt(sum(v * v for v in x) / max(1, len(x))), loop


def build_renderer(work):
    exe = os.path.join(work, 'spu_render')
    src = os.path.join(HERE, 'spu_render.cpp')
    if not os.path.exists(exe) or os.path.getmtime(exe) < os.path.getmtime(src):
        subprocess.run(['clang++', '-std=c++17', '-O2', '-o', exe, src], check=True)
    return exe


G = {}


def init(disc, repo, work, exe, args):
    from ps1drv import Game
    G.update(game=Game(disc), repo=repo, work=work, exe=exe, args=args)


def one(t):
    from capture import capture, write_evt
    a = G['args']
    k, n = t['track'], t['file']
    t0 = time.time()
    evt = os.path.join(G['work'], 'bgm-%02d.evt' % k)
    f32 = os.path.join(G['work'], 'bgm-%02d.f32' % k)
    wav = os.path.join(G['work'], 'bgm-%02d.wav' % k)
    out = os.path.join(a.out, 'bgm-%02d.%s' % (k, 'ogg' if a.format == 'ogg' else 'flac'))
    try:
        hrms, hloop = hca_info(G['repo'], t['cpk'])
        cap = capture(G['game'], n, hint_s=hloop)
        write_evt(evt, cap)
        rate = 4233600 / cap['targets'][-1]
        # Loop candidates, shortest first: keep the first that loops seamlessly, else the last (crossfaded by the
        # renderer: the loop near the Android length when only most tracks repeat, or a voice runs free).
        cands = cap['candidates'] or [(0, 0)]
        for ci, (ls, per) in enumerate(cands):
            r = subprocess.run([G['exe'], evt, f32, '--loop-tail-seconds', str(a.tail), '--loop', str(ls), str(per)],
                               capture_output=True, text=True, check=True)
            s = dict(zip(r.stdout.split()[::2], r.stdout.split()[1::2]))
            if per == 0 or float(s['seam_diff']) < 0.01:
                break
        cap['period'] = per
        rms = float(s['rms'])
        gain = hrms / rms * 10 ** (-a.headroom_db / 20) if rms > 0 else 1.0
        p = subprocess.run([G['exe'], '--post', f32, wav, str(gain), str(10 ** (-0.3 / 20))], capture_output=True,
                           text=True, check=True)
        codec = ['-c:a', 'libvorbis', '-q:a', '8'] if a.format == 'ogg' else ['-c:a', 'flac', '-compression_level', '8']
        cmd = ['ffmpeg', '-v', 'error', '-y', '-i', wav] + codec + [
               '-metadata', 'title=Valkyrie Profile (PS1) - Sound Mode %02d' % k,
               '-metadata', 'comment=Rendered from the player\'s own disc (VALKYRIE.BIN file %d)' % n]
        la, lb = int(s['loop_start']), int(s['loop_end'])
        if cap['period']:
            cmd += ['-metadata', 'LOOPSTART=%d' % la, '-metadata', 'LOOPLENGTH=%d' % (lb - la)]
        tmp = out + '.tmp' + os.path.splitext(out)[1]
        subprocess.run(cmd + [tmp], check=True)
        os.replace(tmp, out)
        for f in (evt, f32, wav):
            os.remove(f)
        ploop = cap['period'] / rate if cap['period'] else None
        return dict(track=k, file=n, ok=True, secs=int(s['samples']) / 44100, loop=ploop, hloop=hloop,
                    seam=float(s['seam_diff']), gain=gain, post=p.stdout.strip(), took=time.time() - t0)
    except Exception as e:  # report and go on with the other tracks
        return dict(track=k, file=n, ok=False, err='%s: %s' % (type(e).__name__, e), took=time.time() - t0)


def parse_tracks(spec):
    out = set()
    for part in spec.split(','):
        a, _, b = part.partition('-')
        out.update(range(int(a), int(b or a) + 1))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('disc')
    ap.add_argument('--repo', default=REPO, help='checkout with extracted/ (the Android data)')
    ap.add_argument('--out', default=None, help='output folder (default: <repo>/custom-ost)')
    ap.add_argument('--tracks', default=None)
    ap.add_argument('--jobs', type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument('--tail', type=float, default=5.0, help='seconds between the loop start and the loop region')
    ap.add_argument('--format', choices=('flac', 'ogg'), default='flac', help='flac (lossless, ~11 MB a track) or '
                    'ogg (Vorbis q8, ~3 MB)')
    ap.add_argument('--headroom-db', type=float, default=3.0, help='level below the Android track (dB RMS)')
    a = ap.parse_args()
    a.out = a.out or os.path.join(a.repo, 'custom-ost')
    os.makedirs(a.out, exist_ok=True)
    tracks = [t for t in track_map(a.repo) if a.tracks is None or t['track'] in parse_tracks(a.tracks)]
    work = tempfile.mkdtemp(prefix='vp-music-')
    exe = build_renderer(work)
    todo = [t for t in tracks if t['file'] is not None]
    for t in tracks:
        if t['file'] is None:
            print('track %02d: soundData %d has no PS1 file' % (t['track'], t['cpk']))
    todo.sort(key=lambda t: -t['seconds'])  # longest first
    with Pool(a.jobs, initializer=init, initargs=(a.disc, a.repo, work, exe, a)) as p:
        for r in p.imap_unordered(one, todo):
            if r['ok']:
                print('track %02d (file %d): %.1f s, loop %s (Android %s), seam %.4f, gain %.2f, %s [%.0f s]' % (
                    r['track'], r['file'], r['secs'], '%.2f s' % r['loop'] if r['loop'] else 'none',
                    '%.2f s' % r['hloop'] if r['hloop'] else 'none', r['seam'], r['gain'], r['post'], r['took']),
                    flush=True)
            else:
                print('track %02d (file %d): FAILED %s' % (r['track'], r['file'], r['err']), flush=True)
    try:
        os.remove(exe)
        os.rmdir(work)
    except OSError:
        pass


if __name__ == '__main__':
    main()
