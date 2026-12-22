// Generated voices for unvoiced message lines (vp-settings.ini audio.generated_voices; audio/custom_sfx.h).
//
// A field / event message is started by Field::CFieldMessage::MessageStartInit(int msg, bool) (ELF 0x455928): it
// points the window's MessageAccess (CFieldMessage +0xa60) at the scene's message table (the decoded text block of
// the scene file, Field::SetDataSub -> CDecompress::allocAndDecodeN) and selects message `msg`
// (MessageAccess::setCurrentByMsgId; MessageAccess +0x0 = the message's bytes, +0x18 = the table, +0x24 = 1 when it
// is a PS1 SCEHEADER table instead). The line id of docs/unvoiced (scripts/unvoiced/gen_unvoiced.py) is
// "<file>-<msg as %04x>", file being the discData.cpk file the table was decoded from. So:
//   * every file loaded from a CPK is noted with its buffer (lift/lib_cpk_manager_load_file_id_port.cpp calls
//     valkyrie_uvoice_note_load);
//   * CDecompress::allocAndDecodeN (0x3fead4) is wrapped: a block decoded from inside a noted file buffer remembers
//     that file;
//   * MessageStartInit is wrapped: once it has run, the table pointer gives the file and the message bytes tell
//     whether the game voices the line itself (\x0bvo or \x0bvr, as gen_unvoiced.py decides). An unvoiced line with
//     a uv-<id> file plays it on the host's own mixer voice (kGeneratedVoice) at the game's voice volume setting.
//   * It stops when that window's next message starts, when the window ends (MessageEnd 0x458170, the destructor
//     0x459b7c), or when the game starts a voice of its own (valkyrie_uvoice_game_voice).
//   * Valhalla (GodCamp) and the world map (WldMap) have message code of their own: ReqMsgFunc(msg, ...) opens message
//     `msg` of a table held in a global, EndMsgFunc() closes it; both pairs are wrapped the same way.
// Not covered: the battle tutorial text (file 1988; the Android release shows its own tutorial pages instead) and
// the camp's own texts (Camp::MessageOut: item / skill descriptions, drawn every frame).
// The hooks replace the function table entries on the first CPK load, so they only exist when the setting is on or
// VALKYRIE_TRACE_UVOICE=1 (which logs every message started: its id, whether voiced, a file if found, its text;
// VALKYRIE_TRACE_UVOICE=2 adds every CPK load, decode and MessageEnd).
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>

#include "native_port/audio/custom_sfx.h"
#include "native_port/audio/sound_mixer.h"
#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

extern "C" uint64_t lift_sp_pass;
extern "C" uint64_t lift_x8_pass;

namespace {

struct lift_x01 {
    uint64_t a, b;
};
using RegFn = lift_x01 (*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, double,
                           double, double, double, double, double, double, double);
#define LIFT_ARGS                                                                                                  \
    uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7, double, \
        double, double, double, double, double, double, double

constexpr unsigned long kAllocAndDecodeN = 0x3fead4;
constexpr unsigned long kMessageStartInit = 0x455928;
constexpr unsigned long kMessageEnd = 0x458170;
constexpr unsigned long kFieldMessageDtor = 0x459b7c;
constexpr unsigned long kSetDataSub = 0x4446f8;
constexpr std::size_t kMessageAccess = 0xa60;  // CFieldMessage's MessageAccess

bool trace() {
    static const bool on = std::getenv("VALKYRIE_TRACE_UVOICE") != nullptr;
    return on;
}
// VALKYRIE_TRACE_UVOICE=2: also every CPK load and decode, to follow a table back to its file.
bool trace2() {
    static const bool on = [] {
        const char *e = std::getenv("VALKYRIE_TRACE_UVOICE");
        return e != nullptr && *e == '2';
    }();
    return on;
}

struct Range {
    std::uintptr_t lo = 0, hi = 0;
    int file = -1;
};

// The most recent loads and decodes (newest wins); a scene's text is decoded right after its file is loaded.
std::mutex g_mu;
Range g_loads[64];
unsigned g_load_next = 0;
Range g_decoded[256];
unsigned g_decoded_next = 0;
// Field::pUtf8MessageHead values and the scene file each was set from (Field::SetDataSub): exact, preferred.
std::uintptr_t g_scene_tables[16];
int g_scene_files[16];
unsigned g_scene_next = 0;

int file_at(std::uintptr_t p) {
    for (unsigned i = 0; i < 256; ++i) {
        const Range &r = g_decoded[(g_decoded_next - 1 - i) % 256];
        if (r.hi != 0 && p >= r.lo && p < r.hi) return r.file;
    }
    for (unsigned i = 0; i < 64; ++i) {
        const Range &r = g_loads[(g_load_next - 1 - i) % 64];
        if (r.hi != 0 && p >= r.lo && p < r.hi) return r.file;
    }
    return -1;
}

lift_x01 call_orig(void *fn, uint64_t a0, uint64_t a1 = 0, uint64_t a2 = 0, uint64_t a3 = 0, uint64_t a4 = 0,
                   uint64_t a5 = 0, uint64_t a6 = 0, uint64_t a7 = 0) {
    lift_x8_pass = 0;
    lift_sp_pass = 0;
    return reinterpret_cast<RegFn>(fn)(a0, a1, a2, a3, a4, a5, a6, a7, 0, 0, 0, 0, 0, 0, 0, 0);
}

void *g_orig_decode = nullptr;
void *g_orig_start = nullptr;
void *g_orig_end = nullptr;
void *g_orig_dtor = nullptr;
void *g_orig_set_data = nullptr;
void *g_orig_god_req = nullptr;
void *g_orig_god_end = nullptr;
void *g_orig_wld_req = nullptr;
void *g_orig_wld_end = nullptr;

// The window whose line is playing (0 = none).
std::uintptr_t g_owner = 0;

void stop_voice(const char *why) {
    if (g_owner == 0) return;
    if (trace()) {
        std::fprintf(stderr, "[uvoice] stop (%s) after %lld ms\n", why,
                     static_cast<long long>(valkyrie::audio::time_ms(valkyrie::audio::kGeneratedVoice)));
    }
    g_owner = 0;
    valkyrie::audio::stop(valkyrie::audio::kGeneratedVoice);
}

// CVPDataBase (the singleton behind the pointer at 0xac0c98) +0xc: the voice volume setting, 0..100, as the gain the
// game's own voice lines get: its square root (0.707 at 50, as the CRI voices are played), then kGeneratedBoost, as the
// generated files are a few dB quieter on average than the game's (peaks past full scale go to the mixer's limiter).
float voice_setting();
constexpr float kGeneratedBoost = 1.58f;  // +4 dB
float voice_volume() { return std::sqrt(voice_setting()) * kGeneratedBoost; }

// The setting as 0..1.
float voice_setting() {
    std::uint64_t slot = 0;
    std::memcpy(&slot, &LIFT_DATA_AT(0xac0c98UL), sizeof slot);
    const auto *db = slot != 0 ? *reinterpret_cast<const unsigned char *const *>(slot) : nullptr;
    if (db == nullptr) return 1.0f;
    std::int32_t v;
    std::memcpy(&v, db + 0xc, sizeof v);
    return v < 0 ? 0.0f : (v > 100 ? 1.0f : static_cast<float>(v) / 100.0f);
}

// The message's bytes up to its terminator (at most 4 KiB). Control-code parameters may hold 0 bytes
// (`\x0bsp\x00`, the portrait index of `\x0bcd\x00\x00Name\n`), so they are skipped as the generator's
// message_end (scripts/unvoiced/gen_unvoiced.py) does.
std::string message_bytes(const unsigned char *p) {
    std::string s;
    if (p == nullptr) return s;
    constexpr std::size_t kMax = 4096;
    std::size_t i = 0;
    while (i < kMax && p[i] != 0) {
        std::size_t len = 1;
        if (p[i] == 0x0b) {
            if (p[i + 1] == 0 || p[i + 2] == 0) break;
            const char code[3] = {static_cast<char>(p[i + 1]), static_cast<char>(p[i + 2]), 0};
            len = 3;
            if (!std::strcmp(code, "cd") || !std::strcmp(code, "vr")) {
                len += 2;
            } else if (!std::strcmp(code, "sp") || !std::strcmp(code, "wt") || !std::strcmp(code, "wi") ||
                       !std::strcmp(code, "rg") || !std::strcmp(code, "cr")) {
                len += 1;
            } else if (!std::strcmp(code, "co") && p[i + 3] < 0x20) {
                len += 1;
            }
        } else if (p[i] == 0x0c) {
            if (p[i + 1] == 0) break;
            len = 2;
        }
        if (i + len > kMax) break;
        s.append(reinterpret_cast<const char *>(p + i), len);
        i += len;
    }
    return s;
}

bool voiced(const std::string &m) {
    return m.find("\x0bvo") != std::string::npos || m.find("\x0bvr") != std::string::npos;
}

// Readable text for the trace: control codes dropped, newlines as " / ".
std::string plain(const std::string &m) {
    std::string out;
    for (std::size_t i = 0; i < m.size() && out.size() < 90; ++i) {
        const unsigned char c = static_cast<unsigned char>(m[i]);
        if (c == 0x0b) {
            i += 2;
            continue;
        }
        if (c == 0x0c) {
            i += 1;
            continue;
        }
        if (c == '\n') {
            out += " / ";
        } else if (c >= 0x20) {
            out.push_back(static_cast<char>(c));
        }
    }
    return out;
}

lift_x01 hook_decode(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_decode, a0, a1, a2, a3, a4, a5, a6, a7);
    if (r.a != 0 && a0 != 0) {
        // The decoded size: *sizep when given, else the COMPHEADER's ("SLZ", u8 mode, u32 packed, u32 unpacked).
        std::uint32_t unpacked = 0;
        std::memcpy(&unpacked, reinterpret_cast<const unsigned char *>(a0) + 8, sizeof unpacked);
        const std::uint64_t size = a1 != 0 ? *reinterpret_cast<const std::uint64_t *>(a1) : unpacked;
        std::lock_guard<std::mutex> lock(g_mu);
        const int file = file_at(static_cast<std::uintptr_t>(a0));
        g_decoded[g_decoded_next++ % 256] = Range{static_cast<std::uintptr_t>(r.a),
                                                 static_cast<std::uintptr_t>(r.a + size), file};
        if (trace2()) {
            std::fprintf(stderr, "[uvoice] decode %p -> %p +%llu (file %d)\n", reinterpret_cast<void *>(a0),
                         reinterpret_cast<void *>(r.a), static_cast<unsigned long long>(size), file);
        }
    }
    return r;
}

// A message line opened by `owner` (a CFieldMessage window, or kGodCampOwner / kWorldMapOwner): plays its generated
// voice when it is unvoiced and has a file.
void start_line(std::uintptr_t owner, int file, unsigned msg, const unsigned char *bytes, const char *where) {
    char id[32];
    std::snprintf(id, sizeof id, "%d-%04x", file, msg & 0xffff);
    const std::string m = message_bytes(bytes);
    const bool has_voice = voiced(m);
    const std::string path = (file >= 0 && !has_voice) ? valkyrie::audio::custom_uvoice_file(id) : std::string();
    if (trace()) {
        std::fprintf(stderr, "[uvoice] %s %p line %s%s%s%s: %s\n", where, reinterpret_cast<void *>(owner), id,
                     has_voice ? " (voiced)" : "", path.empty() ? "" : " plays ", path.c_str(), plain(m).c_str());
    }
    stop_voice("next line");
    if (path.empty()) return;
    if (auto pcm = valkyrie::audio::custom_audio_decode(path)) {
        if (valkyrie::audio::play_file(valkyrie::audio::kGeneratedVoice, std::move(pcm), voice_volume(), 0.0f)) {
            g_owner = owner;
        }
    } else {
        std::fprintf(stderr, "[audio] generated voice: cannot decode %s\n", path.c_str());
    }
}

// scene: a Field table (Field::pUtf8MessageHead), first looked up among the ones SetDataSub set.
int file_of_table(std::uint64_t table, bool scene) {
    std::lock_guard<std::mutex> lock(g_mu);
    if (table == 0) return -1;
    for (unsigned i = 0; scene && i < 16; ++i) {
        const unsigned k = (g_scene_next - 1 - i) % 16;
        if (g_scene_tables[k] == table) return g_scene_files[k];
    }
    return file_at(static_cast<std::uintptr_t>(table));
}

// Field::SetDataSub(LINKTABLEDATA const*, void const* data, bool) (0x4446f8) sets up a scene from its file's data,
// the text block included (Field::pUtf8MessageHead, 0xc4e960): the table it leaves there belongs to that file.
lift_x01 hook_set_data(LIFT_ARGS) {
    int file;
    {
        std::lock_guard<std::mutex> lock(g_mu);
        file = file_at(static_cast<std::uintptr_t>(a1));
    }
    std::uint64_t before = 0, after = 0;
    std::memcpy(&before, &LIFT_DATA_AT(0xc4e960UL), sizeof before);
    const lift_x01 r = call_orig(g_orig_set_data, a0, a1, a2, a3, a4, a5, a6, a7);
    std::memcpy(&after, &LIFT_DATA_AT(0xc4e960UL), sizeof after);
    if (trace2()) {
        std::fprintf(stderr, "[uvoice] SetDataSub data %p (file %d) text %p -> %p\n", reinterpret_cast<void *>(a1), file,
                     reinterpret_cast<void *>(before), reinterpret_cast<void *>(after));
    }
    if (after != 0 && after != before) {
        std::lock_guard<std::mutex> lock(g_mu);
        g_scene_tables[g_scene_next % 16] = static_cast<std::uintptr_t>(after);
        g_scene_files[g_scene_next % 16] = file;
        ++g_scene_next;
    }
    return r;
}

// Message `id`'s bytes in a MessageTable (magic 0xFFEECCBB optional, u32 data offset, sorted (u32 id, u32 offset)
// pairs), as GodCamp::PGetMsgData (0x4b7c2c) finds them; null if absent.
const unsigned char *table_message(std::uint64_t table, unsigned id) {
    if (table == 0) return nullptr;
    const auto *t = reinterpret_cast<const unsigned char *>(table);
    std::uint32_t magic, dofs;
    std::memcpy(&magic, t, 4);
    const std::size_t base = magic == 0xffeeccbbu ? 4 : 0;
    std::memcpy(&dofs, t + base, 4);
    const std::uint32_t n = dofs >= 4 ? (dofs - 4) / 8 : 0;
    for (std::uint32_t i = 0; i < n && i < 100000; ++i) {
        std::uint32_t mid, off;
        std::memcpy(&mid, t + base + 4 + 8 * i, 4);
        std::memcpy(&off, t + base + 4 + 8 * i + 4, 4);
        if (mid == id) return t + base + dofs + off;
    }
    return nullptr;
}

// The pointer stored in a global the code reaches through its GOT slot (GOT -> variable -> value).
std::uint64_t global_via_got(unsigned long got) {
    std::uint64_t slot = 0;
    std::memcpy(&slot, &LIFT_DATA_AT(got), sizeof slot);
    return slot != 0 ? *reinterpret_cast<const std::uint64_t *>(slot) : 0;
}

lift_x01 hook_start(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_start, a0, a1, a2, a3, a4, a5, a6, a7);
    auto *ma = reinterpret_cast<const unsigned char *>(a0) + kMessageAccess;
    std::uint64_t cur = 0, table = 0;
    std::memcpy(&cur, ma, sizeof cur);
    std::memcpy(&table, ma + 0x18, sizeof table);
    const bool sce_table = ma[0x24] != 0;
    if (trace2()) std::fprintf(stderr, "[uvoice] table %p sce %d\n", reinterpret_cast<void *>(table), sce_table);
    start_line(static_cast<std::uintptr_t>(a0), sce_table ? -1 : file_of_table(table, true), static_cast<unsigned>(a1),
               reinterpret_cast<const unsigned char *>(cur), "window");
    return r;
}

// Valhalla (god camp) and world map messages: GodCamp::ReqMsgFunc(int msg) / WldMap::ReqMsgFunc(int msg, ...) open
// message `msg` of the scene's table (GodCamp: the global behind GOT 0xac0e40; WldMap::pMsgData, 0xc51ee0), and
// EndMsgFunc() closes it.
constexpr std::uintptr_t kGodCampOwner = 1;
constexpr std::uintptr_t kWorldMapOwner = 2;

lift_x01 hook_god_req(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_god_req, a0, a1, a2, a3, a4, a5, a6, a7);
    const std::uint64_t table = global_via_got(0xac0e40UL);
    start_line(kGodCampOwner, file_of_table(table, false), static_cast<unsigned>(a0),
               table_message(table, static_cast<unsigned>(a0)), "god camp");
    return r;
}

lift_x01 hook_god_end(LIFT_ARGS) {
    if (g_owner == kGodCampOwner) stop_voice("god camp message ended");
    return call_orig(g_orig_god_end, a0, a1, a2, a3, a4, a5, a6, a7);
}

lift_x01 hook_wld_req(LIFT_ARGS) {
    const lift_x01 r = call_orig(g_orig_wld_req, a0, a1, a2, a3, a4, a5, a6, a7);
    std::uint64_t table = 0;
    std::memcpy(&table, &LIFT_DATA_AT(0xc51ee0UL), sizeof table);
    start_line(kWorldMapOwner, file_of_table(table, false), static_cast<unsigned>(a0),
               table_message(table, static_cast<unsigned>(a0)), "world map");
    return r;
}

lift_x01 hook_wld_end(LIFT_ARGS) {
    if (g_owner == kWorldMapOwner) stop_voice("world map message ended");
    return call_orig(g_orig_wld_end, a0, a1, a2, a3, a4, a5, a6, a7);
}

lift_x01 hook_end(LIFT_ARGS) {
    if (trace2()) {
        std::int16_t cur_msg = 0;
        std::memcpy(&cur_msg, reinterpret_cast<const unsigned char *>(a0) + 0xb1a, sizeof cur_msg);
        std::fprintf(stderr, "[uvoice] MessageEnd window %p msg %04x\n", reinterpret_cast<void *>(a0),
                     static_cast<unsigned>(cur_msg) & 0xffff);
    }
    if (g_owner != 0 && g_owner == a0) stop_voice("window ended");
    return call_orig(g_orig_end, a0, a1, a2, a3, a4, a5, a6, a7);
}

lift_x01 hook_dtor(LIFT_ARGS) {
    if (trace2()) std::fprintf(stderr, "[uvoice] window %p destroyed\n", reinterpret_cast<void *>(a0));
    if (g_owner != 0 && g_owner == a0) stop_voice("window destroyed");
    return call_orig(g_orig_dtor, a0, a1, a2, a3, a4, a5, a6, a7);
}

bool install(unsigned long vaddr, void **orig, void *hook) {
    auto &table = lift_fn_table();
    auto it = table.find(vaddr);
    if (it == table.end() || it->second == nullptr) {
        std::fprintf(stderr, "[uvoice] no function at 0x%lx: generated voices are off\n", vaddr);
        return false;
    }
    *orig = it->second;
    it->second = hook;
    return true;
}

bool hooks_on() {
    static const bool on = [] {
        if (!trace() && !valkyrie::audio::custom_uvoice_possible()) return false;  // the switch itself is read live
        auto &table = lift_fn_table();
        for (unsigned long a : {kAllocAndDecodeN, kMessageStartInit, kMessageEnd, kFieldMessageDtor, kSetDataSub}) {
            if (table.find(a) == table.end()) {
                std::fprintf(stderr, "[uvoice] no function at 0x%lx: generated voices are off\n", a);
                return false;
            }
        }
        install(kAllocAndDecodeN, &g_orig_decode, reinterpret_cast<void *>(&hook_decode));
        install(kMessageStartInit, &g_orig_start, reinterpret_cast<void *>(&hook_start));
        install(kMessageEnd, &g_orig_end, reinterpret_cast<void *>(&hook_end));
        install(kFieldMessageDtor, &g_orig_dtor, reinterpret_cast<void *>(&hook_dtor));
        install(kSetDataSub, &g_orig_set_data, reinterpret_cast<void *>(&hook_set_data));
        // Valhalla and world map messages: optional (each pair is hooked only if both functions exist).
        auto &t = lift_fn_table();
        if (t.count(0x4b8e28UL) != 0 && t.count(0x4b9780UL) != 0) {
            install(0x4b8e28UL, &g_orig_god_req, reinterpret_cast<void *>(&hook_god_req));  // GodCamp::ReqMsgFunc
            install(0x4b9780UL, &g_orig_god_end, reinterpret_cast<void *>(&hook_god_end));  // GodCamp::EndMsgFunc
        }
        if (t.count(0x4d0428UL) != 0 && t.count(0x4d0a3cUL) != 0) {
            install(0x4d0428UL, &g_orig_wld_req, reinterpret_cast<void *>(&hook_wld_req));  // WldMap::ReqMsgFunc
            install(0x4d0a3cUL, &g_orig_wld_end, reinterpret_cast<void *>(&hook_wld_end));  // WldMap::EndMsgFunc
        }
        return true;
    }();
    return on;
}

}  // namespace

// Every file the CPK manager hands out (lift/lib_cpk_manager_load_file_id_port.cpp): its buffer and file id.
void valkyrie_uvoice_note_load(const void *buffer, std::size_t size, int archive, int file_id) {
    (void)archive;
    if (!hooks_on() || buffer == nullptr || size == 0) return;
    std::lock_guard<std::mutex> lock(g_mu);
    const auto lo = reinterpret_cast<std::uintptr_t>(buffer);
    g_loads[g_load_next++ % 64] = Range{lo, lo + size, file_id};
    if (trace2()) std::fprintf(stderr, "[uvoice] load archive %d file %d at %p +%zu\n", archive, file_id, buffer, size);
}

// The game started one of its own voices (lift/lib_cri_sound_manager_port.cpp): a generated line gives way.
void valkyrie_uvoice_game_voice() {
    if (g_owner != 0) stop_voice("game voice");
}
