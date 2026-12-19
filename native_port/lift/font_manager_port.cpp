#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of FontManager::LABEL_OBJECT::LABEL_OBJECT() (ELF 0x3ce2c0). Field offsets come from the Ghidra
// decompile at analysis/title_init_decomp/0x4ce2c0.c. The original writes some fields as unaligned 4- and 8-byte
// stores at +0x5e and +0x6b, which are reproduced byte-for-byte here.

namespace {

template <typename T>
void store_at(void *base, std::size_t off, T value) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &value, sizeof value);
}

void label_object_ctor(void *self) {
    store_at<std::uint64_t>(self, 0x8, 0);
    store_at<std::uint64_t>(self, 0x0, 0);
    store_at<std::uint64_t>(self, 0x18, 0);
    store_at<std::uint64_t>(self, 0x10, 0);
    store_at<std::uint64_t>(self, 0x28, 0);
    store_at<std::uint64_t>(self, 0x20, 0);
    store_at<std::uint64_t>(self, 0x38, 0);
    store_at<std::uint64_t>(self, 0x30, 0);
    store_at<std::uint64_t>(self, 0x48, 0);
    store_at<std::uint64_t>(self, 0x40, 0);
    store_at<std::uint64_t>(self, 0x58, 0);
    store_at<std::uint64_t>(self, 0x50, 0);

    const std::uint64_t word_hi = lift_load(&LIFT_DATA_AT(0x8e8ba8), 0, 8);
    const std::uint64_t word_lo = lift_load(&LIFT_DATA_AT(0x8e8ba0), 0, 8);
    store_at<std::uint64_t>(self, 0x70, 0);
    store_at<std::uint32_t>(self, 0x68, 0);
    store_at<std::uint64_t>(self, 0x80, word_hi);
    store_at<std::uint64_t>(self, 0x78, word_lo);

    const std::uint64_t one = NEON_fmov(0x3f800000, 4);
    store_at<std::uint32_t>(self, 0x6b, 0);
    store_at<std::uint64_t>(self, 0x5e, 0);
    store_at<std::uint64_t>(self, 0x88, one);

    // The original calls operator_new(0x28), which throws on failure rather than returning null.
    void *buffer = ::operator new(0x28);
    store_at<void *>(self, 0x38, buffer);
    store_at<void *>(self, 0x30, buffer);
    store_at<void *>(self, 0x40, static_cast<unsigned char *>(buffer) + 0x28);
}

}  // namespace

namespace {

// Hand port of FontCharManager::getInstance (ELF 0x3cd924). The singleton is the 0x28-byte .bss block at 0xb25530
// (vector<CHAR_DATA*> at +0, shadow/edge scales at +0x18 from rodata 0x8e8b90); the guard byte at 0xb25550 is
// written in place of __cxa_guard_acquire. First use loads the font tables and textures through
// FontCharResource::create (font_char_resource_create_port.cpp).
void *font_char_manager_get_instance() {
    unsigned char *storage = &LIFT_DATA_AT(0xb25530);
    unsigned char *guard = &LIFT_DATA_AT(0xb25550);
    if (*guard == 0) {
        *guard = 1;
        std::memset(storage, 0, 0x18);
        store_at<std::uint64_t>(storage, 0x18, lift_load(&LIFT_DATA_AT(0x8e8b90), 0, 8));
        if (lift_fcall(0x3b6ce0UL) == 0) {
            std::fprintf(stderr, "[valkyrie] FontCharResource::create: some font tables or textures failed to load\n");
        }
    }
    return storage;
}

// Hand port of FontManager::FontManager() (ELF 0x3cf5d0).
void font_manager_ctor(void *self) {
    store_at<std::uint64_t>(self, 0xc88, 0);
    std::memset(self, 0, 0xc84);
    for (std::size_t i = 0; i < 10; ++i) {
        lift_fcall(0x3ce2c0UL, static_cast<unsigned char *>(self) + 0xc90 + i * 0x90);
    }
    store_at<std::uint64_t>(self, 0x12c0, 0);
    store_at<std::uint32_t>(self, 0x12c8, 10);
    font_char_manager_get_instance();
}

// Hand port of std::__ndk1::__deque_base<FontManager::LABEL_DATA>::clear() (ELF 0x3d0234). Blocks hold 0xaa elements
// of 0x18 bytes, and each element's first word is an FLabel pointer. Deque fields: +0x8 map begin, +0x10 map end,
// +0x20 begin offset, +0x28 size.
void label_data_deque_clear(void *self) {
    auto *base = static_cast<unsigned char *>(self);
    constexpr std::uint64_t kBlockElems = 0xaa;
    constexpr std::uint64_t kElemSize = 0x18;
    constexpr std::uint64_t kBlockBytes = kBlockElems * kElemSize;

    auto **map_begin = reinterpret_cast<std::uint64_t **>(lift_load(base + 0x8, 0, 8));
    auto **map_end = reinterpret_cast<std::uint64_t **>(lift_load(base + 0x10, 0, 8));
    if (map_begin != map_end) {
        const std::uint64_t begin = lift_load(base + 0x20, 0, 8);
        const std::uint64_t end_index = lift_load(base + 0x28, 0, 8) + begin;
        auto *first = reinterpret_cast<std::uint64_t *>(reinterpret_cast<unsigned char *>(map_begin[begin / kBlockElems]) +
                                                        (begin % kBlockElems) * kElemSize);
        auto *last = reinterpret_cast<std::uint64_t *>(reinterpret_cast<unsigned char *>(map_begin[end_index / kBlockElems]) +
                                                       (end_index % kBlockElems) * kElemSize);
        if (first != last) {
            std::uint64_t **block_slot = map_begin + begin / kBlockElems;
            std::uint64_t *cur = first;
            while (true) {
                void *label = reinterpret_cast<void *>(*cur);
                if (label != nullptr) {
                    lift_fcall(0x3aa988UL, label);  // FLabel::~FLabel is not ported; reaching this aborts.
                    ::operator delete(label);
                }
                std::uint64_t *next = cur + 3;
                *cur = 0;
                if (reinterpret_cast<unsigned char *>(next) - reinterpret_cast<unsigned char *>(*block_slot) == kBlockBytes) {
                    ++block_slot;
                    next = reinterpret_cast<std::uint64_t *>(*block_slot);
                }
                if (next == last) {
                    break;
                }
                cur = next;
            }
            map_begin = reinterpret_cast<std::uint64_t **>(lift_load(base + 0x8, 0, 8));
            map_end = reinterpret_cast<std::uint64_t **>(lift_load(base + 0x10, 0, 8));
        }
    }

    store_at<std::uint64_t>(self, 0x28, 0);
    std::uint64_t block_count = static_cast<std::uint64_t>(map_end - map_begin);
    while (block_count > 2) {
        ::operator delete(reinterpret_cast<void *>(*map_begin));
        ++map_begin;
        store_at<std::uint64_t>(self, 0x8, reinterpret_cast<std::uint64_t>(map_begin));
        block_count = static_cast<std::uint64_t>(map_end - map_begin);
    }
    if (block_count == 1) {
        store_at<std::uint64_t>(self, 0x20, 0x55);
    } else if (block_count == 2) {
        store_at<std::uint64_t>(self, 0x20, 0xaa);
    }
}

// Hand port of FontManager::init() (ELF 0x3cf7cc). Clears eleven LABEL_DATA deques and resets their counters.
void font_manager_init(void *self) {
    static constexpr std::size_t kDequeAndCounter[][2] = {
        {0xc90, 0xcf8}, {0xd20, 0xd88}, {0xdb0, 0xe18}, {0xe40, 0xea8}, {0xed0, 0xf38}, {0xf60, 0xfc8},
        {0xff0, 0x1058}, {0x1080, 0x10e8}, {0x1110, 0x1178}, {0x11a0, 0x1208}, {0x1230, 0x1298},
    };
    for (const auto &pair : kDequeAndCounter) {
        lift_fcall(0x3d0234UL, static_cast<unsigned char *>(self) + pair[0]);
        store_at<std::uint32_t>(self, pair[1], 0);
    }
    store_at<std::uint32_t>(self, 0xc80, 0);
}

}  // namespace

static lift_fn_register lift_reg_label_data_deque_clear(0x3d0234UL, reinterpret_cast<void *>(&label_data_deque_clear));
static lift_fn_register lift_reg_font_manager_init(0x3cf7ccUL, reinterpret_cast<void *>(&font_manager_init));
static lift_fn_register lift_reg_label_object_ctor(0x3ce2c0UL, reinterpret_cast<void *>(&label_object_ctor));
static lift_fn_register lift_reg_font_char_manager_get_instance(0x3cd924UL,
                                                                reinterpret_cast<void *>(&font_char_manager_get_instance));
static lift_fn_register lift_reg_font_manager_ctor(0x3cf5d0UL, reinterpret_cast<void *>(&font_manager_ctor));
