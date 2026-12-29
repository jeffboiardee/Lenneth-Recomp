<p align="center"><img src="docs/images/logo-embossed.png" width="160" alt="Lenneth Recomp"></p>

# Lenneth Recomp

A native Windows, macOS and Linux version of **VALKYRIE PROFILE: LENNETH** for Android, made by statically
recompiling the Android game's ARM64 code into portable C and C++. This is not an emulator. The game's own code runs natively,
drawing through OpenGL ES (ANGLE on Windows and macOS).

**This repository contains no game data.** To play, you'll need to dump your own copy of the Android game from Google Play;
Lenneth Recomp imports the game data from your Android device or personally dumped APK file on the first launch. This project is not affiliated with or
endorsed by Square Enix.

<p align="center"><img src="docs/images/banner.jpg" alt="Lenneth Recomp: controller support, HD fonts and portraits, original PlayStation audio, custom soundtracks, battle cheats and unlocks, Japanese voices"></p>

<p align="center">
  <!-- <img src="docs/images/title.jpg" width="49%" alt="Title screen"> -->
  <img src="docs/images/camp-menu.jpg" width="49%" alt="Camp menu">
  <img src="docs/images/opening.jpg" width="49%" alt="The opening in Asgard">
  <!-- <img src="docs/images/field.jpg" width="49%" alt="A dungeon save point"> -->
  <img src="docs/images/battle.jpg" width="49%" alt="Battle mode">
  <img src="docs/images/world-map.jpg" width="49%" alt="World map">
</p>

## Installing

### Requirements

- **A 64-bit system:** Windows 10 or 11 (x64 or ARM64), macOS 14 or later on Apple silicon, or Linux (x64 or ARM64)
  with glibc 2.35 or later.
- **Graphics:** a GPU with Direct3D 11 on Windows or Metal on macOS (both through ANGLE, which comes with the
  program); OpenGL ES 2.0 drivers on Linux (`libegl1 libgles2`).
- **Linux tools:** the launcher uses `curl` for update checks and `zenity` or `kdialog` for its file pickers (most
  desktops have them).
- **Your own copy of the game:** VALKYRIE PROFILE: LENNETH from Google Play (the Square Enix release), installed on
  an Android device you can copy its APK files from.
- **Disk space:** about 1.2 GB for the program and the imported game data (940 MB). The optional PS1 audio needs up
  to 1.3 GB more: the music (about 1 GB), the Japanese voices (about 270 MB) and the sound effects (about 30 MB).
- **Optional:** your own Valkyrie Profile PS1 discs as `.cue` / `.bin` or `.iso` images: the US discs (SLUS-01156 /
  01179) for the original sound effects and music, the Japanese discs (SLPM-86379 / 86380) for the Japanese voices.
- Keyboard and mouse, or any game controller SDL2 supports (Xbox, PlayStation, Switch Pro and others).

### Download

Download the archive for your system from the [Releases](../../releases) page:

| System | Archive |
|---|---|
| Windows 10/11, x64 | `lenneth-recomp-windows-x64-<version>.zip` |
| Windows 11 on ARM | `lenneth-recomp-windows-arm64-<version>.zip` |
| ~~macOS 14+ on Apple silicon~~ | ~~`lenneth-recomp-macos-arm64-<version>.zip`~~ |
| Linux x64 (glibc 2.35+, e.g. Ubuntu 22.04+) | `lenneth-recomp-linux-x64-<version>.zip` |
| Linux ARM64 (glibc 2.35+) | `lenneth-recomp-linux-arm64-<version>.zip` |

Then:

1. **Get the game's APK files.** From your Android device with the game installed (VALKYRIE PROFILE: LENNETH from
   Google Play), copy `split_config.arm64_v8a.apk` and `split_assetPack.apk` to your computer, for example with
   `adb shell pm path com.square_enix.android_googleplay.ValkyrieProfilew` and `adb pull <path>`, or a file
   manager that exports split APKs. An `.apks` / `.xapk` / `.apkm` bundle works too, and the assets can also come from an `.obb` expansion file.
2. **Unzip** the archive into a folder you can write to (Documents, Desktop; not Program Files). Everything the game
   keeps (settings, saves, logs, game data, imported audio) stays in that folder: it is portable.
3. **Start Lenneth Recomp** (`LennethRecomp.exe`, `Lenneth Recomp.app` or `LennethRecomp`). Windows SmartScreen or
   macOS Gatekeeper may warn about an unsigned app the first time: Windows, **More info > Run anyway**; macOS,
   **System Settings > Privacy & Security > Open Anyway**.
4. In the launcher, **Game Files > Choose APK files**, then **Import game data** (about 1 GB, once). Or skip step 1
   and use the **Connect with USB (recommended)** or **Connect via Wi-Fi** tab under **Game Files > Android game**: with USB debugging (or Wireless debugging, paired with a QR code
   the launcher shows) turned on, it copies the APK files from your phone with Google's `adb` and imports them.
5. Optional: choose your own PS1 discs (US for the original sound effects and music, Japanese for the Japanese
   voices) and **Import PS1 audio**.
6. **Play.**

[docs/release/README.md](docs/release/README.md) (also inside each archive) has the details: getting the APK files,
where files are kept, controls, settings and troubleshooting.

### Translations
[WookieLordOCG](https://github.com/WookieLordOCG/Lenneth-Recomp-Translations) is providing an add-on for French, Spanish, Italian and German translations. Currently, the French version has been proofread, while Spanish, Italian and German are AI translations.
<https://github.com/WookieLordOCG/Lenneth-Recomp-Translations>

### The Launcher

`LennethRecomp` is the program you launch. It opens on **Game Files** until the game data is imported, and from then
on on **Play**:

- **Game Files:** connect your Android device or choose your personally dumped APK file and import the game data; choose your PS1 discs and import their sound
  effects, music and Japanese voices (each part is switched on once imported, and parts you already have are kept
  unless you ask to replace them); choose where files are kept (portable, in the game's folder, or your user folder)
  and open the save, log and audio folders.
- **Display, Audio, Gameplay, Cheats:** every setting in `vp-settings.ini`, with a play button after each volume
  slider to hear a music track, sound effect or voice line at that volume.
- **Updates:** checks the latest GitHub release at start and installs it, keeping your saves and settings.

<p align="center"><img src="docs/images/launcher.jpg" width="80%" alt="The launcher's Game Files page"></p>

## Status

The game is playable on Windows x64 and macOS (Apple silicon). The Windows ARM64 and Linux builds come from the same
code and CI but have had little or no testing on real hardware. See [PLAYABLE_STATUS.md](PLAYABLE_STATUS.md) for the detailed
history and known issues.

Additions over the Android release include texture filters (bilinear, HQ2x, Eagle2x, 2xSaI) for the backgrounds and
characters separately, 60 fps, an in-game achievements list, keyboard and controller rebinding, custom soundtracks,
and the original PS1 sound effects, music and Japanese voices imported from your own discs.

<p align="center"><img src="docs/images/options.jpg" width="60%" alt="Options menu"></p>


### Filters and scalers

**Texture Filtering** (Options > Display & Voices, or the launcher's Display page) sets how the pixel art is drawn;
**Character Scaling** can give the characters a different choice from the backgrounds. Each tile below is the same
spot (a save point at 1080p, cropped at full size); rows are the texture filter, columns the character scaling, and the
outlined tiles on the diagonal are the same choice for both.

<!-- <p align="center"><img src="docs/images/filters-mosaic.png" alt="Texture filter and character scaling combinations"></p> -->
<table>
  <tr>
    <td align="center"><a href="docs/images/scaling-bilinear.jpg"><img src="docs/images/scaling-bilinear-detail.jpg" alt="Bilinear"></a><br><b>Bilinear</b> (used in the mobile port)</td>
    <td align="center"><a href="docs/images/scaling-nearest.jpg"><img src="docs/images/scaling-nearest-detail.jpg" alt="Nearest"></a><br><b>Nearest</b> (original, sharp pixels)</td>
  </tr>
  <tr>
    <td align="center"><a href="docs/images/scaling-eagle2x.jpg"><img src="docs/images/scaling-eagle2x-detail.jpg" alt="Eagle2x"></a><br><b>Eagle2x</b></td>
    <td align="center"><a href="docs/images/scaling-2xsai.jpg"><img src="docs/images/scaling-2xsai-detail.jpg" alt="2xSaI"></a><br><b>2xSaI</b></td>
  </tr>
</table>

## Cheats and unlocks

**Options > Cheats & Unlocks** in the game, or the launcher's **Cheats** page (`[cheats]` in `vp-settings.ini`). All
are off by default except the Instant Victory button:

- **Instant Victory button:** In battle, press F9 or the right analog stick button (R3) to declare victory of the battle!
- **Unlimited HP, MP and Exp.:** Materialize Points and the Exp. Orb stay at 999,999 and DME stays full.
- **Infinite HP:** Nobody in your party can die in battle.
- **Unlock all characters, abilities or items:** Every Einherjar joins the reserve; every skill and ability a
  character's class can learn, at its highest level; 99 of every item, weapon, armour, accessory and artifact. These
  change the game only in memory: saves keep what you really have, so switching one off gives back exactly what you
  had.
- **Unlock the movie and voice galleries:** Every movie and voice line in Collection, not only those you have seen.

<p align="center"><img src="docs/images/instant-victory.jpg" width="80%" alt="A battle ended with the Instant Victory button"></p>

## Building from source

The build needs CMake 3.21+, Ninja, clang, SDL2, libpng, zlib and (for movies and custom music) FFmpeg. To run a
build you made yourself, start it once with your APK files next to it, as for a release.

The targets are `valkyrie_game` (the game) and `lenneth_launcher` (the launcher, `LennethRecomp`); a release names
the game `LennethRecomp-Game` (`scripts/ci/package_release.py`). The launcher checks for updates only when
configured with `-DVALKYRIE_GITHUB_REPO=<owner>/<name> -DVALKYRIE_PLATFORM=<platform>` (the release workflow
passes both), and installs them by itself only in numbered release builds.

| Platform | Toolchain | Configure and build (in `native_port/`) |
|---|---|---|
| Windows x64 / ARM64 | [MSYS2](https://www.msys2.org/) CLANG64 / CLANGARM64 | `python win/fetch_angle.py build/win-deps [aarch64]`, then `cmake --preset windows-x64` (or `windows-arm64`) and `cmake --build --preset windows-x64 --target valkyrie_game`; or `play.ps1` in the repository root |
| macOS (Apple silicon) | Homebrew `llvm ninja sdl2 libpng pkg-config ffmpeg`, ANGLE dylibs | `cmake --preset macos-arm64 -DANGLE_LIB_DIR=<dir with libEGL.dylib>`, then `cmake --build --preset macos-arm64 --target valkyrie_game`; or `play.sh` |
| Linux x64 / ARM64 | clang, lld, libc++ (`libc++-dev libc++abi-dev`), `libsdl2-dev libpng-dev libegl-dev libgles-dev` | `cmake --preset linux-x64` (or `linux-arm64`), then `cmake --build --preset linux-x64 --target valkyrie_game` |

The first build compiles about 9,600 generated files and takes a while. `.github/workflows/build.yml` and `macos.yml` have the exact
steps the release builds use on each platform, including the small LGPL FFmpeg build (`scripts/ci/build_ffmpeg.sh`).

How it works, the lifting tools and the developer workflow are described in [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md)
and [matching/loop/README.md](matching/loop/README.md).

### Making a release

Releases are built by GitHub Actions. Push a version tag and the workflow builds Windows and Linux and creates a
draft release with the archives:

```
git tag v1.0.0
git push origin v1.0.0
```

macOS is built separately. Once the draft exists, run `gh workflow run macos.yml --ref v1.0.0` to add its archive and
checksum to it.

Check the draft on the Releases page, edit the notes, and publish it. A tag with a suffix (`v1.1.0-beta.1`) is
marked as a pre-release. Every push to `main` and every pull request runs the Windows and Linux builds, and their archives are kept
for 14 days under the run's Artifacts.

## Legal

This repository and the release archives distribute no game data or assets: no graphics, sound, music, movies or text
from the game. They do contain code generated by recompiling the Android game's `libMyGame.so` (`native_port/lift/
generated`), together with hand-written ports and the tools that made them. The program runs only with a copy of the
game you own. VALKYRIE PROFILE is a registered trademark of Square Enix Holdings Co., Ltd. Third-party libraries
included in the release archives are listed in [docs/release/THIRD_PARTY_NOTICES.md](docs/release/THIRD_PARTY_NOTICES.md).

The project's own work is released under the [MIT License](LICENSE); it grants no rights in the game or in other
Square Enix material.
