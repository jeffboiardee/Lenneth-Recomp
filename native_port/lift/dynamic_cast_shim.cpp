// __dynamic_cast for lifted engine bodies (Sprite::addChild / removeAllChildrenWithCleanup downcast children to
// Sprite when a batch node is set). The guest's RTTI lives in the data image: a type_info is {vptr, name, ...};
// __si_class_type_info keeps its single base at +0x10, __vmi_class_type_info keeps {flags, base_count} there and
// the base array at +0x18. The type_info vptrs are libc++abi imports the image cannot resolve, so the two layouts
// are told apart by whether the word at +0x10 is a pointer into the image.
#include <cstdint>
#include <cstring>

#include "native_port/lift/data_image.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

template <class T>
T read(const void *base, long off) {
    T v;
    std::memcpy(&v, static_cast<const unsigned char *>(base) + off, sizeof v);
    return v;
}

// The image spans LIFT_DATA_IMAGE_LO to the end of .bss (0xd6xxxx); 16 MiB bounds the whole range.
bool in_image(const void *p) {
    auto a = reinterpret_cast<std::uintptr_t>(p);
    auto base = reinterpret_cast<std::uintptr_t>(lift_data_base);
    return a >= base && a < base + 0x1000000;
}

const char *type_name(const void *ti) {
    const char *n = read<const char *>(ti, 8);
    return in_image(n) ? n : "";
}

bool derives_from(const void *ti, const void *target, int depth) {
    if (ti == nullptr || depth > 16) return false;
    if (ti == target || std::strcmp(type_name(ti), type_name(target)) == 0) return true;
    const void *word = read<const void *>(ti, 0x10);
    if (in_image(word)) {
        return derives_from(word, target, depth + 1);
    }
    auto count = static_cast<unsigned>(read<std::uint64_t>(ti, 0x10) >> 32);
    if (count > 16) return false;
    for (unsigned i = 0; i < count; ++i) {
        if (derives_from(read<const void *>(ti, 0x18 + i * 16), target, depth + 1)) return true;
    }
    return false;
}

}  // namespace

void *lift_dynamic_cast_impl(const void *object, const void *dst_type) {
    if (object == nullptr) return nullptr;
    const void *vtable = read<const void *>(object, 0);
    const void *dynamic_type = read<const void *>(vtable, -8);
    return derives_from(dynamic_type, dst_type, 0) ? const_cast<void *>(object) : nullptr;
}
