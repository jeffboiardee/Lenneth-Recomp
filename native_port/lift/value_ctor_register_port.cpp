#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// The generator registers only the first overload of cocos2d::Value::Value (0x858140). The int and bool overloads
// are reached through data-image slots (e.g. PTR_Value_00bbc3f0 for the int one), so they need their vaddrs
// registered here.
void cocos2d_Value_Value__0x85819c(Value *self, bool param_1);

static lift_fn_register lift_reg_value_ctor_int(
    0x75815cUL, reinterpret_cast<void *>(static_cast<void (*)(Value *, int)>(&cocos2d_Value_Value)));
static lift_fn_register lift_reg_value_ctor_bool(0x75819cUL,
                                                 reinterpret_cast<void *>(&cocos2d_Value_Value__0x85819c));
