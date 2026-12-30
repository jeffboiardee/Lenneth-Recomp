#include "native_port/audio/sound_mixer.h"
#include "native_port/audio/custom_ost.h"
#include "native_port/audio/time_stretch.h"
#include "native_port/audio/custom_sfx.h"
#include "native_port/movie/movie_audio.h"
#include "native_port/ps1/ps1_sounds.h"

#include <SDL.h>
#ifdef __APPLE__
#include <AudioToolbox/AudioToolbox.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <vector>

extern "C" {
#include "native_port/third_party/clhca/clhca.h"
}

namespace valkyrie::audio {
namespace {

bool trace_enabled() {
    static const bool on = std::getenv("VALKYRIE_TRACE_AUDIO") != nullptr;
    return on;
}

// Streams one in-memory HCA file: decodes 1024-sample blocks on demand, skips the encoder delay, and
// follows the loop points the way the CRI player does (loop forever unless limited).
class HcaStream {
public:
    bool open(std::vector<unsigned char> data, bool allow_replacement = true) {
        data_ = std::move(data);
        if (data_.size() < 8) return false;
        const int header = clHCA_isOurFile(data_.data(), static_cast<unsigned>(data_.size()));
        if (header <= 0 || static_cast<std::size_t>(header) > data_.size()) return false;
        hca_.reset(clHCA_new());
        if (!hca_ || clHCA_DecodeHeader(hca_.get(), data_.data(), static_cast<unsigned>(header)) < 0) return false;
        if (clHCA_getInfo(hca_.get(), &info_) < 0 || info_.channelCount == 0 || info_.channelCount > 8 ||
            info_.samplesPerBlock != 1024 || info_.encryptionEnabled) {
            return false;
        }
        header_size_ = static_cast<std::size_t>(header);
        block_.assign(static_cast<std::size_t>(info_.samplesPerBlock) * info_.channelCount, 0.0f);
        // The player's imported PS1 sound for this file (ps1/ps1_sounds.h), rendered to the HCA's length (and past
        // its loop end) so the loop points and timing stay the HCA's.
        if (allow_replacement && info_.channelCount == 1) {
            const unsigned total = info_.loopEnabled ? std::max(info_.sampleCount, info_.loopEndSample + 1)
                                                     : info_.sampleCount;
            if (valkyrie::ps1::render_replacement(data_.data(), data_.size(), total, &pcm_) && trace_enabled()) {
                std::fprintf(stderr, "[audio] PS1 sound in place of this HCA (%u samples at %u Hz)\n", total,
                             info_.samplingRate);
            }
        }
        seek(0);
        return true;
    }
    bool replaced() const { return !pcm_.empty(); }
    // A player-supplied file plays instead of the HCA: 48 kHz stereo. A soundtrack file (custom_ost.h) loops whole,
    // or its tagged loop region, when the HCA loops; a sound effect file (custom_sfx.h) plays once.
    void set_custom(std::shared_ptr<CustomPcm> custom, bool loop = true) {
        custom_ = std::move(custom);
        custom_pos_ = 0;
        custom_loop_ = loop;
    }

    bool loops() const { return info_.loopEnabled != 0; }
    int channels() const { return custom_ ? 2 : static_cast<int>(info_.channelCount); }
    int rate() const { return custom_ ? kOutputRate : static_cast<int>(info_.samplingRate); }
    void set_loop_limit(int count) { loops_left_ = count; }

    // Writes one source frame as stereo. Returns false at the end of the stream.
    bool next(float &l, float &r) {
        if (custom_) return next_custom(l, r);
        const bool loop = info_.loopEnabled && loops_left_ != -2 && loops_left_ != 0;
        const unsigned end = loop ? info_.loopEndSample : info_.sampleCount;
        if (pos_ >= end) {
            if (!loop) return false;
            if (loops_left_ > 0) --loops_left_;
            seek(info_.loopStartSample);
        }
        if (!pcm_.empty()) {
            if (pos_ >= pcm_.size()) return false;
            l = r = pcm_[pos_++];
            return true;
        }
        if (block_pos_ >= info_.samplesPerBlock) {
            if (!decode(next_block_++)) return false;
            block_pos_ = 0;
        }
        const float *f = &block_[static_cast<std::size_t>(block_pos_) * info_.channelCount];
        l = f[0];
        r = info_.channelCount > 1 ? f[1] : f[0];
        ++block_pos_;
        ++pos_;
        return true;
    }

private:
    bool next_custom(float &l, float &r) {
        bool finished = false;
        std::size_t n = custom_->available(&finished);
        // A tagged loop region: back to its start at its end (once those frames are decoded).
        const std::size_t loop_end = custom_->loop_end();
        if (loop_end != 0 && custom_pos_ >= loop_end && custom_loop_ && loops_left_ != 0 && loops_left_ != -2 &&
            custom_->loop_start() < loop_end) {
            if (loops_left_ > 0) --loops_left_;
            custom_pos_ = custom_->loop_start();
        }
        if (custom_pos_ >= n) {
            if (!finished || n == 0) {  // still decoding (or nothing yet): silence until the frames arrive
                l = r = 0.0f;
                return !(finished && n == 0);
            }
            if (!custom_loop_ || loops_left_ == 0 || loops_left_ == -2) return false;
            if (loops_left_ > 0) --loops_left_;
            custom_pos_ = 0;
        }
        const std::int16_t *f = custom_->frames() + custom_pos_ * 2;
        l = f[0] / 32768.0f;
        r = f[1] / 32768.0f;
        ++custom_pos_;
        return true;
    }

    struct Deleter {
        void operator()(clHCA *p) const { clHCA_delete(p); }
    };

    bool decode(unsigned block) {
        if (block >= info_.blockCount) return false;
        const std::size_t off = header_size_ + static_cast<std::size_t>(block) * info_.blockSize;
        if (off + info_.blockSize > data_.size()) return false;
        if (clHCA_DecodeBlock(hca_.get(), data_.data() + off, info_.blockSize) < 0) {
            std::fill(block_.begin(), block_.end(), 0.0f);  // corrupt block: emit silence, keep going
        } else {
            clHCA_ReadSamples(hca_.get(), block_.data());
        }
        return true;
    }

    // Positions at `sample` (counted after the encoder delay). The block before the target is decoded first
    // so the IMDCT overlap of the target block is primed.
    void seek(unsigned sample) {
        if (!pcm_.empty()) {
            pos_ = sample;
            return;
        }
        const unsigned abs = sample + info_.encoderDelay;
        const unsigned block = abs / info_.samplesPerBlock;
        clHCA_DecodeReset(hca_.get());
        if (block > 0) decode(block - 1);
        next_block_ = block;
        block_pos_ = info_.samplesPerBlock;  // forces a decode of `block` on the next read
        skip_to_ = abs % info_.samplesPerBlock;
        pos_ = sample;
        if (skip_to_ != 0) {
            if (decode(next_block_++)) block_pos_ = skip_to_;
        }
    }

    std::vector<unsigned char> data_;
    std::unique_ptr<clHCA, Deleter> hca_;
    clHCA_stInfo info_{};
    std::size_t header_size_ = 0;
    std::vector<float> block_;
    unsigned next_block_ = 0;
    unsigned block_pos_ = 0;
    unsigned skip_to_ = 0;
    unsigned pos_ = 0;  // samples produced, after the encoder delay
    int loops_left_ = -1;
    std::vector<float> pcm_;  // an imported PS1 sound playing in place of the HCA, or empty
    std::shared_ptr<CustomPcm> custom_;  // a player-supplied track playing in place of the HCA, or null
    std::size_t custom_pos_ = 0;
    bool custom_loop_ = true;
};

struct Voice {
    std::unique_ptr<HcaStream> stream;
    int status = kStop;
    bool paused = false;
    float volume = 1.0f;
    float pan_deg = 0.0f;
    // Fader emulation: gain ramps towards fade_target at fade_step per output frame.
    bool fader = false;
    int fade_in_ms = 0;
    int fade_out_ms = 0;
    float fade_gain = 1.0f;
    float fade_step = 0.0f;
    bool releasing = false;  // fading out after stop(); the stream is dropped when the gain reaches 0
    int loop_limit = -1;
    // Resampler state: f0 / f1 the two source frames around the output position (linear), h the last four source
    // frames, oldest first (Gaussian, the PS1 SPU's interpolation, for mono sounds below 44.1 kHz).
    double step = 1.0;
    double frac = 0.0;
    float f0[2] = {0, 0};
    float f1[2] = {0, 0};
    bool gauss = false;
    float h[4][2] = {};
    bool src_done = false;
    double out_frames = 0;       // output frames of the file played so far (more than real time under fast-forward)
    bool follows_speed = false;  // music or a voice line: set_speed applies
    TimeStretch stretch;         // keeps the pitch when it does
};

struct Mixer {
    std::mutex mu;
    Voice voices[kVoiceCount];
    bool initialised = false;
    SDL_AudioDeviceID device = 0;
    std::FILE *dump = nullptr;
    std::uint32_t dump_bytes = 0;
    // Movie soundtrack (movie/movie_audio.h), resampled linearly to kOutputRate.
    float limiter_gain = 1.0f;  // render_locked's peak limiter
    double speed = 1.0;         // set_speed
    TimeStretch movie_stretch;
    double movie_frac = 1.0;
    float movie_f0[2] = {0, 0}, movie_f1[2] = {0, 0};
};

// The PS1 SPU's Gaussian interpolation table (spu_gauss.inc), scaled to 1.0 = 0x8000.
const float *spu_gauss() {
    static const float *table = [] {
        static const short raw[512] = {
#include "native_port/audio/spu_gauss.inc"
        };
        static float t[512];
        for (int i = 0; i < 512; ++i) t[i] = raw[i] / 32768.0f;
        return t;
    }();
    return table;
}

// Adds the playing movie's soundtrack (if any) to out. Caller holds the mutex.
void mix_movie_locked(Mixer &m, float *out, int frames) {
    int rate = 0, channels = 0;
    if (!valkyrie::movie::movie_audio_format(&rate, &channels) || rate <= 0 || channels <= 0) {
        m.movie_frac = 1.0;
        m.movie_f0[0] = m.movie_f0[1] = m.movie_f1[0] = m.movie_f1[1] = 0;
        m.movie_stretch.reset();
        return;
    }
    const double step = static_cast<double>(rate) / kOutputRate;
    const double speed = m.device != 0 ? m.speed : 1.0;
    if (valkyrie::movie::movie_audio_position() == 0) m.movie_stretch.reset();  // another soundtrack from its start
    std::int16_t frame[8] = {};
    auto pull = [&](float &l, float &r) {
        if (valkyrie::movie::movie_audio_read(frame, 1) != 1) return false;
        l = frame[0] / 32768.0f;
        r = (channels > 1 ? frame[1] : frame[0]) / 32768.0f;
        return true;
    };
    for (int i = 0; i < frames; ++i) {
        while (m.movie_frac >= 1.0) {
            m.movie_frac -= 1.0;
            m.movie_f0[0] = m.movie_f1[0];
            m.movie_f0[1] = m.movie_f1[1];
            if (!m.movie_stretch.next(speed, rate, pull, m.movie_f1[0], m.movie_f1[1])) {
                m.movie_f1[0] = m.movie_f1[1] = 0;
            }
        }
        const float t = static_cast<float>(m.movie_frac);
        out[2 * i] += m.movie_f0[0] + (m.movie_f1[0] - m.movie_f0[0]) * t;
        out[2 * i + 1] += m.movie_f0[1] + (m.movie_f1[1] - m.movie_f0[1]) * t;
        m.movie_frac += step;
    }
}

Mixer &mixer() {
    static Mixer m;
    return m;
}

void write_wav_header(std::FILE *f, std::uint32_t data_bytes) {
    auto u32 = [&](std::uint32_t v) { unsigned char b[4] = {static_cast<unsigned char>(v), static_cast<unsigned char>(v >> 8), static_cast<unsigned char>(v >> 16), static_cast<unsigned char>(v >> 24)}; std::fwrite(b, 1, 4, f); };
    auto u16 = [&](std::uint16_t v) { unsigned char b[2] = {static_cast<unsigned char>(v), static_cast<unsigned char>(v >> 8)}; std::fwrite(b, 1, 2, f); };
    std::fseek(f, 0, SEEK_SET);
    std::fwrite("RIFF", 1, 4, f);
    u32(36 + data_bytes);
    std::fwrite("WAVEfmt ", 1, 8, f);
    u32(16);
    u16(1);
    u16(2);
    u32(kOutputRate);
    u32(kOutputRate * 4);
    u16(4);
    u16(16);
    std::fwrite("data", 1, 4, f);
    u32(data_bytes);
    std::fseek(f, 0, SEEK_END);
}

void pan_gains(float pan_deg, int channels, float &gl, float &gr) {
    const float p = std::clamp(pan_deg, -90.0f, 90.0f) / 90.0f;  // -1 .. 1
    if (channels == 1) {
        const float a = (p + 1.0f) * 0.25f * 3.14159265f;  // equal-power pan
        gl = std::cos(a) * 1.41421356f;
        gr = std::sin(a) * 1.41421356f;
        gl = std::min(gl, 1.0f);
        gr = std::min(gr, 1.0f);
    } else {
        gl = p > 0 ? 1.0f - p : 1.0f;  // balance for stereo sources
        gr = p < 0 ? 1.0f + p : 1.0f;
    }
}

void drop_stream(Voice &v) {
    v.stream.reset();
    v.releasing = false;
    v.paused = false;
}

// Mixes `frames` stereo frames into out (overwrites). Caller holds the mutex.
void render_locked(Mixer &m, float *out, int frames) {
    std::fill(out, out + static_cast<std::size_t>(frames) * 2, 0.0f);
    for (Voice &v : m.voices) {
        if (!v.stream || v.paused) continue;
        float gl, gr;
        pan_gains(v.pan_deg, v.stream->channels(), gl, gr);
        // Without a device voices advance in game time (tick), which fast-forward already speeds up.
        const double speed = v.follows_speed && m.device != 0 ? m.speed : 1.0;
        for (int i = 0; i < frames; ++i) {
            if (v.src_done && v.frac >= 1.0) break;
            const float t = static_cast<float>(v.frac);
            float l, r;
            if (v.gauss) {
                // The SPU's 4-point Gaussian: softer than linear, with far less aliasing ("fizz") on low-rate sounds.
                const float *g = spu_gauss();
                const int p = std::min(static_cast<int>(t * 256.0f), 255);
                l = g[255 - p] * v.h[0][0] + g[511 - p] * v.h[1][0] + g[256 + p] * v.h[2][0] + g[p] * v.h[3][0];
                r = l;
            } else {
                l = v.f0[0] + (v.f1[0] - v.f0[0]) * t;
                r = v.f0[1] + (v.f1[1] - v.f0[1]) * t;
            }
            if (v.fade_step != 0.0f) {
                v.fade_gain += v.fade_step;
                if (v.fade_gain >= 1.0f) { v.fade_gain = 1.0f; v.fade_step = 0.0f; }
                if (v.fade_gain <= 0.0f) { v.fade_gain = 0.0f; v.fade_step = 0.0f; }
            }
            const float g = v.volume * v.fade_gain;
            out[2 * i] += l * g * gl;
            out[2 * i + 1] += r * g * gr;
            v.out_frames += speed;
            v.frac += v.step;
            while (v.frac >= 1.0 && !v.src_done) {
                v.frac -= 1.0;
                v.f0[0] = v.f1[0];
                v.f0[1] = v.f1[1];
                auto pull = [&v](float &l, float &r) { return v.stream->next(l, r); };
                if (!v.stretch.next(speed, v.stream->rate(), pull, v.f1[0], v.f1[1])) {
                    v.f1[0] = v.f1[1] = 0.0f;
                    v.src_done = true;
                }
                std::memmove(v.h[0], v.h[1], sizeof v.h[0] * 3);
                v.h[3][0] = v.f1[0];
                v.h[3][1] = v.f1[1];
            }
        }
        if (v.releasing && v.fade_gain <= 0.0f) {
            drop_stream(v);
        } else if (v.src_done && v.frac >= 1.0) {
            drop_stream(v);
            if (v.status == kPlaying) v.status = kPlayEnd;
        }
    }
    mix_movie_locked(m, out, frames);
    // Peak limiter: music, voices and sound effects can add up past full scale, and clipping them is harsh. The gain
    // drops at once to keep the peak at kCeiling and recovers over ~150 ms (CRI's mixer and the PS1 SPU have headroom).
    constexpr float kCeiling = 0.97f;
    const float release = 1.0f - std::exp(-1.0f / (0.150f * kOutputRate));
    for (int i = 0; i < frames; ++i) {
        const float peak = std::max(std::fabs(out[2 * i]), std::fabs(out[2 * i + 1]));
        if (peak * m.limiter_gain > kCeiling) m.limiter_gain = kCeiling / peak;
        out[2 * i] = std::clamp(out[2 * i] * m.limiter_gain, -1.0f, 1.0f);
        out[2 * i + 1] = std::clamp(out[2 * i + 1] * m.limiter_gain, -1.0f, 1.0f);
        m.limiter_gain += (1.0f - m.limiter_gain) * release;
    }
    if (m.dump) {
        std::vector<std::int16_t> pcm(static_cast<std::size_t>(frames) * 2);
        for (std::size_t i = 0; i < pcm.size(); ++i) pcm[i] = static_cast<std::int16_t>(std::lrint(out[i] * 32767.0f));
        std::fwrite(pcm.data(), sizeof(std::int16_t), pcm.size(), m.dump);
        m.dump_bytes += static_cast<std::uint32_t>(pcm.size() * sizeof(std::int16_t));
        write_wav_header(m.dump, m.dump_bytes);
    }
}

void sdl_callback(void *, Uint8 *stream, int len) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    render_locked(m, reinterpret_cast<float *>(stream), len / static_cast<int>(2 * sizeof(float)));
}

#ifdef __APPLE__
// macOS output goes straight to Core Audio's default output unit (output only). SDL3, under Homebrew's sdl2-compat,
// enumerates the recording devices too when its audio starts, and macOS then asks for microphone access; the game
// never records, so it does not use SDL audio here.
AudioComponentInstance g_output_unit = nullptr;

OSStatus coreaudio_render(void *, AudioUnitRenderActionFlags *, const AudioTimeStamp *, UInt32, UInt32 frames,
                          AudioBufferList *io) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    render_locked(m, static_cast<float *>(io->mBuffers[0].mData), static_cast<int>(frames));
    return noErr;
}

bool open_coreaudio_output() {
    AudioComponentDescription desc{};
    desc.componentType = kAudioUnitType_Output;
    desc.componentSubType = kAudioUnitSubType_DefaultOutput;
    desc.componentManufacturer = kAudioUnitManufacturer_Apple;
    AudioComponent comp = AudioComponentFindNext(nullptr, &desc);
    if (comp == nullptr || AudioComponentInstanceNew(comp, &g_output_unit) != noErr) return false;
    AudioStreamBasicDescription fmt{};
    fmt.mSampleRate = kOutputRate;
    fmt.mFormatID = kAudioFormatLinearPCM;
    fmt.mFormatFlags = kAudioFormatFlagIsFloat | kAudioFormatFlagIsPacked;
    fmt.mChannelsPerFrame = 2;
    fmt.mBitsPerChannel = 32;
    fmt.mFramesPerPacket = 1;
    fmt.mBytesPerFrame = 2 * sizeof(float);
    fmt.mBytesPerPacket = fmt.mBytesPerFrame;
    AURenderCallbackStruct cb{&coreaudio_render, nullptr};
    if (AudioUnitSetProperty(g_output_unit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &fmt,
                             sizeof fmt) != noErr ||
        AudioUnitSetProperty(g_output_unit, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &cb,
                             sizeof cb) != noErr ||
        AudioUnitInitialize(g_output_unit) != noErr) {
        AudioComponentInstanceDispose(g_output_unit);
        g_output_unit = nullptr;
        return false;
    }
    return true;
}
#endif

// Opens the output once. Caller holds the mutex.
void ensure_initialised(Mixer &m) {
    if (m.initialised) return;
    m.initialised = true;
    if (const int n = valkyrie::ps1::load_cache(valkyrie::ps1::default_cache_path()); n > 0) {
        std::fprintf(stderr, "[audio] %d PS1 sound effects imported from disc (VALKYRIE_PS1_SOUNDS=0 turns them off)\n", n);
    }
    custom_sfx_preload();
    if (const char *path = std::getenv("VALKYRIE_AUDIO_DUMP")) {
        m.dump = std::fopen(path, "wb+");
        if (m.dump) write_wav_header(m.dump, 0);
    }
    const char *mode = std::getenv("VALKYRIE_AUDIO");
    const bool headless = std::getenv("VALKYRIE_FRAMES") != nullptr;
    if ((mode && std::strcmp(mode, "0") == 0) || (headless && !(mode && std::strcmp(mode, "1") == 0))) {
        std::fprintf(stderr, "[audio] no output device (%s); voices advance in game time\n",
                     mode ? "VALKYRIE_AUDIO=0" : "headless");
        return;
    }
#ifdef __APPLE__
    if (!open_coreaudio_output()) {
        std::fprintf(stderr, "[audio] no Core Audio output (continuing silent)\n");
        return;
    }
    m.device = 1;  // marks the output as running (no SDL device on macOS)
    std::fprintf(stderr, "[audio] output %d Hz stereo via Core Audio\n", kOutputRate);
    // Stop the render thread before static destructors run (registered after mixer(), so it runs first). Called
    // without the mutex: AudioOutputUnitStop waits for a render callback in progress, which takes it.
    std::atexit([] {
        if (g_output_unit != nullptr) {
            AudioOutputUnitStop(g_output_unit);
            AudioUnitUninitialize(g_output_unit);
            AudioComponentInstanceDispose(g_output_unit);
            g_output_unit = nullptr;
        }
        mixer().device = 0;
    });
    AudioOutputUnitStart(g_output_unit);
    return;
#endif
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
        std::fprintf(stderr, "[audio] SDL audio init failed: %s (continuing silent)\n", SDL_GetError());
        return;
    }
    SDL_AudioSpec want{};
    want.freq = kOutputRate;
    want.format = AUDIO_F32SYS;
    want.channels = 2;
    want.samples = 1024;
    want.callback = &sdl_callback;
    SDL_AudioSpec have{};
    m.device = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);  // SDL converts if the device differs
    if (m.device == 0) {
        std::fprintf(stderr, "[audio] no audio device: %s (continuing silent)\n", SDL_GetError());
        return;
    }
    std::fprintf(stderr, "[audio] output %d Hz stereo via %s\n", kOutputRate, SDL_GetCurrentAudioDriver());
    SDL_PauseAudioDevice(m.device, 0);
    // Stop the callback thread before static destructors run (registered after mixer(), so it runs first).
    std::atexit([] {
        if (mixer().device != 0) SDL_CloseAudioDevice(mixer().device);
        mixer().device = 0;
    });
}

Voice *voice_at(int id) {
    if (id < 0 || id >= kVoiceCount) return nullptr;
    return &mixer().voices[id];
}

}  // namespace

namespace {
bool start_voice(int id, std::unique_ptr<HcaStream> stream, bool ok, std::size_t size, float volume, float pan_deg,
                 bool follows_speed);
}  // namespace

bool play(int id, const void *data, std::size_t size, float volume, float pan_deg, int music_track, int sfx_id,
          int voice_line_id) {
    Mixer &m = mixer();
    // Copy and parse outside the lock: the game may free its buffer as soon as this returns.
    auto stream = std::make_unique<HcaStream>();
    const bool ok = data != nullptr && size != 0 &&
                    stream->open(std::vector<unsigned char>(static_cast<const unsigned char *>(data),
                                                            static_cast<const unsigned char *>(data) + size));
    if (ok && music_track > 0) {
        if (const std::string path = custom_ost_file(music_track); !path.empty()) {
            if (auto pcm = custom_ost_open(path)) {
                std::fprintf(stderr, "[audio] custom OST: track %d plays %s\n", music_track, path.c_str());
                stream->set_custom(std::move(pcm), stream->loops());
            }
        }
    } else if (ok && voice_line_id > 0 && !custom_voice_file(voice_line_id).empty()) {
        if (auto pcm = custom_voice_open(voice_line_id)) {
            if (trace_enabled() || std::getenv("VALKYRIE_TRACE_VOICES") != nullptr) {
                std::fprintf(stderr, "[audio] undubbed voice: soundData %d plays %s\n", voice_line_id,
                             custom_voice_file(voice_line_id).c_str());
            }
            stream->set_custom(std::move(pcm), false);
        }
    } else if (ok && sfx_id > 0) {
        if (auto pcm = custom_sfx_open(sfx_id)) {
            static std::mutex said_mu;
            static bool said[4096];
            std::lock_guard<std::mutex> said_lock(said_mu);
            if (sfx_id < 4096 && !said[sfx_id]) {
                said[sfx_id] = true;
                std::fprintf(stderr, "[audio] custom SFX: soundData %d plays %s\n", sfx_id, custom_sfx_file(sfx_id).c_str());
            }
            stream->set_custom(std::move(pcm), false);
        }
    }
    // The first 4 voices are the BGM players; soundData IDs from kFirstVoiceLineId are spoken lines.
    const bool follows_speed = id < 4 || voice_line_id >= kFirstVoiceLineId;
    return start_voice(id, std::move(stream), ok, size, volume, pan_deg, follows_speed);
}

bool play_file(int id, std::shared_ptr<CustomPcm> pcm, float volume, float pan_deg) {
    if (!pcm) return false;
    auto stream = std::make_unique<HcaStream>();
    stream->set_custom(std::move(pcm), false);
    return start_voice(id, std::move(stream), true, 0, volume, pan_deg, id == kGeneratedVoice);
}

namespace {

// Starts voice `id` on a prepared stream (ok = false: the data was not playable; the voice ends at once).
bool start_voice(int id, std::unique_ptr<HcaStream> stream, bool ok, std::size_t size, float volume, float pan_deg,
                 bool follows_speed) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    ensure_initialised(m);
    Voice *v = voice_at(id);
    if (!v) return false;
    if (trace_enabled()) {
        std::fprintf(stderr, "[audio] play voice=%d size=%zu vol=%.3f pan=%.1f %s\n", id, size, volume, pan_deg,
                     ok ? "" : "(not HCA, ignored)");
    }
    drop_stream(*v);
    if (!ok) {
        v->status = kPlayEnd;
        return false;
    }
    stream->set_loop_limit(v->loop_limit);
    v->step = static_cast<double>(stream->rate()) / kOutputRate;
    v->frac = 0.0;
    v->src_done = false;
    v->f0[0] = v->f0[1] = 0.0f;
    if (!stream->next(v->f1[0], v->f1[1])) v->src_done = true;
    v->f0[0] = v->f1[0];
    v->f0[1] = v->f1[1];
    v->gauss = stream->channels() == 1 && stream->rate() < 44100 && std::getenv("VALKYRIE_LINEAR_RESAMPLE") == nullptr;
    std::memset(v->h, 0, sizeof v->h);
    v->h[3][0] = v->f1[0];
    v->h[3][1] = v->f1[1];
    v->stream = std::move(stream);
    v->volume = volume;
    v->pan_deg = pan_deg;
    v->paused = false;
    v->out_frames = 0;
    v->follows_speed = follows_speed;
    v->stretch.reset();
    if (v->fader && v->fade_in_ms > 0) {
        v->fade_gain = 0.0f;
        v->fade_step = 1000.0f / (static_cast<float>(v->fade_in_ms) * kOutputRate);
    } else {
        v->fade_gain = 1.0f;
        v->fade_step = 0.0f;
    }
    v->status = kPlaying;
    return true;
}

}  // namespace

void stop(int id) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    Voice *v = voice_at(id);
    if (!v) return;
    if (trace_enabled() && v->status == kPlaying) std::fprintf(stderr, "[audio] stop voice=%d\n", id);
    if (v->stream && v->fader && v->fade_out_ms > 0 && !v->paused && m.device != 0) {
        v->releasing = true;
        v->fade_step = -1000.0f / (static_cast<float>(v->fade_out_ms) * kOutputRate);
    } else {
        drop_stream(*v);
    }
    // Reported stopped at once: the original pumps criAtomEx_ExecuteMain until the player leaves PLAYING.
    v->status = kStop;
}

int status(int id) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    Voice *v = voice_at(id);
    return v ? v->status : kStop;
}

void set_pause(int id, bool paused) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (Voice *v = voice_at(id)) v->paused = paused && v->stream != nullptr;
}

bool is_paused(int id) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    Voice *v = voice_at(id);
    return v && v->paused;
}

void set_volume(int id, float volume) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (Voice *v = voice_at(id)) v->volume = volume;
}

void set_pan(int id, float pan_deg) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (Voice *v = voice_at(id)) v->pan_deg = pan_deg;
}

void set_fader(int id, bool attached) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (Voice *v = voice_at(id)) v->fader = attached;
}

void set_fade_in_ms(int id, int ms) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (Voice *v = voice_at(id)) v->fade_in_ms = ms;
}

void set_fade_out_ms(int id, int ms) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (Voice *v = voice_at(id)) v->fade_out_ms = ms;
}

void set_loop_limit(int id, int count) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (Voice *v = voice_at(id)) {
        v->loop_limit = count;
        if (v->stream) v->stream->set_loop_limit(count);
    }
}

std::int64_t time_ms(int id) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    Voice *v = voice_at(id);
    if (!v || v->status != kPlaying) return 0;
    return static_cast<std::int64_t>(v->out_frames * 1000.0 / kOutputRate);
}

void set_speed(double rate) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    m.speed = rate;
}

void tick() {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    if (!m.initialised || m.device != 0) return;
    bool any = false;
    for (const Voice &v : m.voices) any = any || v.stream != nullptr;
    if (!any && !m.dump) return;
    static std::vector<float> scratch(static_cast<std::size_t>(kOutputRate / 60) * 2);
    render_locked(m, scratch.data(), kOutputRate / 60);
}

void fade_in_now(int id, int ms) {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    Voice *v = voice_at(id);
    if (v == nullptr || v->stream == nullptr || ms <= 0) return;
    v->fade_gain = 0.0f;
    v->fade_step = 1000.0f / (static_cast<float>(ms) * kOutputRate);
}

int live_streams() {
    Mixer &m = mixer();
    std::lock_guard<std::mutex> lock(m.mu);
    int n = 0;
    for (const Voice &v : m.voices) n += v.stream != nullptr;
    return n;
}

bool decode_hca_mono(const void *data, std::size_t size, std::vector<float> *out, int *rate) {
    HcaStream stream;
    const auto *p = static_cast<const unsigned char *>(data);
    if (!stream.open(std::vector<unsigned char>(p, p + size), false)) return false;
    stream.set_loop_limit(0);
    out->clear();
    float l = 0, r = 0;
    while (stream.next(l, r)) out->push_back(stream.channels() > 1 ? 0.5f * (l + r) : l);
    *rate = stream.rate();
    return true;
}

bool decode_hca_stereo(const void *data, std::size_t size, std::vector<float> *out, int *rate) {
    HcaStream stream;
    const auto *p = static_cast<const unsigned char *>(data);
    if (!stream.open(std::vector<unsigned char>(p, p + size), false)) return false;
    stream.set_loop_limit(0);
    out->clear();
    float l = 0, r = 0;
    while (stream.next(l, r)) {
        out->push_back(l);
        out->push_back(stream.channels() > 1 ? r : l);
    }
    *rate = stream.rate();
    return true;
}

}  // namespace valkyrie::audio
