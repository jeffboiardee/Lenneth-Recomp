#pragma once

// Host movie decoder: USM demuxer + FFmpeg libavcodec (mpeg1video for pictures, adpcm_adx for the soundtrack).
// Built without FFmpeg (VALKYRIE_HAVE_FFMPEG undefined), open() always fails and the game takes its
// "no movie" path.

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace valkyrie::movie {

class VideoFile;

class MovieDecoder {
public:
    MovieDecoder();
    ~MovieDecoder();
    MovieDecoder(const MovieDecoder &) = delete;
    MovieDecoder &operator=(const MovieDecoder &) = delete;

    // Demuxes `data` (not copied: it must stay valid until the decoder is destroyed) and decodes the first
    // picture, so width()/height() are known. Returns false if the data is not a decodable USM movie.
    bool open(const std::uint8_t *data, std::size_t size);

    // Plays a video file of the player's (movie/video_file.h) instead; the other calls then act on it.
    bool open_file(const std::string &path);

    int width() const;
    int height() const;
    double fps() const;
    std::size_t total_video_packets() const;

    // Decodes forward until `frame_index` (0-based display order) is the current picture, or the stream ends.
    // Returns true if the current picture changed. Never goes backwards.
    bool advance_to(long frame_index);
    // The current picture as tightly packed RGBA8888 (width*height*4 bytes), or null before the first picture.
    const std::uint8_t *rgba() const;
    long current_frame() const;  // index of the current picture, -1 before the first
    bool ended() const;          // true once advance_to ran past the last picture

    // Decodes the whole ADX soundtrack to interleaved s16. Returns false if the movie has no (decodable) audio.
    bool decode_audio(std::vector<std::int16_t> &pcm, int &sample_rate, int &channels);

    static bool available();  // false when built without FFmpeg

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
    std::unique_ptr<VideoFile> file_;  // set by open_file
};

}  // namespace valkyrie::movie
