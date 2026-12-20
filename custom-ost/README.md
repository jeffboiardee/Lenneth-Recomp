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

Track numbers run from 1 to 75, in Sound Mode's order. A custom file plays from its start and loops as a whole; the
game's BGM volume setting applies. When a track has no file here (or the file cannot be decoded), the game's own music
plays. Files can be added while the game runs; they are picked up the next time that track starts.

The game looks for this folder next to the executable, in the working directory, and at the source tree's root.
`VALKYRIE_CUSTOM_OST=<folder>` points it elsewhere; `VALKYRIE_CUSTOM_OST=0` turns custom music off.
