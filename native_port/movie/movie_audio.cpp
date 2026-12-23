#include "native_port/movie/movie_audio.h"

#include <algorithm>
#include <cstring>
#include <mutex>

namespace valkyrie::movie {

namespace {

struct Track {
    std::mutex mutex;
    std::vector<std::int16_t> pcm;
    int sample_rate = 0;
    int channels = 0;
    std::size_t cursor = 0;  // in frames
    bool playing = false;
};

Track &track() {
    static Track t;
    return t;
}

}  // namespace

void movie_audio_publish(int sample_rate, int channels, std::vector<std::int16_t> &&interleaved) {
    Track &t = track();
    std::lock_guard<std::mutex> lock(t.mutex);
    t.pcm = std::move(interleaved);
    t.sample_rate = sample_rate;
    t.channels = channels;
    t.cursor = 0;
    t.playing = false;
}

std::size_t movie_audio_bytes() {
    Track &t = track();
    std::lock_guard<std::mutex> lock(t.mutex);
    return t.pcm.capacity() * sizeof(std::int16_t);
}

void movie_audio_set_playing(bool playing) {
    Track &t = track();
    std::lock_guard<std::mutex> lock(t.mutex);
    t.playing = playing && t.channels > 0;
}

void movie_audio_clear() {
    Track &t = track();
    std::lock_guard<std::mutex> lock(t.mutex);
    t.pcm.clear();
    t.pcm.shrink_to_fit();
    t.sample_rate = 0;
    t.channels = 0;
    t.cursor = 0;
    t.playing = false;
}

bool movie_audio_format(int *sample_rate, int *channels) {
    Track &t = track();
    std::lock_guard<std::mutex> lock(t.mutex);
    if (sample_rate != nullptr) *sample_rate = t.sample_rate;
    if (channels != nullptr) *channels = t.channels;
    return t.playing;
}

std::size_t movie_audio_read(std::int16_t *dst, std::size_t frames) {
    Track &t = track();
    std::lock_guard<std::mutex> lock(t.mutex);
    if (!t.playing || t.channels <= 0 || dst == nullptr) {
        return 0;
    }
    const std::size_t total = t.pcm.size() / static_cast<std::size_t>(t.channels);
    const std::size_t n = std::min(frames, total - std::min(total, t.cursor));
    std::memcpy(dst, t.pcm.data() + t.cursor * t.channels, n * t.channels * sizeof(std::int16_t));
    t.cursor += n;
    return n;
}

std::size_t movie_audio_position() {
    Track &t = track();
    std::lock_guard<std::mutex> lock(t.mutex);
    return t.cursor;
}

}  // namespace valkyrie::movie
