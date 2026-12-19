#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Node::setAdditionalTransform(const Mat4*) (Ghidra 0x80236c, vaddr 0x70236c). The record at
// Node+0x140 is an 0x88-byte block whose Mat4 starts at offset 8. The record is allocated once and reused.
void cocos2d_Node_setAdditionalTransform_ptr(void *self, const Mat4 *param) {
    unsigned char *obj = static_cast<unsigned char *>(self);
    unsigned char *mat = *reinterpret_cast<unsigned char **>(obj + 0x140);
    if (!mat) {
        unsigned char *p = static_cast<unsigned char *>(::operator new(0x88));
        *reinterpret_cast<unsigned long *>(p) = 2;
        mat = p + 8;
        std::memcpy(p + 0x48, obj + 0xb4, sizeof(Mat4));
        *reinterpret_cast<unsigned char **>(obj + 0x140) = mat;
    }
    std::memcpy(mat, param, sizeof(Mat4));
    obj[0x138] = 1;
    *reinterpret_cast<unsigned short *>(obj + 0x148) = 0x101;
}

static lift_fn_register lift_reg_node_set_additional_transform(
    0x70236cUL, reinterpret_cast<void *>(&cocos2d_Node_setAdditionalTransform_ptr));
