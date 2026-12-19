#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::Value::Value(const char *) (Ghidra 0x8581b0). The generated body indexes a
// lift_string pointer with byte offsets (this_00 + 8, this_00 + 0x10), which scales by 24 and writes
// past the 24-byte allocation. Those offsets are byte offsets in the string object.

namespace {

void value_ctor_cstr_port(Value *self, char *text) {
    *reinterpret_cast<uint32_t *>(reinterpret_cast<unsigned char *>(self) + 8) = 7;
    lift_string *str = static_cast<lift_string *>(lift_new(0x18));
    std::memset(str, 0, 0x18);
    *reinterpret_cast<lift_string **>(self) = str;
    if (text != nullptr) {
        lift_string_assign(str, text, std::strlen(text));
    }
}

}  // namespace

static lift_fn_register lift_reg_value_ctor_cstr_port(0x7581b0UL,
                                                      reinterpret_cast<void *>(&value_ctor_cstr_port));
