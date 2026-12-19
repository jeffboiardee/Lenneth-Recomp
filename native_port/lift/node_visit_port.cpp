#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand ports of cocos2d::Node::processParentFlags (Ghidra 0x800f34, vaddr 0x700f34) and cocos2d::Node::visit
// (Ghidra 0x801128, vaddr 0x701128). The child loop mirrors the decompile's control flow, including the negative
// z-order split around the node's own draw.

void *cocos2d_Camera_getVisitingCamera(void);
void cocos2d_Director_pushMatrix(struct Director *self, unsigned long type);
void cocos2d_Director_popMatrix(struct Director *self, unsigned long type);
void cocos2d_Director_loadMatrix(struct Director *self, unsigned long type, const Mat4 *m);

unsigned int cocos2d_Node_processParentFlags(void *self, const Mat4 *parent, unsigned int flags) {
    unsigned char *s = static_cast<unsigned char *>(self);
    if (s[0x4c] != 0 && (((flags >> 1) & 1) != 0 || s[0x4d] != 0)) {
        void *obj = *reinterpret_cast<void **>(s + 0x178);
        unsigned long objVt = *reinterpret_cast<unsigned long *>(obj);
        float *scale = reinterpret_cast<float *>(lift_icall(reinterpret_cast<void *>(objVt + 0x158), obj));
        *reinterpret_cast<float *>(s + 0x38) = *reinterpret_cast<float *>(s + 0x44) * scale[0];
        s[0x138] = 1;
        s[0xf4] = 1;
        s[0x149] = 1;
        *reinterpret_cast<float *>(s + 0x3c) = *reinterpret_cast<float *>(s + 0x48) * scale[1];
        s[0x4d] = 0;
    }

    void *cam = cocos2d_Camera_getVisitingCamera();
    bool camVisible = cam == nullptr ||
                      (*reinterpret_cast<unsigned short *>(s + 0x1fa) &
                       *reinterpret_cast<unsigned short *>(static_cast<unsigned char *>(cam) + 0x3f2)) != 0;
    if (camVisible) {
        flags = static_cast<unsigned int>(s[0x149]) | flags | (static_cast<unsigned int>(s[0x70]) << 1);
        if ((flags & 3) != 0) {
            unsigned long vt = *reinterpret_cast<unsigned long *>(self);
            Mat4 *nodeToParent = reinterpret_cast<Mat4 *>(lift_icall(reinterpret_cast<void *>(vt + 0x3d8), self));
            Mat4 tmp = *parent;
            cocos2d_Mat4_multiply(&tmp, nodeToParent);
            *reinterpret_cast<Mat4 *>(s + 0x74) = tmp;
        }
        s[0x149] = 0;
        s[0x70] = 0;
    }
    return flags;
}

void cocos2d_Node_visit(void *self, Renderer *renderer, const Mat4 *parent, unsigned int flags) {
    unsigned char *s = static_cast<unsigned char *>(self);
    if (s[0x1e1] == 0) {
        return;
    }
    unsigned int f = cocos2d_Node_processParentFlags(self, parent, flags);
    Director *d = *reinterpret_cast<Director **>(s + 0x180);
    const Mat4 *local = reinterpret_cast<const Mat4 *>(s + 0x74);
    cocos2d_Director_pushMatrix(d, 0);
    cocos2d_Director_loadMatrix(d, 0, local);

    void *cam = cocos2d_Camera_getVisitingCamera();
    bool visible = cam == nullptr ||
                   (*reinterpret_cast<unsigned short *>(s + 0x1fa) &
                    *reinterpret_cast<unsigned short *>(static_cast<unsigned char *>(cam) + 0x3f2)) != 0;
    unsigned long vt = *reinterpret_cast<unsigned long *>(self);

    void **begin = *reinterpret_cast<void ***>(s + 0x160);
    void **end = *reinterpret_cast<void ***>(s + 0x168);
    if (begin == end) {
        if (visible) {
            lift_icall(reinterpret_cast<void *>(vt + 0x338), self, renderer, local, f);
        }
    } else {
        lift_icall(reinterpret_cast<void *>(vt + 0x2a0), self);
        begin = *reinterpret_cast<void ***>(s + 0x160);
        end = *reinterpret_cast<void ***>(s + 0x168);

        long bytes = static_cast<long>(reinterpret_cast<unsigned long>(end) - reinterpret_cast<unsigned long>(begin));
        unsigned long idx = 0;
        void *c = bytes < 1 ? nullptr : begin[0];
        if (c != nullptr) {
            idx = 1;
            for (;;) {
                if (static_cast<int>(*reinterpret_cast<long *>(static_cast<unsigned char *>(c) + 0x158)) >= 0) {
                    idx -= 1;
                    break;
                }
                unsigned long cvt = *reinterpret_cast<unsigned long *>(c);
                lift_icall(reinterpret_cast<void *>(cvt + 0x348), c, renderer, local, f);
                begin = *reinterpret_cast<void ***>(s + 0x160);
                end = *reinterpret_cast<void ***>(s + 0x168);
                if ((static_cast<unsigned long>(reinterpret_cast<unsigned long>(end) -
                                                reinterpret_cast<unsigned long>(begin)) >> 3) <= idx) {
                    break;
                }
                c = begin[idx];
                idx += 1;
                if (c == nullptr) {
                    idx -= 1;
                    break;
                }
            }
        }

        if (visible) {
            lift_icall(reinterpret_cast<void *>(vt + 0x338), self, renderer, local, f);
            begin = *reinterpret_cast<void ***>(s + 0x160);
            end = *reinterpret_cast<void ***>(s + 0x168);
        }
        void **p = begin + idx;
        if (p != end) {
            do {
                void **next = p + 1;
                void *child = *p;
                unsigned long cvt = *reinterpret_cast<unsigned long *>(child);
                lift_icall(reinterpret_cast<void *>(cvt + 0x348), child, renderer, local, f);
                p = next;
            } while (p != *reinterpret_cast<void ***>(s + 0x168));
        }
    }
    cocos2d_Director_popMatrix(d, 0);
}

// Base cocos2d::Node::draw(Renderer*, const Mat4&, unsigned) is an empty virtual (a bare ret at vaddr 0x700eec);
// subclasses override it.
void cocos2d_Node_draw(void *self, Renderer *renderer, const Mat4 *parent, unsigned int flags) {
    (void)self;
    (void)renderer;
    (void)parent;
    (void)flags;
}

static lift_fn_register lift_reg_node_process_parent_flags(0x700f34UL,
                                                           reinterpret_cast<void *>(&cocos2d_Node_processParentFlags));
static lift_fn_register lift_reg_node_visit(0x701128UL, reinterpret_cast<void *>(static_cast<void (*)(void *, Renderer *, const Mat4 *, unsigned int)>(&cocos2d_Node_visit)));
static lift_fn_register lift_reg_node_draw(0x700eecUL, reinterpret_cast<void *>(&cocos2d_Node_draw));
