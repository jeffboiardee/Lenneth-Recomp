#include "native_port/lift/fn_table.h"

// Body lifted from 0x85c488 (generated/0x85c488.c). Its C++ name is mangled, so it is declared here.
int cocos2d_ZipUtils_inflateMemoryWithHint(unsigned char *in, long inLen, unsigned char **out, long *outLen, long hint);

// The lifted caller (0x85c620) reaches this C name. The import slot 0xab6d70 is never bound.
extern "C" long inflateMemoryWithHint(unsigned char *in, long inLen, unsigned char **out, long *outLen, long hint) {
    return cocos2d_ZipUtils_inflateMemoryWithHint(in, inLen, out, outLen, hint);
}
