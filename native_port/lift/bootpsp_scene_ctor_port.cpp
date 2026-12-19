#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/host_c_bridge.h"

// Hand port of bootpspScene::bootpspScene() (vaddr 0x318ce4). The original resolves each CPK's
// filename through Lib_FileManager::getOSConvertPath then cricocos2d::getResourcePath before
// binding it; both are decompiled as 2-explicit-argument calls that drop the hidden sret register
// the real ARM64 code passes in x8 (see lift/common_dialog_window_base_update_port.cpp for the
// same class of bug). The destination string (the generated body's `local_58`) is therefore left
// uninitialized. Both helpers are pure identity/move operations on this host (confirmed by their
// own correctly-generated bodies, generated/0x3f5d24.c and generated/0x6ed3d0.c), so this port
// just passes each archive's bare filename straight to Lib_CPKManager::bindCPKFiles.

namespace {

void bootpsp_scene_ctor(bootpspScene *self) {
    unsigned char *b = reinterpret_cast<unsigned char *>(self);

    // Base Scene vtable + the two flags the original ctor sets before binding archives.
    unsigned char *vtable_base = *reinterpret_cast<unsigned char **>(&PTR_vtable_00bc4f90);
    *reinterpret_cast<unsigned char **>(b) = vtable_base + 0x10;
    *reinterpret_cast<std::uint32_t *>(b + 0x10) = 0;
    b[0x14] = 0;

    // Lazily construct the Lib_CPKManager singleton (same double-checked-locking pattern the
    // generated code uses elsewhere; fine_lib_Lib_CPKManager_Lib_CPKManager is a working generated
    // body at vaddr 0x302e60).
    if ((PTR_singleton_00bc3448 & 1) == 0) {
        int acquired = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3448, 0, 8));
        if (acquired != 0) {
            fine_lib_Lib_CPKManager_Lib_CPKManager(
                reinterpret_cast<Lib_CPKManager *>(lift_load(&PTR_singleton_00bc5978, 0, 8)));
            __cxa_guard_release(lift_load(&PTR_singleton_00bc3448, 0, 8));
        }
    }
    void *singleton = reinterpret_cast<void *>(lift_load(&PTR_singleton_00bc5978, 0, 8));

    const char *names[3] = {"soundData.cpk", "movieData.cpk", "discData.cpk"};
    for (int index = 0; index < 3; ++index) {
        lift_string name_blob{};
        lift_string_lift_string(&name_blob, names[index]);
        fine_lib_Lib_CPKManager_bindCPKFiles(static_cast<Lib_CPKManager *>(singleton), index, &name_blob);
        if (name_blob.lift_bytes[0] & 1) {
            void *heap = nullptr;
            std::memcpy(&heap, name_blob.lift_bytes + 16, sizeof heap);
            std::free(heap);
        }
    }
}

}  // namespace

static lift_fn_register lift_reg_bootpsp_scene_ctor(0x318ce4UL, reinterpret_cast<void *>(&bootpsp_scene_ctor));
