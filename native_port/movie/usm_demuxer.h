#pragma once

// Minimal CRI Sofdec2 USM container demuxer (host code, written from public format notes; no CRI code).
//
// A .usm file is a flat sequence of chunks, each with a 0x20-byte big-endian header:
//   +0x00 char[4]  signature: "CRID" (file directory), "@SFV" (video), "@SFA" (audio), "@ALP", "@SBT", ...
//   +0x04 u32      chunk size, counted from +0x08
//   +0x09 u8       payload offset, counted from +0x08
//   +0x0a u16      padding size at the end of the chunk
//   +0x0c u8       channel number
//   +0x0f u8       payload type (low 2 bits): 0 = stream data, 1 = header (@UTF table), 2 = section end
//                  ("#HEADER END" etc.), 3 = seek info
//   +0x10 u32      frame time, +0x14 u32 frame rate (time = frame_time / frame_rate seconds)
// Stream data payloads concatenate into the elementary stream: in this game MPEG-1 video (480x272 story
// movies, 320x112 / 320x240 effect movies) and CRI ADX audio (story movies only).
// References: vgmstream (src/meta/usm.c notes), FFmpeg-devel USM demuxer discussions, and inspection
// of the game's own movieData.cpk files.

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace valkyrie::movie {

struct UsmPacket {
    std::size_t offset = 0;  // payload offset in the file
    std::size_t size = 0;    // payload size
    std::uint32_t frame_time = 0;
    std::uint32_t frame_rate = 0;
};

struct UsmStreams {
    std::vector<UsmPacket> video;  // channel 0 @SFV data packets, one coded picture each
    std::vector<UsmPacket> audio;  // channel 0 @SFA data packets (ADX)
    double fps = 0.0;              // derived from the video packet timestamps (0 when unknown)
};

// Walks the chunk list. Returns false when the data is not a USM file or has no video stream.
// Truncated trailing chunks are ignored.
bool usm_demux(const std::uint8_t *data, std::size_t size, UsmStreams &out);

// The movie's file name without extension ("s00_all"), as its USM header records it, or "". Both of the game's movie
// paths hand over only the file's bytes, and g_movieFileDataTable has other names ("mov_s00").
std::string usm_movie_name(const void *data, std::size_t size);

}  // namespace valkyrie::movie
