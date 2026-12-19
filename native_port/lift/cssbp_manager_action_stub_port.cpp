#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of CSSBPManager::Action() (ELF 0x2e3f74) and CSSBPManager::Draw() (ELF 0x2e4190), from the disassembly.
// The manager holds 12 CSprSSBP pointers at +0x00..+0x58. Each CSprSSBP points (+0x00) at an array of 0x94
// StInfoSSAE records of 0x3138 bytes; +0x91 enables the whole SSBP and +0x10 gates visibility.
// (The file name is kept from the earlier temporary no-op stubs these replace.)
namespace {

constexpr unsigned long kCSprSSBPAction = 0x2e4028UL;
constexpr unsigned long kCSprSSBPDrawSprites = 0x2e4e70UL;
constexpr unsigned long kFLabelSetVisible = 0x3ac88cUL;  // FLabel::setVisible(bool)
constexpr int kSsbpSlots = 12;
constexpr int kInfoCount = 0x94;
constexpr unsigned long kInfoStride = 0x3138;

void cssbp_manager_action(void *self) {
    void **slots = static_cast<void **>(self);
    for (int i = 0; i < kSsbpSlots; ++i) {
        if (slots[i] != nullptr) {
            lift_fcall(kCSprSSBPAction, slots[i]);
        }
    }
}

// For each enabled record of each enabled SSBP: visible = ssbp[+0x10] ? info[+0xa1] : 0. A sprite record
// (info+0x30 != null) sets its ss::Player (sprite+0x48) visibility through vtable +0x160 (setVisible) and, when
// visible, runs CSprSSBP::drawSprites(info). A text-only record sets the FLabel at info+0x8d8 visible instead.
void cssbp_manager_draw(void *self) {
    void **slots = static_cast<void **>(self);
    for (int i = 0; i < kSsbpSlots; ++i) {
        unsigned char *ssbp = static_cast<unsigned char *>(slots[i]);
        if (ssbp == nullptr) {
            continue;
        }
        for (int k = 0; k < kInfoCount; ++k) {
            if (ssbp[0x91] == 0) {
                continue;
            }
            unsigned char *info = *reinterpret_cast<unsigned char **>(ssbp) + static_cast<unsigned long>(k) * kInfoStride;
            if (info[0x4] == 0) {
                continue;
            }
            const bool visible = ssbp[0x10] != 0 && info[0xa1] != 0;
            unsigned char *sprite = *reinterpret_cast<unsigned char **>(info + 0x30);
            if (sprite != nullptr) {
                void *player = *reinterpret_cast<void **>(sprite + 0x48);
                void *slot = reinterpret_cast<void *>(*reinterpret_cast<unsigned long *>(player) + 0x160);
                lift_icall(slot, player, visible);
                if (visible) {
                    lift_fcall(kCSprSSBPDrawSprites, ssbp, info);
                }
            } else if (void *label = *reinterpret_cast<void **>(info + 0x8d8)) {
                lift_fcall(kFLabelSetVisible, label, visible);
            }
        }
    }
}

lift_fn_register lift_reg_cssbp_manager_action(0x2e3f74UL, reinterpret_cast<void *>(&cssbp_manager_action));
lift_fn_register lift_reg_cssbp_manager_draw(0x2e4190UL, reinterpret_cast<void *>(&cssbp_manager_draw));

}  // namespace
