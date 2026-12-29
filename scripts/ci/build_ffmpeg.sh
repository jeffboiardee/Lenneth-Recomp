#!/usr/bin/env bash
# Builds a small FFmpeg (shared libraries, LGPL-2.1 only) with just what Lenneth Recomp uses: the movie decoders
# (MPEG-1 video, CRI ADX audio), custom videos (mp4, mov, mkv, webm), the Video page's extraction (PS1 MDEC
# to FFV1 in mkv) and the custom soundtrack formats (mp3, wav, flac, ogg vorbis/opus), plus
# libswresample and libswscale. A distribution's FFmpeg is usually a GPL build with many more libraries; this one keeps the
# release small and under the LGPL (no --enable-gpl, no --enable-nonfree).
#
# Usage: build_ffmpeg.sh <install prefix>
# Runs in an MSYS2 CLANG64 / CLANGARM64 shell on Windows, and on macOS and Linux with clang (or cc) and make.
# macOS: MACOSX_DEPLOYMENT_TARGET (default 11.0) sets the oldest macOS supported; the libraries get @rpath names.
set -euo pipefail

VERSION=7.1.1
SHA256=733984395e0dbbe5c046abda2dc49a5544e7e0e1e2366bba849222ae9e3a03b1

[ $# -eq 1 ] || { echo "usage: $0 <install prefix>" >&2; exit 2; }
mkdir -p "$1"
# The Windows form (C:/...) on MSYS2: the .pc files are read by a native pkg-config, which does not know /c/...
PREFIX=$(cd "$1" && (pwd -W 2>/dev/null || pwd))
WORK=${FFMPEG_WORK:-${TMPDIR:-/tmp}/lenneth-ffmpeg}
mkdir -p "$WORK"
cd "$WORK"

TARBALL=ffmpeg-$VERSION.tar.xz
if [ ! -f "$TARBALL" ]; then
    curl -fL --retry 3 -o "$TARBALL.part" "https://ffmpeg.org/releases/$TARBALL"
    mv "$TARBALL.part" "$TARBALL"
fi
if command -v sha256sum >/dev/null 2>&1; then
    GOT=$(sha256sum "$TARBALL" | cut -c1-64)
else
    GOT=$(shasum -a 256 "$TARBALL" | cut -c1-64)
fi
if [ "$GOT" != "$SHA256" ]; then
    echo "checksum mismatch for $TARBALL: $GOT" >&2
    rm -f "$TARBALL"
    exit 1
fi
rm -rf "ffmpeg-$VERSION"
tar xf "$TARBALL"
cd "ffmpeg-$VERSION"

EXTRA=()
case "$(uname -s)" in
    Darwin)
        TARGET=${MACOSX_DEPLOYMENT_TARGET:-11.0}
        EXTRA+=(--install-name-dir=@rpath "--extra-cflags=-mmacosx-version-min=$TARGET"
                "--extra-ldflags=-mmacosx-version-min=$TARGET")
        ;;
esac
if command -v clang >/dev/null 2>&1; then
    EXTRA+=(--cc=clang --cxx=clang++)
    # The target CPU from the compiler, not uname: on Windows ARM64 runners MSYS2 itself is x86_64 (emulated), so
    # configure would pick x86 and its assembly for a CLANGARM64 compiler.
    CC_ARCH=$(clang -dumpmachine | cut -d- -f1)
    EXTRA+=("--arch=$CC_ARCH")
    case "$(uname -s)-$CC_ARCH" in
        *_NT*-aarch64|MINGW*-aarch64|MSYS*-aarch64) EXTRA+=(--disable-asm) ;;  # FFmpeg's AArch64 assembly is not built for mingw
    esac
fi

./configure --prefix="$PREFIX" \
    --enable-shared --disable-static \
    --disable-programs --disable-doc --disable-debug --disable-autodetect --disable-network \
    --disable-everything --disable-avdevice --disable-avfilter \
    --enable-avcodec --enable-avformat --enable-avutil --enable-swresample --enable-swscale \
    --enable-decoder=mpeg1video,adpcm_adx,mp3,mp3float,flac,vorbis,opus,pcm_s16le,pcm_s24le,pcm_s32le,pcm_f32le,pcm_u8,h264,hevc,vp8,vp9,aac,mdec,ffv1,mpeg4 \
    --enable-demuxer=mp3,wav,flac,ogg,mov,matroska \
    --enable-encoder=flac,mpeg4,aac --enable-muxer=flac,mp4 \
    --enable-parser=mpegaudio,mpegvideo,flac,vorbis,opus,h264,hevc,vp8,vp9,aac,mpeg4video \
    --enable-protocol=file \
    --disable-x86asm \
    "${EXTRA[@]}"

JOBS=${JOBS:-$( (command -v nproc >/dev/null && nproc) || sysctl -n hw.ncpu 2>/dev/null || echo 4)}
make -j"$JOBS"
make install
# The licence texts, for the release archives (scripts/ci/package_release.py --licenses).
mkdir -p "$PREFIX/share/licenses/ffmpeg"
cp COPYING.LGPLv2.1 LICENSE.md "$PREFIX/share/licenses/ffmpeg/"
echo "FFmpeg $VERSION installed in $PREFIX"
