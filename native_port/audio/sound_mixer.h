#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

// Host audio back end for the game's sound manager (fine_lib::Lib_CRISoundManager, ported in
// lift/lib_cri_sound_manager_port.cpp). It replaces the CRI ADX2 runtime: the game hands the manager
// in-memory HCA files (from soundData.cpk), which are decoded here with clHCA (third_party/clhca, ISC)
// and mixed to an SDL2 audio device.
//
// A voice is one CRI player of the original manager: 4 BGM players, 16 SE players and 16 game SE
// players. Voice ids are 0..kVoiceCount-1 (see lib_cri_sound_manager_port.cpp for the mapping).
//
// Output modes (chosen once, on first use):
//   - SDL audio device (normal windowed runs);
//   - no device: VALKYRIE_AUDIO=0, or a headless run (VALKYRIE_FRAMES set) unless VALKYRIE_AUDIO=1, or the
//     device failed to open. Voices then advance in game time via tick() so play/stop status still behaves.
// VALKYRIE_AUDIO_DUMP=<file.wav> additionally records the mixed output (16-bit stereo, 48 kHz).
// VALKYRIE_TRACE_AUDIO=1 logs every play/stop request.
namespace valkyrie::audio {

constexpr int kVoiceCount = 38;
// The last voices are the host's own: generated voices for unvoiced message lines (lift/unvoiced_voice_port.cpp), and
// cues of the host's features (the Instant Victory button's sound, lift/vp_settings_game_port.cpp).
constexpr int kGeneratedVoice = 36;
constexpr int kCueVoice = 37;
// soundData.cpk IDs from here are voice lines (CCD::soundCpkIdxToVoiceNo); below are music and sound effects.
constexpr int kFirstVoiceLineId = 379;

class CustomPcm;
constexpr int kOutputRate = 48000;

// CRI player status values as the game reads them (criAtomExPlayer_GetStatus).
enum Status : int { kStop = 0, kPrep = 1, kPlaying = 2, kPlayEnd = 3, kError = 4 };

// Starts `voice` on a copy of the HCA file at data[0..size). volume is linear 0..1, pan_deg the CRI 3D pan angle
// (-90 = left, 0 = centre, +90 = right). Returns false (voice left stopped) if the data is not decodable HCA.
// music_track: the Sound Mode track (1-based) this HCA is, or 0; a player-supplied file for that track
// (audio/custom_ost.h) then plays instead, from its start, looping the whole file.
// sfx_id: the soundData.cpk ID this HCA is, or 0; a custom sound effect file for it (audio/custom_sfx.h) then plays
// instead, once (it takes priority over an imported PS1 sound and over the HCA).
// voice_line_id: the soundData.cpk ID of a voice line, or 0; its undubbed file (custom_voice_file) then plays instead.
bool play(int voice, const void *data, std::size_t size, float volume, float pan_deg, int music_track = 0,
          int sfx_id = 0, int voice_line_id = 0);
// Starts `voice` on a decoded custom file (plays once). false when pcm is null.
bool play_file(int voice, std::shared_ptr<CustomPcm> pcm, float volume, float pan_deg);
// Stops the voice (fading out over the fade-out time if a fader is attached). Its status becomes kStop.
void stop(int voice);
int status(int voice);
void set_pause(int voice, bool paused);
bool is_paused(int voice);
void set_volume(int voice, float volume);
void set_pan(int voice, float pan_deg);
// Fader emulation (criAtomExPlayer_AttachFader / SetFadeInTime / SetFadeOutTime).
void set_fader(int voice, bool attached);
void set_fade_in_ms(int voice, int ms);
void set_fade_out_ms(int voice, int ms);
// criAtomExPlayer_LimitLoopCount: -1 = loop forever (default), -2 = ignore loop points, n >= 0 = loop n times.
void set_loop_limit(int voice, int count);
// Playback time in milliseconds since start (criAtomExPlayer_GetTime), 0 when stopped.
std::int64_t time_ms(int voice);

// Decodes a whole mono-mixed HCA file (no loops) to samples in -1..1; false if it is not a playable HCA.
bool decode_hca_mono(const void *data, std::size_t size, std::vector<float> *out, int *rate);
// The same, as interleaved stereo (a mono file is copied to both sides).
bool decode_hca_stereo(const void *data, std::size_t size, std::vector<float> *out, int *rate);

// Fast-forward: music, voice lines and movie soundtracks play `rate` times as fast, at their own pitch (audio/time_stretch.h).
// Sound effects keep their speed. 1 is normal.
void set_speed(double rate);

// Advances one game frame (1/60 s) when no audio device is open. Called from Lib_CRISoundManager::update().
void tick();

// Voices with a stream attached (playing, paused or fading out), for the memory log.
int live_streams();

// Starts the voice's gain from silence, rising to full over `ms` (e.g. music that would cut in hard after a movie).
void fade_in_now(int voice, int ms);

}  // namespace valkyrie::audio
