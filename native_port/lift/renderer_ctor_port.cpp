#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

#ifndef PTR_BLACK_00bc4560
#define PTR_BLACK_00bc4560 LIFT_DATA_AT(0xac4560)
#endif

// Hand port of cocos2d::Renderer::Renderer() (Ghidra 0x87ce64, vaddr 0x77ce64). The decompile inlines the libc++
// deque<int>::__add_back_capacity and vector<RenderQueue>::__push_back_slow_path growth paths, which the generator
// cannot lift, so the containers are built directly in the NDK libc++ layout the lifted readers expect.
//
// Layout (offsets into Renderer): +0x10 deque<int> _commandGroupStack, +0x40 vector<RenderQueue> _renderGroups,
// +0x60 vector<command*> (reserved for 64), +0x78 65536 vertices of 0x18 bytes, +0x180078 0x30000 bytes of indices,
// +0x1b007c.. batching state, +0x1b00b8 GroupCommandManager.
namespace {

constexpr std::size_t kVertexBytes = 0x180000;
constexpr std::size_t kIndexBytes = 0x30000;
constexpr std::size_t kRenderQueueBytes = 0x80;
constexpr std::size_t kTriBatchCapacity = 500;
constexpr std::size_t kTriBatchBytes = 8000;

void renderer_ctor(Renderer *self) {
    unsigned char *obj = reinterpret_cast<unsigned char *>(self);
    auto w64 = [obj](std::size_t off, unsigned long v) { *reinterpret_cast<unsigned long *>(obj + off) = v; };
    auto w32 = [obj](std::size_t off, unsigned int v) { *reinterpret_cast<unsigned int *>(obj + off) = v; };

    // The deque, the RenderQueue vector and the reserved vector start empty.
    std::memset(obj + 0x10, 0, 0x78 - 0x10);
    // Vec3, Color4B and the texcoord of every vertex default to zero, as do the index buffer and batch state.
    std::memset(obj + 0x78, 0, kVertexBytes + kIndexBytes);
    w32(0x1b0078, 0);
    w64(0x1b007c, 0);
    w64(0x1b0088, 0);
    w64(0x1b0090, 0);
    obj[0x1b0098] = 0;
    w64(0x1b00a0, 0);
    w64(0x1b00a8, 0);
    *reinterpret_cast<unsigned short *>(obj + 0x1b00b0) = 0;
    w64(0x1b00c0, 0);

    void *manager = lift_new(0x50);
    if (manager != nullptr) {
        cocos2d_GroupCommandManager_GroupCommandManager(reinterpret_cast<GroupCommandManager *>(manager));
    }
    w64(0x1b00b8, reinterpret_cast<unsigned long>(manager));

    // _commandGroupStack.push_back(0) on an empty deque: a one-pointer map holding one block of 1024 ints.
    unsigned long *block = static_cast<unsigned long *>(lift_new(0x1000));
    unsigned long *map = static_cast<unsigned long *>(lift_new(sizeof(unsigned long)));
    block[0] = 0;
    map[0] = reinterpret_cast<unsigned long>(block);
    w64(0x10, reinterpret_cast<unsigned long>(map));      // map.__first_
    w64(0x18, reinterpret_cast<unsigned long>(map));      // map.__begin_
    w64(0x20, reinterpret_cast<unsigned long>(map + 1));  // map.__end_
    w64(0x28, reinterpret_cast<unsigned long>(map + 1));  // map.__end_cap_
    w64(0x30, 0);                                         // __start_
    w64(0x38, 1);                                         // __size_

    // _renderGroups.push_back(RenderQueue()): the default queue is all zeroes.
    void *queue = lift_new(kRenderQueueBytes);
    std::memset(queue, 0, kRenderQueueBytes);
    w64(0x40, reinterpret_cast<unsigned long>(queue));
    w64(0x48, reinterpret_cast<unsigned long>(queue) + kRenderQueueBytes);
    w64(0x50, reinterpret_cast<unsigned long>(queue) + kRenderQueueBytes);

    // Vector of command pointers, reserved for 64 entries.
    void *batched = lift_new(0x200);
    w64(0x60, reinterpret_cast<unsigned long>(batched));
    w64(0x68, reinterpret_cast<unsigned long>(batched));
    w64(0x70, reinterpret_cast<unsigned long>(batched) + 0x200);

    // Default clear colour is Color4F::BLACK.
    const unsigned char *black = *reinterpret_cast<unsigned char **>(&PTR_BLACK_00bc4560);
    std::memcpy(obj, black, 16);

    w32(0x1b0084, static_cast<unsigned int>(kTriBatchCapacity));
    w64(0x1b0088, reinterpret_cast<unsigned long>(std::malloc(kTriBatchBytes)));
}

}  // namespace

void cocos2d_Renderer_Renderer(Renderer *self) { renderer_ctor(self); }

static lift_fn_register lift_reg_renderer_ctor(0x77ce64UL, reinterpret_cast<void *>(&renderer_ctor));
// The ctor's PLT thunk (0x2cac80) drops self when it calls through the GOT slot, so it maps here too.
static lift_fn_register lift_reg_renderer_ctor_thunk(0x2cac80UL, reinterpret_cast<void *>(&renderer_ctor));
