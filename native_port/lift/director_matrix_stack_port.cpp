#include <cstddef>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/mat4_deque.h"

// Hand port of cocos2d::Director::initMatrixStack (Ghidra 0x83c354, vaddr 0x73c354). The generated body is excluded
// because it calls libc++ std::deque members that do not link on the host. The three matrix stacks sit at
// Director+0x10, +0x40 and +0x70.
void cocos2d_Director_initMatrixStack(struct Director *self) {
    unsigned char *obj = reinterpret_cast<unsigned char *>(self);
    const std::size_t stacks[3] = {0x10, 0x40, 0x70};

    for (std::size_t off : stacks) {
        lift_mat4_deque::clear(reinterpret_cast<lift_mat4_deque::DequeMat4 *>(obj + off));
    }
    for (std::size_t off : stacks) {
        lift_mat4_deque::pushBack(reinterpret_cast<lift_mat4_deque::DequeMat4 *>(obj + off),
                                  lift_mat4_deque::identity());
    }
}

static lift_fn_register lift_reg_director_init_matrix_stack(0x73c354UL,
                                                            reinterpret_cast<void *>(&cocos2d_Director_initMatrixStack));

namespace {

lift_mat4_deque::DequeMat4 *matrixStack(struct Director *self, unsigned long type) {
    return reinterpret_cast<lift_mat4_deque::DequeMat4 *>(reinterpret_cast<unsigned char *>(self) + 0x10 + 0x30 * type);
}

}  // namespace

// Hand port of Director::pushMatrix (Ghidra 0x83ce80, vaddr 0x73ce80). Copies the back element to a new back slot.
void cocos2d_Director_pushMatrix(struct Director *self, unsigned long type) {
    if (type > 2) {
        return;
    }
    lift_mat4_deque::DequeMat4 *stack = matrixStack(self, type);
    if (stack->size == 0) {
        lift_mat4_deque::pushBack(stack, lift_mat4_deque::identity());
        return;
    }
    unsigned long g = stack->start + stack->size - 1;
    const unsigned char *back = static_cast<unsigned char *>(stack->mapBegin[g / lift_mat4_deque::kBlockElems]) +
                                (g % lift_mat4_deque::kBlockElems) * lift_mat4_deque::kMatBytes;
    lift_mat4_deque::pushBack(stack, reinterpret_cast<const float *>(back));
}

static lift_fn_register lift_reg_director_push_matrix(0x73ce80UL,
                                                      reinterpret_cast<void *>(&cocos2d_Director_pushMatrix));

// Hand port of Director::popMatrix (Ghidra 0x83d274, vaddr 0x73d274).
void cocos2d_Director_popMatrix(struct Director *self, unsigned long type) {
    if (type > 2) {
        return;
    }
    lift_mat4_deque::DequeMat4 *stack = matrixStack(self, type);
    if (stack->size == 0) {
        return;
    }
    lift_mat4_deque::popBack(stack);
}

static lift_fn_register lift_reg_director_pop_matrix(0x73d274UL,
                                                     reinterpret_cast<void *>(&cocos2d_Director_popMatrix));

// Hand port of Director::loadMatrix (Ghidra 0x83d658, vaddr 0x73d658). Overwrites the back element.
void cocos2d_Director_loadMatrix(struct Director *self, unsigned long type, const Mat4 *m) {
    if (type > 2) {
        return;
    }
    lift_mat4_deque::DequeMat4 *stack = matrixStack(self, type);
    const float *src = reinterpret_cast<const float *>(m);
    if (stack->size == 0) {
        lift_mat4_deque::pushBack(stack, src);
    } else {
        lift_mat4_deque::overwriteBack(stack, src);
    }
}

static lift_fn_register lift_reg_director_load_matrix(0x73d658UL,
                                                      reinterpret_cast<void *>(&cocos2d_Director_loadMatrix));

// Hand port of Director::getMatrix (Ghidra 0x83d740, vaddr 0x73d740). Returns the back element of the stack. The
// generated thunk at 0x2d7ec0 drops the Director and type arguments, so callers in this port use this function.
Mat4 *cocos2d_Director_getMatrixOf(struct Director *self, unsigned long type) {
    lift_mat4_deque::DequeMat4 *stack = matrixStack(self, type > 2 ? 0 : type);
    unsigned long g = stack->start + stack->size - 1;
    return reinterpret_cast<Mat4 *>(static_cast<unsigned char *>(stack->mapBegin[g / lift_mat4_deque::kBlockElems]) +
                                    (g % lift_mat4_deque::kBlockElems) * lift_mat4_deque::kMatBytes);
}

static lift_fn_register lift_reg_director_get_matrix(0x73d740UL,
                                                     reinterpret_cast<void *>(static_cast<Mat4 *(*)(struct Director *, unsigned long)>(
                                                         &cocos2d_Director_getMatrixOf)));
