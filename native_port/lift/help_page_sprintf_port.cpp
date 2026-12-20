// FUN_0043a244 (ELF 0x33a244): the CMenuOptionInnerHelp constructor's private copy of the bionic sprintf wrapper,
// __vsprintf_chk(dst, 0, 200, fmt, va_list). It builds the Options > Tips page image names ("cg/help/<topic>_<page>").
// The generated body rebuilds an AAPCS64 va_list from the raw register area, which is not the host's va_list.
// Callers are instruction translations that pass the integer registers x0-x7 as 64-bit values; no format it is given
// takes a floating-point argument.
#include <cstdio>
#include "native_port/lift/engine_stubs.h"

static void help_page_sprintf(char *dst, unsigned long /*flags*/, const char *fmt, unsigned long a3, unsigned long a4,
                              unsigned long a5, unsigned long a6, unsigned long a7) {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wformat-nonliteral"
  std::snprintf(dst, 200, fmt, a3, a4, a5, a6, a7);
#pragma clang diagnostic pop
}

static lift_fn_register lift_reg_help_page_sprintf(0x33a244UL, (void *)&help_page_sprintf);
