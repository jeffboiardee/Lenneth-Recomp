#include <cstddef>
#include <cstdint>
#include <cstring>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Partial port of CVPDataBase::CVPDataBase() (ELF 0x3215d8). The constant stores and the two array allocations follow
// the disassembly. TEMPORARY: the std::string constructed at +0x9e0 is skipped because its literal is not recovered.
// The object is zero-filled first, so fields the original leaves uninitialized read as zero here.

namespace {

constexpr std::size_t kCVPDataBaseBytes = 0xa68;
constexpr unsigned long kInitBattleInfo = 0x3217c8UL;

void cvp_data_base_ctor(void *self) {
    unsigned char *obj = static_cast<unsigned char *>(self);
    std::memset(obj, 0, kCVPDataBaseBytes);

    // Rodata at 0x8dcbe0 and 0x8dcbf0. Lane 7 (+0x1c) is the count that drives the label alpha step.
    const std::uint32_t head[8] = {0x0, 0x32, 0x32, 0x32, 0x0, 0x1, 0x0, 0x2};
    std::memcpy(obj, head, sizeof(head));
    // Rodata at 0x8dcc00.
    const std::uint32_t tail[4] = {0x0, 0x0, 0xffffffffu, 0x0};
    std::memcpy(obj + 0x5c, tail, sizeof(tail));

    const std::uint64_t one = 1;
    std::memcpy(obj + 0x870, &one, sizeof(one));
    const float unit = 1.0f;
    std::memcpy(obj + 0x87c, &unit, sizeof(unit));
    const std::uint64_t negHigh = 0xffffffff00000000ull;
    std::memcpy(obj + 0x9c8, &negHigh, sizeof(negHigh));
    obj[0xa1e] = 1;

    lift_fcall(kInitBattleInfo, obj);

    *reinterpret_cast<void **>(obj + 0x9b8) = ::operator new[](1540);
    *reinterpret_cast<void **>(obj + 0x9c0) = ::operator new[](63420);
}

lift_fn_register lift_reg_cvp_data_base_ctor(0x3215d8UL, reinterpret_cast<void *>(&cvp_data_base_ctor));

}  // namespace
