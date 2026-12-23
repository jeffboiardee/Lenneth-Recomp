#!/usr/bin/env python3
"""Step 5: synthesize the lines with zero-shot voice cloning into custom-voices/.

--engine f5 (default): F5-TTS, into custom-voices/ ("low" quality in vp-settings.ini audio.generated_voices_quality).
--engine chatterbox: Chatterbox (Resemble AI), into custom-voices/chatterbox/ ("high"); run it with the Python of a
separate venv that has chatterbox-tts (see custom-voices/README.md). Its delivery follows the reference less
slavishly; --exaggeration sets how expressive it is.

Reads <work>/lines.tsv (attrib.py), <work>/voices.json (refs.py: voice name -> reference wav + its transcript) and
<work>/speakers.tsv (refs.py: speaker -> voice name). Writes <out>/uv-<file>-<msg>.ogg (mono Vorbis, 24 kHz,
levelled to the game's voices) plus a hard link for every other place that shows the same line ("also at"), and
<out>/manifest.tsv. Resumable: lines whose file exists are skipped. Several worker processes share the work
(--procs; each loads its own model; device mps or cpu).
"""
import argparse, csv, hashlib, json, math, os, re, shutil, subprocess, sys, tempfile, time
from multiprocessing import Process, Queue

HERE = os.path.dirname(os.path.abspath(__file__))


def load_lines(work, cats, only_speakers=None, limit_files=None):
    out = []
    for r in csv.DictReader(open(os.path.join(work, 'lines.tsv')), delimiter='\t', quoting=csv.QUOTE_NONE):
        if r['category'] not in cats or not r['speaker']:
            continue
        if only_speakers and r['speaker'] not in only_speakers:
            continue
        if limit_files and not any(lo <= int(r['id'].split('-')[0]) <= hi for lo, hi in limit_files):
            continue
        out.append(r)
    return out


def tts_text(t):
    t = t.replace('...', '… ').replace('…', '... ')
    t = re.sub(r'\s+', ' ', t).strip()
    return t


def write_manifest(a, spk_voice):
    """Manifest of every generated line in the folder (written atomically, also during a run)."""
    tmp = os.path.join(a.out, 'manifest.tsv.part')
    with open(tmp, 'w') as w:
        w.write('id\tspeaker\tvoice\tcategory\ttext\n')
        for r in load_lines(a.work, {'char', 'char_ctx', 'narration'}):
            if os.path.exists(os.path.join(a.out, f"uv-{r['id']}.ogg")):
                w.write(f"{r['id']}\t{r['speaker']}\t{spk_voice.get(r['speaker'], '')}\t{r['category']}\t{r['text']}\n")
    os.replace(tmp, os.path.join(a.out, 'manifest.tsv'))


def worker(wid, q, done_q, a, voices, device):
    import numpy as np, soundfile as sf
    import torch
    if device == 'cpu':
        torch.set_num_threads(a.cpu_threads)
    if a.engine == 'chatterbox':
        from chatterbox.tts import ChatterboxTTS
        cb = ChatterboxTTS.from_pretrained(device=device)
    else:
        from f5_tts.api import F5TTS
        tts = F5TTS(device=device)
    while True:
        job = q.get()
        if job is None:
            break
        rid, voice, text = job
        v = voices[voice]
        dst = os.path.join(a.out, f'uv-{rid}.ogg')
        t0 = time.time()
        try:
            seed = int(hashlib.md5(f'{rid}:{a.seed_offset}'.encode()).hexdigest()[:6], 16)
            if a.engine == 'chatterbox':
                torch.manual_seed(seed)
                out = cb.generate(tts_text(text), audio_prompt_path=v['wav'], exaggeration=a.exaggeration,
                                  cfg_weight=a.cfg_weight)
                wav, sr = out.squeeze(0).detach().cpu().numpy(), cb.sr
            else:
                wav, sr, _ = tts.infer(ref_file=v['wav'], ref_text=v['text'], gen_text=tts_text(text), nfe_step=a.nfe,
                                       speed=v.get('speed', 1.0), remove_silence=False, seed=seed)
            wav = np.asarray(wav, dtype=np.float32)
            rms = math.sqrt(float((wav ** 2).mean()) or 1e-9)
            wav = wav * (a.level / rms)
            peak = float(np.abs(wav).max())
            if peak > 0.97:
                wav *= 0.97 / peak
            with tempfile.NamedTemporaryFile(suffix='.wav', delete=False, dir=a.out) as tf:
                tmp = tf.name
            sf.write(tmp, wav, sr)
            exe, codec = ogg_encoder()
            subprocess.run([exe, '-v', 'error', '-y', '-i', tmp, '-ac', '1', '-ar', '24000'] + codec + [dst + '.part.ogg'],
                           check=True)
            os.replace(dst + '.part.ogg', dst)
            os.remove(tmp)
            done_q.put((rid, True, time.time() - t0, len(wav) / sr))
        except Exception as e:  # keep going; the line is retried on the next run
            done_q.put((rid, False, str(e)[:200], 0))
    done_q.put(None)


_encoder = None


def ogg_encoder():
    """An ffmpeg with libvorbis (Homebrew's ffmpeg 9 has none; another install may), else libopus, also in .ogg."""
    global _encoder
    if _encoder is None:
        found = []
        for exe in [shutil.which('ffmpeg'), '/usr/local/bin/ffmpeg', '/opt/homebrew/bin/ffmpeg']:
            if exe and os.path.exists(exe) and exe not in found:
                found.append(exe)
        for exe in found:
            out = subprocess.run([exe, '-hide_banner', '-encoders'], capture_output=True, text=True).stdout
            if ' libvorbis ' in out:
                _encoder = (exe, ['-c:a', 'libvorbis', '-q:a', '5'])
                break
        else:
            _encoder = (found[0] if found else 'ffmpeg', ['-c:a', 'libopus', '-b:a', '48k'])
    return _encoder


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', default=os.path.abspath(os.path.join(HERE, '..', '..')))
    ap.add_argument('--work', required=True)
    ap.add_argument('--engine', choices=['f5', 'chatterbox'], default='f5')
    ap.add_argument('--out', default=None, help='default: <repo>/custom-voices (f5), <repo>/custom-voices/chatterbox')
    ap.add_argument('--exaggeration', type=float, default=0.55, help='chatterbox: emotion intensity (0.5 neutral)')
    ap.add_argument('--cfg-weight', type=float, default=0.5, help='chatterbox: pace / adherence (lower is slower)')
    ap.add_argument('--categories', default='char,narration', help='also char_ctx (speaker guessed from context)')
    ap.add_argument('--speakers', default='', help='comma list: only these speakers')
    ap.add_argument('--files', default='', help='file ranges, e.g. 3600-3699,4807')
    ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--procs', type=int, default=2)
    ap.add_argument('--device', default='mps')
    ap.add_argument('--cpu-procs', type=int, default=0, help='extra workers on the CPU, beside --procs on --device')
    ap.add_argument('--cpu-threads', type=int, default=3)
    ap.add_argument('--nfe', type=int, default=32)
    ap.add_argument('--level', type=float, default=0.0, help='target RMS (default: from voices.json)')
    ap.add_argument('--seed-offset', type=int, default=0, help='another seed, for lines check.py rejected')
    a = ap.parse_args()
    a.out = a.out or os.path.join(a.repo, 'custom-voices', *(['chatterbox'] if a.engine == 'chatterbox' else []))
    os.makedirs(a.out, exist_ok=True)
    for f in os.listdir(a.out):  # leftovers of an interrupted run
        if f.endswith('.part.ogg') or (f.startswith('tmp') and f.endswith('.wav')):
            os.remove(os.path.join(a.out, f))
    vj = json.load(open(os.path.join(a.work, 'voices.json')))
    voices = vj['voices']
    a.level = a.level or vj.get('level', 0.08)
    spk_voice = {r['speaker']: r['voice'] for r in csv.DictReader(open(os.path.join(a.work, 'speakers.tsv')), delimiter='\t')}
    files = []
    for part in filter(None, a.files.split(',')):
        lo, _, hi = part.partition('-')
        files.append((int(lo), int(hi or lo)))
    lines = load_lines(a.work, set(a.categories.split(',')), set(filter(None, a.speakers.split(','))), files)
    also = {}
    for r in csv.DictReader(open(os.path.join(a.repo, 'docs/unvoiced/all_lines.tsv')), delimiter='\t',
                            quoting=csv.QUOTE_NONE):
        if r['also_at']:
            also[r['id']] = r['also_at'].split()
    todo = [r for r in lines if not os.path.exists(os.path.join(a.out, f"uv-{r['id']}.ogg"))]
    if a.limit:
        todo = todo[:a.limit]
    print(f'{len(lines)} lines selected, {len(todo)} to make, {a.procs} workers on {a.device} + {a.cpu_procs} on cpu', flush=True)
    q, dq = Queue(), Queue()
    for r in todo:
        q.put((r['id'], spk_voice[r['speaker']], r['text']))
    nw = a.procs + a.cpu_procs
    for _ in range(nw):
        q.put(None)
    ps = [Process(target=worker, args=(i, q, dq, a, voices, a.device if i < a.procs else 'cpu')) for i in range(nw)]
    for p in ps:
        p.start()
    ended, n, fails, t_audio, t0 = 0, 0, 0, 0.0, time.time()
    while ended < nw:
        m = dq.get()
        if m is None:
            ended += 1
            continue
        rid, ok, t, dur = m
        if ok:
            n += 1
            t_audio += dur
            for other in also.get(rid, []):
                o = os.path.join(a.out, f'uv-{other}.ogg')
                if not os.path.exists(o):
                    os.link(os.path.join(a.out, f'uv-{rid}.ogg'), o)
        else:
            fails += 1
            print('FAIL', rid, t, flush=True)
        if n and n % 50 == 0 and ok:
            write_manifest(a, spk_voice)
        if (n + fails) % 25 == 0:
            el = time.time() - t0
            print(f'{n + fails}/{len(todo)}  {el:.0f}s elapsed, {t_audio:.0f}s audio, {el / max(1, n):.1f}s per line',
                  flush=True)
    for p in ps:
        p.join()
    write_manifest(a, spk_voice)
    print(f'made {n}, failed {fails}, {time.time() - t0:.0f}s', flush=True)


if __name__ == '__main__':
    main()
