#include <cstdint>

#include "native_port/lift/fn_table.h"

// Hand port of Utf8Helper::getUtf8Ch(char const**) (ELF 0x3f9090). Advances *p past one code point. A NUL byte
// after a lead byte stops decoding at that byte, and the returned value is the raw lead byte, as in the original.

namespace {

uint32_t utf8_get_ch(const char **p) {
    const uint8_t *s = reinterpret_cast<const uint8_t *>(*p);
    const uint8_t *next = s + 1;
    uint32_t cp = s[0];

    if (static_cast<int8_t>(s[0]) >= 0) {
        if (cp != 0) {
            next = s + 1;
        } else {
            next = s;
        }
    } else if (s[1] != 0) {
        next = s + 2;
        const uint32_t c1 = s[1] & 0x3f;
        if (cp < 0xe0) {
            cp = c1 | (cp & 0x1f) << 6;
        } else if (s[2] != 0) {
            next = s + 3;
            const uint32_t c2 = s[2] & 0x3f;
            if (cp < 0xf0) {
                cp = (cp & 0xf) << 12 | c1 << 6 | c2;
            } else if (s[3] != 0) {
                next = s + 4;
                const uint32_t c3 = s[3] & 0x3f;
                if (cp < 0xf8) {
                    cp = (cp & 0x7) << 18 | c1 << 12 | c2 << 6 | c3;
                } else if (s[4] != 0) {
                    next = s + 5;
                    const uint32_t c4 = s[4] & 0x3f;
                    if (cp < 0xfc) {
                        cp = (cp & 0x3) << 24 | c1 << 18 | c2 << 12 | c3 << 6 | c4;
                    } else if (s[5] != 0) {
                        next = s + 6;
                        cp = (cp & 0x1) << 30 | c1 << 24 | c2 << 18 | c3 << 12 | c4 << 6 | (s[5] & 0x3f);
                    }
                }
            }
        }
    }

    *p = reinterpret_cast<const char *>(next);
    return cp;
}

}  // namespace

static lift_fn_register lift_reg_utf8_get_ch(0x3f9090UL, reinterpret_cast<void *>(&utf8_get_ch));
