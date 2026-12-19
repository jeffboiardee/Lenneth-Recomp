// Hand port of cocos2d::StringUtils::format(char const *, ...) (ELF 0x760604).
//
// The original returns a std::string through the sret register and is variadic. Ghidra prints the hidden result
// slot as the second argument ("format(fmt, local_60, args...)"), so the lifted callers are matched with that
// parameter order and the result blob is built directly in their stack slot. The variadic arguments stay variadic
// so caller and callee agree on the Apple arm64 stack convention.
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>

#include "native_port/lift/ghidra_shim.h"

void cocos2d_StringUtils_format(const char *fmt, void *out, ...) {
    va_list ap;
    va_start(ap, out);
    va_list ap2;
    va_copy(ap2, ap);
    int n = vsnprintf(nullptr, 0, fmt, ap);
    va_end(ap);
    std::string s;
    if (n > 0) {
        s.resize(static_cast<size_t>(n));
        vsnprintf(&s[0], static_cast<size_t>(n) + 1, fmt, ap2);
    }
    va_end(ap2);
    lift_string *blob = static_cast<lift_string *>(out);
    std::memset(blob->lift_bytes, 0, sizeof blob->lift_bytes);
    lift_string_assign(blob, s.data(), s.size());
}
