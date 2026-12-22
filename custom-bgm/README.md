# PS1 soundtrack

The game's music rendered from your own PlayStation disc, one file per Sound Mode track (`bgm-01.flac` ...
`bgm-75.flac`). Nothing in this folder is committed (see `.gitignore`); the files are made on your machine:

```sh
python3 matching/ps1_disc/music/make_music.py "/path/to/Valkyrie Profile - Disc 1.bin"
```

(either disc works: both carry the same music). It takes about 10 minutes with 10 cores and writes ~1 GB of FLAC;
`--format ogg` writes Vorbis instead (~3 MB a track). `--tracks 1,5-9` renders some tracks only; `--out DIR`
writes elsewhere. Needs `clang++`, `ffmpeg` and the Android data in `extracted/` (for the track list and levels).

How: each song is played through the game's own sound driver (from the disc's boot executable, run in a small MIPS
interpreter), and the driver's sound-chip writes are rendered by a model of the PS1 SPU (sample decoding, Gaussian
interpolation, envelopes, reverb). Songs loop where the game's do (seamlessly, or for a few with a short crossfade): the files carry `LOOPSTART` / `LOOPLENGTH` tags, which the
game follows (intro once, then the loop). Levels are matched to the Android tracks (3 dB lower, peaks limited).
Details: `matching/ps1_disc/README.md`, "Music".

The game plays a track from here when `custom-ost/` has no file for it (your own picks win), and only for tracks the
game would play from soundData.cpk. `VALKYRIE_CUSTOM_BGM=<folder>` points elsewhere; `VALKYRIE_CUSTOM_BGM=0` turns
this folder off.
