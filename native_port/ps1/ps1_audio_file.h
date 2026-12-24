#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

// Writes the PS1 audio import's files (ps1_import.h). Each file is written under a temporary name and renamed when
// complete, so an interrupted import never leaves a half-written file behind.
namespace valkyrie::ps1 {

using AudioTags = std::vector<std::pair<std::string, std::string>>;

// 16-bit PCM WAV.
bool write_wav(const std::string &path, int rate, int channels, const std::int16_t *pcm, std::size_t frames,
               std::string *error);

// FLAC with Vorbis comment tags (LOOPSTART / LOOPLENGTH for the custom soundtrack loader). Needs FFmpeg's FLAC
// encoder; without FFmpeg it returns false with `error` set.
bool write_flac(const std::string &path, int rate, int channels, const std::int16_t *pcm, std::size_t frames,
                const AudioTags &tags, std::string *error);

// True when write_flac can work in this build.
bool flac_available();

}  // namespace valkyrie::ps1
