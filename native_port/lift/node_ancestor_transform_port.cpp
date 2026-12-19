#include "native_port/lift/engine_stubs.h"

namespace {

unsigned long slotOf(void *obj, unsigned long off) {
    unsigned long vt = *reinterpret_cast<unsigned long *>(obj);
    return *reinterpret_cast<unsigned long *>(vt + off);
}

}  // namespace

// Hand port of cocos2d::Node::getNodeToParentTransform(Node *ancestor) const (vaddr 0x701b08). Walks _parent (+0x178) up to `ancestor`, left-multiplying each parent's transform. Virtual slots: +0x3d8 returns const Mat4&, +0x250 returns the parent.
static Mat4 cocos2d_Node_getNodeToAncestorTransform(void *self, void *ancestor) {
    using MatRefFn = Mat4 *(*)(void *);
    using ParentFn = void *(*)(void *);

    Mat4 ret = *reinterpret_cast<MatRefFn>(lift_resolve(slotOf(self, 0x3d8)))(self);
    void *p = *reinterpret_cast<void **>(static_cast<unsigned char *>(self) + 0x178);
    while (p && p != ancestor) {
        Mat4 step = *reinterpret_cast<MatRefFn>(lift_resolve(slotOf(p, 0x3d8)))(p);
        cocos2d_Mat4_multiply(&step, &ret);
        ret = step;
        p = reinterpret_cast<ParentFn>(lift_resolve(slotOf(p, 0x250)))(p);
    }
    return ret;
}

static lift_fn_register lift_reg_node_get_node_to_ancestor(0x701b08UL, reinterpret_cast<void *>(&cocos2d_Node_getNodeToAncestorTransform));
