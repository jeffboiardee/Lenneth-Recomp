#include <cstdint>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of cocos2d::PolygonInfo::~PolygonInfo (ELF 0x72121c) and cocos2d::TrianglesCommand::~TrianglesCommand
// (ELF 0x78c114). The Vec3 elements of the PolygonInfo array and the Mat4 and RenderCommand bases are no-op
// destructors, so the element loop and base calls are omitted.

#define PTR_operator_delete_array_00bb1328 LIFT_DATA_AT(0xab1328)

namespace {

void delete_array(void *p) {
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_array_00bb1328), p);
}

void delete_single(void *p) {
    lift_icall(reinterpret_cast<void *>(&PTR_operator_delete_00bb3470), p);
}

}  // namespace

// cocos2d::PolygonInfo::~PolygonInfo(), ELF 0x72121c.
void cocos2d_PolygonInfo_dtor(void *self) {
    auto *base = static_cast<unsigned char *>(self);
    if (base[0x40] != 0) {
        auto *array = *reinterpret_cast<unsigned char **>(base + 0x28);
        if (array != nullptr) {
            delete_array(array - 8);
            *reinterpret_cast<void **>(base + 0x28) = nullptr;
        }
        void *buffer = *reinterpret_cast<void **>(base + 0x30);
        if (buffer != nullptr) {
            delete_array(buffer);
            *reinterpret_cast<void **>(base + 0x30) = nullptr;
        }
    }
    if ((base[0x10] & 1) != 0) {
        delete_single(*reinterpret_cast<void **>(base + 0x20));
    }
}

// cocos2d::TrianglesCommand::~TrianglesCommand(), ELF 0x78c114.
void cocos2d_TrianglesCommand_dtor(void *self) {
    *reinterpret_cast<std::uint64_t *>(self) = lift_load(&PTR_vtable_00bc36d0, 0, 8) + 0x10;
}

static lift_fn_register lift_reg_polygon_info_dtor(0x72121cUL, reinterpret_cast<void *>(&cocos2d_PolygonInfo_dtor));
static lift_fn_register lift_reg_triangles_command_dtor(0x78c114UL,
                                                        reinterpret_cast<void *>(&cocos2d_TrianglesCommand_dtor));
