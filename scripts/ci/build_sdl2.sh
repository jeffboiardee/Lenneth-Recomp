#!/usr/bin/env bash
# Builds SDL2 (shared library, zlib licence) for the Linux release archives. A distribution's SDL2 links its video
# and audio backends directly (Ubuntu 22.04's libSDL2 needs libX11 and seven more X libraries, Wayland, libdecor,
# libdrm, libgbm, ALSA and PulseAudio), so it fails to start where any one of them is missing. SDL's own default
# build loads every backend at run time instead (the SDL_*_SHARED options) and uses whatever the player's system has:
# X11 or Wayland, PipeWire, PulseAudio or ALSA. The build headers of each backend must be installed to compile it in
# (the workflow's Dependencies (Linux) step).
#
# Usage: build_sdl2.sh <install prefix>
# Runs on Linux with cmake, ninja and clang (or cc). After the build the library is checked to need nothing beyond
# the C library.
set -euo pipefail

VERSION=2.32.10
SHA256=5f5993c530f084535c65a6879e9b26ad441169b3e25d789d83287040a9ca5165

[ $# -eq 1 ] || { echo "usage: $0 <install prefix>" >&2; exit 2; }
mkdir -p "$1"
PREFIX=$(cd "$1" && pwd)
WORK=${SDL2_WORK:-${TMPDIR:-/tmp}/lenneth-sdl2}
mkdir -p "$WORK"
cd "$WORK"

TARBALL=SDL2-$VERSION.tar.gz
if [ ! -f "$TARBALL" ]; then
    curl -fL --retry 3 -o "$TARBALL.part" "https://github.com/libsdl-org/SDL/releases/download/release-$VERSION/$TARBALL"
    mv "$TARBALL.part" "$TARBALL"
fi
GOT=$(sha256sum "$TARBALL" | cut -c1-64)
if [ "$GOT" != "$SHA256" ]; then
    echo "checksum mismatch for $TARBALL: $GOT" >&2
    rm -f "$TARBALL"
    exit 1
fi
rm -rf "SDL2-$VERSION" build
tar xzf "$TARBALL"

cmake -S "SDL2-$VERSION" -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX="$PREFIX" \
    -DCMAKE_INSTALL_LIBDIR=lib \
    -DSDL_SHARED=ON -DSDL_STATIC=OFF -DSDL_TEST=OFF -DSDL_TESTS=OFF \
    -DSDL_X11_SHARED=ON -DSDL_WAYLAND_SHARED=ON -DSDL_WAYLAND_LIBDECOR_SHARED=ON \
    -DSDL_KMSDRM_SHARED=ON -DSDL_ALSA_SHARED=ON -DSDL_PULSEAUDIO_SHARED=ON -DSDL_PIPEWIRE_SHARED=ON \
    -DSDL_RPATH=OFF
# SDL leaves out a backend whose headers are missing, silently: check the ones players need are in.
for def in SDL_VIDEO_DRIVER_X11 SDL_VIDEO_DRIVER_X11_DYNAMIC SDL_VIDEO_DRIVER_WAYLAND \
           SDL_VIDEO_DRIVER_WAYLAND_DYNAMIC_LIBDECOR SDL_VIDEO_OPENGL_EGL SDL_VIDEO_OPENGL_ES2 \
           SDL_AUDIO_DRIVER_ALSA SDL_AUDIO_DRIVER_PULSEAUDIO SDL_AUDIO_DRIVER_PIPEWIRE; do
    grep -q "^#define $def " build/SDL_config.h.intermediate || { echo "SDL2 was configured without $def" >&2; exit 1; }
done
cmake --build build
cmake --install build  # also installs the licence text in share/licenses/SDL2 (package_release.py --licenses)

# Only the C library and its parts may be linked directly; anything else would have to exist on every system.
LIB=$(ls "$PREFIX"/lib/libSDL2-2.0.so.0.* | head -1)
NEEDED=$(readelf -d "$LIB" | sed -n 's/.*(NEEDED).*\[\(.*\)\]/\1/p')
echo "$(basename "$LIB") needs: $(echo $NEEDED)"
for lib in $NEEDED; do
    case "$lib" in
        libc.so.*|libm.so.*|libdl.so.*|libpthread.so.*|librt.so.*|ld-linux*) ;;
        *) echo "SDL2 links $lib directly: install its -dev package and check the SDL_*_SHARED options" >&2; exit 1 ;;
    esac
done
echo "SDL2 $VERSION installed in $PREFIX"
