// Host entry for ~EventListenerCustom D0 at vaddr 0x74af38, reached through the Ref vtable from Ref::release.
// The generated body in generated/0x84af38.c is the deleting destructor (it calls lift_delete), but the
// generator did not register it at this vaddr.

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

static lift_fn_register lift_reg_event_listener_custom_dtor_d0(0x74af38UL,
                                                               reinterpret_cast<void *>(&cocos2d_EventListenerCustom_dtor));
