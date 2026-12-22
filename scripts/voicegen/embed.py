#!/usr/bin/env python3
"""Step 2b: a speaker embedding (Resemblyzer, 256-d) for every decoded clip of at least 0.6 s.
Output: <work>/embeddings.npz (files, vectors). Resumable."""
import argparse, csv, os
import numpy as np


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--work', required=True)
    a = ap.parse_args()
    # Resemblyzer ships its encoder weights in the pip package as an old-format torch pickle.
    os.environ.setdefault("TORCH_FORCE_NO_WEIGHTS_ONLY_LOAD", "1")
    import torch
    torch.backends.mkldnn.enabled = False  # its oneDNN LSTM fails on this CPU ("could not create a primitive")
    from resemblyzer import VoiceEncoder, preprocess_wav
    enc = VoiceEncoder('cpu')
    out = os.path.join(a.work, 'embeddings.npz')
    have = {}
    if os.path.exists(out):
        z = np.load(out)
        have = dict(zip(z['files'].tolist(), z['vecs']))
    for r in csv.DictReader(open(os.path.join(a.work, 'voices.tsv')), delimiter='\t'):
        f = int(r['file'])
        if f in have or float(r['seconds']) < 0.6:
            continue
        wav = preprocess_wav(os.path.join(a.work, 'voices', f'f{f}.wav'))
        if len(wav) < 16000 * 0.4:
            continue
        have[f] = enc.embed_utterance(wav)
    files = np.array(sorted(have))
    np.savez(out, files=files, vecs=np.stack([have[f] for f in files]))
    print(len(files), 'embeddings')


if __name__ == '__main__':
    main()
