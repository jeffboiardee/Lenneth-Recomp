// Decodes every movie in movieData.cpk with the host USM demuxer + FFmpeg decoder and reports size, frame
// count and soundtrack length. Usage: movie_decoder_test <movieData.cpk> [dump_dir [frame]]
// With dump_dir, writes <dump_dir>/<id>.ppm (the picture at `frame`, default 300) for each movie.
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "native_port/lift/cpk_archive.h"
#include "native_port/movie/movie_decoder.h"

int main(int argc, char **argv) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: %s movieData.cpk [dump_dir [frame]]\n", argv[0]);
        return 2;
    }
    valkyrie::cpk::Archive archive;
    if (!archive.open(argv[1])) {
        std::fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }
    const long dump_frame = argc > 3 ? std::atol(argv[3]) : 300;
    int failures = 0;
    for (unsigned id = 0; id < archive.file_count(); ++id) {
        const valkyrie::cpk::Entry *e = archive.find_by_id(id);
        if (e == nullptr) {
            continue;
        }
        const std::vector<unsigned char> bytes = archive.read(*e);
        valkyrie::movie::MovieDecoder dec;
        if (!dec.open(bytes.data(), bytes.size())) {
            std::printf("%2u: OPEN FAILED\n", id);
            ++failures;
            continue;
        }
        std::vector<unsigned char> dump;
        long frames = 1;
        while (dec.advance_to(frames)) {
            if (dec.current_frame() == dump_frame) {
                dump.assign(dec.rgba(), dec.rgba() + static_cast<size_t>(dec.width()) * dec.height() * 4);
            }
            ++frames;
        }
        frames = dec.current_frame() + 1;
        std::vector<std::int16_t> pcm;
        int rate = 0, channels = 0;
        const bool audio = dec.decode_audio(pcm, rate, channels);
        std::printf("%2u: %dx%d %.3f fps, %ld/%zu pictures (%.2fs), audio %s %d Hz x%d, %.2fs\n", id, dec.width(),
                    dec.height(), dec.fps(), frames, dec.total_video_packets(), frames / dec.fps(),
                    audio ? "adx" : "none", rate, channels, audio ? double(pcm.size()) / channels / rate : 0.0);
        if (static_cast<size_t>(frames) != dec.total_video_packets()) {
            ++failures;
        }
        if (argc > 2 && !dump.empty()) {
            const std::string path = std::string(argv[2]) + "/" + std::to_string(id) + ".ppm";
            if (FILE *f = std::fopen(path.c_str(), "wb")) {
                std::fprintf(f, "P6\n%d %d\n255\n", dec.width(), dec.height());
                for (size_t i = 0; i < dump.size(); i += 4) {
                    std::fwrite(&dump[i], 1, 3, f);
                }
                std::fclose(f);
            }
        }
    }
    std::printf("%d failure(s)\n", failures);
    return failures == 0 ? 0 : 1;
}
