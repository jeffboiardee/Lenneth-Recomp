# Resources

- `logo.png`: the Lenneth Recomp logo (the launcher's sidebar).
- `icon-512.png`: the app icon, the logo centred on a square canvas (the window icon of the launcher and the game;
  `scripts/ci/package_release.py` makes the macOS `.icns` and the Linux icon from it).
- `lenneth.ico`: the Windows icon (16-256 px), in both executables through `win/valkyrie_game.rc`.

Remake the icons after changing the logo:

```
magick logo.png -background none -gravity center -extent 660x660 -resize 512x512 icon-512.png
magick icon-512.png -define icon:auto-resize=256,128,64,48,32,24,16 lenneth.ico
```
