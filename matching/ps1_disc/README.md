# PS1 disc import (research)

Goal: let players optionally pull the original PS1 sound effects from their own discs (.bin/.cue, .iso, .chd)
to replace the Android port's low-bitrate HCA re-encodes. Nothing from the discs is shipped.

## Disc layout (SLUS-01156 / SLUS-01179, NTSC-U)

- One MODE2/2352 data track. ISO9660 holds `SYSTEM.CNF`, the executable (`SLUS_011.56` / `SLUS_011.79`) and
  `VALKYRIE.BIN` (all game data, starting at LBA 150).
- `VALKYRIE.BIN` starts with a scrambled file table, 0x6400 bytes: 5120 u32 entries, then 5120 bytes. The boot
  executable unscrambles it at 0x80011de4 (`vptoc.decrypt`): key starts at 0x64283921; per entry
  `word ^= k; k ^= k << 1; byte ^= k & 0xff; k = ~k ^ 0x64283921`.
- Entry i: bytes 0..2 of the word are the file's absolute BCD MSF (minute, second, frame; LBA = MSF - 150),
  byte 3 is the high byte of its size in sectors, and byte i of the byte array is the low byte. A zero word is no
  file. Disc 1 has 4473 files (last index 4859), disc 2 4452 (last 4866); shared indices hold identical data.

## Mapping to the Android sounds

- `CCD::fileNoToSoundCpkIdx` (Android, table at 0x8f6e78, 2503 pairs) maps a file number to an ID in
  `soundData.cpk` (8888 / 9999 are markers). File numbers are the PS1 `VALKYRIE.BIN` indices: 2299 of the 2422
  sound pairs exist on the discs; the other 123 (numbers above 4866) are PSP / Android additions.
- `soundData.cpk` is ID-only (ITOC); files are laid out by ascending ID from `ContentOffset` (`cpk.itoc`).
- Sound files: a small header (first u32 = header size 0x1c / 0x20 / 0x24 / 0x28, or 0x98 / 0x5c for banks of
  several samples), records like `14 00 00 00 nn 00 03 40 83 00 ..`, then PS1 SPU ADPCM (the usual zero block
  first). For the 0x1c header the ADPCM length is at +0x38 and the data starts at +0x48.
- 1406 pairs match the HCA's sample count exactly (e.g. file 1542 -> ID 379, 24528 samples at 22642 Hz). The HCA
  rates are SPU pitches: 0x837 = 22642 Hz, 0x5ce = 15999 Hz, 0x41b = 11315 Hz.
- The other 893 have longer HCAs: their headers carry two or more regions (loops), which the Android encoder
  rendered out. Matching them means decoding the ADPCM with its loop flags to the HCA's length.

## Validation (survey.py)

`survey.py` decodes every pair (PS1 rendered through its loop flags to the HCA's length; HCA with ffmpeg) and
compares loudness envelopes and band spectra: 2265 of 2299 agree. The waveforms themselves correlate poorly
(0.4-0.8): the low-bitrate HCA keeps each band's level but not its phase. The 25 that differ are three runs of
neighbouring files (2086-2097, 354-365, 1004-1007), probably sounds the game shapes further (pitch envelopes, key
zones); 9 IDs are not HCA files. `spuadpcm.py` is the decoder.

## In the game

- `native_port/ps1/`: disc reading (.cue / .bin / .iso), the file table, the import with the same checks against
  the player's own soundData.cpk (envelope correlation, level, zero-crossing rate), and the cache
  (`ps1_sounds.bin` in the save folder: ADPCM keyed by a hash of the HCA file).
- `audio/sound_mixer.cpp`: an HCA with a cached PS1 sound plays the PS1 sound, rendered to the HCA's length and
  looped at the HCA's loop points.
- Import: `valkyrie_game --import-ps1 <disc images>`, or drop the images on the window (title shows progress).
  Discs can be imported one at a time (earlier sounds are kept). F9 switches the PS1 sounds on / off;
  `VALKYRIE_PS1_SOUNDS=0` disables them.
- With both discs: 2221 distinct sounds (2647 of the 3241 non-music IDs) come from the PS1 discs; no system sound
  effects. The content search (`xsearch/`, table in `native_port/ps1/ps1_extra_sounds.inc`) adds ~10 distinct sounds: most IDs it matched hold
  byte-identical copies of HCAs already covered (the cache is keyed by HCA content, so those were replaced already).
- Content matches are also checked by band spectrum (0-5 kHz, correlation >= 0.98; the game's own file-table pairs all
  score >= 0.994): the envelope test alone accepted 29 wrong sounds, among them all 9 system sound effects.
- The system sound effects come from a resident bank in the 159 sectors after VALKYRIE.BIN's file table (not in the
  table; 48 SPU samples at 0x22550-0x37000 of that area). The sound driver builds each effect from these samples
  (pitch, envelopes, layering), so no single sample matches; the Android copies are cut off at ~5.6 kHz.

## System sound effects from the sound driver (disc only)

The system SE are rendered by running the game's own sound driver (from the player's boot executable) in a MIPS
interpreter and feeding its SPU register writes to an SPU model (psx-spx: ADPCM, pitch counter, Gaussian
interpolation, ADSR, reverb). Everything comes from the disc; no save state is needed.

- `VALKYRIE.BIN` 0x24000: resident tone table. Header `u32 total, u16 header size (0x550), u16 0x14, u32 1`, then 48
  entries of 28 bytes (ADSR, sample offset, loop offset, tuning). The game copies them to the driver's bank slot 6
  (`ctx+0x1d40`, SPU base 0x1010; offsets + 0x1010), terminated by `ffffffff`.
- `VALKYRIE.BIN` 0x24550: the 48-sample ADPCM bank, uploaded to SPU RAM 0x1010 (byte-identical to a save state's SPU RAM).
- `VALKYRIE.BIN` 0x39000: SLZ type 1 block (0x33c8 bytes unpacked): the effect programs. Its first u32 is the offset of
  the 212-entry int16 offset table; registered with `0x80014620(ctx, block)` (ctx+0x38 = block+4, ctx+0x3c = table).
- SLZ (tri-Ace): 16-byte header `"SLZ", type, u32 packed, u32 unpacked, u32 next`. Decoder at 0x800122c0 in the boot
  executable. Type 1: flag byte (LSB first, 1 = literal), else 2 bytes: distance `b0 | (b1 & 15) << 8`, length
  `(b1 >> 4) + 3`, distance 0 ends. Type 2: same, but length field 15 is a fill: distance < 0x100 → `count = distance
  + 0x13`, value = next byte; else `count = (distance >> 8) + 3`, value = distance & 0xff.
- Driver (boot executable, same bytes on both discs): init `0x80014a6c(ctx)` (ctx 0x800964b4 in the game), play
  `0x80019b70(ctx, se, pan, vol)` (the game's wrapper passes vol 0x7e40 at full SE volume), tick `0x80015398(ctx)`,
  tick rate `0x80015294` from the music tempo at ctx+0x53 (root counter 2 target at ctx+0x58, clock 4233600 Hz;
  effect timing is scaled to it). The init needs `malloc` (0x80013104).
- Reverb: libspu Studio Large preset at 0x8002bdb8 in the boot executable, depth 0x6400, work area 0xf204 (x8).
  The driver enables reverb per effect (e.g. select yes, highlight and cancel no).
- Android ID = 172 + effect number (checked by duration and spectrum). Of the 212 effects: 34 play nothing with only the
  resident bank (they need a bank the game loads elsewhere, e.g. battle), 28 loop until stopped, 118 match the Android
  sound's band spectrum at >= 0.9. The other ~59 play the same notes as in a save state but differ from the Android
  recordings (some by about an octave), so they stay Android for now.

## Music (rendered by the sound driver, disc only)

`music/make_music.py <disc image>` renders the 75 Sound Mode tracks into `custom-bgm/` as `bgm-01.flac` ...
`bgm-75.flac` (FLAC with loop tags; see `custom-bgm/README.md`). Both discs hold the same music files.

- Files: `VALKYRIE.BIN` 2212-2291, one per entry of the Android `CCD::changeBGMNo` table (0x8f6bf0, 80 x {file,
  soundData ID}; entry i is file 2212 + i). Android swaps entries 32 and 46 for PSP-era files 1491 / 1490 (on the
  PS1 disc those are code); the PS1 songs are 2244 and 2258 (their loop lengths match the Android tracks).
- Layout: u32 offset of the wave block; at +4 an SLZ type 1 sequence; the wave block has the resident bank's layout
  (u32 total, s16 header size, byte +7 bank slot - 6, tone table at +0xc, then SPU ADPCM).
- The PS1 loader (field overlay at 0x80059800 in a field RAM image) reads the file, calls
  `send_wave(ctx, file + u32[0], 0, 0)` (0x80019060: tone table into the bank slot, samples to SPU RAM 0x18000 by
  `SpuSetTransferStartAddr` 0x8001d940 / `SpuWrite` 0x8001d8e0), unpacks the sequence in steps (0x8001ab48 /
  0x8001ac1c) and calls `start_music(ctx, sequence)` (0x8001a5f8). The tick (0x80015398) then runs the sequencer;
  tick rate = 4233600 / u16 [ctx+0x58] Hz (104 Hz for the first track).
- `music/capture.py` does the same in the MIPS interpreter (`music/mips.py`, `music/ps1drv.py`, with the SPU transfer
  hooked) and records the driver's SPU register writes per tick. Loop candidates: the 24 track records (0x58 bytes
  at ctx+0x9c) repeat exactly after one period (sub-periods where every read pointer, +4, already repeats; the
  start moved back while they repeat); and the period within 1 % of the Android HCA's loop length over which most
  tracks' read pointers repeat (some songs have parts that cycle on their own, e.g. track 49, whose whole state
  only repeats at the LCM); failing both, the period most tracks' own loops divide (track 3: parts at 78.7 s,
  86.2 s and 3.7 s, while the Android loop is 71.2 s). A state that cycles while no read pointer moves is an ending, as is 5 s without change.
  Track 1: period 9216 ticks = 88.58 s, the Android HCA's loop length to the sample.
- `music/spu_render.cpp` renders the writes (psx-spx SPU: ADPCM, pitch counter, Gaussian interpolation, ADSR,
  sweep volumes, reverb at 22.05 kHz with half-band resampling). The file's loop region starts 5 s after the loop
  start, so notes and reverb from the intro have died away. `make_music.py` keeps the first candidate whose two
  ends sound the same (the 0.5 s after each differ by < 1 % RMS); if none does (a voice that runs free of the
  sequence, or parts that loop on their own), it uses the last (Android-length or most tracks') one and the renderer crossfades the
  last 2048 samples into the audio before the loop start. Against the Android track: band spectra correlate 0.98-0.99 with no pitch offset,
  onsets within 30 ms; the PS1 render is slightly darker (Gaussian interpolation).
- Level: the Android track's RMS minus 3 dB, with a 2 ms look-ahead limiter (no added delay) at -0.3 dBFS.
- Not modelled: pitch modulation and noise voices (the renderer reports their use).

## Japanese voices (Undub, disc only)

`scripts/undub/make_undub.py <JP disc 1> <JP disc 2>` writes the Japanese voice lines into `custom-undub/` as
`vo-<soundData ID>.flac` (see `custom-undub/README.md`; the game's `audio.undub` switch plays them).

- Discs: SLPM-86379 / SLPM-86380 (NTSC-J). Same layout as the US discs: `VALKYRIE.BIN` at LBA 150, the same scrambled
  file table and key. 4590 / 4575 files (last index 4976 / 4983); 4984 distinct numbers over both discs (US: 4867).
- Voice files are single sound files like the US ones (no XA streaming): header size 0x1c-0x28 (`u32 h`, `u32
  0x80000004`, the sequence that plays the tone), then at `h` a tone record: `u16 +4` offset of the ADPCM from `h`
  (0x2c), `+0x1c` ADPCM length, `+0x21` note: 0xf4 / 0xee / 0xe8 = SPU pitch 0x837 / 0x5ce / 0x41b (22642 / 15999 /
  11315 Hz; this byte alone predicts the Android HCA's rate for 1412 of 1414 US voice files).
- Numbering: the Japanese release keeps ~120 voice files the US release dropped (extra enemy battle lines, spell
  chants in more parts), so most files sit 66, 117 or 123 numbers later and a few runs differ in length.
- The battle voice table: `VALKYRIE.BIN` file 1 (SLZ type 2) holds 1242 u16 file numbers, every character's and
  enemy's battle lines; on the US disc it is exactly the first column of the Android `CNV_FNo2VoiceIndex` table
  (0x8fe2a8) except the 32 entries the Android port moved to PSP files. The Japanese file 1 has the same table, same
  length and order, with Japanese file numbers, so it pairs those files directly.
- `undub_align.py` (needs both releases' discs and the Android `.so`) pairs the rest by aligning the two file
  tables: the table's pairs and identical files are anchors, the runs between them are aligned by dynamic
  programming on file kind and line length. That pairs 2270 IDs (every Android voice ID whose US file is a voice
  file; 1242 files through the battle voice table). The Android `CNV_FNo2VoiceIndex` rows add 621 IDs: the alternate
  soundData IDs battles actually play (columns 2-5, mostly the same recording again, e.g. 3441 = file 1526 "To my
  side, my noble Einherjar!") and the 32 rows moved to PSP files; each gets the Japanese file of its row. Result:
  `scripts/undub/jp_voice_map.tsv`, 2891 IDs. Disc 1 holds 87 % of those files, disc 2 90 %.
- Checks: Japanese vs Android line length correlate at 0.89 (log seconds; 73 % within 1.5x: the languages differ in
  length). Whisper (small, Japanese) on samples, read against the English transcripts: 68 of 69 random event lines
  (aligned part) say the same thing (one unclear); of 25 random battle-table lines, 21 clearly match (spell names in
  katakana, the same lines) and 4 are taunts localized freely; 12 of 13 spell names that an earlier, duration-only
  alignment had wrong now match. The duration-only alignment missed 237 battle-table files, which is why the table
  is used.
- ~250 Android IDs in the voice range have no Japanese file (PSP / Android additions and other sounds): they stay
  English.

## What stays the Android HCA

soundData.cpk: IDs 0-167 are the music (75 Sound Mode tracks, `soundTable` at 0xaccd68; stereo 44.1 kHz, ~235 kbps),
172-378 the system sound effects (`CCD::seNoToSoundCpkIdx` = SE + 172; mono 44.1 kHz, ~30 kbps), 379-3526 the voices
(`CCD::voiceNoToSoundCpkIdx` = voice + 379) and other sounds.

- ~200 system sound effects: the PS1 builds them in its sound driver; 94 are rendered into `custom-sfx/` (above). The music is
  rendered from the disc by `music/make_music.py` (above) for the custom soundtrack folder.
- ~376 voices with no match on the discs (compressed there, or added in the PSP release: not settled).
- 123 table sounds whose file numbers do not exist on the PS1 discs (PSP / Android additions), and ~65 that differ.

Players can replace the music with their own files instead: `custom-bgm/README.md`.

## Next

- `.chd` images (libchdr).
- The 57 that differ: look at what the game does to them.
