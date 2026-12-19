#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand port of cocos2d::DisplayLinkDirector::mainLoop (Ghidra 0x83ee94). The lifter cannot express
// `this` as a class with byte-offset flags, so the Director fields are read at their offsets. The
// callees are the generated free functions for the same engine methods.

void cocos2d_Director_reset(Director *self);
void cocos2d_Director_restartDirector(Director *self);
void cocos2d_Director_drawScene(Director *self);
extern "C" PoolManager *cocos2d_PoolManager_getInstance(void);
void cocos2d_AutoreleasePool_clear(AutoreleasePool *self);
void cocos2d_Ref_release(Ref *self);

namespace {

// Offsets within the Director object, as used by the decompiled body.
constexpr unsigned long kEndPendingFlag = 0xc;
constexpr unsigned long kRestartPendingFlag = 0xd;
constexpr unsigned long kPaused = 0x1b8;
constexpr unsigned long kSchedulerSlot = 0xf0;

void main_loop(Director *director) {
    unsigned char *base = reinterpret_cast<unsigned char *>(director);

    if (base[kEndPendingFlag] != 0) {
        base[kEndPendingFlag] = 0;
        cocos2d_Director_reset(director);
        void *owned = *reinterpret_cast<void **>(base + kSchedulerSlot);
        if (owned != nullptr) {
            // Virtual slot 2 (offset 0x10) of the owned object is called with the object as `this`.
            unsigned long vtable = *reinterpret_cast<unsigned long *>(owned);
            lift_fcall(*reinterpret_cast<unsigned long *>(vtable + 0x10), owned);
            *reinterpret_cast<void **>(base + kSchedulerSlot) = nullptr;
        }
        cocos2d_Ref_release(reinterpret_cast<Ref *>(director));
        return;
    }

    if (base[kRestartPendingFlag] != 0) {
        base[kRestartPendingFlag] = 0;
        cocos2d_Director_restartDirector(director);
        return;
    }

    if (base[kPaused] == 0) {
        cocos2d_Director_drawScene(director);
        PoolManager *pool_manager = cocos2d_PoolManager_getInstance();
        AutoreleasePool *pool = reinterpret_cast<AutoreleasePool *>(cocos2d_PoolManager_getCurrentPool(pool_manager));
        cocos2d_AutoreleasePool_clear(pool);
    }
}

}  // namespace

static lift_fn_register lift_reg_display_link_main_loop(0x73ee94UL, reinterpret_cast<void *>(&main_loop));
