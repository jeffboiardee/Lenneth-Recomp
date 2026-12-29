// Movie layer (roadmap step 12): hand ports of XpMovie / XpMovieUpdater / OmajinaiDraw::start and a host backend
// for the game's Lib_CRIMovieManager_* C API. Replaces the old stub xp_movie_update_stub_port.cpp.
//
// No CRI code is lifted or reimplemented: fine_lib::Lib_CRIMovieManager drove a cricocos2d::mana::Player and a
// mana::Sprite. Here the "player" is valkyrie::movie::MovieDecoder (USM demuxer + FFmpeg, native_port/movie/) and
// the "mana sprite" is an ordinary cocos2d::Sprite (lifted cocos code) whose Texture2D is refreshed with
// glTexSubImage2D each time the decoder produces a picture. The game's own state machine (XpMovie, Field::Movie,
// CMenuTitle, Battle::CMovie) is unchanged and sees the CRI player statuses it expects.
//
// Movie data: XpMovie::create(name_id, ...) maps the name id (e.g. 0x13c2 = mov_s00) through g_movieFileDataTable
// to a movieData.cpk file id; all 39 files are MPEG-1 video (480x272 story movies with ADX stereo 44.1 kHz audio,
// 320x112 / 320x224 / 320x240 effect movies without audio).
//
// Clock: XpMovie::update is called once per frame by Lib_SceneManager::update (also when no movie exists), so it
// ticks the movie clock at the game's 60 Hz frame rate and the decoder is advanced to tick * fps / 60.
//
// Deviations from the original, all inside XpMovie (no other code reads these fields):
//  - Render-texture mode (create(..., use_rt=true, ...), used by Battle::CMovie): the original drew the mana sprite
//    into a 1280x720 cocos2d::RenderTexture every frame (stepPlay) and addprim() put that texture on the PS1 OT.
//    RenderTexture is not lifted, so +0x20 holds the movie's own Texture2D (retained) instead; the decoder uploads
//    the pictures bottom-up (render-texture orientation) and addprim normalises UVs by the movie quad size
//    (+0x38/+0x3c) instead of the render texture's power-of-two size (+0x40/+0x44), which maps the same picture.
//  - The file buffer at +0x00 is malloc-owned (the original used std::vector<unsigned char>).
//
// Test hook: VALKYRIE_MOVIE_TEST="<frame>:<name_id>[:rt][:skip=<frame>]" creates the movie at that frame
// (auto start), optionally requests a skip, and releases it when it ends, like Field::Movie does.
// VALKYRIE_MOVIE_TEST="<frame>:<cpk_file_id>:cri[:skip=<frame>]" replays CMenuTitle's opening-movie sequence instead.
// VALKYRIE_MOVIE_TRACE=1 logs status changes and every 30th picture.

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <filesystem>
#include <cstdlib>
#include <cstring>
#include <future>
#include <memory>
#include <string>
#include <vector>

#include "native_port/audio/custom_ost.h"
#include "native_port/movie/usm_demuxer.h"
#include "native_port/src/user_paths.h"
#include "native_port/src/vp_settings.h"
#include "native_port/lift/cpk_archive.h"
#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/movie/movie_audio.h"
#include "native_port/movie/movie_decoder.h"

extern "C" void *lift_new(unsigned long);
extern "C" void lift_delete(void *);
// cocos2d::Ref::retain (0x74f464): the generated body has C linkage and no vaddr registration.
extern "C" void cocos2d_Ref_retain(void *self);

// GLES2 entry points (ANGLE libGLESv2 is linked into valkyrie_game).
extern "C" void glTexSubImage2D(unsigned int target, int level, int x, int y, int w, int h, unsigned int format,
                                unsigned int type, const void *pixels);
extern "C" void glPixelStorei(unsigned int pname, int param);

namespace {

using valkyrie::movie::MovieDecoder;

// ---- original addresses -----------------------------------------------------------------------------------
constexpr unsigned long kXpMovieInstance = 0xb25ec8;   // XpMovie::s_instance
constexpr unsigned long kOmajinaiSprite = 0xb25ed0;    // OmajinaiDraw instance (a cocos2d::Sprite*)
constexpr unsigned long kUpdaterVtable = 0xa88f90;     // _ZTV14XpMovieUpdater
constexpr unsigned long kGameViewOffsetX = 0xb1bfb8;   // Lib_GameManager::s_gameViewOffsetX (float)
constexpr unsigned long kGameViewOffsetYRev = 0xb1bfc0;// Lib_GameManager::s_gameViewOffsetYForRev (float)
constexpr unsigned long kGameLayer = 0xb1bf90;         // Lib_GameManager::s_game_layer; +8 / +0x18 are layers too
constexpr unsigned long kLibDisplay = 0xb23510;        // fine_lib::Lib_Display::singleton (+0xc = height)
constexpr unsigned long kAnchorTopLeft = 0xb14b90;     // cocos2d::Vec2::ANCHOR_TOP_LEFT
constexpr unsigned long kAnchorBottomLeft = 0xc87578;  // cocos2d::Vec2::ANCHOR_BOTTOM_LEFT
constexpr unsigned long kMovieTable = 0xb0a350;        // g_movieFileDataTable {char*, u32 name_id, u32}
constexpr unsigned long kMovieTableSize = 0xb0a5c0;    // g_movieFileDataTable_size
constexpr unsigned long kCpkManager = 0xb1bed0;        // Lib_CPKManager::getInstance()::singleton
constexpr unsigned long kCpkManagerGuard = 0xb1bf68;
constexpr unsigned long kGlobalDataManager = 0xb1bf70;   // GlobalDataManager::getInstance()::singleton
constexpr unsigned long kCriMovieManager = 0xb234e8;     // fine_lib::Lib_CRIMovieManager singleton (0x20 bytes)
constexpr unsigned long kCriAdjustTexUV = 0xc53be8;    // vpsp_cri_setAdjustTexUV flag
constexpr unsigned long kCriIsDraw = 0xc53bec;         // vpsp_cri_setIsDrawFlag flag

constexpr unsigned long kRefRelease = 0x74f474, kRefAutorelease = 0x74f498;
constexpr unsigned long kTexture2DCtor = 0x7821b8, kTexture2DInitWithData = 0x782450, kTexture2DGetName = 0x782364;
constexpr unsigned long kSpriteCreateWithTexture = 0x714528, kSpriteCreateWithTextureRect = 0x7145bc;
constexpr unsigned long kGlBindTexture2D = 0x78c348;
constexpr unsigned long kNodeCtor = 0x6fe070, kNodeDtor = 0x6fe49c;
constexpr unsigned long kForceDeleteSprite = 0x3cbf14;  // forceDeleteCocosNode<cocos2d::Sprite> (same body for
                                                         // the mana::Sprite and RenderTexture instances)
// cocos2d::Node / Sprite vtable offsets (matching/loop/vtslot.py)
constexpr std::size_t kVtScale2 = 0x90, kVtSetPosition = 0xb8, kVtSetAnchor = 0x138, kVtSetVisible = 0x160,
                      kVtAddChild = 0x200, kVtRemoveFromParent = 0x268, kVtRemoveChild = 0x270,
                      kVtSetOpacity = 0x480, kVtInit = 0x4e8, kVtGetTexture = 0x538;

template <class T>
T &data_at(unsigned long vaddr) {
    return *reinterpret_cast<T *>(&LIFT_DATA_AT(vaddr));
}

// Calls virtual `off` of a lifted cocos object with exact host types (floats stay in s registers).
template <class R, class... A>
R vcall(void *obj, std::size_t off, A... a) {
    const unsigned long fn = *reinterpret_cast<unsigned long *>(*reinterpret_cast<unsigned char **>(obj) + off);
    return reinterpret_cast<R (*)(void *, A...)>(lift_resolve(fn))(obj, a...);
}

template <class R, class... A>
R fcall(unsigned long vaddr, A... a) {
    return reinterpret_cast<R (*)(A...)>(lift_resolve(vaddr))(a...);
}

void ref_retain(void *ref) { cocos2d_Ref_retain(ref); }

bool trace() {
    static const bool on = std::getenv("VALKYRIE_MOVIE_TRACE") != nullptr;
    return on;
}

long g_tick = 0;  // XpMovie::update calls (two per frame here: Lib_SceneManager::update runs twice per frame)
long g_frames = 0;  // frames presented (60 per second): the movie clock, from valkyrie_movie_frame()
void *g_updater = nullptr;  // the XpMovieUpdater node driven once per frame by xp_movie_update

// ---- Lib_CRIMovieManager host backend --------------------------------------------------------------------
// CriManaPlayerStatus values the game's Lib_CRIMovieManager wrappers test.
enum Status { kStop = 0, kDecHdr = 1, kWaitPrep = 2, kPrep = 3, kReady = 4, kPlaying = 5, kPlayEnd = 6 };

struct Backend {
    std::unique_ptr<MovieDecoder> decoder;  // null = no player (all queries report false)
    void *sprite = nullptr;                 // cocos2d::Sprite* (autoreleased; owned by the parent or the caller)
    void *texture = nullptr;                // cocos2d::Texture2D*, one reference held here
    unsigned int tex_name = 0;
    int pad_x = 0, pad_y = 0;               // where the picture lies in the texture (black bars around it)
    void *parent = nullptr;
    int status = kStop;
    long start_tick = 0;
    bool flip_rows = false;  // upload bottom-up (render-texture mode)
    bool has_audio = false;
    // The soundtrack is decoded on a worker thread from prepare (the church movie's 50 s track took about 0.4 s,
    // a visible hitch); play waits for it. The worker only reads the movie data and has its own codec context.
    struct Soundtrack { bool ok = false; int rate = 0, channels = 0; std::vector<std::int16_t> pcm; };
    std::future<Soundtrack> soundtrack;
    std::vector<std::uint8_t> flipped;
    double original_fps = 0.0;  // of the game's movie, when a custom video plays in its place (else 0)
};

// Waits for a pending soundtrack decode and hands the result to the movie mixer.
void finish_soundtrack(Backend &b, bool publish) {
    if (!b.soundtrack.valid()) {
        return;
    }
    Backend::Soundtrack t = b.soundtrack.get();
    b.has_audio = t.ok;
    if (t.ok && publish) {
        if (trace()) {
            std::fprintf(stderr, "[movie] soundtrack %d Hz x%d, %.2fs\n", t.rate, t.channels, double(t.pcm.size()) / t.channels / t.rate);
        }
        valkyrie::movie::movie_audio_publish(t.rate, t.channels, std::move(t.pcm));
    }
}

// ---- custom videos ---------------------------------------------------------------------------------------
// The player's videos: VALKYRIE_CUSTOM_VIDEOS; else custom-videos in their data folder, beside the launcher's
// custom-sfx (a developer build does not set the variables, src/user_paths.cpp); else the usual custom folders.
const std::string &videos_dir() {
    static const std::string &dir = *new std::string([] {
        const char *env = std::getenv("VALKYRIE_CUSTOM_VIDEOS");
        if (env == nullptr || *env == '\0') {
            const std::string root = valkyrie_paths().custom_root;
            std::error_code ec;
            if (!root.empty() && std::filesystem::is_directory(std::filesystem::u8path(root + "/custom-videos"), ec))
                return root + "/custom-videos";
        }
        return valkyrie::audio::custom_audio_folder("VALKYRIE_CUSTOM_VIDEOS", "custom-videos");
    }());
    return dir;
}

}  // namespace

// The PlayStation "opening" or "final" that --import-video wrote, or "": the Japanese disc's while Japanese voices are
// on (audio.undub), else the US disc's; the other one if only it is there.
std::string valkyrie_ps1_video(const char *which) {
    const std::string &dir = videos_dir();
    if (dir.empty()) return {};
    bool japanese = false;
    vp_settings_bool("audio.undub", &japanese);
    for (const bool jp : {japanese, !japanese}) {
        for (const char *ext : {".mp4", ".mkv"}) {  // .mkv: extracted by an earlier build
            const std::string path = dir + "/ps1/" + which + (jp ? "-jp" : "-us") + ext;
            if (valkyrie::audio::custom_audio_is_file(path)) return path;
        }
    }
    return {};
}

// lift/movie_gallery_nav_port.cpp: null outside the Movie Gallery; in it, "opening" / "final" while that PlayStation
// tile is the one selected, else "".
const char *movie_gallery_ps1_selected();

namespace {

// custom-videos/<name>.<ext> for a loaded movie, or "". Looked up each time, so files can be added while running.
// The PlayStation opening / ending stands in for the Android one with video.ps1_movies on; in the Movie Gallery only
// when its own tile is picked, so the Android tiles play the Android videos.
std::string custom_video_file(const void *data, int size) {
    const std::string &dir = videos_dir();
    if (dir.empty()) return {};
    const std::string name = valkyrie::movie::usm_movie_name(data, size > 0 ? static_cast<std::size_t>(size) : 0);
    if (name.empty()) return {};
    const char *which = name == "s00_all" ? "opening" : name == "s14_all" ? "final" : nullptr;
    if (which != nullptr) {
        bool on = false;
        const char *picked = movie_gallery_ps1_selected();
        const bool wanted = picked != nullptr ? std::strcmp(picked, which) == 0
                                              : vp_settings_bool("video.ps1_movies", &on) && on;
        if (wanted) {
            if (std::string path = valkyrie_ps1_video(which); !path.empty()) return path;
        }
    }
    for (const char *ext : {"mp4", "m4v", "mov", "mkv", "webm", "MP4", "M4V", "MOV", "MKV", "WEBM"}) {
        const std::string path = dir + "/" + name + "." + ext;
        if (valkyrie::audio::custom_audio_is_file(path)) return path;
    }
    if (trace()) std::fprintf(stderr, "[movie] no custom video for %s\n", name.c_str());
    return {};
}

Backend &backend() {
    static Backend b;
    return b;
}

void set_status(Backend &b, int s) {
    if (trace() && b.status != s) {
        std::fprintf(stderr, "[movie] status %d -> %d (tick %ld, picture %ld)\n", b.status, s, g_tick,
                     b.decoder ? b.decoder->current_frame() : -1L);
    }
    b.status = s;
}

void upload(Backend &b) {
    if (!b.decoder || b.tex_name == 0 || b.decoder->rgba() == nullptr) {
        return;
    }
    const int w = b.decoder->width();
    const int h = b.decoder->height();
    const std::uint8_t *src = b.decoder->rgba();
    if (b.flip_rows) {
        b.flipped.resize(static_cast<std::size_t>(w) * h * 4);
        for (int y = 0; y < h; ++y) {
            std::memcpy(&b.flipped[static_cast<std::size_t>(h - 1 - y) * w * 4], src + static_cast<std::size_t>(y) * w * 4,
                        static_cast<std::size_t>(w) * 4);
        }
        src = b.flipped.data();
    }
    fcall<void>(kGlBindTexture2D, b.tex_name);
    glPixelStorei(0x0CF5 /* GL_UNPACK_ALIGNMENT */, 4);
    glTexSubImage2D(0x0DE1 /* GL_TEXTURE_2D */, 0, b.pad_x, b.pad_y, w, h, 0x1908 /* GL_RGBA */, 0x1401 /* GL_UNSIGNED_BYTE */, src);
}

void backend_teardown(Backend &b) {
    finish_soundtrack(b, false);
    valkyrie::movie::movie_audio_clear();
    b.decoder.reset();
    if (b.texture != nullptr) {
        fcall<void>(kRefRelease, b.texture);
    }
    b.texture = nullptr;
    b.tex_name = 0;
    b.sprite = nullptr;
    b.has_audio = false;
    b.flip_rows = false;
    b.original_fps = 0.0;
    b.status = kStop;
}

// Advances a playing movie to the current frame-clock time.
void backend_pump() {
    Backend &b = backend();
    if (!b.decoder || b.status != kPlaying) {
        return;
    }
    const long target = static_cast<long>(double(g_frames - b.start_tick) * b.decoder->fps() / 60.0);
    if (b.decoder->advance_to(target)) {
        upload(b);
        if (trace() && b.decoder->current_frame() % 30 == 0) {
            std::fprintf(stderr, "[movie] picture %ld/%zu at tick %ld\n", b.decoder->current_frame(),
                         b.decoder->total_video_packets(), g_tick);
        }
    }
    if (b.decoder->ended()) {
        std::fprintf(stderr, "[movie] finished: %ld pictures shown\n", b.decoder->current_frame() + 1);
        valkyrie::movie::movie_audio_set_playing(false);
        set_status(b, kPlayEnd);
    }
}

// fine_lib::Lib_CRIMovieManager::init(data, size, x, y, w, h, parent, z): creates the movie sprite, places its
// top-left corner at (x, display_height - 1 - y) in the parent (or at (x, y) without one), stretches it to w x h,
// binds the movie data and adds the sprite to `parent` at z order `z`. Returns the sprite (null if the movie
// cannot be decoded: the game then sees a player that is neither preparing nor playing).
void *backend_init(const void *data, int size, float x, float y, float w, float h, void *parent, int z) {
    Backend &b = backend();
    backend_teardown(b);
    b.parent = nullptr;
    auto decoder = std::make_unique<MovieDecoder>();
    const auto t0 = std::chrono::steady_clock::now();
    if (data == nullptr || size <= 0 || !decoder->open(static_cast<const std::uint8_t *>(data), static_cast<std::size_t>(size))) {
        std::fprintf(stderr, "[movie] Lib_CRIMovieManager_init: undecodable movie (%d bytes); skipping it\n", size);
        return nullptr;
    }
    bool custom_shape = false;
    if (const std::string path = custom_video_file(data, size); !path.empty()) {
        auto custom = std::make_unique<MovieDecoder>();
        if (custom->open_file(path)) {
            std::fprintf(stderr, "[movie] custom video: %s\n", path.c_str());
            b.original_fps = decoder->fps();
            decoder = std::move(custom);
            custom_shape = true;
        } else {
            std::fprintf(stderr, "[movie] cannot play %s; playing the game's movie\n", path.c_str());
        }
    }
    const int vw = decoder->width();
    const int vh = decoder->height();
    if (trace()) {
        std::fprintf(stderr, "[movie] opened in %.1f ms\n", std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }

    // The game stretches its own movies over the quad it asks for. A video of the player's with another shape keeps
    // it: the texture is made that of the quad, black around the picture (a 4:3 video gets bars at its sides).
    int tw = vw, th = vh;
    if (custom_shape && w > 0 && h > 0) {
        const float ratio = (float(vw) / float(vh)) / (w / h);
        if (ratio < 0.98f) tw = static_cast<int>(std::lround(float(vh) * w / h));
        if (ratio > 1.02f) th = static_cast<int>(std::lround(float(vw) * h / w));
    }
    b.pad_x = (tw - vw) / 2;
    b.pad_y = (th - vh) / 2;
    std::vector<std::uint8_t> canvas;
    const std::uint8_t *first = decoder->rgba();
    if (tw != vw || th != vh) {
        canvas.assign(static_cast<std::size_t>(tw) * th * 4, 0);
        for (std::size_t i = 3; i < canvas.size(); i += 4) canvas[i] = 0xff;
        for (int row = 0; first != nullptr && row < vh; ++row)
            std::memcpy(&canvas[(static_cast<std::size_t>(b.pad_y + row) * tw + b.pad_x) * 4],
                        first + static_cast<std::size_t>(row) * vw * 4, static_cast<std::size_t>(vw) * 4);
        first = canvas.data();
    }

    void *tex = lift_new(0x70);
    fcall<void>(kTexture2DCtor, tex);
    const float content[2] = {float(tw), float(th)};
    if (fcall<long>(kTexture2DInitWithData, tex, static_cast<const void *>(first), static_cast<long>(tw) * th * 4,
                    2 /* PixelFormat::RGBA8888 */, tw, th, static_cast<const void *>(content)) == 0) {
        std::fprintf(stderr, "[movie] Texture2D::initWithData failed\n");
        fcall<void>(kRefRelease, tex);
        return nullptr;
    }
    void *sprite = reinterpret_cast<void *>(fcall<long>(kSpriteCreateWithTexture, tex));
    if (sprite == nullptr) {
        fcall<void>(kRefRelease, tex);
        return nullptr;
    }
    b.decoder = std::move(decoder);
    b.texture = tex;
    b.tex_name = static_cast<unsigned int>(fcall<long>(kTexture2DGetName, tex));
    b.sprite = sprite;

    vcall<void>(sprite, kVtSetAnchor, static_cast<const void *>(&data_at<float>(kAnchorTopLeft)));
    if (parent != nullptr) {
        const float display_h = data_at<float>(kLibDisplay + 0xc);
        vcall<void>(sprite, kVtSetPosition, x, display_h - 1.0f - y);
    } else {
        vcall<void>(sprite, kVtSetPosition, x, y);
    }
    // mana::Sprite::setQuadVertices(Rect(0, 0, w, h)) equivalent.
    vcall<void>(sprite, kVtScale2, w / float(tw), h / float(th));
    if (parent != nullptr) {
        vcall<void>(parent, kVtAddChild, sprite, z);
        b.parent = parent;
    }
    // Nothing is shown until playback starts: the CRI mana sprite had no picture before the first decoded frame.
    // Field::Movie creates some movies well before starting them (the church movie 0x13c3 is prepared, then the
    // scenario plays a whole dialogue scene and starts it at opcode 0x13), so a still picture here hid that scene.
    vcall<void>(sprite, kVtSetVisible, false);
    set_status(b, kStop);
    std::fprintf(stderr, "[movie] init %dx%d %.2f fps, %zu pictures, quad %.0fx%.0f at (%.0f,%.0f) parent=%p z=0x%x\n", vw, vh,
                 b.decoder->fps(), b.decoder->total_video_packets(), w, h, x, y, parent, z);
    return sprite;
}

void backend_prepare() {
    Backend &b = backend();
    if (!b.decoder) {
        return;
    }
    finish_soundtrack(b, false);
    MovieDecoder *dec = b.decoder.get();
    b.soundtrack = std::async(std::launch::async, [dec]() {
        Backend::Soundtrack t;
        t.ok = dec->decode_audio(t.pcm, t.rate, t.channels);
        return t;
    });
    set_status(b, kReady);
}

void backend_play() {
    Backend &b = backend();
    if (!b.decoder) {
        return;
    }
    finish_soundtrack(b, true);
    b.start_tick = g_frames;
    if (b.sprite != nullptr) vcall<void>(b.sprite, kVtSetVisible, true);
    set_status(b, kPlaying);
    if (b.has_audio) {
        valkyrie::movie::movie_audio_set_playing(true);
    }
}

void backend_stop() {
    Backend &b = backend();
    if (!b.decoder) {
        return;
    }
    valkyrie::movie::movie_audio_set_playing(false);
    set_status(b, kStop);
}

// fine_lib::Lib_CRIMovieManager::release: stops the player and removes the sprite from the parent it was added to.
void backend_release() {
    Backend &b = backend();
    if (b.decoder && trace()) {
        std::fprintf(stderr, "[movie] release at picture %ld\n", b.decoder->current_frame());
    }
    if (b.parent != nullptr && b.sprite != nullptr) {
        vcall<void>(b.parent, kVtRemoveChild, b.sprite, true);
    }
    b.parent = nullptr;
    backend_teardown(b);
}

bool has_player() { return static_cast<bool>(backend().decoder); }

void *mgr_init8(void *self, const void *data, int size, float x, float y, float w, float h, void *parent, int z);
void mgr_release(void *self);

// ---- Lib_CRIMovieManager_* C API (the game's wrappers around its singleton) -------------------------------
// Lib_CRIMovieManager_init(data, size, x, y, w, h) / fine_lib::Lib_CRIMovieManager::init(data, size, x, y, w, h):
// the 8-argument init with parent = GlobalDataManager::getInstance()::singleton's first word (0xb1bf70), z = 0.
// (Ghidra printed the C wrapper as (float x4, void*, int); on AArch64 that is the same register assignment.)
void *cri_init6(const void *data, int size, float x, float y, float w, float h) {
    return backend_init(data, size, x, y, w, h, data_at<void *>(kGlobalDataManager), 0);
}
void *cri_init8(const void *data, int size, float x, float y, float w, float h, void *parent, int z) {
    return mgr_init8(&LIFT_DATA_AT(kCriMovieManager), data, size, x, y, w, h, parent, z);
}
void cri_release() { mgr_release(&LIFT_DATA_AT(kCriMovieManager)); }
void cri_prepare() { backend_prepare(); }
void cri_play() { backend_play(); }
void cri_stop() { backend_stop(); }
// In the game's own movie's frames, also for a custom video at another frame rate.
int cri_get_frame_no() {
    if (!has_player()) return 0;
    const Backend &b = backend();
    const long frame = b.decoder->current_frame();
    return static_cast<int>(b.original_fps > 0.0 ? double(frame) * b.original_fps / b.decoder->fps() : double(frame));
}
int cri_is_play() { return has_player() && backend().status != kPlayEnd && backend().status != kStop; }
int cri_is_preparing() { return has_player() && backend().status >= kDecHdr && backend().status <= kPrep; }
int cri_is_stop() {
    const int s = backend().status;
    return has_player() && (s == kStop || s == kPlayEnd || s == 7 || s == 8);
}
void cri_set_speed(int, int) {}

// fine_lib::Lib_CRIMovieManager members (this = the singleton at 0xb234e8). The host keeps the player state in
// Backend; the object's own fields mirror it where the original kept the sprite (+0x00) and the parent (+0x18).
// The shared_ptr<mana::Player> at +0x08/+0x10 stays null so the singleton's atexit destructor has nothing to free.
void sync_singleton_fields(void *self) {
    if (self == nullptr) return;
    auto *p = static_cast<unsigned char *>(self);
    *reinterpret_cast<void **>(p + 0x00) = backend().sprite;
    *reinterpret_cast<void **>(p + 0x18) = backend().parent;
}
void *mgr_init8(void *self, const void *data, int size, float x, float y, float w, float h, void *parent, int z) {
    void *sprite = backend_init(data, size, x, y, w, h, parent, z);
    sync_singleton_fields(self);
    return sprite;
}
void *mgr_init6(void *self, const void *data, int size, float x, float y, float w, float h) {
    return mgr_init8(self, data, size, x, y, w, h, data_at<void *>(kGlobalDataManager), 0);
}
void mgr_release(void *self) { backend_release(); sync_singleton_fields(self); }
void mgr_prepare(void *) { backend_prepare(); }
void mgr_play(void *) { backend_play(); }
int mgr_get_frame_no(void *) { return cri_get_frame_no(); }
void mgr_stop(void *) { backend_stop(); }
bool mgr_is_play(void *) { return cri_is_play() != 0; }
bool mgr_is_preparing(void *) { return cri_is_preparing() != 0; }
bool mgr_is_stop(void *) { return cri_is_stop() != 0; }
void mgr_set_speed(void *, int, int) {}

// ---- small game helpers -----------------------------------------------------------------------------------
void vpsp_cri_set_adjust_tex_uv(bool) { data_at<std::uint8_t>(kCriAdjustTexUV) = 1; }  // the original stores 1
void vpsp_cri_set_is_draw_flag(bool v) { data_at<std::uint8_t>(kCriIsDraw) = v ? 1 : 0; }
bool vpsp_cri_get_is_draw_flag() { return data_at<std::uint8_t>(kCriIsDraw) != 0; }

unsigned int uint32_to_2n(unsigned int v) {  // xpLibgpu::uint32To2n: next power of two >= v
    unsigned int p = 1;
    while (p < v && p != 0x80000000u) p <<= 1;
    return v == 0 ? 1 : p;
}

int vppsp_get_file_name_id(int name_id) {
    if (name_id < 0) return -1;
    const unsigned int key = name_id == 0x1300 ? 0x13cd : static_cast<unsigned int>(name_id);
    const unsigned long count = data_at<unsigned long>(kMovieTableSize);
    for (unsigned long i = 0; i < count; ++i) {
        if (data_at<std::uint32_t>(kMovieTable + i * 0x10 + 8) == key) return static_cast<int>(i);
    }
    return -1;
}

valkyrie::cpk::Archive *cpk_archive_raw(int index) {
    return *reinterpret_cast<valkyrie::cpk::Archive **>(&LIFT_DATA_AT(kCpkManager + static_cast<unsigned long>(index) * 0x10));
}

valkyrie::cpk::Archive *cpk_archive(int index) {
    if (data_at<std::uint8_t>(kCpkManagerGuard) == 0) return nullptr;
    return *reinterpret_cast<valkyrie::cpk::Archive **>(&LIFT_DATA_AT(kCpkManager + static_cast<unsigned long>(index) * 0x10));
}

// Lib_CPKManager_loadFineSIZE(archive, id) -> size, Lib_CPKManager_loadFileID_direct(archive, id, dst, size).
int cpk_load_file_size(int archive, int id) {
    valkyrie::cpk::Archive *a = cpk_archive(archive);
    const valkyrie::cpk::Entry *e = a != nullptr && id >= 0 ? a->find_by_id(static_cast<std::uint32_t>(id)) : nullptr;
    return e != nullptr ? static_cast<int>(e->decompressed_size) : 0;
}
int cpk_load_file_direct(int archive, int id, void *dst, int size) {
    valkyrie::cpk::Archive *a = cpk_archive(archive);
    const valkyrie::cpk::Entry *e = a != nullptr && id >= 0 ? a->find_by_id(static_cast<std::uint32_t>(id)) : nullptr;
    if (e == nullptr || dst == nullptr) return 0;
    const std::vector<unsigned char> bytes = a->read(*e);
    const std::size_t n = std::min(bytes.size(), static_cast<std::size_t>(size > 0 ? size : 0));
    std::memcpy(dst, bytes.data(), n);
    return static_cast<int>(n);
}

// ---- XpMovie ------------------------------------------------------------------------------------------------
struct XpMovie {
    std::uint8_t *data_begin;  // +0x00 file buffer (begin/end/capacity)
    std::uint8_t *data_end;    // +0x08
    std::uint8_t *data_cap;    // +0x10
    void *cri_sprite;          // +0x18 movie sprite (render-texture mode only)
    void *render_texture;      // +0x20 (host: the movie Texture2D in render-texture mode, see header)
    void *updater;             // +0x28 XpMovieUpdater*
    int name_id;               // +0x30
    int file_id;               // +0x34 movieData.cpk id
    int width;                 // +0x38
    int height;                // +0x3c
    int pow2_width;            // +0x40
    int pow2_height;           // +0x44
    std::uint8_t state;        // +0x48 0 none, 2 init, 3 prepare, 4 wait start, 5 start, 6 start wait, 7 play,
                               //       8 stop, 9 error
    std::uint8_t cri_inited;   // +0x49
    std::uint8_t auto_start;   // +0x4a
    std::uint8_t skip;         // +0x4b
    std::uint8_t use_rt;       // +0x4c
    std::uint8_t mirror;       // +0x4d
    std::uint8_t pad[2];
};
static_assert(sizeof(XpMovie) == 0x50, "XpMovie layout");

XpMovie *&s_instance() { return data_at<XpMovie *>(kXpMovieInstance); }

void xp_movie_ctor(XpMovie *m, int name_id, int use_rt, int auto_start, int mirror, int w, int h) {
    std::memset(m, 0, 0x30);
    m->name_id = name_id;
    m->file_id = -1;
    m->width = w;
    m->height = h;
    m->pow2_width = static_cast<int>(uint32_to_2n(static_cast<unsigned int>(w)));
    m->pow2_height = static_cast<int>(uint32_to_2n(static_cast<unsigned int>(h)));
    m->state = 0;
    m->cri_inited = 0;
    m->skip = 0;
    m->auto_start = auto_start & 1;
    m->use_rt = use_rt & 1;
    m->mirror = mirror & 1;
    if (name_id >= 0) {
        m->file_id = vppsp_get_file_name_id(name_id);
        if (m->file_id >= 0) m->state = 2;
    }
}

void xp_movie_release_render_texture(XpMovie *m) {
    if (m->render_texture != nullptr) {
        fcall<void>(kRefRelease, m->render_texture);
        m->render_texture = nullptr;
    }
}

void xp_movie_dtor(XpMovie *m) {
    void **omajinai = &data_at<void *>(kOmajinaiSprite);
    if (*omajinai != nullptr) fcall<void>(kForceDeleteSprite, omajinai);
    xp_movie_release_render_texture(m);
    if (m->cri_inited) {
        if (m->cri_sprite != nullptr) fcall<void>(kForceDeleteSprite, &m->cri_sprite);
        backend_release();
    }
    std::free(m->data_begin);
    m->data_begin = m->data_end = m->data_cap = nullptr;
}

void *xp_movie_updater_create();

int xp_movie_create(int name_id, int use_rt, int auto_start, int mirror, int w, int h) {
    XpMovie *&inst = s_instance();
    if (inst != nullptr) {
        xp_movie_dtor(inst);
        lift_delete(inst);
    }
    inst = nullptr;
    auto *m = static_cast<XpMovie *>(lift_new(sizeof(XpMovie)));
    xp_movie_ctor(m, name_id, use_rt, auto_start, mirror, w, h);
    inst = m;
    if (use_rt & 1) {
        m->updater = xp_movie_updater_create();
        if (m->updater != nullptr) {
            void *layer = data_at<void *>(kGameLayer + 8);
            if (layer != nullptr) vcall<void>(layer, kVtAddChild, m->updater, 0x20010);
        }
    }
    std::fprintf(stderr, "[movie] XpMovie::create name_id=0x%x -> cpk file %d (rt=%d auto=%d mirror=%d %dx%d)\n", name_id,
                 m->file_id, use_rt & 1, auto_start & 1, mirror & 1, w, h);
    return s_instance() != nullptr;
}

void xp_movie_release() {
    XpMovie *&inst = s_instance();
    if (inst != nullptr) {
        xp_movie_dtor(inst);
        lift_delete(inst);
    }
    inst = nullptr;
}

int xp_movie_load(XpMovie *m) {
    const int size = cpk_load_file_size(1, m->file_id);
    if (size == 0) {
        std::fprintf(stderr, "[movie] XpMovie::load: movieData.cpk file %d unavailable (guard %d, archive %p)\n", m->file_id,
                     data_at<std::uint8_t>(kCpkManagerGuard), static_cast<void *>(cpk_archive_raw(1)));
        return 0;
    }
    std::free(m->data_begin);
    m->data_begin = static_cast<std::uint8_t *>(std::malloc(static_cast<std::size_t>(size) + 0x400));
    m->data_end = m->data_begin + size;
    m->data_cap = m->data_begin + size + 0x400;
    const auto t0 = std::chrono::steady_clock::now();
    cpk_load_file_direct(1, m->file_id, m->data_begin, size);
    if (trace()) {
        std::fprintf(stderr, "[movie] read %d bytes in %.1f ms\n", size,
                     std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
    }
    return size;
}

int xp_movie_create_render_texture(XpMovie *) {
    // Render-texture mode keeps the movie texture itself (attached in initMovieNode); nothing to create here.
    return 1;
}

int xp_movie_init_movie_node(XpMovie *m) {
    const int size = static_cast<int>(m->data_end - m->data_begin);
    if (m->use_rt) {
        backend().flip_rows = false;
        void *sprite = cri_init8(m->data_begin, size, 0.0f, 0.0f, float(m->width), float(m->height), nullptr, 0);
        m->cri_sprite = sprite;
        if (sprite == nullptr) return 0;
        ref_retain(sprite);
        vcall<void>(sprite, kVtSetPosition, 0.0f, 0.0f);
        vcall<void>(sprite, kVtSetAnchor, static_cast<const void *>(&data_at<float>(kAnchorBottomLeft)));
        vcall<void>(sprite, kVtSetVisible, true);
        backend().flip_rows = true;
        upload(backend());
        m->render_texture = backend().texture;
        ref_retain(m->render_texture);
    } else {
        cri_init8(m->data_begin, size, data_at<float>(kGameViewOffsetX), data_at<float>(kGameViewOffsetYRev),
                  float(m->width), float(m->height), data_at<void *>(kGameLayer + 8), 0x20011);
    }
    cri_prepare();
    vpsp_cri_set_is_draw_flag(false);
    m->cri_inited = 1;
    return 1;
}

int xp_movie_step_init(XpMovie *m) {
    if (m->data_begin == m->data_end && xp_movie_load(m) == 0) return 0;
    if (!xp_movie_create_render_texture(m) || !xp_movie_init_movie_node(m)) return 0;
    m->state = 3;
    return 1;
}

int xp_movie_step_prepare(XpMovie *m) {
    if (cri_is_stop()) return 0;
    if (!cri_is_preparing()) m->state = m->auto_start ? 5 : 4;
    return 1;
}

void omajinai_draw_start(void **self);

int xp_movie_step_play(XpMovie *m) {
    const int playing = cri_is_play();
    if (playing && !m->skip) {
        // The original drew the mana sprite into the render texture here (render-texture mode); the decoder
        // already uploaded the current picture into the texture addprim() uses.
        if (m->render_texture != nullptr) vpsp_cri_set_adjust_tex_uv(true);
        return 1;
    }
    if (m->skip) cri_stop();
    m->state = 8;
    return 1;
}

int xp_movie_step_start(XpMovie *m) {
    omajinai_draw_start(&data_at<void *>(kOmajinaiSprite));
    cri_play();
    m->state = 7;
    xp_movie_step_play(m);
    return 1;
}

int xp_movie_step_start_wait(XpMovie *m) {
    m->state = 7;
    xp_movie_step_play(m);
    return 1;
}

int xp_movie_step_stop(XpMovie *m) {
    cri_release();
    m->updater = nullptr;
    m->state = 0;
    return 1;
}

int xp_movie_update_impl(XpMovie *m) {
    switch (m->state) {
    case 2:
        if (xp_movie_step_init(m)) return 1;
        break;
    case 3:
        if (xp_movie_step_prepare(m)) return 1;
        break;
    case 4:
        return 1;
    case 5:
        return xp_movie_step_start(m);
    case 6:
        return xp_movie_step_start_wait(m);
    case 7:
        return xp_movie_step_play(m);
    case 8:
        return xp_movie_step_stop(m);
    default:
        break;
    }
    if (m->state != 0) {
        if (m->state != 9) std::fprintf(stderr, "[movie] XpMovie state %d -> 9 (error)\n", m->state);
        m->state = 9;
    }
    return 0;
}

int xp_movie_start_impl(XpMovie *m) {
    const int s = m->state | 1;
    if (s == 5) m->state = 5;
    return s == 5;
}

unsigned int xp_movie_tex_id(const XpMovie *m) {
    return m->render_texture != nullptr ? static_cast<unsigned int>(fcall<long>(kTexture2DGetName, m->render_texture)) : 0;
}

// Appends the movie quad (xpLibgpu custom primitive type 5, 0x88 bytes) to the ordering table.
int xp_movie_addprim_impl(XpMovie *m, std::uint64_t *ot, std::uint8_t **pprim, float x, float y, float w, float h) {
    if (m->state != 7 || m->skip || m->render_texture == nullptr) return 0;
    const unsigned int name = xp_movie_tex_id(m);
    if (name == 0) return 0;
    std::uint8_t *p = *pprim;
    auto u64 = [p](std::size_t o) -> std::uint64_t & { return *reinterpret_cast<std::uint64_t *>(p + o); };
    auto u32 = [p](std::size_t o) -> std::uint32_t & { return *reinterpret_cast<std::uint32_t *>(p + o); };
    auto f32 = [p](std::size_t o) -> float & { return *reinterpret_cast<float *>(p + o); };
    // addPrim(ot, p)
    u64(0) = (*ot & ~3ull) | (u64(0) & 3ull);
    *ot = (reinterpret_cast<std::uint64_t>(p) & ~3ull) | (*ot & 3ull);
    *pprim += 0x88;
    p[0x5c] = 0xff;
    u32(0x84) = 0xffff0104u;
    u64(0x70) = 0x0000000300000003ull;
    u64(0x68) = 0;
    u32(0x8) = 0x1c808080u;
    u64(0) = (u64(0) & ~3ull) | 1;
    const float x1 = x + w - 2.0f;
    const float y1 = y + h - 2.0f;
    f32(0x14) = x; f32(0x18) = y;
    f32(0x28) = x1; f32(0x2c) = y;
    f32(0x3c) = x; f32(0x40) = y1;
    f32(0x50) = x1; f32(0x54) = y1;
    u64(0x60) = 0;
    p[0x5d] = 5;
    const float umax = static_cast<float>(static_cast<unsigned int>(static_cast<int>(w - 2.0f)));
    const float vmax = static_cast<float>(static_cast<unsigned int>(static_cast<int>(h - 2.0f + 1.0f)));
    const float u_left = m->mirror ? umax : 0.0f;
    const float u_right = m->mirror ? 0.0f : umax;
    f32(0xc) = u_left;  f32(0x10) = vmax;
    f32(0x20) = u_right; f32(0x24) = vmax;
    f32(0x34) = u_left;  f32(0x38) = 1.0f;
    f32(0x48) = u_right; f32(0x4c) = 1.0f;
    u64(0x60) = name;
    // Texture size for UV normalisation: the movie quad size (host texture holds exactly the picture), where
    // the original used the render texture's power-of-two size (+0x40/+0x44).
    f32(0x7c) = static_cast<float>(m->width);
    f32(0x80) = static_cast<float>(m->height);
    return 1;
}

int xp_movie_addprim_impl_default(XpMovie *m, std::uint64_t *ot, std::uint8_t **pprim) {
    return xp_movie_addprim_impl(m, ot, pprim, 0.0f, 0.0f, 1280.0f, 720.0f);
}
int xp_movie_addprim(std::uint64_t *ot, std::uint8_t **pprim) {
    XpMovie *m = s_instance();
    return m != nullptr ? xp_movie_addprim_impl(m, ot, pprim, 0.0f, 0.0f, 1280.0f, 720.0f) : 0;
}
int xp_movie_addprim_rect(std::uint64_t *ot, std::uint8_t **pprim, float x, float y, float w, float h) {
    XpMovie *m = s_instance();
    return m != nullptr ? xp_movie_addprim_impl(m, ot, pprim, x, y, w, h) : 0;
}

// ---- XpMovieUpdater (a cocos2d::Node scheduled every frame while a render-texture movie runs) --------------
void xp_movie_updater_update(void *self, float /*dt*/) {
    XpMovie *m = s_instance();
    if (m == nullptr || xp_movie_update_impl(m)) return;
    std::uint8_t &active = *(static_cast<std::uint8_t *>(self) + 0x2c0);
    if (!active) return;
    active = 0;
    if (g_updater == self) g_updater = nullptr;  // removeFromParentAndCleanup may free it
    vcall<void>(self, kVtRemoveFromParent, true);
}

void xp_movie_updater_deleting_dtor(void *self) {
    fcall<void>(kNodeDtor, self);
    lift_delete(self);
}

void *xp_movie_updater_create() {
    void *node = lift_new(0x2d0);
    fcall<void>(kNodeCtor, node);
    *reinterpret_cast<void **>(node) = &LIFT_DATA_AT(kUpdaterVtable + 0x10);
    *(static_cast<std::uint8_t *>(node) + 0x2c0) = 1;
    // The original scheduled XpMovieUpdater::update (vtable +0x3c8) every frame with Node::schedule. Node::schedule
    // and Scheduler::schedule(SEL_SCHEDULE, ...) are not lifted, so xp_movie_update() calls it once per frame
    // instead while the node is the movie's updater and still in the scene (same cadence).
    if (vcall<bool>(node, kVtInit)) fcall<void>(kRefAutorelease, node);
    g_updater = node;
    return node;
}

// ---- OmajinaiDraw::start: a 1x1 nearly transparent red sprite at the right edge of the game layer -----------
void omajinai_draw_start(void **self) {
    if (*self != nullptr) return;
    void *tex = lift_new(0x70);
    fcall<void>(kTexture2DCtor, tex);
    const std::uint8_t color[4] = {0xff, 0, 0, 1};
    const float content[2] = {0.0f, 0.0f};
    if (fcall<long>(kTexture2DInitWithData, tex, static_cast<const void *>(color), 4L, 2, 1, 1,
                    static_cast<const void *>(content)) == 0) {
        vcall<void>(tex, 8);  // deleting destructor
        return;
    }
    const float rect[4] = {0.0f, 0.0f, 1.0f, 1.0f};
    void *sprite = reinterpret_cast<void *>(fcall<long>(kSpriteCreateWithTextureRect, tex, static_cast<const void *>(rect), false));
    if (sprite == nullptr) return;
    ref_retain(sprite);  // the original new'ed the sprite (one owner reference) ...
    ref_retain(sprite);  // ... and retained it
    *self = sprite;
    vcall<void>(sprite, kVtSetPosition, 1279.0f, 1.0f);
    vcall<void>(sprite, kVtSetAnchor, static_cast<const void *>(&data_at<float>(kAnchorTopLeft)));
    vcall<void>(sprite, kVtSetVisible, true);
    vcall<void>(sprite, kVtSetOpacity, static_cast<unsigned char>(0xff));
    void *layer = data_at<void *>(kGameLayer + 0x18);
    if (layer != nullptr) vcall<void>(layer, kVtAddChild, sprite, 0x10);
}

// ---- test hook ----------------------------------------------------------------------------------------------
struct MovieTest {
    long frame = -1;
    int name_id = -1;
    bool rt = false;
    bool cri = false;
    long skip_frame = -1;
    bool started = false;
    bool done = false;
};

MovieTest &movie_test() {
    static MovieTest t = [] {
        MovieTest r;
        const char *env = std::getenv("VALKYRIE_MOVIE_TEST");
        if (env == nullptr || *env == '\0') return r;
        std::string s(env);
        r.frame = std::strtol(s.c_str(), nullptr, 0);
        const std::size_t c1 = s.find(':');
        if (c1 != std::string::npos) r.name_id = static_cast<int>(std::strtol(s.c_str() + c1 + 1, nullptr, 0));
        r.rt = s.find(":rt") != std::string::npos;
        r.cri = s.find(":cri") != std::string::npos;
        const std::size_t sk = s.find("skip=");
        if (sk != std::string::npos) r.skip_frame = std::strtol(s.c_str() + sk + 5, nullptr, 0);
        std::fprintf(stderr, "[movie] test: frame %ld name_id 0x%x rt=%d skip=%ld\n", r.frame, r.name_id, r.rt, r.skip_frame);
        return r;
    }();
    return t;
}

// ":cri" variant: replays CMenuTitle::Action's opening-movie sequence through the C wrappers by vaddr
// (Lib_CPKManager_loadFileID(1, id), Lib_CRIMovieManager_init/prepare/isPreparing/play/isplay/release, free).
// Here name_id is the movieData.cpk file id (the title uses 0). skip=<frame> releases it early (the title's tap).
void run_cri_test(MovieTest &t) {
    static void *buffer = nullptr;
    static int size = 0;
    static int phase = 0;
    if (!t.started) {
        if (g_tick < t.frame) return;
        t.started = true;
        size = fcall<int>(0x2f775cUL, 1, t.name_id, &buffer);  // Lib_CPKManager_loadFileID
        const float x = data_at<float>(kGameViewOffsetX);
        const float y = data_at<float>(kGameViewOffsetYRev) - 1.0f;
        fcall<void *>(0x2f7b54UL, static_cast<const void *>(buffer), size, x, y, 1280.0f, 720.0f,
                      data_at<void *>(kGameLayer + 8), 0x20011);
        fcall<void>(0x2f7c98UL);  // prepareMovie
        phase = 1;
        std::fprintf(stderr, "[movie] test(cri): loaded file %d (%d bytes) at tick %ld\n", t.name_id, size, g_tick);
        return;
    }
    if (phase == 1 && fcall<int>(0x2f7eb4UL) == 0) {  // !isPreparingMovie
        fcall<void>(0x2f7d04UL);                     // playMovie
        phase = 2;
        return;
    }
    if (phase == 2) {
        const bool skip = t.skip_frame >= 0 && g_tick >= t.skip_frame;
        if (fcall<int>(0x2f7e48UL) != 0 && !skip) return;  // isplayMovie
        std::fprintf(stderr, "[movie] test(cri): %s at tick %ld, frame no %d\n", skip ? "skipped" : "finished", g_tick,
                     fcall<int>(0x2f7d70UL));
        if (size > 0) std::free(buffer);
        buffer = nullptr;
        fcall<void>(0x2f7c2cUL);  // release
        t.done = true;
    }
}

void run_movie_test() {
    MovieTest &t = movie_test();
    if (t.frame < 0 || t.done) return;
    if (t.cri) {
        run_cri_test(t);
        return;
    }
    if (!t.started && g_tick >= t.frame) {
        t.started = true;
        xp_movie_create(t.name_id, t.rt, 1, 0, 1280, 720);
        return;
    }
    if (!t.started) return;
    XpMovie *m = s_instance();
    if (m != nullptr && t.skip_frame >= 0 && g_tick == t.skip_frame) {
        std::fprintf(stderr, "[movie] test: skip requested at tick %ld\n", g_tick);
        m->skip = 1;
    }
    // Like Field::Movie: keep the movie while it starts/plays (states 2..7), release it otherwise.
    if (m == nullptr || m->state == 0 || m->state >= 8) {
        std::fprintf(stderr, "[movie] test: releasing at tick %ld (state %d)\n", g_tick, m != nullptr ? m->state : -1);
        xp_movie_release();
        t.done = true;
    }
}

// Once per presented frame (src/game_main.cpp): the movie clock. XpMovie::update below runs twice per frame, so
// counting its calls played movies at double speed.
}  // namespace
// ticks: the 60 Hz frames this presented frame stands for (2 when the window runs at the game's 30 fps).
bool valkyrie_movie_playing();
namespace {
long g_last_movie_frame = -1;  // g_frames at the last frame a movie was playing; -1 = none yet
}
void valkyrie_movie_frame(int ticks) {
    g_frames += ticks;
    if (valkyrie_movie_playing()) g_last_movie_frame = g_frames;
}
long valkyrie_movie_frames() { return g_frames; }
// 60 Hz ticks since a movie last played (0 while one plays), or -1 when none has (lib_cri_sound_manager_port.cpp:
// music that starts as a movie ends fades in).
long valkyrie_movie_frames_since_end() {
    if (valkyrie_movie_playing()) return 0;
    return g_last_movie_frame < 0 ? -1 : g_frames - g_last_movie_frame;
}
// True while a movie is playing (src/game_main.cpp turns Return / Start into a tap then, which skips it).
bool valkyrie_movie_playing() { return backend().decoder != nullptr && backend().status == kPlaying; }
// How far the playing movie is, in 60 Hz ticks from its first picture, or -1 when none plays (still preparing, or
// stopped): the soundtrack's position when it has one and the mixer is pulling it (what is heard), else the frame
// clock the pictures follow. For the subtitles (lift/movie_subtitle_port.cpp).
long valkyrie_movie_elapsed_ticks() {
    const Backend &b = backend();
    if (b.decoder == nullptr || b.status != kPlaying) return -1;
    // The soundtrack's position moves in the mixer's buffer steps (and not at all without an audio device): the
    // frames presented since it last moved are added, so the count runs on smoothly.
    static long last_start = -1, last_audio = -1, frames_at = 0;
    if (last_start != b.start_tick) {
        last_start = b.start_tick;
        last_audio = -1;
    }
    int rate = 0;
    if (b.has_audio && valkyrie::movie::movie_audio_format(&rate, nullptr) && rate > 0) {
        const std::size_t pos = valkyrie::movie::movie_audio_position();
        const long audio = static_cast<long>(static_cast<double>(pos) * 60.0 / rate);
        if (pos > 0 && audio != last_audio) {
            last_audio = audio;
            frames_at = g_frames;
        }
        if (last_audio >= 0) return last_audio + (g_frames - frames_at);
    }
    return g_frames - b.start_tick;
}
namespace {

// XpMovie::update: called by Lib_SceneManager::update (twice per frame here).
int xp_movie_update() {
    ++g_tick;
    backend_pump();
    run_movie_test();
    XpMovie *m = nullptr;
    // Stand-in for the scheduler callback of the live XpMovieUpdater (see xp_movie_updater_create).
    if (g_updater != nullptr) xp_movie_updater_update(g_updater, 1.0f / 60.0f);
    m = s_instance();
    if (m == nullptr || m->updater != nullptr) return 0;
    return xp_movie_update_impl(m);
}

// ---- registrations ------------------------------------------------------------------------------------------
#define REG(name, vaddr, fn) lift_fn_register name(vaddr##UL, reinterpret_cast<void *>(&fn))
REG(r_ctor, 0x3d88d8, xp_movie_ctor);
REG(r_dtor, 0x3d89bc, xp_movie_dtor);
REG(r_release_rt, 0x3d8a3c, xp_movie_release_render_texture);
REG(r_create, 0x3d8af8, xp_movie_create);
REG(r_release, 0x3d8c4c, xp_movie_release);
REG(r_updater_create, 0x3d8c88, xp_movie_updater_create);
REG(r_start_impl, 0x3d8d1c, xp_movie_start_impl);
REG(r_update, 0x3d8d44, xp_movie_update);
REG(r_update_impl, 0x3d8d68, xp_movie_update_impl);
REG(r_step_init, 0x3d8e5c, xp_movie_step_init);
REG(r_step_prepare, 0x3d8ebc, xp_movie_step_prepare);
REG(r_step_start, 0x3d8f08, xp_movie_step_start);
REG(r_step_start_wait, 0x3d8f48, xp_movie_step_start_wait);
REG(r_step_play, 0x3d8f68, xp_movie_step_play);
REG(r_step_stop, 0x3d910c, xp_movie_step_stop);
REG(r_load, 0x3d9138, xp_movie_load);
REG(r_create_rt, 0x3d9210, xp_movie_create_render_texture);
REG(r_init_node, 0x3d92e4, xp_movie_init_movie_node);
REG(r_omajinai, 0x3d9490, omajinai_draw_start);
REG(r_tex_id, 0x3d96a0, xp_movie_tex_id);
REG(r_addprim, 0x3d9700, xp_movie_addprim);
REG(r_addprim_impl, 0x3d9740, xp_movie_addprim_impl_default);
REG(r_addprim_rect, 0x3d975c, xp_movie_addprim_rect);
REG(r_addprim_impl_rect, 0x3d9784, xp_movie_addprim_impl);
REG(r_updater_d0, 0x3d996c, xp_movie_updater_deleting_dtor);
REG(r_updater_update, 0x3d9990, xp_movie_updater_update);

REG(r_mgr_init6, 0x2f7338, mgr_init6);
REG(r_mgr_init8, 0x2f734c, mgr_init8);
REG(r_mgr_release, 0x2f7538, mgr_release);
REG(r_mgr_prepare, 0x2f75bc, mgr_prepare);
REG(r_mgr_play, 0x2f75c4, mgr_play);
REG(r_mgr_frame_no, 0x2f75cc, mgr_get_frame_no);
REG(r_mgr_stop, 0x2f7604, mgr_stop);
REG(r_mgr_is_play, 0x2f760c, mgr_is_play);
REG(r_mgr_is_preparing, 0x2f7654, mgr_is_preparing);
REG(r_mgr_is_stop, 0x2f767c, mgr_is_stop);
REG(r_mgr_set_speed, 0x2f76b8, mgr_set_speed);
REG(r_cri_init6, 0x2f7a9c, cri_init6);
REG(r_cri_init8, 0x2f7b54, cri_init8);
REG(r_cri_release, 0x2f7c2c, cri_release);
REG(r_cri_prepare, 0x2f7c98, cri_prepare);
REG(r_cri_play, 0x2f7d04, cri_play);
REG(r_cri_frame_no, 0x2f7d70, cri_get_frame_no);
REG(r_cri_stop, 0x2f7ddc, cri_stop);
REG(r_cri_is_play, 0x2f7e48, cri_is_play);
REG(r_cri_is_preparing, 0x2f7eb4, cri_is_preparing);
REG(r_cri_is_stop, 0x2f7f28, cri_is_stop);
REG(r_cri_set_speed, 0x2f7f9c, cri_set_speed);

REG(r_adjust_uv, 0x5f0284, vpsp_cri_set_adjust_tex_uv);
REG(r_set_draw, 0x5f0294, vpsp_cri_set_is_draw_flag);
REG(r_get_draw, 0x5f02a4, vpsp_cri_get_is_draw_flag);
REG(r_uint32_to_2n, 0x3edd28, uint32_to_2n);
REG(r_get_file_name_id, 0x4e3384, vppsp_get_file_name_id);
REG(r_cpk_file_size, 0x2f77f0, cpk_load_file_size);
REG(r_cpk_load_direct, 0x2f76c0, cpk_load_file_direct);
#undef REG

}  // namespace

// Named definitions for generated callers that call the C API by name (CMenuTitle::Action, Title::DemoCheck,
// once they compile). The generated wrapper bodies are excluded in CMakeLists.txt. C++ mangling ignores the return
// type, so these also satisfy the void-returning declarations in engine_stubs.h (which this file does not include).
void *Lib_CRIMovieManager_init(void *data, int size, float x, float y, float w, float h, void *parent, int z) {
    return cri_init8(data, size, x, y, w, h, parent, z);
}
void *Lib_CRIMovieManager_init(float x, float y, float w, float h, void *data, int size) {
    return cri_init6(data, size, x, y, w, h);  // Ghidra's parameter order for the 6-argument C wrapper
}
void Lib_CRIMovieManager_release() { cri_release(); }
void Lib_CRIMovieManager_prepareMovie() { cri_prepare(); }
void Lib_CRIMovieManager_playMovie() { cri_play(); }
int Lib_CRIMovieManager_isplayMovie() { return cri_is_play(); }
unsigned int Lib_CRIMovieManager_isPreparingMovie() { return static_cast<unsigned int>(cri_is_preparing()); }
