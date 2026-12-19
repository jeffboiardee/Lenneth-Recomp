#include <cstdint>
#include <string>

#include "native_port/lift/data_image.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/gl_program_state_tables.h"
#include "native_port/lift/ndk_umap.h"

// Hand port of cocos2d::GLProgramState::~GLProgramState (D1/D2, ELF 0x7735a8) and the deleting destructor
// (D0, ELF 0x77380c). The hand ports of GLProgramState::init / setUniform* (gl_program_state_port.cpp,
// gl_program_state_set_uniform_float_port.cpp) fill the five libc++-shaped tables with ndk_umap nodes that hold host
// std::string keys, so the generated destructor (which frees NDK-layout strings) frees garbage. This port tears the
// tables down with the same node types; otherwise it follows the original:
//   vptr = GLProgramState vtable; Director::getInstance()->eventDispatcher (+0xb0)->removeEventListener(+0xf0);
//   release the program (+0xb8); clear, in this order, the tables at +0xc8 (_autoBindings, string -> string),
//   +0x88 (_boundTextureUnits, string -> int), +0x60 (_attributes, string -> VertexAttribValue),
//   +0x38 (_uniforms, int -> UniformValue), +0x10 (_uniformsByName, string -> int); then Ref::~Ref.
// Callback values own a heap std::function (NDK layout, __f_ at +0x20): destroy() (+0x20) when it uses its inline
// buffer, destroy_deallocate() (+0x28) otherwise, then the std::function object is freed.
// The generated bodies (0x8735a8, 0x87380c) are excluded in CMakeLists.txt.

namespace {

constexpr unsigned long kGLProgramStateVtableGot = 0xac2728;

void destroy_heap_std_function(long *fn) {
    if (fn == nullptr) {
        return;
    }
    long *base = reinterpret_cast<long *>(fn[4]);
    if (base == fn) {
        reinterpret_cast<void (*)(long *)>(lift_resolve(*reinterpret_cast<unsigned long *>(*base + 0x20)))(base);
    } else if (base != nullptr) {
        reinterpret_cast<void (*)(long *)>(lift_resolve(*reinterpret_cast<unsigned long *>(*base + 0x28)))(base);
    }
    lift_delete(fn);
}

template <class K, class V, class OnValue>
void clear_table(void *object, std::size_t offset, OnValue on_value) {
    ndk_umap::Table &t = valk_gl::table_at(object, offset);
    auto *node = reinterpret_cast<ndk_umap::Entry<K, V> *>(t.first);
    while (node != nullptr) {
        auto *next = reinterpret_cast<ndk_umap::Entry<K, V> *>(node->next);
        on_value(node->value);
        delete node;
        node = next;
    }
    delete[] t.buckets;
    t.buckets = nullptr;
    t.bucket_count = 0;
    t.first = nullptr;
    t.size = 0;
}

void gl_program_state_dtor(void *self) {
    auto *state = static_cast<unsigned char *>(self);
    *reinterpret_cast<unsigned char **>(state) =
        reinterpret_cast<unsigned char *>(lift_load(&LIFT_DATA_AT(kGLProgramStateVtableGot), 0, 8)) + 0x10;

    auto *director = reinterpret_cast<unsigned char *>(cocos2d_Director_getInstance());
    cocos2d_EventDispatcher_removeEventListener(*reinterpret_cast<void **>(director + 0xb0),
                                                *reinterpret_cast<void **>(state + 0xf0));
    if (auto *program = *reinterpret_cast<Ref **>(state + 0xb8)) {
        cocos2d_Ref_release(program);
    }

    clear_table<std::string, std::string>(self, 0xc8, [](std::string &) {});
    clear_table<std::string, int>(self, 0x88, [](int &) {});
    clear_table<std::string, valk_gl::VertexAttribValue>(self, 0x60, [](valk_gl::VertexAttribValue &v) {
        // Callback attribute: flag byte at value+0x08, std::function* at value+0x10.
        if (v.flags_low != 0) {
            destroy_heap_std_function(*reinterpret_cast<long **>(reinterpret_cast<unsigned char *>(&v) + 0x10));
        }
    });
    clear_table<int, valk_gl::UniformValue>(self, 0x38, [](valk_gl::UniformValue &v) {
        // Callback uniform: kind 2, std::function* in the payload (value+0x18).
        if (v.kind == 2) {
            destroy_heap_std_function(*reinterpret_cast<long **>(&v.payload[0]));
        }
    });
    clear_table<std::string, int>(self, 0x10, [](int &) {});

    cocos2d_Ref_dtor(static_cast<Ref *>(self));
}

void gl_program_state_deleting_dtor(void *self) {
    gl_program_state_dtor(self);
    lift_delete(self);
}

}  // namespace

static lift_fn_register lift_reg_gl_program_state_dtor(0x7735a8UL, reinterpret_cast<void *>(&gl_program_state_dtor));
static lift_fn_register lift_reg_gl_program_state_deleting_dtor(0x77380cUL,
                                                                reinterpret_cast<void *>(&gl_program_state_deleting_dtor));
