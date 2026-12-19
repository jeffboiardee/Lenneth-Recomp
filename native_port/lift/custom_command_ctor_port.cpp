#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::CustomCommand::CustomCommand() (ELF 0x76a028). Runs the RenderCommand base constructor, then
// sets the CustomCommand vtable (base slot + 0x10), the command type at +0x8, and zeroes the callback slot at +0x40.

#define PTR_vtable_00bc4550 LIFT_DATA_AT(0xac4550)

namespace {

void custom_command_ctor(void *self) {
    lift_fcall(0x77aed0UL, self);
    unsigned char *base = static_cast<unsigned char *>(self);
    std::uint64_t vtable = lift_load(&PTR_vtable_00bc4550, 0, 8) + 0x10;
    std::memset(base + 0x40, 0, 8);
    std::uint32_t type = 2;
    std::memcpy(base + 0x8, &type, sizeof type);
    std::memcpy(base, &vtable, sizeof vtable);
}

}  // namespace

static lift_fn_register lift_reg_custom_command_ctor(0x76a028UL, reinterpret_cast<void *>(&custom_command_ctor));
