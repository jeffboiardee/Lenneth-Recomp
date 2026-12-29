# Custom videos

Put video files here to play them instead of the game's movies. Nothing in this folder is committed (see
`.gitignore`).

Name a file after the movie it replaces, with the extension `mp4`, `m4v`, `mov`, `mkv` or `webm`: `s00_all.mp4` plays
in place of `s00_all.usm` from `movieData.cpk`. Without a file, or if it cannot be decoded, the game's movie plays.

| Movies | Names |
| --- | --- |
| Story | `s00_all` `s01_all` `s02_all` `s04_all` `s05_all` `s06_all` `s07_all` `s09_all` `s10_all` `s12_all` `s13_all` `s14_all` |
| Effects | `calamity` `efreet` `delta` `absol` `brutish` `gravty` `meteo` `final` `petro` `carnage` `celes` `serap` `roki` |
| Scene effects | `EncMIZU` `JaakuKANE` `FairanUZU` `GekkaBizin` `MelLaboFreeze` `ValharaBreak` `ValharaGenerate` `WaterA2Water` `WaterA2WaterDelete` `WaterA2WaterLeft` `WaterA2WaterNoDoor` `WaterA2WaterRight` |
| US additions | `US_ADD_MOVIE01` `US_ADD_MOVIE04` |

- **Video:** H.264 is the safest choice; HEVC, VP8 and VP9 also work. The picture is stretched to the movie's place on
  screen, so keep the original's shape (the story movies are 480x272, about 16:9).
- **Sound:** the file's own soundtrack plays (AAC, Opus, MP3, ...). A file without one is silent.
- **Length:** keep story movies as long as the originals: subtitles are timed to the movie's position.

The game looks for this folder next to the executable, in the working directory, and at the source tree's root.
`VALKYRIE_CUSTOM_VIDEOS=<folder>` points it elsewhere; `VALKYRIE_CUSTOM_VIDEOS=0` turns custom videos off.

## Extracting videos (launcher, 04 Video)

- **Extract Android videos** writes all 39 movies here as `<name>.mp4`. Videos already here are kept.
- **Extract PS1 videos** writes the PlayStation opening and ending from your discs as `ps1/opening-us.mp4`,
  `ps1/final-us.mp4`, `ps1/opening-jp.mp4` and `ps1/final-jp.mp4`, in their own 4:3 shape; the game shows black bars at their sides.
  The opening's sound is the Android opening's; the ending's is its voice lines from disc 2.
- **PS1 opening and ending** (`video.ps1_movies` in vp-settings.ini) plays them in place of `s00_all` and `s14_all`,
  the Japanese ones while Japanese voices are on. It comes before a `s00_all` / `s14_all` file here.

Once extracted, the PlayStation opening and ending are also in the game's **Collection > Movie Gallery**, in a new row
below the others (scroll down), whether or not the setting above is on. The gallery's other tiles always play the Android videos (or your
replacements for them).

The same from a terminal: `valkyrie_game --import-video [--android] [--ps1] [--overwrite] <disc image>...`
