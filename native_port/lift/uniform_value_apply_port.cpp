#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::UniformValue::apply() (ELF 0x772168, Ghidra 0x872168). The generated body is excluded.
// UniformValue is stored inline in the GLProgramState location map node at +0x18: slot pointer +0x00, GLProgram* +0x08,
// kind +0x10 (0 scalar, 1 array, 2 vtable callback), payload +0x18, count +0x20.
namespace {

template <class T>
T field(const unsigned char *base, std::size_t offset) {
    T value;
    std::memcpy(&value, base + offset, sizeof value);
    return value;
}

void uniform_value_apply(unsigned char *self) {
    int kind = field<int>(self, 0x10);
    if (kind == 2) {
        std::uint64_t lo = field<std::uint64_t>(self, 0x00);
        std::uint64_t hi = field<std::uint64_t>(self, 0x08);
        auto *object = field<unsigned char *>(field<unsigned char *>(self, 0x18), 0x20);
        if (object == nullptr) {
            std::abort();
        }
        auto vtable = reinterpret_cast<std::uintptr_t>(*reinterpret_cast<void **>(object));
        lift_icall(reinterpret_cast<void *>(vtable + 0x30), object, &hi, &lo);
        return;
    }

    auto *slot = field<unsigned char *>(self, 0x00);
    int location = field<int>(slot, 0x00);
    int type = field<int>(slot, 0x08);
    auto *program = reinterpret_cast<GLProgram *>(field<void *>(self, 0x08));
    auto *payload = self + 0x18;

    if (kind == 1) {
        auto *values = field<float *>(self, 0x18);
        auto count = field<std::uint32_t>(self, 0x20);
        switch (type) {
        case 0x1406:
            cocos2d_GLProgram_setUniformLocationWith1fv(program, location, values, count);
            break;
        case 0x8b50:
            cocos2d_GLProgram_setUniformLocationWith2fv(program, location, values, count);
            break;
        case 0x8b51:
            cocos2d_GLProgram_setUniformLocationWith3fv(program, location, values, count);
            break;
        case 0x8b52:
            cocos2d_GLProgram_setUniformLocationWith4fv(program, location, values, count);
            break;
        default:
            break;
        }
        return;
    }

    switch (type) {
    case 0x8b50:
        cocos2d_GLProgram_setUniformLocationWith2f(program, location, field<float>(self, 0x18), field<float>(self, 0x1c));
        break;
    case 0x8b51:
        cocos2d_GLProgram_setUniformLocationWith3f(program, location, field<float>(self, 0x18), field<float>(self, 0x1c),
                                                   field<float>(self, 0x20));
        break;
    case 0x8b52:
        cocos2d_GLProgram_setUniformLocationWith4f(program, location, field<float>(self, 0x18), field<float>(self, 0x1c),
                                                   field<float>(self, 0x20), field<float>(self, 0x24));
        break;
    case 0x8b5c:
        cocos2d_GLProgram_setUniformLocationWithMatrix4fv(program, location, reinterpret_cast<float *>(payload), 1);
        break;
    case 0x8b5e:
        cocos2d_GLProgram_setUniformLocationWith1i(program, location, field<int>(self, 0x1c));
        cocos2d_GL_bindTexture2DN(field<std::uint32_t>(self, 0x1c), field<std::uint32_t>(self, 0x18));
        break;
    case 0x8b60:
        cocos2d_GLProgram_setUniformLocationWith1i(program, location, field<int>(self, 0x1c));
        cocos2d_GL_bindTextureN(field<std::uint32_t>(self, 0x1c), field<std::uint32_t>(self, 0x18), 0x8513);
        break;
    case 0x1404:
        cocos2d_GLProgram_setUniformLocationWith1i(program, location, field<int>(self, 0x18));
        break;
    case 0x1406:
        cocos2d_GLProgram_setUniformLocationWith1f(program, location, field<float>(self, 0x18));
        break;
    default:
        break;
    }
}

}  // namespace

static lift_fn_register lift_reg_uniform_value_apply(0x772168UL, reinterpret_cast<void *>(&uniform_value_apply));
