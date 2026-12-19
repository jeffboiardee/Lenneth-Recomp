#include <cstring>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Director::setOpenGLView (Ghidra 0x83d490, vaddr 0x73d490). The generator skips this body
// because its header comment names cocos2d::. The thunk at 0x3ba780 dispatches through a slot that resolves to this
// address. Engine calls that take named parameters go through lift_icall on their PTR_ slots, since the (...)
// declarations would pass arguments on the stack under the Apple arm64 variadic ABI.
static void director_set_opengl_view_port(Director *self, GLView *glView) {
    unsigned char *obj = reinterpret_cast<unsigned char *>(self);
    GLView **viewSlot = reinterpret_cast<GLView **>(obj + 0xf0);
    if (*viewSlot == glView) {
        return;
    }
    long config = cocos2d_Configuration_getInstance();
    lift_icall(&PTR_gatherGPUInfo_00bb4cc8, reinterpret_cast<void *>(config));
    if (*viewSlot != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(*viewSlot));
    }
    *viewSlot = glView;
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(glView));

    unsigned char *view = reinterpret_cast<unsigned char *>(glView);
    long vtable = *reinterpret_cast<long *>(view);
    long sizePtr = lift_icall(reinterpret_cast<void *>(vtable + 0xb0), view);
    std::memcpy(obj + 0x180, reinterpret_cast<void *>(sizePtr), 8);
    obj[0x1a8] = 1;

    Renderer *renderer = *reinterpret_cast<Renderer **>(obj + 0x198);
    if (*viewSlot != nullptr) {
        cocos2d_GL_blendFunc(1, 0x303);
        cocos2d_Renderer_setDepthTest(renderer, false);
        lift_icall(&PTR_setProjection_00baf398, self, *reinterpret_cast<int *>(obj + 0x17c));
    }
    cocos2d_Renderer_initGLView(renderer);

    EventDispatcher *dispatcher = *reinterpret_cast<EventDispatcher **>(obj + 0xb0);
    if (dispatcher != nullptr) {
        cocos2d_EventDispatcher_setEnabled(dispatcher, true);
    }

    long fbo = lift_icall(&PTR_getOrCreateDefaultFBO_00bb72a8, *viewSlot);
    *reinterpret_cast<long *>(obj + 0x1a0) = fbo;
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(fbo));
}

// Direct callers in the generated code reference the C symbol rather than the fn_table slot.
extern "C" void cocos2d_Director_setOpenGLView(Director *self, GLView *glView) {
    director_set_opengl_view_port(self, glView);
}

static lift_fn_register lift_reg_director_set_opengl_view(0x73d490UL,
                                                          reinterpret_cast<void *>(&director_set_opengl_view_port));
