# Finding PS1 sounds by content

For soundData.cpk sounds that `CCD::fileNoToSoundCpkIdx` does not map (voices the game plays by voice number, and
mapped files holding several samples), the PS1 source is found by its loudness envelope. Output:
`native_port/ps1/ps1_extra_sounds.inc`. Set `WORK` (a scratch folder) and `SOUND_CPK` first; numpy is needed.

1. `../unpaired.py hca <disc1.bin> <disc2.bin> <soundData.cpk> <libMyGame.so> $WORK`: the unmapped HCAs, decoded
   (`$WORK/unp/hca.npz`; the script writes to `<work>`, so pass `$WORK/unp`).
2. `flat.py $WORK <disc1.bin> <disc2.bin>`: every VALKYRIE.BIN file once, end to end (`flat.bin`, `flat_idx.json`).
3. `cc -O2 -o adpcmenv adpcmenv.c`, then `adpcmenv flat.bin env<p>.f32 <p>` for p = 0, 4, 8, 12: the whole of it
   decoded as SPU ADPCM from each 4-byte phase, one RMS value per 16-byte block (sound data is 4-byte aligned).
4. `xbatch.py`: for each HCA, normalised cross-correlation of its log envelope with the disc's (FFT), best 3 places.
5. `cc -O2 -shared -o $WORK/adpcmlib.dylib adpcmlib.c`, then `xverify.py hca xres xver_main`: each place decoded and checked
   with the game's `same_sound` test (envelope > 0.9, level 0.5-2, brightness 0.7-1.4), start offset refined.

With the US discs: 328 of 704 extra voices, 2 of the 57 earlier rejects and 9 of the 210 system sound effects match.
The other system sound effects are built by the PS1 sound driver (like the music), not stored as samples.
