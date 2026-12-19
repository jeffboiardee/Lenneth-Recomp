#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/fn_table.h"

// Hand ports of cocos2d::Configuration::supports{NPOT,PVRTC,ETC,S3TC,ATITC,BGRA8888}() const. The generated bodies
// (generated/0x839000.c .. 0x839028.c) index the object as a Configuration array and return the whole struct, so they
// are excluded in CMakeLists.txt. The flags are byte offsets, the same ones configuration_gpu_info.cpp writes.
namespace {

template <unsigned long Offset>
unsigned long configuration_flag(const unsigned char *self) {
    return self[Offset];
}

}  // namespace

static lift_fn_register lift_reg_supports_npot(0x739000UL, reinterpret_cast<void *>(&configuration_flag<0x18>));
static lift_fn_register lift_reg_supports_pvrtc(0x739008UL, reinterpret_cast<void *>(&configuration_flag<0x14>));
static lift_fn_register lift_reg_supports_etc(0x739010UL, reinterpret_cast<void *>(&configuration_flag<0x15>));
static lift_fn_register lift_reg_supports_s3tc(0x739018UL, reinterpret_cast<void *>(&configuration_flag<0x16>));
static lift_fn_register lift_reg_supports_atitc(0x739020UL, reinterpret_cast<void *>(&configuration_flag<0x17>));
static lift_fn_register lift_reg_supports_bgra8888(0x739028UL, reinterpret_cast<void *>(&configuration_flag<0x19>));
