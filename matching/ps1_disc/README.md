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

## Next

1. Decoder: PS1 ADPCM with loop flags, the header variants, banks.
2. Validate against the decoded HCA (correlation), per pair.
3. Import: read .bin/.cue, .iso, .chd (libchdr); write decoded PCM to a cache in the save folder; the mixer
   prefers a cached sample for an ID when present.
