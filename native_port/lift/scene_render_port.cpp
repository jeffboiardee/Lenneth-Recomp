#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"

// Hand port of cocos2d::Scene::render (Ghidra 0x813514, vaddr 0x713514). Each camera that reports visible draws the
// scene under its own view-projection. Divergence: the generated Scene::getCameras sort is skipped (its dirty flag at
// Scene+0x2e0 is ignored), so cameras are visited in insertion order.

// Camera and Director helpers are hand-ported in camera_matrix_port.cpp, node_additional_transform_port.cpp and
// director_matrix_stack_port.cpp.
Mat4 *cocos2d_Camera_getProjectionMatrix(void *cam);
Mat4 *cocos2d_Camera_getViewProjectionMatrix(void *cam);
void cocos2d_Camera_setAdditionalProjection(void *cam, const Mat4 *arg);
void cocos2d_Camera_apply(void *cam);
void cocos2d_Camera_clearBackground(void *cam);
void cocos2d_Camera_restore(void *cam);
void cocos2d_Node_setAdditionalTransform_ptr(void *self, const Mat4 *param);
void cocos2d_Director_pushMatrix(struct Director *self, unsigned long type);
void cocos2d_Director_popMatrix(struct Director *self, unsigned long type);
void cocos2d_Director_loadMatrix(struct Director *self, unsigned long type, const Mat4 *m);

namespace {

Mat4 product(const Mat4 &a, const Mat4 &b) {
    Mat4 out = a;
    cocos2d_Mat4_multiply(&out, const_cast<Mat4 *>(&b));
    return out;
}

Mat4 inverseOf(const Mat4 &a) {
    Mat4 out = a;
    cocos2d_Mat4_inverse(&out);
    return out;
}

}  // namespace

void cocos2d_Scene_render(Scene *scene, Renderer *renderer, const Mat4 *p2, Mat4 *p3) {
    (void)p2;
    unsigned char *s = reinterpret_cast<unsigned char *>(scene);
    Director *d = cocos2d_Director_getInstance();
    unsigned long sceneVt = *reinterpret_cast<unsigned long *>(scene);
    Mat4 *transform = reinterpret_cast<Mat4 *>(lift_icall(reinterpret_cast<void *>(sceneVt + 0x3d8), scene));

    void **begin = *reinterpret_cast<void ***>(s + 0x2c0);
    void **end = *reinterpret_cast<void ***>(s + 0x2c8);
    for (void **it = begin; it != end; ++it) {
        void *camera = *it;
        unsigned long camVt = *reinterpret_cast<unsigned long *>(camera);
        long visible = lift_icall(reinterpret_cast<void *>(camVt + 0x168), camera);
        if ((visible & 1) == 0) {
            continue;
        }
        *reinterpret_cast<void **>(lift_load(&PTR__visitingCamera_00bc4f58, 0, 8)) = camera;

        if (p3) {
            Mat4 tmp = *p3;
            Mat4 inv = inverseOf(*cocos2d_Camera_getProjectionMatrix(camera));
            tmp = product(tmp, inv);
            cocos2d_Camera_setAdditionalProjection(camera, &tmp);
        }
        Mat4 invT = inverseOf(*transform);
        cocos2d_Node_setAdditionalTransform_ptr(camera, &invT);

        cocos2d_Director_pushMatrix(d, 1);
        cocos2d_Director_loadMatrix(d, 1, cocos2d_Camera_getViewProjectionMatrix(camera));
        cocos2d_Camera_apply(camera);
        cocos2d_Camera_clearBackground(camera);
        lift_icall(reinterpret_cast<void *>(sceneVt + 0x348), scene, renderer, transform, 0UL);
        lift_fcall(0x77e614UL, renderer);
        cocos2d_Camera_restore(camera);
        cocos2d_Director_popMatrix(d, 1);
    }
    *reinterpret_cast<void **>(lift_load(&PTR__visitingCamera_00bc4f58, 0, 8)) = nullptr;
}

static lift_fn_register lift_reg_scene_render(0x713514UL, reinterpret_cast<void *>(&cocos2d_Scene_render));
