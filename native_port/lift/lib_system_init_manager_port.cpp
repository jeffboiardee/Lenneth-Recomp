#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of Lib_SystemInitManager::createScene() (ELF 0x2df6c4), init() (ELF 0x2df78c), and
// update(float) (ELF 0x2df7c4). createScene builds the Scene, then a 0x2f0-byte Layer subclass that is
// scheduled for update and autoreleased, then adds it to the Scene through Node::addChild (vtable+0x1f8).
// update replaces the running scene with Lib_SceneManager::createScene(), and it runs every frame once
// scheduled. Callees are reached by their ELF vaddrs.

#define PTR_vtable_00bc21e0 LIFT_DATA_AT(0xac21e0)

namespace {

constexpr unsigned long kSystemInitManagerSize = 0x2f0;
constexpr unsigned long kNodeAddChildSlot = 0x1f8;
constexpr unsigned long kObjectDeleteSlot = 0x8;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

// Vtable pointer as the object stores it: the PTR_vtable value plus 0x10.
std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

long system_init_manager_init(void *self) {
    if ((lift_fcall(0x6facc4UL, self) & 1) == 0) {
        return 0;
    }
    lift_fcall(0x701634UL, self);
    return 1;
}

void system_init_manager_update(void *self, float dt) {
    (void)self;
    (void)dt;
    long director = lift_fcall(0x73b614UL);
    long scene = lift_fcall(0x2df7f0UL);
    lift_fcall(0x73dec0UL, director, scene);
}

void *system_init_manager_create_scene() {
    void *scene = reinterpret_cast<void *>(lift_fcall(0x7132b8UL));
    void *layer = operator_new__(kSystemInitManagerSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    if (layer != nullptr) {
        std::memset(layer, 0, kSystemInitManagerSize);
        lift_fcall(0x6fabf8UL, layer);
        *field<std::uint64_t>(layer, 0) = vtable_value(&PTR_vtable_00bc21e0);
        if ((lift_fcall(0x6facc4UL, layer) & 1) != 0) {
            lift_fcall(0x701634UL, layer);
            lift_fcall(0x74f498UL, layer);
        } else {
            std::uint64_t vptr = *field<std::uint64_t>(layer, 0);
            lift_icall(reinterpret_cast<void *>(vptr + kObjectDeleteSlot), layer);
            layer = nullptr;
        }
    }
    std::uint64_t sceneVptr = *field<std::uint64_t>(scene, 0);
    lift_icall(reinterpret_cast<void *>(sceneVptr + kNodeAddChildSlot), scene, layer);
    return scene;
}

// Lib_SystemInitManager::~Lib_SystemInitManager() (D2), ELF 0x2df8b8. It tail-calls cocos2d::Layer D2 (ELF 0x6fac9c).
void system_init_manager_dtor_base(void *self) {
    lift_fcall(0x6fac9cUL, self);
}

// Lib_SystemInitManager::~Lib_SystemInitManager() (D0, deleting), ELF 0x2df8bc.
void system_init_manager_dtor_deleting(void *self) {
    lift_fcall(0x6fac9cUL, self);
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), self);
}

static lift_fn_register lift_reg_system_init_manager_dtor_base(0x2df8b8UL,
                                                               reinterpret_cast<void *>(&system_init_manager_dtor_base));
static lift_fn_register lift_reg_system_init_manager_dtor_deleting(
    0x2df8bcUL, reinterpret_cast<void *>(&system_init_manager_dtor_deleting));

static lift_fn_register lift_reg_system_init_manager_create_scene(0x2df6c4UL,
                                                                  reinterpret_cast<void *>(&system_init_manager_create_scene));
static lift_fn_register lift_reg_system_init_manager_init(0x2df78cUL,
                                                          reinterpret_cast<void *>(&system_init_manager_init));
static lift_fn_register lift_reg_system_init_manager_update(0x2df7c4UL,
                                                            reinterpret_cast<void *>(&system_init_manager_update));

}  // namespace
