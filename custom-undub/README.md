# Undub (Japanese voices)

With **Undub** on (vp-settings.ini `audio.undub`, or the setting in the game's menu), the game plays the original
Japanese voice track from the PlayStation release instead of the English one. The voice files come from your own
Japanese discs; none are included, and nothing in this folder is committed (see `.gitignore`).

## Making the files

You need the Japanese PS1 discs of Valkyrie Profile (SLPM-86379 and SLPM-86380) as disc images (`.cue` / `.bin`,
or `.iso`), Python 3 and ffmpeg.

```sh
python3 scripts/undub/make_undub.py "Valkyrie Profile (Japan) (Disc 1).cue" "Valkyrie Profile (Japan) (Disc 2).cue"
```

This writes `vo-<soundData ID>.flac` here, one per voice line (2891 lines, about 2.5 hours of audio, 270 MB; about a minute on
several cores). Give both discs: each holds only part of the lines (disc 1 about 87 %, disc 2 about 90 %). Options:
`--out DIR` (another folder), `--format ogg`, `--jobs N`, `--force` (rewrite files that exist).

## How it plays

- Every voice line the game plays (story scenes, battles, the Voice Collection) looks for `vo-<ID>.*` here; lines
  without a file keep the English voice. The ~250 Android IDs in the voice range with no PS1 counterpart (lines added
  in the PSP release, other sounds) stay English.
- Your own files in `custom-voices/` (`audio.undubbed_voices`) win over these.
- Generated voices for unvoiced lines (`audio.generated_voices`) do not play while Undub is on.
- The game looks for this folder next to the executable, in the working directory, and at the source tree's root.
  `VALKYRIE_CUSTOM_UNDUB=<folder>` points it elsewhere; `VALKYRIE_CUSTOM_UNDUB=0` turns Undub off.

## Sound effects

Some system sound effects differ between the releases: Lenneth's own grunts and cries, in the field and dungeons
(attacks and jumps: `se-373`, `se-374`) and in battle (`se-373` to `se-376`), are sound effects 201-204. With Undub
on, a `se-<soundData ID>.*` file here plays instead of the one in `custom-sfx/` and the game's own sound (same naming
and formats as `custom-sfx/`, see its README). `make_undub.py` writes these four too (`se-373.wav` to `se-376.wav`,
needs numpy; `--no-sfx` leaves them out), rendered from the Japanese disc by `scripts/undub/jp_sfx/`: the same sound-driver renderer as the `custom-sfx/` files
(the Japanese `VALKYRIE.BIN` keeps the tone table at 0x23800 and the effect programs at 0x38000, the US one at
0x24000 and 0x39000; the driver code is the same), peak-normalised like them.

## How lines are paired

The Android game names each voice line by its soundData.cpk ID and keeps a table from the US PS1 discs' file
numbers to those IDs. The Japanese discs number their files differently (they keep ~120 voice files the US release
dropped). `scripts/undub/jp_voice_map.tsv` pairs each ID with its Japanese file; it was made by
`matching/ps1_disc/undub_align.py` from the game's own battle voice table (same layout on both releases; the
Android copy of it also gives the alternate IDs battles play) and an alignment of the two discs' file tables. See `matching/ps1_disc/README.md`.
