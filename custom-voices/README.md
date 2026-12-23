# Custom voices

Voice files that the game plays in place of, or in addition to, its own voice lines. Nothing in this folder is
committed (see `.gitignore`).

- `vo-<soundData ID>.{wav,flac,ogg,mp3}`: replaces a line the game already voices (vp-settings.ini
  `audio.undubbed_voices`; `VALKYRIE_TRACE_VOICES=1` logs each line's ID).
- `uv-<file>-<msg>.{wav,flac,ogg,mp3}`: a voice for a line the game shows without one. The id is the scene file and
  message id from `docs/unvoiced/` (`scripts/unvoiced`). Playing these needs the game-side hook and its vp-settings
  option.

## Generated voices for the unvoiced lines

`scripts/voicegen/` makes `uv-*.ogg` files for the dialogue lines that have no voice in the game. It clones each
character's voice from the game's own voice clips. Everything is made on your machine from your copy of the game;
the files are for your own use and must not be shared (they imitate the original voice cast).

```sh
python3.11 -m venv ../voicegen-venv
../voicegen-venv/bin/pip install f5-tts faster-whisper resemblyzer soundfile "setuptools<80"
scripts/voicegen/run_all.sh                       # everything: about 2-3 hours on an M-series Mac
scripts/voicegen/run_all.sh --files 3600-3699     # some scene files only
scripts/voicegen/run_all.sh --categories char,narration,char_ctx   # also the lines whose speaker is a guess
```

`manifest.tsv` lists every generated line (id, speaker, voice used, category, text) and `qa.tsv` the
intelligibility check (Whisper's transcript of each file and its word match with the line). Details:
`scripts/voicegen/README.md`.

Models (downloaded on first use, kept outside the repo):

| Model | Use | Licence |
|---|---|---|
| F5-TTS v1 Base (SWivid/F5-TTS) | voice cloning | code MIT; weights CC BY-NC 4.0 (non-commercial) |
| Vocos mel 24 kHz (charactr/vocos-mel-24khz) | F5-TTS vocoder | MIT |
| Chatterbox (ResembleAI/chatterbox) | voice cloning, `--engine chatterbox` (own venv: `pip install chatterbox-tts`), into `chatterbox/` | MIT |
| Whisper small.en via faster-whisper | transcripts, check | MIT |
| Resemblyzer | speaker embeddings | Apache-2.0 |
