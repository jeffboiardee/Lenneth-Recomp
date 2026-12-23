#!/usr/bin/env python3
"""Step 4: reference voices and the speaker -> voice map.

Speaker labels for the game's clips:
  * the voice table (CNV_FNo2VoiceIndex, 0x8fe2a8) lists each character's battle voices as one block, in character
    id order (g_pCharacterName: Valkyrie, Freya, Arngrim, ... Brahms); a block starts with the character's
    battle-start lines (files 1526-1637). Every file of a row (main and alternates) is that character's.
  * event voices (files the field scripts play) get the speaker of the voiced line whose text their transcript
    matches (docs/unvoiced voiced lines), or of the line that names them explicitly (\\x0bvr).
  * the remaining event clips (NPCs and others) are clustered by speaker embedding into a pool of extra voices,
    each with a gender guess from its pitch.
Per voice, a reference of 6-11 s is assembled from its clearest clips (best transcription confidence, 1.5-10 s,
conversational event lines first, spell incantations last) into <work>/refs/<voice>.wav, with the transcript.
Outputs: <work>/voices.json ({voices: {name: {wav, text, gender, kind}}, level}), <work>/speakers.tsv
(speaker, voice, how), <work>/clip_speakers.tsv (file, speaker, how).
NPCs with no clips of their own get a pool voice of their gender, chosen by a hash of the name (stable between
runs).
"""
import argparse, csv, collections, difflib, hashlib, json, os, re, struct
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
VOICE_TABLE, VOICE_ROWS = 0x8fe2a8, 0x4da
NAMES = ['Valkyrie', 'Freya', 'Arngrim', 'Jelanda', 'Lawfer', 'Belenus', 'Llewelyn', 'Kashell', 'Janus', 'Nanami',
         'Yumei', 'Aelia', 'Jun', 'Lyseria', 'Badrach', 'Grey', 'Lorenta', 'Mystina', 'Shiho', 'Jayle', 'Suo', 'Gandar',
         'Lucian', 'Lezard', 'Brahms']
FEMALE_CHARS = {'Valkyrie', 'Freya', 'Jelanda', 'Nanami', 'Yumei', 'Aelia', 'Lyseria', 'Lorenta', 'Mystina', 'Shiho',
                'Platina', 'Claire', 'Celia', 'Hrist', 'Silmeria'}
ALIASES = {'Noble Vampire': 'Brahms', 'Vampire': 'Brahms', 'Lenneth': 'Valkyrie', 'Lezard Valeth': 'Lezard'}
SPELL = re.compile(r'\b(thy|thou|thee|ye|hark|lo)\b', re.I)


def norm(t):
    return re.sub(r'[^a-z ]', '', re.sub(r'\s+', ' ', t.lower())).strip()


def table_blocks(so):
    rows = [struct.unpack_from('<6h', so, VOICE_TABLE + 12 * i) for i in range(VOICE_ROWS)]
    starts = [0] + [i for i in range(1, len(rows)) if 1526 <= rows[i][0] <= 1637 and not 1526 <= rows[i - 1][0] <= 1637]
    lab, alt = {}, {}
    for k, s in enumerate(starts):
        if k >= len(NAMES):
            break
        e = starts[k + 1] if k + 1 < len(starts) else len(rows)
        for r in rows[s:e]:
            if r[0] > 0:
                lab.setdefault(r[0], NAMES[k])
            for f in r[2:]:
                if f > 0:
                    alt.setdefault(f, NAMES[k])
    return lab, alt


def pitch(path):
    import librosa
    y, sr = librosa.load(path, sr=16000)
    f0, vflag, _ = librosa.pyin(y, fmin=60, fmax=500, sr=sr)
    f0 = f0[~np.isnan(f0)]
    return float(np.median(f0)) if len(f0) else 0.0


def reverb_tail(path, sf):
    """Median decay tail of a clip in 10 ms frames: from the end of each loud run (peak - 15 dB) to silence
    (peak - 40 dB). Dry speech stops within ~150 ms; reverb and echo (caves, temples, the Seraphic Gate) ring
    for 200 ms and more, and a clone made from such a reference rings on every line."""
    y, sr = sf.read(path, dtype='float32')
    if y.ndim > 1:
        y = y.mean(1)
    hop = sr // 100
    n = len(y) // hop
    if n < 20:
        return None
    e = np.sqrt(np.mean(y[:n * hop].reshape(n, hop) ** 2, axis=1)) + 1e-9
    db = 20 * np.log10(e)
    pk = db.max()
    tails, i = [], 0
    while i < n:
        if db[i] > pk - 15 and (i + 1 >= n or db[i + 1] <= pk - 15):
            j = i + 1
            while j < n and pk - 40 < db[j] <= pk - 15:
                j += 1
            if j < n and db[j] <= pk - 40:
                tails.append(j - i)
            i = j
        else:
            i += 1
    return float(np.median(tails)) if tails else None


MIN_POOL = 6  # pool voices per gender, made up with pitch-shifted copies of the dry ones
POOL_SHIFTS = [-2, 2, -3, 3, -1, 1]  # semitones

MAX_TAIL = 20  # frames; clips above this are reverberant and never used as references


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', default=os.path.abspath(os.path.join(HERE, '..', '..')))
    ap.add_argument('--work', required=True)
    a = ap.parse_args()
    import soundfile as sf
    W = a.work
    so = open(os.path.join(a.repo, 'extracted/lib/arm64-v8a/libMyGame.so'), 'rb').read()
    clips = {int(r['file']): r for r in csv.DictReader(open(os.path.join(W, 'voices.tsv')), delimiter='\t')}
    tr = {int(r['file']): r for r in csv.DictReader(open(os.path.join(W, 'transcripts.tsv')), delimiter='\t',
                                                     quoting=csv.QUOTE_NONE)}
    z = np.load(os.path.join(W, 'embeddings.npz'))
    emb = {int(f): v / np.linalg.norm(v) for f, v in zip(z['files'], z['vecs'])}

    main_lab, alt_lab = table_blocks(so)
    label = {f: (s, 'voice table') for f, s in main_lab.items()}
    real = lambda sp: bool(re.fullmatch(r"[A-Z][a-z]{2,}( [A-Z][a-z]+)?", sp or ''))
    voiced = list(csv.DictReader(open(os.path.join(W, 'voiced.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE))
    for v in voiced:
        sp = ALIASES.get(v['speaker'], v['speaker'])
        for x in re.split(r'[ ,]+', v['voice_ids'] or ''):
            if x.isdigit() and int(x) in clips and int(x) not in label and real(sp):
                label[int(x)] = (sp, 'named by its line')
    cand = [(norm(v['text']), ALIASES.get(v['speaker'], v['speaker'])) for v in voiced if real(v['speaker'])]
    for f, r in tr.items():
        if f in label or not r['text']:
            continue
        t = norm(r['text'])
        if len(t) < 8:
            continue
        best = max(cand, key=lambda c: difflib.SequenceMatcher(None, t, c[0]).ratio(), default=None)
        if best and difflib.SequenceMatcher(None, t, best[0]).ratio() >= 0.72:
            label[f] = (best[1], 'transcript matches its line')

    # A row's alternate files (columns 2-5) are not always the same speaker (event lines reuse rows): keep one only
    # when its voice is close to the main files of that character.
    c0 = collections.defaultdict(list)
    for f, (sp, how) in label.items():
        if how == 'voice table' and f in emb:
            c0[sp].append(emb[f])
    c0 = {sp: np.mean(v, axis=0) / np.linalg.norm(np.mean(v, axis=0)) for sp, v in c0.items()}
    for f, sp in alt_lab.items():
        if f not in label and f in emb and sp in c0 and float(emb[f] @ c0[sp]) >= 0.80:
            label[f] = (sp, 'voice table (alternate, voice checked)')
    # An event clip matched by its text to a playable character must also sound like that character.
    for f, (sp, how) in list(label.items()):
        if how.startswith(('transcript', 'named')) and sp in c0 and f in emb and float(emb[f] @ c0[sp]) < 0.70:
            del label[f]
    # Speaker centroids, then the pool of other voices from unlabelled clips.
    by_spk = collections.defaultdict(list)
    for f, (s, _) in label.items():
        if f in emb:
            by_spk[s].append(f)
    cent = {s: np.mean([emb[f] for f in fs], axis=0) for s, fs in by_spk.items()}
    cent = {s: c / np.linalg.norm(c) for s, c in cent.items()}
    rest = [f for f in emb if f not in label and float(clips[f]['seconds']) >= 1.2 and f in tr
            and float(tr[f]['logprob']) > -0.7 and len(norm(tr[f]['text'])) >= 6
            and max((float(emb[f] @ c) for c in cent.values()), default=0) < 0.80]
    from sklearn.cluster import AgglomerativeClustering
    pool = {}
    if len(rest) >= 2:
        X = np.stack([emb[f] for f in rest])
        cl = AgglomerativeClustering(n_clusters=None, distance_threshold=0.30, metric='cosine',
                                     linkage='average').fit(X)
        groups = collections.defaultdict(list)
        for f, k in zip(rest, cl.labels_):
            groups[k].append(f)
        k = 0
        for g in sorted(groups.values(), key=lambda g: -sum(float(clips[f]['seconds']) for f in g)):
            if len(g) < 2 or sum(float(clips[f]['seconds']) for f in g) < 5:
                continue
            k += 1
            name = f'pool{k:02d}'
            for f in g:
                label[f] = (name, 'pool (embedding cluster)')
            pool[name] = g

    # References.
    os.makedirs(os.path.join(W, 'refs'), exist_ok=True)
    voices, levels = {}, []
    for s in sorted({s for s, _ in label.values()}):
        fs = [f for f, (x, _) in label.items() if x == s and f in tr and tr[f]['text']]
        def repeats(t):  # Whisper sometimes says a line twice
            w = norm(t).split()
            h = len(w) // 2
            return h >= 3 and w[:h] == w[h:2 * h]
        good = [f for f in fs if 1.5 <= float(clips[f]['seconds']) <= 10 and float(tr[f]['logprob']) > -0.55
                and len(norm(tr[f]['text'])) >= 6 and not repeats(tr[f]['text'])]
        # Dry clips only: a reverberant or echoing reference is cloned with its room.
        tails = {f: reverb_tail(os.path.join(W, 'voices', f'f{f}.wav'), sf) for f in good}
        good = [f for f in good if tails[f] is not None and tails[f] < MAX_TAIL]
        if not good:
            continue
        def rank(f):
            event = 0 if (f < 1526 or 1637 < f < 2018 or f > 2172) and label[f][1] != 'voice table' else 1
            spell = 1 if SPELL.search(tr[f]['text']) else 0
            return (spell, event, -float(tr[f]['logprob']))
        good.sort(key=rank)
        pick, tot = [], 0.0
        for f in good:
            d = float(clips[f]['seconds'])
            if tot + d > 11:
                continue
            pick.append(f)
            tot += d
            if tot >= 6:
                break
        parts, texts = [], []
        for f in pick:
            y, sr = sf.read(os.path.join(W, 'voices', f'f{f}.wav'), dtype='float32')
            parts += [y, np.zeros(int(0.3 * sr), dtype='float32')]
            texts.append(tr[f]['text'].strip())
            levels.append(float(np.sqrt((y ** 2).mean())))
        out = os.path.join(W, 'refs', f'{s}.wav')
        sf.write(out, np.concatenate(parts), sr)
        g = 'f' if s in FEMALE_CHARS else ('m' if s in NAMES or not s.startswith('pool') else
                                         ('f' if pitch(out) >= 170 else 'm'))
        voices[s] = dict(wav=out, text=' '.join(texts), seconds=round(tot, 2), gender=g, files=pick,
                         kind='pool' if s.startswith('pool') else 'character')

    # Most event clips that would make pool voices carry the scene's echo (the gaps between words never fall silent),
    # so few pool voices are dry. To keep the NPCs apart, each gender gets at least MIN_POOL pool voices: the dry ones,
    # then copies of them shifted in pitch (no echo added).
    import librosa
    for g in 'fm':
        base = sorted(n for n, v in voices.items() if v['kind'] == 'pool' and v['gender'] == g)
        have = len(base)
        for k, shift in enumerate(POOL_SHIFTS * len(base)):
            if have >= MIN_POOL or not base:
                break
            src = base[k % len(base)]
            name = f'{src}{"+" if shift > 0 else "-"}{abs(shift)}'
            if name in voices:
                continue
            y, sr = sf.read(voices[src]['wav'], dtype='float32')
            out = os.path.join(W, 'refs', f'{name}.wav')
            sf.write(out, librosa.effects.pitch_shift(y, sr=sr, n_steps=shift), sr)
            voices[name] = dict(voices[src], wav=out, shift=shift, base=src)
            have += 1

    # Speaker -> voice.
    lines = list(csv.DictReader(open(os.path.join(W, 'lines.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE))
    spk_g = {}
    for r in lines:
        if r['speaker']:
            spk_g.setdefault(r['speaker'], r['gender'])
    pools = {g: sorted(n for n, v in voices.items() if v['kind'] == 'pool' and v['gender'] == g) for g in 'fm'}
    with open(os.path.join(W, 'speakers.tsv'), 'w') as w:
        w.write('speaker\tvoice\thow\n')
        for sp in sorted(spk_g):
            s = ALIASES.get(sp, sp)
            if s in voices:
                w.write(f'{sp}\t{s}\town voice\n')
                continue
            g = 'f' if spk_g[sp] in ('f', 'c') else 'm'
            choices = pools[g] or pools['f' if g == 'm' else 'm']
            h = int(hashlib.md5(sp.encode()).hexdigest(), 16)
            w.write(f'{sp}\t{choices[h % len(choices)]}\tassigned ({g})\n')
    with open(os.path.join(W, 'clip_speakers.tsv'), 'w') as w:
        w.write('file\tspeaker\thow\n')
        for f in sorted(label):
            w.write(f'{f}\t{label[f][0]}\t{label[f][1]}\n')
    json.dump(dict(voices=voices, level=float(np.median(levels)) if levels else 0.08),
              open(os.path.join(W, 'voices.json'), 'w'), indent=1)
    c = collections.Counter(h for _, h in label.values())
    print('clip labels:', dict(c))
    print('voices:', len(voices), 'characters:', sum(v['kind'] == 'character' for v in voices.values()),
          'pool:', {g: len(p) for g, p in pools.items()})


if __name__ == '__main__':
    main()
