# Third-party software in Lenneth Recomp

The Lenneth Recomp release archives include the libraries below. Each keeps its own licence; the full licence
texts that ship with the libraries are in the `licenses` folder where the build provides them.

| Library | Used for | Licence | Included as | Source |
|---|---|---|---|---|
| FFmpeg 7.1.1 (libavcodec, libavformat, libavutil, libswresample) | Movies, custom music | LGPL-2.1-or-later | Shared libraries (all platforms) | https://ffmpeg.org/releases/ffmpeg-7.1.1.tar.xz |
| SDL 2 | Window, input, audio | zlib | Shared library (Windows, macOS, Linux) | https://github.com/libsdl-org/SDL |
| SDL 3 (with sdl2-compat) | The SDL2 interface over SDL 3, where the build's SDL2 is sdl2-compat (MSYS2, Homebrew) | zlib | Shared library (Windows, macOS) | https://github.com/libsdl-org/sdl2-compat |
| ANGLE | OpenGL ES on Direct3D 11 / Metal | BSD-3-Clause | `libEGL`, `libGLESv2` (Windows, macOS) | https://chromium.googlesource.com/angle/angle |
| libpng | PNG images | PNG Reference Library License v2 | Shared library | http://www.libpng.org/pub/png/libpng.html |
| zlib | Compression | zlib | Shared library (Windows) | https://zlib.net |
| clHCA (from vgmstream) | HCA audio decoding | ISC | Compiled in | https://github.com/vgmstream/vgmstream |
| LLVM libc++, libunwind | C++ runtime | Apache-2.0 WITH LLVM-exception | `libc++.dll`, `libunwind.dll` (Windows) | https://github.com/llvm/llvm-project |
| mingw-w64 winpthreads | Threads | MIT and ZPL-2.1 | `libwinpthread-1.dll` (Windows) | https://www.mingw-w64.org |
| Dear ImGui 1.92 | The launcher's interface | MIT | compiled into `LennethRecomp` | https://github.com/ocornut/imgui |
| tinyfiledialogs 3.22 | The launcher's file choosers | zlib | compiled into `LennethRecomp` | https://sourceforge.net/projects/tinyfiledialogs |
| Marcellus | The launcher's font | SIL OFL 1.1 | compiled into `LennethRecomp` | https://fonts.google.com/specimen/Marcellus |
| Cinzel | The launcher's digits | SIL OFL 1.1 | compiled into `LennethRecomp` | https://github.com/NDISCOVER/Cinzel |
| QR Code generator (Project Nayuki), C version | The launcher's QR code for pairing a phone over Wi-Fi | MIT | compiled into `LennethRecomp` (`licenses/qrcodegen-LICENSE.txt`) | https://github.com/nayuki/QR-Code-generator |
| Octicons (mark-github) | The launcher's GitHub link | MIT | compiled into `LennethRecomp` (`licenses/octicons-LICENSE.txt`) | https://github.com/primer/octicons |

## FFmpeg

This software uses libraries from the FFmpeg project under the LGPLv2.1. FFmpeg is built from the unmodified
source above, without `--enable-gpl` or `--enable-nonfree`, by `scripts/ci/build_ffmpeg.sh` in the Lenneth Recomp
repository (the configure options are in that script). It is linked dynamically: you can replace the `avcodec`,
`avformat`, `avutil` and `swresample` libraries with your own build of the same FFmpeg version. Each release on
GitHub also has the FFmpeg source archive attached.

## Fonts

The launcher uses Marcellus (Copyright (c) 2012, Brian J. Bonislawsky DBA Astigmatic (AOETI), Reserved Font Name
"Marcellus") and Cinzel (Copyright 2020 The Cinzel Project Authors), both under the SIL Open Font License 1.1. The
licence texts are in the `licenses` folder (`OFL-Marcellus.txt`, `OFL-Cinzel.txt`), with Dear ImGui's
(`imgui-LICENSE.txt`).

## Where the libraries come from

- **Windows:** SDL2, libpng, zlib, libc++, libunwind and winpthreads come from MSYS2's CLANG64 / CLANGARM64
  packages; ANGLE from MSYS2's `angleproject` package.
- **macOS:** SDL2 and libpng come from Homebrew; ANGLE from the Electron release's `libEGL.dylib` and
  `libGLESv2.dylib`.
- **Linux:** SDL2 2.32 is built from its source release (`scripts/ci/build_sdl2.sh`) so that it loads X11, Wayland,
  libdecor, PipeWire, PulseAudio and ALSA only when your system has them; libpng comes from Ubuntu 22.04's packages
  and libc++ from LLVM 15. The C library and the OpenGL ES drivers (`libEGL`, `libGLESv2`) are your system's.

FFmpeg is built from source for every platform as described above.
