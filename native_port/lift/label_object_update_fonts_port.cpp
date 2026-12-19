#include <cstddef>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of FontManager::LABEL_OBJECT::updateFontsTgtAlpha (ELF 0x3cf48c). The object holds a deque of 24-byte
// label records (170 per block). Each record moves its alpha at +0x12 toward its target at +0x13 by a step taken from
// the CVPDataBase global at 0xac0c98, then calls FLabel::setAlpha when the record has a label.

namespace {

constexpr unsigned long kCVPDataBaseCtor = 0x3215d8UL;
constexpr unsigned long kFLabelSetAlpha = 0x3ac3b4UL;
constexpr std::size_t kCVPDataBaseBytes = 0xa68;
constexpr std::size_t kDequeBlockElems = 170;
constexpr std::size_t kElemBytes = 0x18;
constexpr std::size_t kBlockBytes = kDequeBlockElems * kElemBytes;

unsigned char *cvp_data_base() {
    unsigned char **cell = *reinterpret_cast<unsigned char ***>(&LIFT_DATA_AT(0xac0c98UL));
    if (cell[0] == nullptr) {
        unsigned char *obj = static_cast<unsigned char *>(::operator new(kCVPDataBaseBytes));
        lift_fcall(kCVPDataBaseCtor, obj);
        cell[0] = obj;
    }
    return cell[0];
}

int alpha_step() {
    unsigned char *db = cvp_data_base();
    int count = *reinterpret_cast<int *>(db + 0x1c);
    int step = 0xff;
    if (count != 0) {
        step = step / (count * 3 * 2);
    }
    return step;
}

unsigned char *deque_elem(unsigned char **map, std::size_t index) {
    return map[index / kDequeBlockElems] + (index % kDequeBlockElems) * kElemBytes;
}

void label_object_update_fonts_tgt_alpha(void *self) {
    unsigned char *obj = static_cast<unsigned char *>(self);
    const int step = alpha_step();

    unsigned char **map = *reinterpret_cast<unsigned char ***>(obj + 0x8);
    unsigned char **mapEnd = *reinterpret_cast<unsigned char ***>(obj + 0x10);
    if (map == mapEnd) {
        return;
    }
    const std::size_t start = *reinterpret_cast<std::size_t *>(obj + 0x20);
    const std::size_t size = *reinterpret_cast<std::size_t *>(obj + 0x28);

    unsigned char *cur = deque_elem(map, start);
    unsigned char *end = deque_elem(map, start + size);
    if (cur == end) {
        return;
    }
    unsigned char **slot = map + start / kDequeBlockElems;

    while (cur != end) {
        if (cur[0x11] != 0) {
            const int a = cur[0x12];
            const int t = cur[0x13];
            if (a != t) {
                int next;
                if (a < t) {
                    next = a + step;
                    if (next > t) {
                        next = t;
                    }
                } else {
                    next = a - step;
                    if (next < t) {
                        next = t;
                    }
                }
                cur[0x12] = static_cast<unsigned char>(next);
                unsigned char *label = *reinterpret_cast<unsigned char **>(cur);
                if (label != nullptr) {
                    lift_fcall(kFLabelSetAlpha, label, next);
                }
            }
        }
        cur += kElemBytes;
        if (static_cast<std::size_t>(cur - *slot) == kBlockBytes) {
            ++slot;
            cur = *slot;
        }
    }
}

lift_fn_register lift_reg_label_object_update_fonts_tgt_alpha(0x3cf48cUL, reinterpret_cast<void *>(&label_object_update_fonts_tgt_alpha));

}  // namespace
