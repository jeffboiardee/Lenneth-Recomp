#include "native_port/movie/usm_demuxer.h"

#include <algorithm>
#include <cctype>
#include <cstring>

namespace valkyrie::movie {

namespace {

std::uint32_t be32(const std::uint8_t *p) {
    return (std::uint32_t(p[0]) << 24) | (std::uint32_t(p[1]) << 16) | (std::uint32_t(p[2]) << 8) | p[3];
}

std::uint16_t be16(const std::uint8_t *p) {
    return static_cast<std::uint16_t>((p[0] << 8) | p[1]);
}

}  // namespace

bool usm_demux(const std::uint8_t *data, std::size_t size, UsmStreams &out) {
    out = UsmStreams{};
    if (data == nullptr || size < 0x20 || std::memcmp(data, "CRID", 4) != 0) {
        return false;
    }
    std::size_t pos = 0;
    while (pos + 0x20 <= size) {
        const std::uint8_t *h = data + pos;
        const std::size_t chunk_size = be32(h + 4);
        const std::size_t end = pos + 8 + chunk_size;
        if (chunk_size < 0x18 || end > size) {
            break;  // truncated or corrupt tail
        }
        const std::size_t payload_offset = h[9];
        const std::size_t padding = be16(h + 10);
        const unsigned channel = h[12];
        const unsigned type = h[15] & 3;
        const std::size_t begin = pos + 8 + payload_offset;
        if (type == 0 && channel == 0 && begin + padding <= end) {
            UsmPacket packet;
            packet.offset = begin;
            packet.size = end - padding - begin;
            packet.frame_time = be32(h + 16);
            packet.frame_rate = be32(h + 20);
            if (packet.size > 0) {
                if (std::memcmp(h, "@SFV", 4) == 0) {
                    out.video.push_back(packet);
                } else if (std::memcmp(h, "@SFA", 4) == 0) {
                    out.audio.push_back(packet);
                }
            }
        }
        pos = end;
    }
    if (out.video.empty()) {
        return false;
    }
    const UsmPacket &first = out.video.front();
    const UsmPacket &last = out.video.back();
    if (out.video.size() > 1 && last.frame_time > first.frame_time && last.frame_rate != 0) {
        const double span = double(last.frame_time - first.frame_time) / double(last.frame_rate);
        out.fps = double(out.video.size() - 1) / span;
    }
    return true;
}

std::string usm_movie_name(const void *data, std::size_t size) {
    const char *p = static_cast<const char *>(data);
    const std::size_t n = std::min<std::size_t>(size, 0x2000);
    for (std::size_t dot = 1; dot + 5 <= n; ++dot) {
        if (std::memcmp(p + dot, ".usm", 5) != 0 && std::memcmp(p + dot, ".avi", 5) != 0) continue;
        std::size_t start = dot;
        while (start > 0 && (std::isalnum(static_cast<unsigned char>(p[start - 1])) || p[start - 1] == '_')) --start;
        if (start < dot) return std::string(p + start, dot - start);
    }
    return {};
}

}  // namespace valkyrie::movie
