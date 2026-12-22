#!/usr/bin/env python3
"""Step 2: transcribe every decoded clip with faster-whisper (CPU int8 or MPS), in parallel worker processes.
Output: <work>/transcripts.tsv (file, seconds, avg log-prob, text). Resumable: files already listed are skipped."""
import argparse, csv, os
from multiprocessing import Pool

_model = None


def init(model, threads, device):
    global _model
    from faster_whisper import WhisperModel
    _model = WhisperModel(model, device=device, compute_type='int8' if device == 'cpu' else 'default',
                          cpu_threads=threads)


def work(job):
    f, path, sec = job
    segs, _ = _model.transcribe(path, language='en', beam_size=5, vad_filter=False, condition_on_previous_text=False)
    segs = list(segs)
    text = ' '.join(s.text.strip() for s in segs).strip()
    lp = sum(s.avg_logprob for s in segs) / len(segs) if segs else -9
    return f, sec, lp, text.replace('\t', ' ').replace('\n', ' ')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--work', required=True)
    ap.add_argument('--model', default='small.en')
    ap.add_argument('--procs', type=int, default=5)
    ap.add_argument('--threads', type=int, default=2)
    ap.add_argument('--device', default='cpu', help='cpu, or mps (experimental in ctranslate2)')
    a = ap.parse_args()
    out = os.path.join(a.work, 'transcripts.tsv')
    done = set()
    if os.path.exists(out):
        done = {r['file'] for r in csv.DictReader(open(out), delimiter='\t', quoting=csv.QUOTE_NONE)}
    jobs = []
    for r in csv.DictReader(open(os.path.join(a.work, 'voices.tsv')), delimiter='\t'):
        if r['file'] in done or float(r['seconds']) < 0.3:
            continue
        jobs.append((r['file'], os.path.join(a.work, 'voices', f"f{r['file']}.wav"), r['seconds']))
    new = not os.path.exists(out)
    with open(out, 'a') as w, Pool(a.procs, initializer=init, initargs=(a.model, a.threads, a.device)) as p:
        if new:
            w.write('file\tseconds\tlogprob\ttext\n')
        for i, (f, sec, lp, text) in enumerate(p.imap_unordered(work, jobs, chunksize=4)):
            w.write(f'{f}\t{sec}\t{lp:.3f}\t{text}\n')
            w.flush()
            if i % 200 == 0:
                print(i, len(jobs), flush=True)
    print('done', len(jobs))


if __name__ == '__main__':
    main()
