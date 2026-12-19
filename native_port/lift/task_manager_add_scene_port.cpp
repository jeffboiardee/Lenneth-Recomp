#include <algorithm>
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of fine_lib::Lib_TaskManager::addScene(int, TaskObject*) (ELF 0x2dfd58).
// The TaskManager vector is libc++'s {begin, end, cap} at +0x8/+0x10/+0x18, stored as raw pointers
// so it matches the Android layout. Divergence: the static pre-registration vector's atexit
// destructor is not registered.

#define PTR_s_00bc0338 LIFT_DATA_AT(0xac0338)
#define PTR_s_00bc5b58 LIFT_DATA_AT(0xac5b58)

namespace {

constexpr unsigned long kStaticVectorBytes = 0x960;
constexpr unsigned long kFontManagerSetFontGroup = 0x3b2dd0UL;
constexpr unsigned long kFontManagerCallModuleChange = 0x3b3798UL;
constexpr unsigned long kWindowManagerSetWindowGroup = 0x3aa4ccUL;
constexpr unsigned long kWindowManagerSetWindowType = 0x3aa498UL;
constexpr unsigned long kWindowManagerDeleteAll = 0x3aa460UL;
constexpr unsigned long kTaskObjectSlot = 0x10;
constexpr int kFontGroupCount = 10;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*field<std::uint64_t>(obj, 0) + off);
}

// The static vector is initialized once, guarded by the byte at PTR_s_00bc5b58. Its entries are run first.
void run_static_entries() {
    std::uint64_t *storage = reinterpret_cast<std::uint64_t *>(lift_load(&PTR_s_00bc0338, 0, 8));
    unsigned char *guard = reinterpret_cast<unsigned char *>(lift_load(&PTR_s_00bc5b58, 0, 8));
    if ((*guard & 1) == 0) {
        storage[0] = 0;
        storage[1] = 0;
        storage[2] = 0;
        void *buffer = lift_new(kStaticVectorBytes);
        storage[0] = reinterpret_cast<std::uint64_t>(buffer);
        storage[1] = reinterpret_cast<std::uint64_t>(buffer);
        storage[2] = reinterpret_cast<std::uint64_t>(buffer) + kStaticVectorBytes;
        *guard = 1;
    }
    std::uint64_t begin = storage[0];
    std::uint64_t end = storage[1];
    for (std::uint64_t entry = begin; entry != end; entry += 8) {
        lift_icall(reinterpret_cast<void *>(*reinterpret_cast<std::uint64_t *>(entry)));
    }
}

void push_task(void *self, void *task) {
    std::uint64_t *begin = field<std::uint64_t>(self, 0x8);
    std::uint64_t *end = field<std::uint64_t>(self, 0x10);
    std::uint64_t *cap = field<std::uint64_t>(self, 0x18);
    if (*end == *cap) {
        std::size_t count = (*end - *begin) / 8;
        std::size_t newCount = count == 0 ? 1 : count * 2;
        std::uint64_t *buffer = reinterpret_cast<std::uint64_t *>(lift_new(newCount * 8));
        if (count != 0) {
            std::memcpy(buffer, reinterpret_cast<void *>(*begin), count * 8);
            lift_delete(reinterpret_cast<void *>(*begin));
        }
        *begin = reinterpret_cast<std::uint64_t>(buffer);
        *end = reinterpret_cast<std::uint64_t>(buffer + count);
        *cap = reinterpret_cast<std::uint64_t>(buffer + newCount);
    }
    *reinterpret_cast<std::uint64_t *>(*end) = reinterpret_cast<std::uint64_t>(task);
    *end += 8;
}

void lib_task_manager_add_scene(void *self, int sceneId, void *task) {
    *field<std::int32_t>(task, 0x10) = sceneId;
    *field<std::uint64_t>(task, 0x8) = *field<std::uint64_t>(self, 0);

    run_static_entries();
    lift_icall(vtable_slot(task, kTaskObjectSlot), task);

    for (int group = 0; group != kFontGroupCount; ++group) {
        lift_fcall(kFontManagerSetFontGroup, group);
        lift_fcall(kFontManagerCallModuleChange);
        lift_fcall(kWindowManagerSetWindowGroup, group);
        lift_fcall(kWindowManagerSetWindowType, 0);
        lift_fcall(kWindowManagerDeleteAll);
        lift_fcall(kWindowManagerSetWindowType, 1);
        lift_fcall(kWindowManagerDeleteAll);
        lift_fcall(kWindowManagerSetWindowType, 2);
        lift_fcall(kWindowManagerDeleteAll);
    }

    push_task(self, task);
    std::uint64_t *begin = field<std::uint64_t>(self, 0x8);
    std::uint64_t *end = field<std::uint64_t>(self, 0x10);
    std::sort(reinterpret_cast<std::uint64_t *>(*begin), reinterpret_cast<std::uint64_t *>(*end));
}

static lift_fn_register lift_reg_lib_task_manager_add_scene(0x2dfd58UL,
                                                            reinterpret_cast<void *>(&lib_task_manager_add_scene));

}  // namespace
