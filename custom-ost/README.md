# Custom soundtrack

Put audio files here to play them instead of the game's music. Nothing in this folder is committed (see `.gitignore`).

A track is found by, in this order:

1. **A JSON file** in this folder (any name ending in `.json`) mapping Sound Mode track numbers to files:

   ```json
   { "1": "Out of Chaos.flac", "2": "albums/OST/02.ogg", "bgm-03": "/absolute/path/track3.mp3" }
   ```

   Keys are the track number as shown in **Collection > Sound Mode** (`"1"`, `"01"` or `"bgm-01"`). Paths are relative
   to this folder unless absolute.
2. **A file named after the track**: `bgm-01.flac`, `bgm-02.mp3`, ... (`bgm-1.ogg` also works). Formats: mp3, wav,
   flac, ogg.

Track numbers run from 1 to 75, in Sound Mode's order. A custom file plays from its start and loops as a whole, or,
with `LOOPSTART` and `LOOPLENGTH` (or `LOOPEND`) tags in samples (FLAC / Ogg comments, MP3 TXXX frames), plays its
intro once and then repeats that region. It loops only where the game's own track loops; the game's BGM volume
setting applies. When a track has no file here (or the file cannot be decoded), the game's own music
plays. Files can be added while the game runs; they are picked up the next time that track starts.

The game looks for this folder next to the executable, in the working directory, and at the source tree's root.
`VALKYRIE_CUSTOM_OST=<folder>` points it elsewhere; `VALKYRIE_CUSTOM_OST=0` turns custom music off.

## PS1 soundtrack

The game's music can be rendered from your own PlayStation disc into this folder, one file per Sound Mode track
(`bgm-01.flac` ... `bgm-75.flac`):

```sh
python3 matching/ps1_disc/music/make_music.py "/path/to/Valkyrie Profile - Disc 1.bin"
```

Either disc works (both carry the same music). It takes about 10 minutes with 10 cores and writes ~1 GB of FLAC;
`--format ogg` writes Vorbis instead (~3 MB a track), `--tracks 1,5-9` renders some tracks only, `--out DIR` writes
elsewhere. Needs `clang++`, `ffmpeg` and the Android data in `extracted/` (for the track list and levels). Each song
is played through the game's own sound driver (from the disc's boot executable, in a small MIPS interpreter) and the
driver's sound-chip writes are rendered by a model of the PS1 SPU. The files carry `LOOPSTART` / `LOOPLENGTH` tags
where the game's songs loop. Levels are matched to the Android tracks (3 dB lower, peaks limited). Details:
`matching/ps1_disc/README.md`, "Music". A file of your own for a track replaces the rendered one (same name), or
point a JSON map at it.
