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

## What stays the Android HCA

soundData.cpk: IDs 0-167 are the music (75 Sound Mode tracks, `soundTable` at 0xaccd68; stereo 44.1 kHz, ~235 kbps),
172-378 the system sound effects (`CCD::seNoToSoundCpkIdx` = SE + 172; mono 44.1 kHz, ~30 kbps), 379-3526 the voices
(`CCD::voiceNoToSoundCpkIdx` = voice + 379) and other sounds.

- Music and ~200 system sound effects: the PS1 builds them in its sound driver from sequences and instrument samples;
  nothing on the disc is a recording. Replacing them means emulating that driver and the SPU.
- ~376 voices with no match on the discs (compressed there, or added in the PSP release: not settled).
- 123 table sounds whose file numbers do not exist on the PS1 discs (PSP / Android additions), and ~65 that differ.

Players can replace the music with their own files instead: `custom-ost/README.md`.

## Next

- `.chd` images (libchdr).
- The 57 that differ: look at what the game does to them.
