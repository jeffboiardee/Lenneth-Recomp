#!/usr/bin/env python3
"""Step 6: intelligibility check. Transcribes each generated uv-*.ogg with faster-whisper and compares it with the
line it should say (word similarity, 0-1). Writes <out>/qa.tsv; --delete-below X removes files under X (and their
"also at" hard links) so that `synth.py --seed-offset N` makes them again with another seed."""
import argparse, csv, difflib, os, re
from multiprocessing import Pool

_m = None


def init(device):
    global _m
    from faster_whisper import WhisperModel
    _m = WhisperModel('small.en', device=device, compute_type='int8' if device == 'cpu' else 'default', cpu_threads=2)


def norm(t):
    return re.sub(r'[^a-z ]', ' ', t.lower()).split()


def job(j):
    rid, path, text = j
    segs, _ = _m.transcribe(path, language='en', beam_size=5, condition_on_previous_text=False)
    heard = ' '.join(s.text.strip() for s in segs)
    return rid, difflib.SequenceMatcher(None, norm(text), norm(heard)).ratio(), heard


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', required=True, help='the custom-voices folder')
    ap.add_argument('--procs', type=int, default=2)
    ap.add_argument('--device', default='mps')
    ap.add_argument('--delete-below', type=float, default=0.0)
    a = ap.parse_args()
    man = list(csv.DictReader(open(os.path.join(a.out, 'manifest.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE))
    jobs = [(r['id'], os.path.join(a.out, f"uv-{r['id']}.ogg"), r['text']) for r in man
            if os.path.exists(os.path.join(a.out, f"uv-{r['id']}.ogg"))]
    with Pool(a.procs, initializer=init, initargs=(a.device,)) as p:
        res = p.map(job, jobs, chunksize=4)
    res.sort()
    bad = [r for r in res if r[1] < a.delete_below]
    with open(os.path.join(a.out, 'qa.tsv'), 'w') as w:
        w.write('id\tscore\theard\n')
        for rid, sc, heard in res:
            w.write(f'{rid}\t{sc:.2f}\t{heard}\n')
    if a.delete_below:
        ino = {os.stat(os.path.join(a.out, f'uv-{rid}.ogg')).st_ino for rid, _, _ in bad}
        for f in os.listdir(a.out):
            p = os.path.join(a.out, f)
            if f.startswith('uv-') and f.endswith('.ogg') and os.stat(p).st_ino in ino:
                os.remove(p)
    scores = [r[1] for r in res]
    print(f'{len(res)} checked, median {sorted(scores)[len(scores) // 2] if scores else 0:.2f}, '
          f'{sum(s >= 0.8 for s in scores)} >= 0.8, {len(bad)} below {a.delete_below}')


if __name__ == '__main__':
    main()
