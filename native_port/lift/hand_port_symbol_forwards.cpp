#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Lifted code calls these functions by C++ name. Their generated bodies are excluded in CMakeLists.txt because a hand
// port registers the same vaddr. Each definition here forwards through the function table, so a call by name runs the
// same hand port that indirect calls reach.
namespace {

template <typename Fn>
auto body(unsigned long vaddr) {
    return reinterpret_cast<Fn>(lift_resolve(vaddr));
}

}  // namespace

void cocos2d_EventDispatcher_addEventListenerWithFixedPriority(EventDispatcher *self, EventListener *listener,
                                                               int priority) {
    body<void (*)(EventDispatcher *, EventListener *, int)>(0x742834UL)(self, listener, priority);
}

void cocos2d_GLProgramState_apply(GLProgramState *self, Mat4 *modelView) {
    body<void (*)(GLProgramState *, Mat4 *)>(0x773a44UL)(self, modelView);
}

void cocos2d_GLProgram_setUniformsForBuiltins(GLProgram *self, Mat4 *modelView) {
    body<void (*)(GLProgram *, Mat4 *)>(0x76c41cUL)(self, modelView);
}

void cocos2d_Mat4_multiply(Mat4 *self, Mat4 *other) { body<void (*)(Mat4 *, Mat4 *)>(0x733b7cUL)(self, other); }

void cocos2d_Scheduler_schedulePerFrame(Scheduler *self, function *callback, void *target, int priority, bool paused) {
    body<void (*)(Scheduler *, function *, void *, int, bool)>(0x7517c0UL)(self, callback, target, priority, paused);
}

void cocos2d_Texture2D_setTexParameters(Texture2D *self, _TexParams *params) {
    body<void (*)(Texture2D *, _TexParams *)>(0x785264UL)(self, params);
}

void cocos2d_Vec3_subtract(Vec3 *v1, Vec3 *v2, Vec3 *dst) { body<void (*)(Vec3 *, Vec3 *, Vec3 *)>(0x7365b8UL)(v1, v2, dst); }

// Hand-ported in lift/lib_cri_sound_manager_port.cpp; CSoundDriver::PlaySE calls the (int, int, int) overload by name.
void fine_lib_Lib_CRISoundManager_set_reservation_sound_data(Lib_CRISoundManager *self, int param_1, int param_2,
                                                             int param_3) {
    body<void (*)(Lib_CRISoundManager *, int, int, int)>(0x300cdcUL)(self, param_1, param_2, param_3);
}

// Hand-ported in lift/lib_cri_sound_manager_port.cpp (C wrappers over Lib_CRISoundManager).
void Lib_SCRISoundManager_changeSEGameVolume(int param_1, int param_2, int param_3, int param_4, int param_5) {
    body<void (*)(int, int, int, int, int)>(0x2f79e0UL)(param_1, param_2, param_3, param_4, param_5);
}

void Lib_SCRISoundManager_changeSEGamePan(int param_1, int param_2) {
    body<void (*)(int, int)>(0x2f7a34UL)(param_1, param_2);
}

void Lib_SCRISoundManager_stopSEGame(int param_1) { body<void (*)(int)>(0x2f79bcUL)(param_1); }
