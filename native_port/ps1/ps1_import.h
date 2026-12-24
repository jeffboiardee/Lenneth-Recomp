#pragma once

#include <functional>
#include <string>
#include <vector>

// The PS1 audio import: renders audio from the player's own PS1 discs into the folders the game plays them from.
// Nothing from the discs ships with the game. Run by the launcher through `LennethRecomp --import-ps1` (game_main.cpp),
// after the game data is loaded (it reads the game's track and sound tables).
//
//   sound effects  (US disc)     the PS1 originals of the sounds the Android release re-encoded (ps1_sounds.h, a
//                                cache in the save folder) and the system sound effects rendered through the game's
//                                own sound driver (custom-sfx/se-<ID>.wav)
//   music          (US disc)     every Sound Mode track rendered through the sound driver, with loop points
//                                (custom-bgm/bgm-NN.flac); C++ port of matching/ps1_disc/music/make_music.py
//   Japanese voices (JP discs)   the Japanese voice track (custom-undub/vo-<ID>.flac) and Lenneth's Japanese grunts
//                                (custom-undub/se-373..376.wav); C++ port of scripts/undub/make_undub.py
namespace valkyrie::ps1 {

struct ImportOptions {
    std::vector<std::string> us_discs;  // disc images (.cue / .bin / .iso / .chd), disc 1 and / or 2
    std::vector<std::string> jp_discs;
    bool sound_effects = false, music = false, japanese_voices = false;
    bool overwrite = false;    // rewrite files that exist (otherwise they are kept)
    std::string sfx_folder;    // custom-sfx
    std::string bgm_folder;    // custom-bgm
    std::string undub_folder;  // custom-undub
    std::string sound_cpk;     // the game data's soundData.cpk (for levels and the sound-effect comparison)
    std::string sound_cache;   // the PS1 sound-effect cache (ps1_sounds.h default_cache_path())
    int jobs = 0;              // worker threads (0: from the processor count)
};

// Progress: `fraction` of the whole import done (0..1) and a line for the player.
using ImportProgress = std::function<void(double fraction, const std::string &line)>;

// Runs the import. Returns true when every part that was asked for worked (a part that fails is reported through
// `progress` and the others still run); `summary` gets one line per part.
bool run_import(const ImportOptions &options, const ImportProgress &progress, std::vector<std::string> *summary);

}  // namespace valkyrie::ps1
