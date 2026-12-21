#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of CVPDataBase::setStringLoadLogo(int, char const*) (ELF 0x322c0c). It is a three-instruction tail call:
// x0 = *(StInfoSSAE **)0xb23d60 (the load-logo sprite), w1/x2 pass through, b StInfoSSAE::SetString(int, char const*, ...).
// The decompiler dropped the `this` load and shifted the arguments, so the generated body (0x422c0c) is excluded.
//
// CSprSSBP::StInfoSSAE::SetString has two printf-style overloads (ELF 0x2e7a24: (int, char const*, ...) and
// ELF 0x2e7cb0: (int, int, int, char const*, ...)). They format text into SpriteStudio text part `index` (the FLabel at
// +0x8d8 + index*0x50, valid while index < +0x30d0) and call FLabel::setString; the second overload also stores x/y at
// +0x8e0/+0x8e4 first. Ported below.

extern "C" void CSprSSBP_StInfoSSAE_SetString(long, const char *, ...);

namespace {

constexpr unsigned long kLoadLogoSpriteVaddr = 0xb23d60;
constexpr unsigned long kSetStringFmt = 0x2e7a24UL;

void cvp_set_string_load_logo(int index, const char *text) {
    void *sprite = *reinterpret_cast<void **>(&LIFT_DATA_AT(kLoadLogoSpriteVaddr));
    // The C-variadic port reads the format from the variadic tail, so call it by name (not through lift_fcall).
    (void)kSetStringFmt;
    CSprSSBP_StInfoSSAE_SetString(reinterpret_cast<long>(sprite), reinterpret_cast<const char *>(static_cast<long>(index)), "%s", text);
}

}  // namespace

// StInfoSSAE::SetString(int, char const*, ...) and (int, int, int, char const*, ...).
// Generated callers use the decompiler's signature: `this` is truncated to int ((int)ptr, or an int variable holding
// it) and the index is rendered as a char* literal. So the first parameter is `long`, the index is the second, and the
// format and its arguments come through the host variadic tail. Callers must call these by name, not via lift_fcall.
// Every StInfoSSAE lives in one of CSSBPManager's 12 CSprSSBP info arrays (array at CSprSSBP+0, 0x94 entries of
// 0x3138 bytes), so the full pointer is recovered from its low 32 bits.
namespace {

constexpr unsigned long kCSSBPManagerInstanceGot = 0xac35b8;
constexpr unsigned long kFLabelSetStringFmt = 0x3ab770UL;  // FLabel::setString(char const*, ...)
constexpr int kSsbpSlots = 12;
constexpr int kInfoCount = 0x94;
constexpr unsigned long kInfoStride = 0x3138;

unsigned char *resolve_stinfo(long truncated) {
    const std::uint64_t full = static_cast<std::uint64_t>(truncated);
    auto **slot = reinterpret_cast<unsigned char ***>(lift_load(&LIFT_DATA_AT(kCSSBPManagerInstanceGot), 0, 8));
    unsigned char **mgr = slot ? *slot : nullptr;
    if (mgr == nullptr) {
        return nullptr;
    }
    const std::uint64_t low = full & 0xffffffffULL;
    for (int i = 0; i < kSsbpSlots; ++i) {
        unsigned char *ssbp = mgr[i];
        if (ssbp == nullptr) {
            continue;
        }
        const std::uint64_t base = reinterpret_cast<std::uint64_t>(*reinterpret_cast<unsigned char **>(ssbp));
        if (base == 0) {
            continue;
        }
        const std::uint64_t end = base + kInfoCount * kInfoStride;
        for (std::uint64_t hi = (base >> 32); hi <= (end >> 32); ++hi) {
            const std::uint64_t cand = (hi << 32) | low;
            if (cand >= base && cand < end && (cand - base) % kInfoStride == 0) {
                return reinterpret_cast<unsigned char *>(cand);
            }
        }
    }
    return nullptr;
}

// Text part `index`'s FLabel, or null when the index is out of range or the part has no label.
void *text_part_label(unsigned char *info, long index) {
    if (info == nullptr || index < 0 || static_cast<std::uint32_t>(index) >= *reinterpret_cast<std::uint32_t *>(info + 0x30d0)) {
        return nullptr;
    }
    return *reinterpret_cast<void **>(info + 0x8d8 + index * 0x50);
}

// FLabel::setString(fmt, ...) through lift_fcall with the text as the format: escape '%' so it prints verbatim.
void label_set_text(void *label, const char *text) {
    char escaped[2048];
    std::size_t o = 0;
    for (const char *c = text; *c != '\0' && o + 2 < sizeof escaped; ++c) {
        escaped[o++] = *c;
        if (*c == '%') {
            escaped[o++] = '%';
        }
    }
    escaped[o] = '\0';
    lift_fcall(kFLabelSetStringFmt, label, static_cast<const char *>(escaped));
}

}  // namespace

extern "C" void CSprSSBP_StInfoSSAE_SetString(long self, const char *index_as_ptr, ...) {
    const long index = static_cast<int>(reinterpret_cast<long>(index_as_ptr));
    unsigned char *info = resolve_stinfo(self);
    void *label = text_part_label(info, index);
    if (std::getenv("VALKYRIE_SETSTRING_TRACE") != nullptr)
        std::fprintf(stderr, "setstring: self %lx info %p part %ld label %p drawtype %d fmt %s\n", self,
                     static_cast<void *>(info), index, label,
                     label != nullptr ? static_cast<const unsigned char *>(label)[0x88] : -1, index_as_ptr ? "?" : "");
    if (label == nullptr) {
        return;
    }
    va_list ap;
    va_start(ap, index_as_ptr);
    const char *fmt = va_arg(ap, const char *);
    char buf[0x400];
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    label_set_text(label, buf);
}

// (int index, int x, int y, char const* fmt, ...): x and y arrive in the variadic tail after the index.
extern "C" void CSprSSBP_StInfoSSAE_SetString3(long self, const char *index_as_ptr, ...) {
    const long index = static_cast<int>(reinterpret_cast<long>(index_as_ptr));
    unsigned char *info = resolve_stinfo(self);
    void *label = text_part_label(info, index);
    if (label == nullptr) {
        return;
    }
    va_list ap;
    va_start(ap, index_as_ptr);
    const int x = va_arg(ap, int);
    const int y = va_arg(ap, int);
    const char *fmt = va_arg(ap, const char *);
    char buf[0x400];
    std::vsnprintf(buf, sizeof buf, fmt, ap);
    va_end(ap);
    *reinterpret_cast<std::int32_t *>(info + 0x8e0 + index * 0x50) = x;
    *reinterpret_cast<std::int32_t *>(info + 0x8e4 + index * 0x50) = y;
    label_set_text(label, buf);
}

// StInfoSSAE::AddAnime(char const*, int) (ELF 0x2e5940; decompile analysis/addanime_decomp/0x3e5940.c).
// The original has two branches: with a loaded Lib_SpriteStudio at +0x30 it calls setAnimation/analyzeTreeInfo and
// records the anime name (stinfo_add_anime_sprite), otherwise it adds a text part showing the animation name: slot i of the
// 0x80 text parts lives at +0x8d0 + i*0x50 (+0 index, +8 FLabel*, +0x10/+0x14 int x/y, +0x18 u64 (0, 28),
// +0x20 size 0x1c, +0x24 shadow byte, +0x30 edge byte, +0x44/+0x48 draw-type row/col, +0x4c float space scale);
// +0x30d0 counts them, +0x30e0 is the parent node (s_game_layer when unset), +0x44 the order as float.
// Returns the part index, or -1 when the table is full.
namespace {

constexpr unsigned long kTextPartBase = 0x8d0;
constexpr unsigned long kTextPartStride = 0x50;
constexpr unsigned long kTextPartMax = 0x80;
constexpr unsigned long kFLabelCtorWH = 0x3aad4cUL;  // FLabel(Node*, f, f, uint, int, int, bool, bool, fmt, ...)
constexpr unsigned long kFLabelSetAlpha = 0x3ac3b4UL;
constexpr unsigned long kFLabelSetColor3 = 0x3abe08UL;
constexpr unsigned long kFLabelSetPosition = 0x3ac578UL;
constexpr unsigned long kFLabelSetScaleX = 0x3ac76cUL;
constexpr unsigned long kFLabelSetScaleY = 0x3ac780UL;
constexpr unsigned long kFLabelSetOrder = 0x3ac798UL;
constexpr unsigned long kFLabelSetSpace = 0x3aba68UL;
constexpr unsigned long kFLabelSetDrawType = 0x3abcf8UL;
constexpr unsigned long kTextPartDefaults = 0x8c7350;   // rodata: int x=100, y=100, then (0, 28)
constexpr unsigned long kDrawTypeTable = 0x8c76f1;      // 3x3 byte table indexed [row*3 + col]
constexpr unsigned long kGameLayerSlot = 0xac4868;
constexpr unsigned long kSetAnimation = 0x2e5f6cUL;   // Lib_SpriteStudio::setAnimation(string const&, string const&, bool, bool, int, float)
constexpr unsigned long kAnalyzeTreeInfo = 0x2e6094UL;
constexpr unsigned long kCheckConfig = 0x2e624cUL;
constexpr unsigned long kSetAnimeInfo = 0x2e7398UL;

template <typename T>
T get(const void *base, unsigned long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

template <typename T>
void put(void *base, unsigned long off, T v) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &v, sizeof v);
}

// Frees the heap buffer of a libc++ std::string local in long form (bit 0 of byte 0 set).
void release_string(lift_string *str) {
    const auto *bytes = reinterpret_cast<const unsigned char *>(str);
    if (bytes[0] & 1) {
        ::operator delete(get<void *>(bytes, 16));
    }
}

// SpriteStudio branch of AddAnime (ELF 0x2e5980-0x2e5cd0): play the animation on the sprite, analyse its part tree,
// record the name in anime slot [+0xc4] (+0xc8 + i*0x20, sprintf "%s"), apply '@' config parts on the first anime,
// then bump the count and select anime 0. Returns count - 1.
long stinfo_add_anime_sprite(void *self, void *sprite, const char *name) {
    lift_string ssae;
    lift_string anime;
    lift_string_lift_string(&ssae, reinterpret_cast<const char *>(static_cast<unsigned char *>(self) + 0xa4));
    lift_string_lift_string(&anime, name);
    lift_fcall(kSetAnimation, sprite, &ssae, &anime, true, true, std::int32_t{0}, 1.0f);
    release_string(&anime);
    release_string(&ssae);
    lift_fcall(kAnalyzeTreeInfo, self);
    int count = get<int>(self, 0xc4);
    std::sprintf(reinterpret_cast<char *>(static_cast<unsigned char *>(self) + 0xc8 + static_cast<long>(count) * 0x20),
                 "%s", name);
    count = get<int>(self, 0xc4);
    if (count == 0) {
        int parts = get<int>(self, 0x4c8);
        if (parts < 1) {
            put<int>(self, 0xc4, 1);
            put<int>(self, 0x24, 0);
            put<int>(self, 0x38, 0);
            lift_fcall(kSetAnimeInfo, self, std::int32_t{0});
            return get<int>(self, 0xc4) - 1;
        }
        for (long i = 0x9a;; ++i) {
            const char *part = get<const char *>(self, static_cast<unsigned long>(i) * 8);
            if (part[0] == '@') {
                char *copy = new char[std::strlen(part) + 1];
                std::sprintf(copy, "%s", part);
                lift_fcall(kCheckConfig, self, get<const char *>(self, static_cast<unsigned long>(i) * 8), copy);
                delete[] copy;
                parts = get<int>(self, 0x4c8);
            }
            if (i - 0x99 >= parts) {
                break;
            }
        }
        count = get<int>(self, 0xc4);
    }
    put<int>(self, 0xc4, count + 1);
    if (count >= 0) {
        put<int>(self, 0x24, 0);
        put<int>(self, 0x38, 0);
        lift_fcall(kSetAnimeInfo, self, std::int32_t{0});
    }
    return get<int>(self, 0xc4) - 1;
}

long stinfo_add_anime_text_part(void *self, const char *name, int order) {
    if (void *sprite = get<void *>(self, 0x30)) {
        return stinfo_add_anime_sprite(self, sprite, name);
    }
    unsigned idx = get<unsigned>(self, 0x30d0);
    if (idx >= kTextPartMax) {
        return -1;
    }
    unsigned char *part = static_cast<unsigned char *>(self) + kTextPartBase + idx * kTextPartStride;
    part[0x30] = 1;
    part[0x24] = 0;
    put<int>(part, 0x48, 0);
    put<int>(part, 0x44, 0);
    put<std::uint64_t>(part, 0x18, lift_load(&LIFT_DATA_AT(kTextPartDefaults + 8), 0, 8));
    put<std::uint64_t>(part, 0x10, lift_load(&LIFT_DATA_AT(kTextPartDefaults), 0, 8));
    put<int>(part, 0x20, 0x1c);
    void *node = get<void *>(self, 0x30e0);
    put(self, 0x44, static_cast<float>(order));
    if (node == nullptr) {
        node = *reinterpret_cast<void **>(lift_load(&LIFT_DATA_AT(kGameLayerSlot), 0, 8));
        put(self, 0x30e0, node);
    }
    float x = static_cast<float>(get<int>(part, 0x10));
    float y = static_cast<float>(0x2cf - get<int>(part, 0x14));
    void *label = ::operator new(0x90);
    // The ctor's table entry takes the Android (AAPCS64) register layout (flabel_text_port.cpp flabel_ctor_wh_regs):
    // x0-x7 the label, node, order, width, height, shadow, edge and format; the floats in d0 / d1 (low 32 bits); the
    // format argument past x7 in the caller's stack slots, given through lift_sp_pass. (A C-variadic call put it on the
    // host stack, so the adapter read a stale lift_sp_pass from the translated caller and crashed formatting "%s".)
    const auto fbits = [](float f) {
        std::uint32_t b;
        std::memcpy(&b, &f, 4);
        double d;
        std::uint64_t w = b;
        std::memcpy(&d, &w, 8);
        return d;
    };
    std::uint64_t slots[16] = {reinterpret_cast<std::uint64_t>(name)};
    lift_sp_pass = reinterpret_cast<std::uint64_t>(slots);
    reinterpret_cast<void (*)(std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t, std::uint64_t,
                              std::uint64_t, std::uint64_t, double, double, double, double, double, double, double,
                              double)>(lift_resolve(kFLabelCtorWH))(
        reinterpret_cast<std::uint64_t>(label), reinterpret_cast<std::uint64_t>(node), 4000u, 0x1c,
        static_cast<std::uint64_t>(static_cast<std::uint32_t>(get<int>(part, 0x20))), part[0x24] != 0 ? 1u : 0u,
        part[0x30] != 0 ? 1u : 0u, reinterpret_cast<std::uint64_t>("%s"), fbits(x), fbits(y), 0, 0, 0, 0, 0, 0);
    lift_sp_pass = 0;
    put(part, 0x8, label);
    put<int>(part, 0x0, static_cast<int>(idx));
    lift_fcall(kFLabelSetAlpha, label, 0xff);
    lift_fcall(kFLabelSetColor3, label, 0xff, 0xff, 0xff);
    lift_fcall(kFLabelSetPosition, label, x, y);
    lift_fcall(kFLabelSetScaleX, label, 1.0f);
    lift_fcall(kFLabelSetScaleY, label, 1.0f);
    lift_fcall(kFLabelSetOrder, label, static_cast<unsigned>(static_cast<int>(get<float>(self, 0x44))));
    lift_fcall(kFLabelSetSpace, label, get<float>(part, 0x4c) * static_cast<float>(part[0x30] * 2 + 3));
    unsigned char drawType = LIFT_DATA_AT(kDrawTypeTable + get<int>(part, 0x48) * 3 + get<int>(part, 0x44));
    lift_fcall(kFLabelSetDrawType, label, drawType);
    put<unsigned>(self, 0x30d0, idx + 1);
    return static_cast<long>(idx);
}


// TEMP: CVPDataBase::createLoadLogo (ELF 0x322974; generated/0x422974.c excluded). Same sequence as the original:
// CSSBPManager::GetSSBP(7) -> CreateSSAE("load_img", 0x30000000, s_game_layer[2]) -> AddAnime x3, SetPos, ChangeAnime,
// Play, then setDrawType(1) on the SSAE's text parts 3 and 4. Those two parts are created by the SpriteStudio runtime
// (analyzeTreeInfo) and do not exist while Lib_SpriteStudio is a TEMP stub, so they are skipped when null.
constexpr unsigned long kCSSBPManagerSlot = 0xac35b8;
constexpr unsigned long kCSSBPManagerCtor = 0x2e3b88UL;
constexpr unsigned long kGetSSBP = 0x2e3ee0UL;
constexpr unsigned long kCreateSSAE = 0x2e5280UL;
constexpr unsigned long kAddAnime = 0x2e5940UL;
constexpr unsigned long kSetPos = 0x2e5d8cUL;
constexpr unsigned long kChangeAnime = 0x2e5dacUL;
constexpr unsigned long kPlay = 0x2e74d0UL;
constexpr unsigned long kFLabelSetDrawTypePlain = 0x3abcf8UL;

void cvp_create_load_logo() {
    void **managerSlot = reinterpret_cast<void **>(lift_load(&LIFT_DATA_AT(kCSSBPManagerSlot), 0, 8));
    void *manager = *managerSlot;
    if (manager == nullptr) {
        manager = ::operator new(0x2e0);
        lift_fcall(kCSSBPManagerCtor, manager);
        *managerSlot = manager;
    }
    void *ssbp = reinterpret_cast<void *>(lift_fcall(kGetSSBP, manager, 7));
    void **layers = reinterpret_cast<void **>(lift_load(&LIFT_DATA_AT(0xac4868), 0, 8));
    void *logo = reinterpret_cast<void *>(lift_fcall(kCreateSSAE, ssbp, "load_img", 0x30000000, layers[2]));
    *reinterpret_cast<void **>(&LIFT_DATA_AT(kLoadLogoSpriteVaddr)) = logo;
    lift_fcall(kAddAnime, logo, "01_loading", 0);
    lift_fcall(kAddAnime, logo, "02_end", 0);
    lift_fcall(kAddAnime, logo, "03", 0);
    lift_fcall(kSetPos, logo, 640.0f, 360.0f);
    lift_fcall(kChangeAnime, logo, 2, false);
    lift_fcall(kPlay, logo, false);
    for (unsigned long off : {0x9c8UL, 0xa18UL}) {
        void *label = get<void *>(logo, off);
        if (label != nullptr) {
            lift_fcall(kFLabelSetDrawTypePlain, label, static_cast<unsigned char>(1));
        }
    }
}

}  // namespace

static lift_fn_register lift_reg_cvp_set_string_load_logo(0x322c0cUL, reinterpret_cast<void *>(&cvp_set_string_load_logo));
// Function-table entries. Callers through the table (asm2c translations, lift_fcall) pass the format arguments in
// registers as on Android, so these take x0-x7 and d0-d7 and format with lift_format_regs; the C-variadic functions
// above stay for generated callers that call them by name.
int lift_format_regs(char *out, std::size_t cap, const char *fmt, const std::uint64_t *xs, int nx, const double *ds,
                     int nd);

namespace {

std::uint64_t set_string_regs(std::uint64_t self, std::uint64_t index, std::uint64_t fmt, std::uint64_t a3,
                              std::uint64_t a4, std::uint64_t a5, std::uint64_t a6, std::uint64_t a7, double d0,
                              double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
    unsigned char *info = resolve_stinfo(static_cast<long>(self));
    void *label = text_part_label(info, static_cast<int>(index));
    if (label == nullptr) {
        return 0;
    }
    const std::uint64_t xs[] = {a3, a4, a5, a6, a7};
    const double ds[] = {d0, d1, d2, d3, d4, d5, d6, d7};
    char buf[0x400];
    lift_format_regs(buf, sizeof buf, reinterpret_cast<const char *>(fmt), xs, 5, ds, 8);
    if (std::getenv("VALKYRIE_SETSTRING_TRACE") != nullptr)
        std::fprintf(stderr, "setstring: info %p part %d label %p drawtype %d at (%.0f, %.0f) part44/48 %d/%d \"%s\"\n",
                     static_cast<void *>(info), static_cast<int>(index), label, static_cast<unsigned char *>(label)[0x88],
                     *reinterpret_cast<float *>(static_cast<unsigned char *>(label) + 0x58),
                     *reinterpret_cast<float *>(static_cast<unsigned char *>(label) + 0x5c),
                     *reinterpret_cast<int *>(info + 0x8d0 + 0x50 * static_cast<int>(index) + 0x44),
                     *reinterpret_cast<int *>(info + 0x8d0 + 0x50 * static_cast<int>(index) + 0x48), buf);
    label_set_text(label, buf);
    return 0;
}

std::uint64_t set_string3_regs(std::uint64_t self, std::uint64_t index, std::uint64_t x, std::uint64_t y,
                               std::uint64_t fmt, std::uint64_t a5, std::uint64_t a6, std::uint64_t a7, double d0,
                               double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
    unsigned char *info = resolve_stinfo(static_cast<long>(self));
    const long i = static_cast<int>(index);
    void *label = text_part_label(info, i);
    if (label == nullptr) {
        return 0;
    }
    const std::uint64_t xs[] = {a5, a6, a7};
    const double ds[] = {d0, d1, d2, d3, d4, d5, d6, d7};
    char buf[0x400];
    lift_format_regs(buf, sizeof buf, reinterpret_cast<const char *>(fmt), xs, 3, ds, 8);
    *reinterpret_cast<std::int32_t *>(info + 0x8e0 + i * 0x50) = static_cast<std::int32_t>(x);
    *reinterpret_cast<std::int32_t *>(info + 0x8e4 + i * 0x50) = static_cast<std::int32_t>(y);
    label_set_text(label, buf);
    return 0;
}

}  // namespace

static lift_fn_register lift_reg_stinfo_set_string_fmt(0x2e7a24UL, reinterpret_cast<void *>(&set_string_regs));
static lift_fn_register lift_reg_stinfo_set_string3_fmt(0x2e7cb0UL, reinterpret_cast<void *>(&set_string3_regs));
static lift_fn_register lift_reg_cvp_create_load_logo(0x322974UL, reinterpret_cast<void *>(&cvp_create_load_logo));
static lift_fn_register lift_reg_stinfo_add_anime_text_part(0x2e5940UL, reinterpret_cast<void *>(&stinfo_add_anime_text_part));
