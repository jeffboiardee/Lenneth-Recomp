# Custom sound effects

Audio files here play instead of the game's sound effects. Nothing in this folder except this README and `.gitignore`
is committed: the files are rendered from your own PS1 discs, or are your own.

- **File name:** `se-<soundData ID>.<ext>`, for example `se-172.wav`. Formats: wav, flac, ogg, mp3.
- **IDs:** the system sound effects are IDs 172-378 (sound effect number + 172). Three examples:
  `se-172` is the menu cursor, `se-174` select and `se-175` cancel.
- **Playback:** a file plays once from its start, at the volume and pan the game asks for.
- **Priority:** a file here comes first, then an imported PS1 sound, then the game's own sound. A sound with no file
  here plays as before.
- **Loading:** files are loaded when the game starts; a file added or changed while the game runs is picked up at the
  next start.
- **Turning it off:** `VALKYRIE_CUSTOM_SFX=0`. `VALKYRIE_CUSTOM_SFX=<folder>` uses another folder.

The PS1 renders come from running the game's own sound driver on the disc data (see
`matching/ps1_disc/README.md`, "System sound effects from the sound driver").
