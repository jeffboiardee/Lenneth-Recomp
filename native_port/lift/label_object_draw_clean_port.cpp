#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the LABEL_OBJECT::drawClean call chain, all from the disassembly at the ELF addresses below:
//   FLabel::setVisible(bool)                    ELF 0x3ac88c
//   FontCharManager::CHAR_DATA::setVisible(bool) ELF 0x3cc6b8
//   FontManager::LABEL_OBJECT::drawClean()      ELF 0x3ce4c4

namespace {

constexpr std::uintptr_t kNodeSetVisibleSlot = 0x160;
constexpr std::uint64_t kBlockElems = 0xaa;
constexpr std::uint64_t kElemSize = 0x18;
constexpr std::uintptr_t kLabelVisTable = 0x8e8bf0;

template <typename T>
T load_at(const void *base, std::size_t off) {
    T value;
    std::memcpy(&value, static_cast<const unsigned char *>(base) + off, sizeof value);
    return value;
}

template <typename T>
void store_at(void *base, std::size_t off, T value) {
    std::memcpy(static_cast<unsigned char *>(base) + off, &value, sizeof value);
}

void node_set_visible(void *node, int visible) {
    void *slot = reinterpret_cast<void *>(load_at<std::uint64_t>(node, 0) + kNodeSetVisibleSlot);
    lift_icall(slot, node, visible);
}

void char_data_set_visible(void *self, int visible) {
    const bool show = (visible & 1) != 0;

    if (void *c = load_at<void *>(self, 0x10)) {
        node_set_visible(c, show ? 1 : 0);
    }
    if (void *c = load_at<void *>(self, 0x18)) {
        node_set_visible(c, show && load_at<float>(self, 0x90) != 0.0f);
    }
    static constexpr std::size_t kTailOffsets[] = {0x20, 0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x58};
    for (std::size_t off : kTailOffsets) {
        if (void *c = load_at<void *>(self, off)) {
            node_set_visible(c, show && load_at<float>(self, 0x94) != 0.0f);
        }
    }
}

void flabel_set_visible(void *self, int visible) {
    const std::uint8_t want = static_cast<std::uint8_t>(visible & 1);
    if (load_at<std::uint8_t>(self, 0x85) == want) {
        return;
    }
    store_at<std::uint8_t>(self, 0x85, want);

    // The vector is re-read on every pass, as the original does, since a child call may change it.
    for (std::size_t i = 0;; ++i) {
        void **begin = load_at<void **>(self, 0);
        void **end = load_at<void **>(self, 8);
        if (i >= static_cast<std::size_t>(end - begin)) {
            break;
        }
        if (void *c = begin[i]) {
            char_data_set_visible(c, want);
        }
    }
}

void label_object_draw_clean(void *self) {
    if (load_at<std::uint8_t>(self, 0x65) != 0) {
        return;
    }

    if (load_at<std::uint8_t>(self, 0x6e) != 0) {
        const std::int32_t idx = load_at<std::int32_t>(self, 0x84);
        std::uint32_t value = 0;
        store_at<std::uint8_t>(self, 0x6e, 0);
        if (static_cast<std::uint32_t>(idx) <= 8) {
            value = static_cast<std::uint32_t>(lift_load(&LIFT_DATA_AT(kLabelVisTable + idx * 4), 0, 4));
        }
        store_at<std::uint32_t>(self, 0x70, value);
    }

    std::int32_t threshold = load_at<std::int32_t>(self, 0x28);
    for (std::size_t i = 0;; ++i) {
        std::int32_t *vbegin = load_at<std::int32_t *>(self, 0x30);
        std::int32_t *vend = load_at<std::int32_t *>(self, 0x38);
        if (i >= static_cast<std::size_t>(vend - vbegin)) {
            break;
        }

        const std::int32_t idx = vbegin[i];
        const std::uint64_t off = load_at<std::uint64_t>(self, 0x20) + static_cast<std::uint64_t>(static_cast<std::int64_t>(idx));
        auto **map = load_at<std::uint64_t **>(self, 0x8);
        const std::uint64_t block = off / kBlockElems;
        const std::uint64_t rem = off % kBlockElems;
        auto *elem = reinterpret_cast<unsigned char *>(map[block]) + rem * kElemSize;

        flabel_set_visible(load_at<void *>(elem, 0), 0);
        store_at<std::uint16_t>(elem, 0x10, 0xff);
        store_at<std::uint64_t>(elem, 0x8, 0);
        if (threshold > idx) {
            threshold = idx;
            store_at<std::int32_t>(self, 0x68, idx);
        }
    }

    // Clears the index vector: end is set back to begin.
    store_at<std::int32_t *>(self, 0x38, load_at<std::int32_t *>(self, 0x30));
}

}  // namespace

static lift_fn_register lift_reg_char_data_set_visible(0x3cc6b8UL, reinterpret_cast<void *>(&char_data_set_visible));
static lift_fn_register lift_reg_flabel_set_visible(0x3ac88cUL, reinterpret_cast<void *>(&flabel_set_visible));
static lift_fn_register lift_reg_label_object_draw_clean(0x3ce4c4UL, reinterpret_cast<void *>(&label_object_draw_clean));
