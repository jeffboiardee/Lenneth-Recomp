#pragma once
// Player-supplied soundtrack: audio files that play in place of the game's music, one per Sound Mode track.
//
// Folder: VALKYRIE_CUSTOM_BGM if set, else the first `custom-bgm` folder found next to the executable, in the working
// directory, or at the source tree's root (development builds). It holds the player's own picks and the PS1
// soundtrack rendered from the player's own disc (matching/ps1_disc/music/make_music.py writes bgm-NN.flac there).
// A track's file is, in this order:
//   1. named in a JSON file in the folder (any *.json): {"1": "Dragon Dance.flac", "bgm-02": "x.ogg", ...}; keys are
//      the Sound Mode track number ("1", "01", "bgm-01"); a path is relative to the folder unless absolute;
//   2. bgm-01.<ext> (or bgm-1.<ext>), <ext> one of mp3, wav, flac, ogg.
// The track number is the one shown in Collection > Sound Mode (the game's soundTable order, from 1).
// A file loops whole, or, when it carries LOOPSTART and LOOPLENGTH (or LOOPEND) tags in samples (the RPG Maker
// convention; FLAC / Ogg comments, ID3 TXXX), it plays its intro once and then repeats that region. It loops only
// where the game's own track loops (jingles play once).
// When there is no file for a track (or it cannot be decoded) the game's own music plays.
// VALKYRIE_CUSTOM_BGM=0 turns custom music off.

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace valkyrie::audio {

// A decoded custom track: 48 kHz interleaved stereo int16, filled by a worker thread.
class CustomPcm {
public:
    virtual ~CustomPcm() = default;
    // Frames decoded so far, and whether decoding has finished (the count is then final).
    virtual std::size_t available(bool *finished) const = 0;
    virtual const std::int16_t *frames() const = 0;
    // The loop region in output frames ([start, end)), from the file's LOOPSTART / LOOPLENGTH tags; end 0 = none.
    virtual std::size_t loop_start() const { return 0; }
    virtual std::size_t loop_end() const { return 0; }
};

// The Sound Mode track (1-based) whose music is soundData.cpk file `cpk_id`, or 0.
int custom_ost_track_of_cpk_id(int cpk_id);

// The custom file for a track, or an empty string.
std::string custom_ost_file(int track);

// Starts decoding a file (or returns the one already decoded / decoding); null when it cannot be opened.
std::shared_ptr<CustomPcm> custom_ost_open(const std::string &path);

// Shared with custom_sfx.cpp:
// the folder named by environment variable `env` ("0" = off), else the first `name` folder found next to the
// executable, in the app bundle's Resources, in the working directory, or at the source tree's root; "" if none.
std::string custom_audio_folder(const char *env, const char *name);
// Starts decoding a file to 48 kHz stereo int16 on its own thread (no caching); null when it cannot be opened or the
// build has no FFmpeg audio decoding.
std::shared_ptr<CustomPcm> custom_audio_decode(const std::string &path);
bool custom_audio_is_file(const std::string &path);
// Decoded custom-audio buffers alive now: count, bytes decoded into them, bytes of address space reserved.
void custom_audio_stats(long *live, long long *decoded_bytes, long long *reserved_bytes);

}  // namespace valkyrie::audio
