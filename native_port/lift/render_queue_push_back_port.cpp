#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

// Hand port of cocos2d::RenderQueue::push_back(RenderCommand*) (vaddr 0x77c900). The command's z value picks one of
// four vectors inside the queue: z < 0 at +0x00, z > 0 at +0x60, and z == 0 at +0x18, +0x30, or +0x48 depending on
// the command's flag bytes at +0x10 and +0x12. NaN takes the z == 0 path, matching the fcmp branch sequence.
void render_queue_push_back(void *self, void *cmd) {
    unsigned char *queue = static_cast<unsigned char *>(self);
    const unsigned char *command = static_cast<const unsigned char *>(cmd);
    float z;
    std::memcpy(&z, command + 0xc, sizeof z);

    unsigned long offset;
    if (z < 0.0f) {
        offset = 0x00;
    } else if (z > 0.0f) {
        offset = 0x60;
    } else if (command[0x12] == 0) {
        offset = 0x48;
    } else {
        offset = command[0x10] == 0 ? 0x18 : 0x30;
    }
    lift_vector_push_back<void *>(queue + offset, &cmd);
}

}  // namespace

static lift_fn_register lift_reg_render_queue_push_back(0x77c900UL, reinterpret_cast<void *>(&render_queue_push_back));
