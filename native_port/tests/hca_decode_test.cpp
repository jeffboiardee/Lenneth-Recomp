// Decodes every HCA file in soundData.cpk with the vendored clHCA and reports block errors, sample counts and
// RMS levels. Exit status 1 if any file fails to parse or any block fails to decode.
//
//   hca_decode_test <soundData.cpk>                  all files, summary
//   hca_decode_test <soundData.cpk> <id> <out.wav>   also writes file <id> (one pass, no loop) as 16-bit WAV
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "native_port/lift/cpk_archive.h"

extern "C" {
#include "native_port/third_party/clhca/clhca.h"
}

namespace {

struct Result {
    bool hca = false;
    bool ok = false;
    unsigned channels = 0, rate = 0, samples = 0, bad_blocks = 0;
    bool loop = false;
    double rms = 0, peak = 0;
};

Result decode(std::vector<unsigned char> &d, std::vector<std::int16_t> *pcm) {
    Result r;
    const int header = clHCA_isOurFile(d.data(), static_cast<unsigned>(d.size()));
    if (header <= 0) return r;
    r.hca = true;
    clHCA *h = clHCA_new();
    clHCA_stInfo info{};
    if (clHCA_DecodeHeader(h, d.data(), static_cast<unsigned>(header)) < 0 || clHCA_getInfo(h, &info) < 0) {
        clHCA_delete(h);
        return r;
    }
    r.channels = info.channelCount;
    r.rate = info.samplingRate;
    r.loop = info.loopEnabled != 0;
    std::vector<float> buf(1024 * info.channelCount);
    double sum = 0;
    std::uint64_t n = 0;
    for (unsigned b = 0; b < info.blockCount; ++b) {
        const std::size_t off = static_cast<std::size_t>(header) + static_cast<std::size_t>(b) * info.blockSize;
        if (off + info.blockSize > d.size() || clHCA_DecodeBlock(h, d.data() + off, info.blockSize) < 0) {
            ++r.bad_blocks;
            continue;
        }
        clHCA_ReadSamples(h, buf.data());
        for (unsigned i = 0; i < 1024; ++i) {
            const std::uint64_t abs = static_cast<std::uint64_t>(b) * 1024 + i;
            if (abs < info.encoderDelay || abs >= info.encoderDelay + static_cast<std::uint64_t>(info.sampleCount)) continue;
            for (unsigned c = 0; c < info.channelCount; ++c) {
                const float f = buf[i * info.channelCount + c];
                sum += static_cast<double>(f) * f;
                r.peak = std::fmax(r.peak, std::fabs(f));
                ++n;
                if (pcm) pcm->push_back(static_cast<std::int16_t>(std::lrint(std::fmax(-1.0f, std::fmin(1.0f, f)) * 32767)));
            }
        }
    }
    r.samples = static_cast<unsigned>(n / info.channelCount);
    r.rms = n ? std::sqrt(sum / static_cast<double>(n)) : 0;
    r.ok = r.bad_blocks == 0;
    clHCA_delete(h);
    return r;
}

void write_wav(const char *path, const std::vector<std::int16_t> &pcm, unsigned channels, unsigned rate) {
    std::FILE *f = std::fopen(path, "wb");
    if (!f) return;
    auto u32 = [&](std::uint32_t v) { std::fwrite(&v, 4, 1, f); };  // little-endian hosts only (test tool)
    auto u16 = [&](std::uint16_t v) { std::fwrite(&v, 2, 1, f); };
    const std::uint32_t bytes = static_cast<std::uint32_t>(pcm.size() * 2);
    std::fwrite("RIFF", 1, 4, f); u32(36 + bytes); std::fwrite("WAVEfmt ", 1, 8, f); u32(16); u16(1);
    u16(static_cast<std::uint16_t>(channels)); u32(rate); u32(rate * channels * 2); u16(static_cast<std::uint16_t>(channels * 2)); u16(16);
    std::fwrite("data", 1, 4, f); u32(bytes);
    std::fwrite(pcm.data(), 2, pcm.size(), f);
    std::fclose(f);
}

}  // namespace

int main(int argc, char **argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s <soundData.cpk> [id out.wav]\n", argv[0]);
        return 2;
    }
    valkyrie::cpk::Archive archive;
    if (!archive.open(argv[1])) {
        std::fprintf(stderr, "cannot open %s\n", argv[1]);
        return 2;
    }
    if (argc >= 4) {
        const auto id = static_cast<std::uint32_t>(std::strtoul(argv[2], nullptr, 0));
        const auto *e = archive.find_by_id(id);
        if (!e) return 2;
        std::vector<unsigned char> d = archive.read(*e);
        std::vector<std::int16_t> pcm;
        const Result r = decode(d, &pcm);
        write_wav(argv[3], pcm, r.channels, r.rate);
        std::printf("id %u: hca=%d ok=%d ch=%u rate=%u samples=%u loop=%d rms=%.4f peak=%.4f\n", id, r.hca, r.ok,
                    r.channels, r.rate, r.samples, r.loop, r.rms, r.peak);
        return r.ok ? 0 : 1;
    }
    unsigned files = 0, hca = 0, failed = 0, silent = 0;
    double seconds = 0;
    for (std::uint32_t id = 0; files < archive.file_count() && id < 100000; ++id) {
        const auto *e = archive.find_by_id(id);
        if (!e) continue;
        ++files;
        std::vector<unsigned char> d = archive.read(*e);
        const Result r = decode(d, nullptr);
        if (!r.hca) continue;
        ++hca;
        if (!r.ok) {
            ++failed;
            std::printf("FAIL id %u: %u bad blocks\n", id, r.bad_blocks);
        }
        if (r.rms < 1e-4) ++silent;
        if (r.rate) seconds += static_cast<double>(r.samples) / r.rate;
        if (std::getenv("HCA_LIST")) {
            std::printf("id %u ch=%u rate=%u samples=%u loop=%d rms=%.4f peak=%.4f\n", id, r.channels, r.rate, r.samples,
                        r.loop, r.rms, r.peak);
        }
    }
    std::printf("files=%u hca=%u failed=%u near-silent=%u total=%.1f s\n", files, hca, failed, silent, seconds);
    return failed == 0 && hca > 0 ? 0 : 1;
}
