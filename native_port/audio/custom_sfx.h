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

// The custom file for a soundData.cpk ID, or "". With Undub on (audio.undub), se-<id>.<ext> in the custom-undub
// folder comes first (the Japanese release's sounds with Lenneth's voice: 373, 375, 376), then custom-sfx.
std::string custom_sfx_file(int cpk_id);

// Whether an ID has a file in either folder, whatever the Undub switch (it changes while the game runs).
bool custom_sfx_possible(int cpk_id);

// The decoded file for an ID (decoded once, then kept); null when there is none or it cannot be decoded.
std::shared_ptr<CustomPcm> custom_sfx_open(int cpk_id);

// Starts decoding every file in the folder on a background thread, so the first play of each starts at once.
void custom_sfx_preload();

// Undubbed voice lines (vp-settings.ini audio.undubbed_voices): files that play in place of the game's voice lines,
// one per soundData.cpk ID. Folder: VALKYRIE_CUSTOM_VOICES, else the first `custom-voices` folder found as above.
// File: vo-<soundData ID>.<ext> (VALKYRIE_TRACE_VOICES=1 logs each voice line's ID as it plays).
// Undub (vp-settings.ini audio.undub): the Japanese voice track, vo-<soundData ID>.<ext> files made from the
// player's Japanese PS1 discs by scripts/undub/make_undub.py. Folder: VALKYRIE_CUSTOM_UNDUB, else the first
// `custom-undub` folder found as above. A custom voice file (when audio.undubbed_voices is on) overrides Undub.
// Both switches are read on every call. "" / null when neither has a file for the line.
std::string custom_voice_file(int cpk_id);
std::shared_ptr<CustomPcm> custom_voice_open(int cpk_id);

// Generated voices for unvoiced message lines (vp-settings.ini audio.generated_voices, or
// VALKYRIE_GENERATED_VOICES=1 / 0): uv-<line id>.<ext> in the same folder, the line id being <file>-<msg> as in
// docs/unvoiced (scripts/unvoiced/gen_unvoiced.py). An optional aliases.tsv ("<line id>\t<line id>") points lines
// repeated in several scenes at one file. "" when the setting is off, audio.undub is on, or there is no file.
std::string custom_uvoice_file(const std::string &line_id);
bool custom_uvoice_enabled();
// True when generated voices could be switched on while running: a voices folder exists (and the environment does
// not force them off).
bool custom_uvoice_possible();

}  // namespace valkyrie::audio
