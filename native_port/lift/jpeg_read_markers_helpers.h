// Typed prototypes for the generated libjpeg read_markers helpers. Each one is defined in its
// generated file under native_port/lift/generated/ (0x986284.c, 0x986a94.c, 0x986bac.c, 0x986d58.c).
// Only the read_markers dispatch shell includes this header. The generated 0x98755c.c declares
// these as variadic, which mangles to a different symbol, so it must not be compiled alongside.
#pragma once

#include "ghidra_shim.h"

// SOF handler. The three flags select the baseline, extended, progressive, and arithmetic variants.
undefined8 FUN_00986284(long* cinfo, undefined4 f1, undefined4 f2, undefined4 f3);
// Next-marker fetch, used when unread_marker is 0.
undefined8 FUN_00986bac(long* cinfo);
// DNL handler.
undefined8 FUN_00986a94(long* cinfo);
// DHT handler.
void FUN_00986d58(long* cinfo);
