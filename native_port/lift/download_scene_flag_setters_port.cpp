#include "native_port/lift/fn_table.h"

#include <cstdint>

// Hand ports of VirtualPad::setEnablePadCtrl(int, bool) (ELF 0x3d7fb8) and CVPDataBase::setIsCheckTitleSave(bool)
// (ELF 0x323404). Each writes one flag byte; other parameter values are ignored, as in the original.
namespace {

void virtual_pad_set_enable_pad_ctrl(void *self, std::int32_t index, bool enabled) {
    auto *pad = static_cast<std::uint8_t *>(self);
    if (index == 1) {
        pad[0x15e] = enabled;
    } else if (index == 0) {
        pad[0x15d] = enabled;
    }
}

lift_fn_register lift_reg_virtual_pad_set_enable_pad_ctrl(0x3d7fb8UL,
                                                          reinterpret_cast<void *>(&virtual_pad_set_enable_pad_ctrl));

void cvp_data_base_set_is_check_title_save(void *self, bool enabled) {
    static_cast<std::uint8_t *>(self)[0xa45] = enabled;
}

lift_fn_register lift_reg_cvp_data_base_set_is_check_title_save(
    0x323404UL, reinterpret_cast<void *>(&cvp_data_base_set_is_check_title_save));

}  // namespace
