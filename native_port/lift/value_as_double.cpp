// Hand port of cocos2d::Value::asDouble() const (generated 0x859594). The type tag at +8 selects the
// value, and string values go through the utils::atof rule from 0x864dd8.

#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

lift_vreg double_lane(double d) {
    lift_vreg v = {};
    std::memcpy(v.bytes, &d, sizeof d);
    return v;
}

// Copies at most 0x100 bytes, cuts the text 8 bytes past the first '.' when that dot is within the first 0xf8
// bytes, then parses with atof.
double utils_atof(const char *s) {
    if (!s) {
        return 0.0;
    }
    char buf[0x100];
    std::strncpy(buf, s, sizeof buf);
    buf[0xff] = 0;
    char *dot = std::strchr(buf, '.');
    if (dot && dot - buf < 0xf8) {
        dot[8] = 0;
    }
    return std::atof(buf);
}

}  // namespace

lift_vreg cocos2d_Value_asDouble(Value *self) {
    unsigned char *base = reinterpret_cast<unsigned char *>(self);
    int type = *reinterpret_cast<int *>(base + 8);
    switch (type) {
    case 1:
        return double_lane((double)*base);
    case 2:
        return double_lane((double)*reinterpret_cast<int *>(base));
    case 3:
        return double_lane((double)*reinterpret_cast<unsigned int *>(base));
    case 4:
        return double_lane((double)*reinterpret_cast<float *>(base));
    case 5:
        return double_lane(*reinterpret_cast<double *>(base));
    case 6:
        return double_lane(*base != 0 ? 1.0 : 0.0);
    case 7:
        break;
    default:
        return ZEXT816(0);
    }
    // The string object is behind the pointer at +0. Bit 0 of its first byte marks the long form.
    unsigned char *str = *reinterpret_cast<unsigned char **>(base);
    if ((*str & 1) == 0) {
        return double_lane(utils_atof(reinterpret_cast<const char *>(str + 1)));
    }
    return double_lane(utils_atof(*reinterpret_cast<const char *const *>(str + 0x10)));
}
