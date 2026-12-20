#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

// Optional PS1 sound effects (matching/ps1_disc/README.md for the formats).
//
// The Android release re-encoded the PS1 game's sound effects as low-bitrate HCA. The player may import the originals
// from their own PS1 discs: each sound the game looks up by its PS1 file number (CCD::fileNoToSoundCpkIdx, the table
// at 0x8f6e78) is read from VALKYRIE.BIN, checked against the HCA it replaces (loudness envelope, level, brightness),
// and its SPU ADPCM data is stored in a cache in the save folder, keyed by the HCA file's bytes. When a cached sound
// exists, the mixer (audio/sound_mixer.cpp) plays it in place of that HCA, rendered to the HCA's length and looped at
// the HCA's loop points, so the game's timing is unchanged. Nothing from the discs is shipped.
namespace valkyrie::ps1 {

struct ImportStats {
    int pairs = 0;     // sounds the game maps to a PS1 file
    int found = 0;     // of those, present on the given discs
    int replaced = 0;  // validated and cached
    int rejected = 0;  // differ from the HCA (left to the HCA)
    std::string error;  // non-empty when the import failed as a whole
};

// Imports from the given disc images (.cue / .bin / .iso; one or both discs) into `cache_path`, comparing with the
// HCA files of `sound_cpk` (soundData.cpk). Needs the data image loaded (the file-number table). `log` gets progress
// lines. The cache is written to a temporary file and renamed, so a failed import keeps the previous one.
ImportStats import_sounds(const std::vector<std::string> &images, const std::string &sound_cpk,
                          const std::string &cache_path, const std::function<void(const std::string &)> &log);

// The cache file in the save folder (VALKYRIE_SAVE_DIR, else the platform's application-support folder).
std::string default_cache_path();

// Loads (or reloads) the cache; returns the number of sounds. VALKYRIE_PS1_SOUNDS=0 disables the replacement.
int load_cache(const std::string &path);

// Sounds in the loaded cache.
int cached_count();
// Switches the replacement on / off for sounds started from now on (on after loading); returns the new state.
bool toggle_enabled();

// The cached PS1 sound replacing this HCA file, rendered to `samples` samples (-1..1), or false when there is none.
bool render_replacement(const unsigned char *hca, std::size_t size, unsigned samples, std::vector<float> *out);

// SPU ADPCM decoding as the PS1 plays it: blocks in order; an end block with the repeat flag jumps back to the last
// loop-start block (keeps looping until `samples` are produced); an end block without it ends the sound (the rest is
// silence).
// `used`, if given, receives the bytes of `data` the decoding read.
void decode_adpcm(const unsigned char *data, std::size_t size, unsigned samples, std::vector<float> *out,
                  std::size_t *used = nullptr);

}  // namespace valkyrie::ps1
