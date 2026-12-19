#include "native_port/lift/fn_table.h"

// TEMPORARY stub for CMenuManager::Update(int) (ELF 0x327354). Menu state does not advance while this stub is
// registered. Replace with a faithful port before claiming menu support.
namespace {

void cmenu_manager_update_stub(void *, int) {}

lift_fn_register lift_reg_cmenu_manager_update_stub(0x327354UL, reinterpret_cast<void *>(&cmenu_manager_update_stub));

// TEMPORARY no-op for CMenuManager::Draw() (ELF 0x327798), paired with the update stub above.
void cmenu_manager_draw_stub(void *) {}

lift_fn_register lift_reg_cmenu_manager_draw_stub(0x327798UL, reinterpret_cast<void *>(&cmenu_manager_draw_stub));

}  // namespace
