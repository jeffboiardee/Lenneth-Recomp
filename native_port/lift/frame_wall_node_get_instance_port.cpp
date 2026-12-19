#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

// FrameWallNode::getInstance() (ELF 0x3cab6c). Data slot 0xac03d8 holds the address of a cell, and the cell holds the
// singleton pointer.

namespace {

void *frame_wall_node_get_instance() {
    void **cell = *reinterpret_cast<void ***>(&LIFT_DATA_AT(0xac03d8UL));
    return *cell;
}

lift_fn_register lift_reg_frame_wall_node_get_instance(0x3cab6cUL, reinterpret_cast<void *>(&frame_wall_node_get_instance));

}  // namespace
