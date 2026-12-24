#include <cstdint>
#include <cstring>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

// Hand ports of the Scene::create closure. The generator skips the Scene and Camera members, and the
// Frustum, Plane, Viewport, and CameraBackgroundDepthBrush constructors are not lifted. Ghidra addresses
// appear in comments. Registrations use ELF vaddrs (Ghidra minus 0x100000).
//
// Helpers defined in scene_node_port.cpp.
void cocos2d_Camera_initDefault(void *self);
void cocos2d_Node_setAnchorPoint__0x7ff3fc(void *self, const float *anchor);
EventListener *cocos2d_EventDispatcher_addCustomEventListener(EventDispatcher *self, void *name, function *callback);

void *cocos2d_Camera_create();
void *cocos2d_CameraBackgroundBrush_createDepthBrush(float depth);

// Data slots the decompile reads. The generator emits no macros for these vtables or the callback pointer.
#define PTR_vtable_00bc07c8 LIFT_DATA_AT(0xac07c8)
#define PTR_vtable_00bc02a8 LIFT_DATA_AT(0xac02a8)
#define DAT_009c93c0 LIFT_DATA_AT(0x8c93c0)
#define DAT_009e36c0 LIFT_DATA_AT(0x8e36c0)
#define PTR_vtable_00bc2d00 LIFT_DATA_AT(0xac2d00)
#define PTR_vtable_00bc5a68 LIFT_DATA_AT(0xac5a68)
#define PTR_onProjectionChanged_00bc00b8 LIFT_DATA_AT(0xac00b8)

namespace {

constexpr unsigned long kSceneSize = 0x310;
constexpr unsigned long kCameraSize = 0x490;
constexpr unsigned long kDepthBrushSize = 0x80;
constexpr unsigned long kSceneVptrInit = 0x1f8;
constexpr unsigned long kSceneVptrInitCall = 0x4e8;
constexpr unsigned long kSceneVptrDelete = 0x8;
constexpr unsigned long kSceneVptrWinSizeInit = 0x150;
constexpr unsigned long kDirectorDispatcher = 0xb0;
constexpr unsigned long kDirectorWinSize = 0x180;

template <typename T>
T *field(void *base, unsigned long off) {
    return reinterpret_cast<T *>(static_cast<unsigned char *>(base) + off);
}

// Vtable pointer as the object stores it: the PTR_vtable value plus 0x10.
std::uint64_t vtable_value(const void *ptrSlot) {
    return lift_load(ptrSlot, 0, 8) + 0x10;
}

std::uint64_t vptr_of(void *self) {
    return *field<std::uint64_t>(self, 0);
}

void plane_init(void *self) {
    float *normal = field<float>(self, 0);
    normal[0] = 0.0f;
    normal[1] = 0.0f;
    normal[2] = 1.0f;
    *field<int>(self, 0xc) = 0;
}

// Plane::Plane() x6 at +0x0..+0x50, then the u16 at +0x60.
void frustum_init(void *self) {
    for (unsigned long i = 0; i < 6; ++i) {
        plane_init(field<void>(self, i * 0x10));
    }
    *field<std::uint16_t>(self, 0x60) = 1;
}

// Copies the two-word default viewport from the data image (ELF 0x8e8b80, Ghidra _DAT_009e8b80).
void viewport_init(void *self) {
    std::memcpy(self, &LIFT_DATA_AT(0x8e8b80), 16);
}

void v3f_quad_init(void *self) {
    std::memset(self, 0, 0x60);
}

void depth_brush_init(void *self) {
    cocos2d_Ref_Ref(reinterpret_cast<Ref *>(self));
    *field<std::uint64_t>(self, 0x10) = 0;
    *field<std::uint32_t>(self, 0x18) = 0;
    *field<std::uint8_t>(self, 0x1c) = 0;
    *field<std::uint64_t>(self, 0) = vtable_value(&PTR_vtable_00bc5a68);
    v3f_quad_init(field<void>(self, 0x20));
}

void camera_init(void *self) {
    cocos2d_Node_Node(reinterpret_cast<Node *>(self));
    *field<std::uint64_t>(self, 0x2c0) = 0;
    *field<std::uint64_t>(self, 0) = vtable_value(&PTR_vtable_00bc2d00);
    cocos2d_Mat4_Mat4(field<Mat4>(self, 0x2c8));
    cocos2d_Mat4_Mat4(field<Mat4>(self, 0x308));
    cocos2d_Mat4_Mat4(field<Mat4>(self, 0x348));
    cocos2d_Mat4_Mat4(field<Mat4>(self, 0x388));
    // Vec3() default constructor: x, y, z = 0.
    std::memset(field<void>(self, 0x3c8), 0, 12);
    *field<std::uint64_t>(self, 0x3d4) = 0;
    *field<std::uint64_t>(self, 0x3e4) = 0;
    *field<std::uint64_t>(self, 0x3ec) = 0x1000100000000ULL;
    frustum_init(field<void>(self, 0x3f4));
    *field<std::uint16_t>(self, 0x458) = 0xff01;
    viewport_init(field<void>(self, 0x468));
    *field<std::uint64_t>(self, 0x3dc) = 0;
    *field<std::uint64_t>(self, 0x488) = 0;
    *field<std::uint64_t>(self, 0x480) = 0;
    *field<std::uint64_t>(self, 0x478) = 0;
    *field<std::uint8_t>(self, 0x454) = 1;
    void *brush = cocos2d_CameraBackgroundBrush_createDepthBrush(1.0f);
    *field<void *>(self, 0x460) = brush;
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(brush));
}

void scene_init_fields(void *self) {
    cocos2d_Node_Node(reinterpret_cast<Node *>(self));
    *field<std::uint64_t>(self, 0x2c0) = 0;
    *field<std::uint64_t>(self, 0x2d0) = 0;
    *field<std::uint64_t>(self, 0x2c8) = 0;
    *field<std::uint64_t>(self, 0x2f0) = 0;
    *field<std::uint64_t>(self, 0x300) = 0;
    *field<std::uint64_t>(self, 0x2f8) = 0;
    *field<std::uint8_t>(self, 0x1e2) = 1;
    *field<std::uint64_t>(self, 0) = vtable_value(&PTR_vtable_00bc07c8);

    const float anchor[2] = {0.5f, 0.5f};
    cocos2d_Node_setAnchorPoint__0x7ff3fc(self, anchor);
    *field<std::uint8_t>(self, 0x2e0) = 1;

    *field<void *>(self, 0x2d8) = cocos2d_Camera_create();
    lift_icall(reinterpret_cast<void *>(vptr_of(self) + kSceneVptrInit), self,
               *field<void *>(self, 0x2d8));

    void *director = cocos2d_Director_getInstance();
    EventDispatcher *dispatcher = *field<EventDispatcher *>(director, kDirectorDispatcher);
    const char *eventName = *reinterpret_cast<const char *const *>(
        lift_load(&PTR_EVENT_PROJECTION_CHANGED_00bc2a70, 0, 8));
    lift_string name;
    lift_string_lift_string(&name, eventName);

    // In-place std::function holding the bound member: vptr, callback word, zero, `this`, and at +0x20 the __f_
    // pointer to this same buffer.
    std::uint64_t functor[5];
    functor[0] = vtable_value(&PTR_vtable_00bc02a8);
    functor[1] = lift_load(&PTR_onProjectionChanged_00bc00b8, 0, 8);
    functor[2] = 0;
    functor[3] = reinterpret_cast<std::uint64_t>(self);
    functor[4] = reinterpret_cast<std::uint64_t>(functor);
    *field<void *>(self, 0x2e8) = cocos2d_EventDispatcher_addCustomEventListener(
        dispatcher, &name, reinterpret_cast<function *>(functor));
    lift_icall(reinterpret_cast<void *>(functor[0] + 0x20), functor);

    if ((*field<std::uint8_t>(&name, 0) & 1) != 0) {
        lift_delete(*field<void *>(&name, 0x10));
    }
    cocos2d_Ref_retain(*field<Ref *>(self, 0x2e8));
    *reinterpret_cast<std::uint64_t *>(lift_load(&PTR__visitingCamera_00bc4f58, 0, 8)) = 0;
}

bool scene_init(void *self) {
    void *director = cocos2d_Director_getInstance();
    Size winSize;
    std::memcpy(&winSize, field<void>(director, kDirectorWinSize), sizeof winSize);
    lift_icall(reinterpret_cast<void *>(vptr_of(self) + kSceneVptrWinSizeInit), self, &winSize);
    return true;
}

}  // namespace

// Camera::Camera(), Ghidra 0x8bd1d8.
void cocos2d_Camera_Camera(void *self) {
    camera_init(self);
}

// Camera::create(), Ghidra 0x8bcc7c. The ctor's u16 write of 0xff01 at +0x458 leaves +0x459 nonzero.
void *cocos2d_Camera_create() {
    void *camera = operator_new__(kCameraSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    camera_init(camera);
    cocos2d_Camera_initDefault(camera);
    cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(camera));
    if (*field<std::uint8_t>(camera, 0x459) != 0) {
        *field<std::uint8_t>(camera, 0x459) = 0;
        void *scene = *field<void *>(camera, 0x2c0);
        if (scene != nullptr) {
            *field<std::uint8_t>(scene, 0x2e0) = 1;
        }
    }
    return camera;
}

// Frustum::Frustum(), Ghidra 0x8bd368.
void cocos2d_Frustum_Frustum(void *self) {
    frustum_init(self);
}

// Plane::Plane(), Ghidra 0x8d41e4.
void cocos2d_Plane_Plane(void *self) {
    plane_init(self);
}

// experimental::Viewport::Viewport(), Ghidra 0x88c85c.
void cocos2d_experimental_Viewport_Viewport(void *self) {
    viewport_init(self);
}

// CameraBackgroundDepthBrush::CameraBackgroundDepthBrush(), Ghidra 0x8be9c8.
void cocos2d_CameraBackgroundDepthBrush_CameraBackgroundDepthBrush(void *self) {
    depth_brush_init(self);
}

// CameraBackgroundDepthBrush::init(), Ghidra 0x8beaf4. Ports the quad positions, colors, and texcoords.
// The camera-clear GLProgramState comes from the "ShaderCameraClear" program, through the name-keyed lookup at
// 0x772a44 (same cache chain as GLProgramCache::getGLProgram + GLProgramState::getOrCreateWithGLProgram).
void cocos2d_CameraBackgroundDepthBrush_init(void *self) {
    lift_string name{};
    lift_string_assign(&name, "ShaderCameraClear", std::strlen("ShaderCameraClear"));
    void *state = reinterpret_cast<void *>(lift_fcall(0x772a44UL, &name));
    *field<void *>(self, 0x10) = state;
    if (state != nullptr) {
        cocos2d_Ref_retain(reinterpret_cast<Ref *>(state));
    }

    constexpr std::uint32_t kOpaqueBlack = 0x01000000u;
    constexpr std::uint64_t kOneOneTex = 0x3f8000003f800000ull;
    auto place = [self](unsigned long off, float x, float y, std::uint64_t tex) {
        *field<float>(self, off) = x;
        *field<float>(self, off + 4) = y;
        *field<float>(self, off + 8) = 0.0f;
        *field<std::uint32_t>(self, off + 0xc) = kOpaqueBlack;
        *field<std::uint64_t>(self, off + 0x10) = tex;
    };
    place(0x20, -1.0f, 1.0f, vtable_value(&DAT_009c93c0));
    place(0x38, -1.0f, -1.0f, 0);
    place(0x50, 1.0f, 1.0f, kOneOneTex);
    place(0x68, 1.0f, -1.0f, vtable_value(&DAT_009e36c0));
}

// CameraBackgroundBrush::createDepthBrush(float), Ghidra 0x8be800.
void *cocos2d_CameraBackgroundBrush_createDepthBrush(float depth) {
    void *brush = operator_new__(kDepthBrushSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    depth_brush_init(brush);
    *field<float>(brush, 0x18) = depth;
    lift_icall(reinterpret_cast<void *>(vptr_of(brush) + 0x28), brush);
    cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(brush));
    return brush;
}

// V3F_C4B_T2F_Quad::V3F_C4B_T2F_Quad(), Ghidra 0x409e10.
void cocos2d_V3F_C4B_T2F_Quad_V3F_C4B_T2F_Quad(void *self) {
    v3f_quad_init(self);
}

// Scene::Scene(), Ghidra 0x811f50.
void cocos2d_Scene_Scene(void *self) {
    scene_init_fields(self);
}

// Scene::init(), Ghidra 0x813228.
bool cocos2d_Scene_init(void *self) {
    return scene_init(self);
}

// Scene::create(), Ghidra 0x8132b8.
void *cocos2d_Scene_create() {
    void *scene = operator_new__(kSceneSize, reinterpret_cast<nothrow_t *>(&PTR_nothrow_00bc58f0));
    if (scene == nullptr) {
        return nullptr;
    }
    cocos2d_Scene_Scene(scene);
    if ((lift_icall(reinterpret_cast<void *>(vptr_of(scene) + kSceneVptrInitCall), scene) & 1) == 0) {
        lift_icall(reinterpret_cast<void *>(vptr_of(scene) + kSceneVptrDelete), scene);
        return nullptr;
    }
    cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(scene));
    return scene;
}

static lift_fn_register lift_reg_scene_ctor(0x711f50UL, reinterpret_cast<void *>(&cocos2d_Scene_Scene));
static lift_fn_register lift_reg_scene_init(0x713228UL, reinterpret_cast<void *>(&cocos2d_Scene_init));
static lift_fn_register lift_reg_scene_create(0x7132b8UL, reinterpret_cast<void *>(&cocos2d_Scene_create));
static lift_fn_register lift_reg_camera_ctor(0x7bd1d8UL, reinterpret_cast<void *>(&cocos2d_Camera_Camera));
static lift_fn_register lift_reg_camera_create(0x7bcc7cUL, reinterpret_cast<void *>(&cocos2d_Camera_create));
static lift_fn_register lift_reg_frustum_ctor(0x7bd368UL, reinterpret_cast<void *>(&cocos2d_Frustum_Frustum));
static lift_fn_register lift_reg_plane_ctor(0x7d41e4UL, reinterpret_cast<void *>(&cocos2d_Plane_Plane));
static lift_fn_register lift_reg_viewport_ctor(0x78c85cUL, reinterpret_cast<void *>(&cocos2d_experimental_Viewport_Viewport));
static lift_fn_register lift_reg_depth_brush_create(0x7be800UL, reinterpret_cast<void *>(&cocos2d_CameraBackgroundBrush_createDepthBrush));
static lift_fn_register lift_reg_depth_brush_ctor(0x7be9c8UL, reinterpret_cast<void *>(&cocos2d_CameraBackgroundDepthBrush_CameraBackgroundDepthBrush));
static lift_fn_register lift_reg_depth_brush_init(0x7beaf4UL, reinterpret_cast<void *>(&cocos2d_CameraBackgroundDepthBrush_init));
static lift_fn_register lift_reg_v3f_quad_ctor(0x309e10UL, reinterpret_cast<void *>(&cocos2d_V3F_C4B_T2F_Quad_V3F_C4B_T2F_Quad));
