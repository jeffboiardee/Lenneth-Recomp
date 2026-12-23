#pragma once

// Movie soundtrack PCM hook (pull model) for the host audio mixer.
//
// The movie layer does not open an audio device. When a movie with a soundtrack starts playing, its ADX track
// is decoded up front into interleaved signed 16-bit PCM and published here; the mixer (Lib_CRISoundManager's
// host backend) pulls it from its audio callback. All functions are thread-safe.
//
//   Producer (movie layer, game thread): movie_audio_publish / movie_audio_set_playing / movie_audio_clear.
//   Consumer (mixer, any thread):        movie_audio_format / movie_audio_read.
//
// The video clock is the game's frame clock (60 updates per second), so the mixer should pull at real time;
// movie_audio_position() reports how many PCM frames were consumed, for diagnostics or resync.

#include <cstddef>
#include <cstdint>
#include <vector>

namespace valkyrie::movie {

// Replaces the current track (paused until movie_audio_set_playing(true)).
void movie_audio_publish(int sample_rate, int channels, std::vector<std::int16_t> &&interleaved);
void movie_audio_set_playing(bool playing);
void movie_audio_clear();

// True when a track is published and playing; fills the format (either pointer may be null).
bool movie_audio_format(int *sample_rate, int *channels);
// Copies up to `frames` PCM frames (frames * channels samples) into dst and advances the cursor. Returns the
// number of frames written; 0 when nothing is playing or the track ended. The caller mixes/zero-fills the rest.
std::size_t movie_audio_read(std::int16_t *dst, std::size_t frames);
// Bytes held by the published track (memory log).
std::size_t movie_audio_bytes();
// PCM frames consumed so far by movie_audio_read for the current track.
std::size_t movie_audio_position();

}  // namespace valkyrie::movie
