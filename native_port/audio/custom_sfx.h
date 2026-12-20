#pragma once
// Sound effect files that play in place of the game's own, one per soundData.cpk ID: PS1 renders made from the
// player's discs, or the player's own files.
//
// Folder: VALKYRIE_CUSTOM_SFX if set, else the first `custom-sfx` folder found next to the executable, in the app
// bundle's Resources, in the working directory, or at the source tree's root (development builds).
// File: se-<soundData ID>.<ext>, <ext> one of wav, flac, ogg, mp3 (e.g. se-172.wav is the menu cursor sound).
// A file plays once, from its start, at the volume and pan the game asks for; it takes priority over an imported PS1
// sound (ps1/ps1_sounds.h) and over the game's HCA. Without a file the usual sound plays.
// Covered now: the system sound effects, IDs 172-378. VALKYRIE_CUSTOM_SFX=0 turns the feature off.

#include <memory>
#include <string>

#include "native_port/audio/custom_ost.h"

namespace valkyrie::audio {

// The custom file for a soundData.cpk ID, or "".
std::string custom_sfx_file(int cpk_id);

// The decoded file for an ID (decoded once, then kept); null when there is none or it cannot be decoded.
std::shared_ptr<CustomPcm> custom_sfx_open(int cpk_id);

// Starts decoding every file in the folder on a background thread, so the first play of each starts at once.
void custom_sfx_preload();

}  // namespace valkyrie::audio
