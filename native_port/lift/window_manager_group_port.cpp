#include <cstddef>
#include <cstdint>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the GWindowManager wrappers that TaskManager::addScene calls: setWindowGroup (ELF 0x3aa4cc),
// setWindowType (ELF 0x3aa498), and deleteAll (ELF 0x3aa460). Each takes the WindowManager from getInstance (0x3af550)
// and runs the body as a local function: WindowManager::setWindowGroup (0x3afe98), WINDOW_DATA::setWindowType (0x3af178),
// WindowManager::deleteAll (0x3b0298), and WINDOW_DATA::clear (0x3af1b8).
// Divergence: deleteAll reads the layer at +0x28, as the disassembly does. window_manager_port.cpp stores the layer at
// +0x18, so the CVPDataBase step in deleteAll does not run until the two offsets are reconciled.

#define PTR_s_00bc0c98 LIFT_DATA_AT(0xac0c98)

namespace {

constexpr std::uint64_t kWindowDataBytes = 0x140;
constexpr std::uint64_t kCVPDataBaseBytes = 0xa68;
constexpr unsigned long kCVPDataBaseCtor = 0x3215d8UL;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

void *vtable_slot(void *obj, unsigned long off) {
    return reinterpret_cast<void *>(*field<std::uint64_t>(obj, 0) + off);
}

// The holder is the address of a static pointer. Constructs the object on first use.
void *lazy_singleton(void **holder, std::uint64_t size, unsigned long ctor) {
    if (*holder == nullptr) {
        void *obj = ::operator new(size);
        lift_fcall(ctor, obj);
        *holder = obj;
    }
    return *holder;
}

unsigned char *window_manager_instance() {
    return reinterpret_cast<unsigned char *>(lift_fcall(0x3af550UL));
}

// Calls the virtual method at +0x160 with arg 0 on a child, if the child is set.
void release_child(void *child) {
    if (child != nullptr) {
        lift_icall(vtable_slot(child, 0x160), child, 0);
    }
}

void window_data_clear(unsigned char *w) {
    lift_fcall(0x3ad3bcUL, w + 0x108);

    void *scroll = *field<void *>(w, 0xe8);
    if (scroll != nullptr) {
        lift_fcall(0x3b3ba4UL, scroll, 0.0f, 0.0f, *field<std::int32_t>(w, 0xf0), 1.0f, 1.0f,
                   static_cast<void *>(nullptr));
    }

    std::int64_t index = *field<std::int32_t>(w, 0xf4);
    if (index <= 2) {
        unsigned char *el = w + index * 0x40;
        for (unsigned long off = 0x10; off <= 0x48; off += 8) {
            release_child(*field<void *>(el, off));
        }
    }
    release_child(*field<void *>(w, 0xd0));
    release_child(*field<void *>(w, 0xd8));
    *field<std::uint8_t>(w, 0x100) = 0;
}

void window_data_set_window_type(unsigned char *w, int type) {
    if (*field<std::int32_t>(w, 0xf4) == type) {
        return;
    }
    window_data_clear(w);
    *field<std::int32_t>(w, 0xf4) = type;
}

void window_manager_set_window_group_body(unsigned char *self, int group) {
    *field<std::int32_t>(self, 0x20) = group;
}

void g_window_manager_set_window_group(int group) {
    window_manager_set_window_group_body(window_manager_instance(), group);
}

void g_window_manager_set_window_type(int type) {
    unsigned char *self = window_manager_instance();
    unsigned char *begin = *field<unsigned char *>(self, 0);
    unsigned char *window = begin + static_cast<std::int64_t>(*field<std::int32_t>(self, 0x20)) * kWindowDataBytes;
    window_data_set_window_type(window, type);
}

void g_window_manager_delete_all() {
    unsigned char *self = window_manager_instance();
    unsigned char *begin = *field<unsigned char *>(self, 0);
    unsigned char *end = *field<unsigned char *>(self, 8);
    std::uint64_t count = static_cast<std::uint64_t>(end - begin) / kWindowDataBytes;
    for (std::uint64_t i = 0; i < count; ++i) {
        window_data_clear(begin + i * kWindowDataBytes);
    }

    void *layer = *field<void *>(self, 0x28);
    if (layer != nullptr) {
        lazy_singleton(reinterpret_cast<void **>(lift_load(&PTR_s_00bc0c98, 0, 8)), kCVPDataBaseBytes,
                       kCVPDataBaseCtor);
        lift_icall(vtable_slot(layer, 0x160), layer, 0);
    }
}

}  // namespace

static lift_fn_register lift_reg_g_window_manager_set_window_group(
    0x3aa4ccUL, reinterpret_cast<void *>(&g_window_manager_set_window_group));
static lift_fn_register lift_reg_g_window_manager_set_window_type(
    0x3aa498UL, reinterpret_cast<void *>(&g_window_manager_set_window_type));
static lift_fn_register lift_reg_g_window_manager_delete_all(0x3aa460UL,
                                                             reinterpret_cast<void *>(&g_window_manager_delete_all));
