#include <algorithm>
#include <cstdio>
#include <cstdlib>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Renderer::render (Ghidra 0x87e614, vaddr 0x77e614). The generated body was excluded.
// Divergence: visitRenderQueue (command execution) is not ported. If any command is queued while the sort flag
// is set, this aborts instead of silently dropping the commands.

namespace {

constexpr unsigned long kGroupsBegin = 0x40;
constexpr unsigned long kGroupsEnd = 0x48;
constexpr unsigned long kGroupStride = 0x80;
constexpr unsigned long kSortFlag = 0x1b0098;
constexpr unsigned long kRenderingFlag = 0x1b00b0;
constexpr unsigned long kPendingCount = 0x1b0090;
constexpr unsigned long kQueueTail = 0x58;
constexpr unsigned long kQueueRef = 0x60;
constexpr unsigned long kQueueRefCopy = 0x68;

template <typename T>
T &field(void *base, unsigned long off) {
    return *reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

// Comparators at 0x77cad0 (depth, descending) and 0x77cae4 (z, ascending).
bool compare_by_depth_desc(RenderCommand *a, RenderCommand *b) {
    return field<float>(a, 0x14) > field<float>(b, 0x14);
}

bool compare_by_z_asc(RenderCommand *a, RenderCommand *b) {
    return field<float>(a, 0x0c) < field<float>(b, 0x0c);
}

void sort_queue(unsigned char *queue, unsigned long begin_off, bool (*cmp)(RenderCommand *, RenderCommand *)) {
    RenderCommand **begin = field<RenderCommand **>(queue, begin_off);
    RenderCommand **end = field<RenderCommand **>(queue, begin_off + 8);
    std::sort(begin, end, cmp);
}

void sort_groups(unsigned char *groups_begin, unsigned char *groups_end) {
    for (unsigned char *group = groups_begin; group != groups_end; group += kGroupStride) {
        sort_queue(group, 0x30, compare_by_depth_desc);
        sort_queue(group, 0x00, compare_by_z_asc);
        sort_queue(group, 0x60, compare_by_z_asc);
    }
}

void copy_groups(unsigned char *groups_begin, unsigned char *groups_end) {
    for (unsigned char *group = groups_begin; group != groups_end; group += kGroupStride) {
        field<void *>(group, 0x08) = field<void *>(group, 0x00);
        field<void *>(group, 0x20) = field<void *>(group, 0x18);
        field<void *>(group, 0x38) = field<void *>(group, 0x30);
        field<void *>(group, 0x50) = field<void *>(group, 0x48);
        field<void *>(group, 0x68) = field<void *>(group, 0x60);
    }
}

}  // namespace

void cocos2d_Renderer_render(Renderer *self) {
    unsigned char *base = reinterpret_cast<unsigned char *>(self);
    base[kRenderingFlag] = 1;

    unsigned char *groups_begin = field<unsigned char *>(base, kGroupsBegin);
    unsigned char *groups_end = field<unsigned char *>(base, kGroupsEnd);

    if (base[kSortFlag] != 0) {
        sort_groups(groups_begin, groups_end);
        cocos2d_Renderer_visitRenderQueue(self, reinterpret_cast<RenderQueue *>(groups_begin));
    }

    copy_groups(groups_begin, groups_end);
    field<void *>(base, kQueueRefCopy) = field<void *>(base, kQueueRef);
    field<unsigned long>(base, kPendingCount) = 0;
    field<unsigned long>(base, kQueueTail) = 0;
    base[kRenderingFlag] = 0;
}

static lift_fn_register lift_reg_renderer_render(0x77e614UL, reinterpret_cast<void *>(&cocos2d_Renderer_render));
