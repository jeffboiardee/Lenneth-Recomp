// Hand port of cocos2d::Value::asString() from CRI's Cocos2d-x 3.13.1 fork (lifted body at
// analysis/reachable_decomp, address 0x859718). Value is laid out as a payload union at offset 0 and
// a 4-byte type tag at offset 8. The arm64 code loads INTEGER and UNSIGNED as 32-bit ints, DOUBLE as
// a double, and FLOAT as a float, so the decompiler's float casts on those branches are mistyped.

#include <cstdint>
#include <cstring>
#include <iomanip>
#include <new>
#include <sstream>
#include <string>

namespace {

enum ValueType : uint32_t {
    VALUE_BYTE = 1,
    VALUE_INTEGER = 2,
    VALUE_UNSIGNED = 3,
    VALUE_FLOAT = 4,
    VALUE_DOUBLE = 5,
    VALUE_BOOLEAN = 6,
    VALUE_STRING = 7,
};

}  // namespace

std::string lift_string_to_std(const void* blob);

std::string value_as_string(const unsigned char* self) {
    uint32_t type;
    std::memcpy(&type, self + 8, sizeof(type));

    switch (type) {
        case VALUE_BYTE:
            return std::string(1, static_cast<char>(self[0]));
        case VALUE_INTEGER: {
            int32_t v;
            std::memcpy(&v, self, sizeof(v));
            return std::to_string(v);
        }
        case VALUE_UNSIGNED: {
            uint32_t v;
            std::memcpy(&v, self, sizeof(v));
            return std::to_string(v);
        }
        case VALUE_FLOAT: {
            float v;
            std::memcpy(&v, self, sizeof(v));
            std::ostringstream os;
            os << std::fixed << std::setprecision(7) << v;
            return os.str();
        }
        case VALUE_DOUBLE: {
            double v;
            std::memcpy(&v, self, sizeof(v));
            std::ostringstream os;
            os << std::fixed << std::setprecision(16) << v;
            return os.str();
        }
        case VALUE_BOOLEAN:
            return self[0] != 0 ? "true" : "false";
        case VALUE_STRING: {
            const void* blob;
            std::memcpy(&blob, self, sizeof(blob));
            return lift_string_to_std(blob);
        }
        default:
            return std::string();
    }
}

void cocos2d_Value_asString(void* ret, const void* self) {
    new (ret) std::string(value_as_string(static_cast<const unsigned char*>(self)));
}
