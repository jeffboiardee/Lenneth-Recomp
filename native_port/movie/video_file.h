#pragma once

// A player-supplied video file (mp4, mov, mkv, webm) played in place of a movieData.cpk movie: streamed from disk
// through FFmpeg's libavformat / libavcodec, converted to RGBA by libswscale, soundtrack resampled by libswresample.
// Built without those (VALKYRIE_HAVE_FFMPEG_VIDEO undefined), open() always fails and the game's own movie plays.

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace valkyrie::movie {

class VideoFile {
public:
    VideoFile();
    ~VideoFile();
    VideoFile(const VideoFile &) = delete;
    VideoFile &operator=(const VideoFile &) = delete;

    // Opens the file and decodes the first picture. False if there is no decodable video stream.
    bool open(const std::string &path);

    int width() const;
    int height() const;
    double fps() const;
    long frame_count() const;  // estimate from the duration, for the log

    // As MovieDecoder: moves to the picture showing at frame_index / fps() seconds, by the file's timestamps.
    bool advance_to(long frame_index);
    const std::uint8_t *rgba() const;
    long current_frame() const;
    bool ended() const;

    // The whole soundtrack as 48 kHz stereo s16. Opens the file again, so it may run beside advance_to on
    // another thread. False if there is no decodable audio.
    bool decode_audio(std::vector<std::int16_t> &pcm, int &sample_rate, int &channels) const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace valkyrie::movie
