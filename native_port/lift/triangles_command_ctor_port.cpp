#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::TrianglesCommand::TrianglesCommand() (ELF 0x78be10). The generated body in
// generated/0x88be10.c does not compile on the host because RenderCommand and Mat4 are incomplete types here, so it
// stays excluded. Base and Mat4 constructors are called by address.

namespace {

void triangles_command_ctor(void *self) {
    unsigned char *base = static_cast<unsigned char *>(self);
    lift_fcall(0x77aed0UL, self);
    std::uint64_t vtable = lift_load(&PTR_vtable_00bc36d0, 0, 8);
    std::memset(base + 0x20, 0, 8);
    std::memset(base + 0x28, 0, 8);
    std::memset(base + 0x18, 0, 8);
    std::uint64_t disable = lift_load(&PTR_DISABLE_00bc48c0, 0, 8);
    std::uint64_t vtable_ptr = vtable + 0x10;
    std::memcpy(base, &vtable_ptr, sizeof vtable_ptr);
    std::memcpy(base + 0x30, reinterpret_cast<void *>(disable), 8);
    lift_fcall(0x7326acUL, static_cast<void *>(base + 0x50));
    std::uint32_t zero32 = 0;
    std::memcpy(base + 0x90, &zero32, sizeof zero32);
    std::memset(base + 0x40, 0, 8);
    std::memset(base + 0x48, 0, 8);
    std::uint32_t type = 7;
    std::memcpy(base + 0x8, &type, sizeof type);
    std::memset(base + 0x38, 0, 8);
}


}  // namespace

static lift_fn_register lift_reg_triangles_command_ctor(0x78be10UL, reinterpret_cast<void *>(&triangles_command_ctor));
