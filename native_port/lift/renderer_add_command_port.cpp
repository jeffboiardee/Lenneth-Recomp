#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

constexpr unsigned long kRenderQueuePushBack = 0x77c900UL;

// Hand port of cocos2d::Renderer::addCommand(RenderCommand*) (vaddr 0x77d904). The slot index comes from the
// counter at +0x30 + +0x38 - 1, looked up through the two-level page table at +0x18. The command is then pushed
// onto the queue at +0x40, which uses 0x80-byte entries.
void renderer_add_command(void *self, void *cmd) {
    unsigned char *renderer = static_cast<unsigned char *>(self);
    uint64_t counter = *reinterpret_cast<uint64_t *>(renderer + 0x30) + *reinterpret_cast<uint64_t *>(renderer + 0x38) - 1;
    unsigned char *table = *reinterpret_cast<unsigned char **>(renderer + 0x18);
    unsigned char *page = *reinterpret_cast<unsigned char **>(table + ((counter >> 7) & ~static_cast<uint64_t>(7)));
    int32_t slot = *reinterpret_cast<int32_t *>(page + (counter & 0x3ff) * 4);
    unsigned char *queue = *reinterpret_cast<unsigned char **>(renderer + 0x40);
    lift_fcall(kRenderQueuePushBack, queue + (static_cast<int64_t>(slot) << 7), cmd);
}

}  // namespace

static lift_fn_register lift_reg_renderer_add_command(0x77d904UL, reinterpret_cast<void *>(&renderer_add_command));
