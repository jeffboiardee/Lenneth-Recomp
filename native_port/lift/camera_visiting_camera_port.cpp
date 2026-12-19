#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Camera::getVisitingCamera() (Ghidra 0x8bd1c8, vaddr 0x7bd1c8). Returns the camera currently
// visiting the scene graph, or null outside Scene::render.
void *cocos2d_Camera_getVisitingCamera(void) {
    return *reinterpret_cast<void **>(lift_load(&PTR__visitingCamera_00bc4f58, 0, 8));  // GOT slot -> Camera::_visitingCamera
}

// Hand port of cocos2d::Camera::getDefaultCamera() (ELF 0x7bd17c). Returns the director's default camera, or null
// before the director has a running scene.
void *cocos2d_Camera_getDefaultCamera(void) {
    unsigned char *director = reinterpret_cast<unsigned char *>(lift_fcall(0x73b614UL));
    void *running_scene = *reinterpret_cast<void **>(director + 0x140);
    if (running_scene == nullptr) {
        return nullptr;
    }
    return *reinterpret_cast<void **>(static_cast<unsigned char *>(running_scene) + 0x2d8);
}

void cocos2d_Node_visit(void *self, Renderer *renderer, const Mat4 *parent, unsigned int flags);

// Hand port of cocos2d::Camera::visit(Renderer*, const Mat4&, unsigned) (vaddr 0x7be438). Latches the +0x149 flag
// into +0x3f1, then tail-calls Node::visit.
void cocos2d_Camera_visit(void *self, Renderer *renderer, const Mat4 *parent, unsigned int flags) {
    unsigned char *s = static_cast<unsigned char *>(self);
    s[0x3f1] = s[0x149];
    cocos2d_Node_visit(self, renderer, parent, flags);
}

static lift_fn_register lift_reg_camera_get_visiting_camera(0x7bd1c8UL,
                                                            reinterpret_cast<void *>(&cocos2d_Camera_getVisitingCamera));
static lift_fn_register lift_reg_camera_get_default_camera(0x7bd17cUL,
                                                           reinterpret_cast<void *>(&cocos2d_Camera_getDefaultCamera));
static lift_fn_register lift_reg_camera_visit(0x7be438UL, reinterpret_cast<void *>(&cocos2d_Camera_visit));
