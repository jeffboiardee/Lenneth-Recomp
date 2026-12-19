#include <cstdint>
#include <cstring>
#include <new>

#include "native_port/lift/data_image.h"
#include "native_port/lift/fn_table.h"

// The data image keeps every unbound import slot at the same file value (0x2b4630, the PLT header),
// so calls through those slots would all land on one shim. These four C++ deallocation slots are
// rewritten to their own host shims when the image loads. Keys are above 4 GiB and never collide with
// original vaddrs. The slot for _ZnamRKSt9nothrow_t (0xabcd98) already resolves through 0x2b4630.
namespace {

void host_operator_delete(void *p) { ::operator delete(p); }
void host_operator_delete_array(void *p) { ::operator delete[](p); }
void host_operator_delete_nothrow(void *p, std::nothrow_t *) { ::operator delete(p, std::nothrow); }
void host_operator_delete_array_nothrow(void *p, std::nothrow_t *) { ::operator delete[](p, std::nothrow); }

constexpr unsigned long kDeleteKey = 0x100000001UL;
constexpr unsigned long kDeleteArrayKey = 0x100000002UL;
constexpr unsigned long kDeleteNothrowKey = 0x100000003UL;
constexpr unsigned long kDeleteArrayNothrowKey = 0x100000004UL;

static lift_fn_register reg_delete(kDeleteKey, reinterpret_cast<void *>(&host_operator_delete));
static lift_fn_register reg_delete_array(kDeleteArrayKey, reinterpret_cast<void *>(&host_operator_delete_array));
static lift_fn_register reg_delete_nothrow(kDeleteNothrowKey,
                                           reinterpret_cast<void *>(&host_operator_delete_nothrow));
static lift_fn_register reg_delete_array_nothrow(kDeleteArrayNothrowKey,
                                                 reinterpret_cast<void *>(&host_operator_delete_array_nothrow));

void write_slot(unsigned long slot_vaddr, unsigned long target_key) {
    std::memcpy(lift_data_base + (slot_vaddr - LIFT_DATA_IMAGE_LO), &target_key, 8);
}

}  // namespace

void lift_fixup_cxx_import_slots() {
    write_slot(0xab1328UL, kDeleteArrayKey);          // _ZdaPv
    write_slot(0xab3470UL, kDeleteKey);               // _ZdlPv
    write_slot(0xab4a30UL, kDeleteNothrowKey);        // _ZdlPvRKSt9nothrow_t
    write_slot(0xabc2a8UL, kDeleteArrayNothrowKey);   // _ZdaPvRKSt9nothrow_t
}
