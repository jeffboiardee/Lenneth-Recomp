// Hand port of cocos2d::Configuration::gatherGPUInfo (lifted body at 0x8382f8) and
// cocos2d::Configuration::init (0x837f84). The lifted code fills a libc++ unordered_map<lift_string,
// cocos2d::Value> at Configuration+0x40. cocos2d::Value is opaque to the lifter, so this file uses a
// 16-byte mirror: payload at offset 0 and a type tag at +8. Each entry is emplaced and then assigned,
// as the lifted code does.

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ndk_umap.h"
#include "native_port/lift/engine_stubs.h"

extern "C" const unsigned char *glGetString(unsigned int name);
extern "C" void glGetIntegerv(unsigned int pname, int *params);

namespace {

constexpr uint32_t VALUE_INTEGER = 2;
constexpr uint32_t VALUE_BOOLEAN = 6;
constexpr uint32_t VALUE_STRING = 7;

constexpr unsigned int GL_VENDOR = 0x1f00;
constexpr unsigned int GL_RENDERER = 0x1f01;
constexpr unsigned int GL_VERSION = 0x1f02;
constexpr unsigned int GL_EXTENSIONS = 0x1f03;
constexpr unsigned int GL_MAX_TEXTURE_SIZE = 0xd33;
constexpr unsigned int GL_MAX_TEXTURE_IMAGE_UNITS = 0x8b4d;

struct GpuValue {
    union {
        int32_t i;
        void *blob;
    } payload;
    uint32_t type;
    uint32_t pad;
};

static_assert(sizeof(GpuValue) == 0x10, "Value mirror must match the 16-byte cocos2d::Value layout");

GpuValue make_int(int32_t v) {
    GpuValue g{};
    g.payload.i = v;
    g.type = VALUE_INTEGER;
    return g;
}

GpuValue make_bool(bool v) {
    GpuValue g{};
    g.payload.i = v ? 1 : 0;
    g.type = VALUE_BOOLEAN;
    return g;
}

// A NULL GL string becomes an empty string, matching cocos2d::Value(const char*). The payload is a
// 24-byte libc++ string blob, as the lifted Value destructor expects.
GpuValue make_string(const char *v) {
    GpuValue g{};
    g.payload.blob = std::calloc(1, 24);
    lift_string_lift_string(static_cast<lift_string *>(g.payload.blob), v ? v : "");
    g.type = VALUE_STRING;
    return g;
}


void put(ndk_umap::Table *table, const char *key, const GpuValue &v) {
    auto *node = ndk_umap::emplace_unique<std::string, GpuValue>(table, std::string(key), v);
    node->value = v;
}

}  // namespace

void cocos2d_Configuration_gatherGPUInfo(Configuration *self) {
    unsigned char *base = self->lift_bytes;
    auto *gl = reinterpret_cast<ndk_umap::Table *>(base + 0x40);

    put(gl, "gl.vendor", make_string(reinterpret_cast<const char *>(glGetString(GL_VENDOR))));
    put(gl, "gl.renderer", make_string(reinterpret_cast<const char *>(glGetString(GL_RENDERER))));
    put(gl, "gl.version", make_string(reinterpret_cast<const char *>(glGetString(GL_VERSION))));

    *reinterpret_cast<const char **>(base + 0x28) = reinterpret_cast<const char *>(glGetString(GL_EXTENSIONS));

    glGetIntegerv(GL_MAX_TEXTURE_SIZE, reinterpret_cast<int *>(base + 0xc));
    put(gl, "gl.max_texture_size", make_int(*reinterpret_cast<int *>(base + 0xc)));

    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, reinterpret_cast<int *>(base + 0x24));
    put(gl, "gl.max_texture_units", make_int(*reinterpret_cast<int *>(base + 0x24)));

    // Stores the extension match in a flag byte of Configuration, then records it in the map.
    auto extension_flag = [&](int offset, const char *extension, const char *key) {
        const char *exts = *reinterpret_cast<const char *const *>(base + 0x28);
        const bool on = exts != nullptr && std::strstr(exts, extension) != nullptr;
        base[offset] = on ? 1 : 0;
        put(gl, key, make_bool(on));
    };

    extension_flag(0x15, "GL_OES_compressed_ETC1_RGB8_texture", "gl.supports_ETC1");
    extension_flag(0x16, "GL_EXT_texture_compression_s3tc", "gl.supports_S3TC");
    extension_flag(0x17, "GL_AMD_compressed_ATC_texture", "gl.supports_ATITC");
    extension_flag(0x14, "GL_IMG_texture_compression_pvrtc", "gl.supports_PVRTC");

    base[0x18] = 1;
    put(gl, "gl.supports_NPOT", make_bool(true));

    extension_flag(0x19, "GL_IMG_texture_format_BGRA888", "gl.supports_BGRA8888");
    extension_flag(0x1a, "GL_EXT_discard_framebuffer", "gl.supports_discard_framebuffer");
    extension_flag(0x1b, "vertex_array_object", "gl.supports_vertex_array_object");
    extension_flag(0x1c, "GL_OES_mapbuffer", "gl.supports_OES_map_buffer");
    extension_flag(0x1d, "GL_OES_depth24", "gl.supports_OES_depth24");
    extension_flag(0x1e, "GL_OES_packed_depth_stencil", "gl.supports_OES_packed_depth_stencil");
}

// Hand port of cocos2d::Configuration::init (lifted body at 0x837f84), which records the build flags
// in the same map at Configuration+0x40.
long cocos2d_Configuration_init(Configuration *self) {
    auto *table = reinterpret_cast<ndk_umap::Table *>(self->lift_bytes + 0x40);
    put(table, "cocos2d.x.version", make_string(reinterpret_cast<const char *>(cocos2d_cocos2dVersion(nullptr))));
    put(table, "cocos2d.x.compiled_with_profiler", make_bool(false));
    put(table, "cocos2d.x.compiled_with_gl_state_cache", make_bool(true));
    put(table, "cocos2d.x.build_type", make_string("RELEASE"));
    return 1;
}

static lift_fn_register lift_reg_configuration_gather_gpu_info(
    0x7382f8UL, reinterpret_cast<void *>(static_cast<void (*)(Configuration *)>(&cocos2d_Configuration_gatherGPUInfo)));
static lift_fn_register lift_reg_configuration_init(0x737f84UL, reinterpret_cast<void *>(&cocos2d_Configuration_init));
