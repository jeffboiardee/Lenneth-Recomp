# Lenneth Recomp

A native Windows, macOS and Linux version of **VALKYRIE PROFILE: LENNETH** for Android, made by statically
recompiling the Android game's ARM64 code into portable C and C++. No emulator: the game's own code runs natively,
drawing through OpenGL ES (ANGLE on Windows and macOS).

**This repository contains no game data.** To play, you need your own copy of the Android game from Google Play;
Lenneth Recomp imports the game data from its APK files on the first start. This project is not affiliated with or
endorsed by Square Enix.

<p align="center">
  <img src="docs/images/title.jpg" width="49%" alt="Title screen">
  <img src="docs/images/opening.jpg" width="49%" alt="The opening in Asgard">
  <img src="docs/images/field.jpg" width="49%" alt="A dungeon save point">
  <img src="docs/images/camp-menu.jpg" width="49%" alt="Camp menu">
</p>

## Installing

Download the archive for your system from the [Releases](../../releases) page:

| System | Archive |
|---|---|
| Windows 10/11, x64 | `lenneth-recomp-windows-x64-<version>.zip` |
| Windows 11 on ARM | `lenneth-recomp-windows-arm64-<version>.zip` |
| macOS 14+ on Apple silicon | `lenneth-recomp-macos-arm64-<version>.zip` |
| Linux x64 (glibc 2.35+, e.g. Ubuntu 22.04+) | `lenneth-recomp-linux-x64-<version>.zip` |
| Linux ARM64 (glibc 2.35+) | `lenneth-recomp-linux-arm64-<version>.zip` |

Then:

1. **Get the game's APK files.** From your Android device with the game installed (VALKYRIE PROFILE: LENNETH from
   Google Play), copy `split_config.arm64_v8a.apk` and `split_assetPack.apk` to your computer, for example with
   `adb shell pm path com.square_enix.android_googleplay.ValkyrieProfilew` and `adb pull <path>`, or a file
   manager that exports split APKs. An `.apks` / `.xapk` bundle works too.
2. **Unzip** the archive into a folder you can write to (Documents, Desktop; not Program Files). Everything the game
   keeps (settings, saves, logs, game data, imported audio) stays in that folder: it is portable.
3. **Start Lenneth Recomp** (`LennethRecomp.exe`, `Lenneth Recomp.app` or `LennethRecomp`). Windows SmartScreen or
   macOS Gatekeeper may warn about an unsigned app the first time: Windows, **More info > Run anyway**; macOS,
   **System Settings > Privacy & Security > Open Anyway**.
4. In the launcher, **Game Files > Choose APK files**, then **Import game data** (about 1 GB, once).
5. Optional: choose your own PS1 discs (US for the original sound effects and music, Japanese for the Japanese
   voices) and **Import PS1 audio**.
6. **Play.**

[docs/release/README.md](docs/release/README.md) (also inside each archive) has the details: getting the APK files,
where files are kept, controls, settings and troubleshooting.

### The launcher

The launcher sets up the game files, imports the PS1 audio, changes the settings in `vp-settings.ini` (display,
audio, gameplay, cheats), switches between portable and user-folder storage, links to the save, log and audio folders, and updates
itself from the latest GitHub release.

<p align="center"><img src="docs/images/launcher.png" width="80%" alt="The launcher"></p>

Only the Square Enix Google Play release (`com.square_enix.android_googleplay.ValkyrieProfilew`) works: the
recompiled code matches one build of the game's `libMyGame.so`, which the program checks before importing.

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

<p align="center"><img src="docs/images/filters-mosaic.png" alt="Texture filter and character scaling combinations"></p>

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

The first build compiles about 9,600 generated files and takes a while. `.github/workflows/build.yml` has the exact
steps the release builds use on each platform, including the small LGPL FFmpeg build (`scripts/ci/build_ffmpeg.sh`).

How it works, the lifting tools and the developer workflow are described in [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md)
and [matching/loop/README.md](matching/loop/README.md).

### Making a release

Releases are built by GitHub Actions. Push a version tag and the workflow builds all five platforms and creates a
draft release with the archives:

```
git tag v1.0.0
git push origin v1.0.0
```

Check the draft on the Releases page, edit the notes, and publish it. A tag with a suffix (`v1.1.0-beta.1`) is
marked as a pre-release. Every push to `main` and every pull request runs the same builds, and their archives are kept
for 14 days under the run's Artifacts.

## Legal

This repository and the release archives contain no game data or assets: no graphics, sound, music, movies or text
from the game. They do contain code generated by recompiling the Android game's `libMyGame.so` (`native_port/lift/
generated`), together with hand-written ports and the tools that made them. The program runs only with a copy of the
game you own. VALKYRIE PROFILE is a registered trademark of Square Enix Holdings Co., Ltd. Third-party libraries
included in the release archives are listed in [docs/release/THIRD_PARTY_NOTICES.md](docs/release/THIRD_PARTY_NOTICES.md).

The project's own work is released under the [MIT License](LICENSE); it grants no rights in the game or in other
Square Enix material.
