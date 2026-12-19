#include <cstdio>
#include <cstdlib>
#include <map>
#include <utility>

#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/gl_program_state_tables.h"

// Hand ports of cocos2d::GLProgramState and GLProgramStateCache (ELF 0x772a44, 0x772af8, 0x7791f4).
// Divergences:
// - GLProgramStateCache::getGLProgramState keeps (cache, program) -> state in a host-side map instead of the libc++
//   unordered_map at cache+0. The create, retain, and release sequence matches the Ghidra body, so the map owns one
//   reference per state.

namespace {

std::map<std::pair<void *, void *>, void *> &state_table() {
    static std::map<std::pair<void *, void *>, void *> table;
    return table;
}

// Mirrors GLProgramState::init (ELF 0x772af8): records and retains the program, then builds the attribute map at
// state+0x60 from program+0x78, and the uniform location map at state+0x38 plus the name map at state+0x10 from
// program+0x50.
unsigned long valk_GLProgramState_init(void *self, void *program) {
    auto *state = static_cast<unsigned char *>(self);
    *reinterpret_cast<void **>(state + 0xb8) = program;
    cocos2d_Ref_retain(reinterpret_cast<Ref *>(program));

    using SlotEntry = ndk_umap::Entry<std::string, valk_gl::SlotValue>;
    for (auto *p = valk_gl::list_head<SlotEntry>(valk_gl::table_at(program, 0x78)); p != nullptr;
         p = valk_gl::list_next(p)) {
        auto *node = ndk_umap::emplace_unique(&valk_gl::table_at(state, 0x60), p->key, valk_gl::VertexAttribValue{});
        node->value = valk_gl::VertexAttribValue{};
        node->value.slot = &p->value;
    }

    for (auto *p = valk_gl::list_head<SlotEntry>(valk_gl::table_at(program, 0x50)); p != nullptr;
         p = valk_gl::list_next(p)) {
        const int location = p->value.location;
        auto *loc = ndk_umap::emplace_unique(&valk_gl::table_at(state, 0x38), location, valk_gl::UniformValue{});
        loc->value = valk_gl::UniformValue{};
        loc->value.uniform = &p->value;
        loc->value.program = program;
        auto *name = ndk_umap::emplace_unique(&valk_gl::table_at(state, 0x10), p->key, location);
        name->value = location;
    }
    return 1;
}

void *valk_GLProgramStateCache_getGLProgramState(void *self, void *program) {
    auto key = std::make_pair(self, program);
    auto &table = state_table();
    auto it = table.find(key);
    if (it != table.end()) {
        return it->second;
    }

    void *state = lift_new(0xf8);
    lift_fcall(0x773010UL, state);
    if (valk_GLProgramState_init(state, program) & 1) {
        cocos2d_Ref_retain(reinterpret_cast<Ref *>(state));
        table[key] = state;
    }
    cocos2d_Ref_release(reinterpret_cast<Ref *>(state));
    return state;
}

// GLProgramState::getOrCreateWithGLProgramName(std::string const&). Returns null when no program is cached under the name.
void *valk_GLProgramState_getOrCreateWithGLProgramName(void *name) {
    void *cache = reinterpret_cast<void *>(lift_fcall(0x76dfb8UL));
    void *program = reinterpret_cast<void *>(lift_fcall(0x770d0cUL, cache, name));
    if (program == nullptr) {
        return nullptr;
    }
    void *stateCache = reinterpret_cast<void *>(lift_fcall(0x779168UL));
    return valk_GLProgramStateCache_getGLProgramState(stateCache, program);
}

// GLProgramState::setNodeBinding(Node*) (ELF 0x775580). The Ghidra body walks the auto-binding list at +0xd8 and
// calls each resolver from _customAutoBindingResolvers. Nothing on the title path fills that list, so a non-empty
// list aborts instead of silently skipping the resolvers.
void valk_GLProgramState_setNodeBinding(void *self, void *node) {
    char *state = static_cast<char *>(self);
    *reinterpret_cast<void **>(state + 0xc0) = node;
    if (*reinterpret_cast<void **>(state + 0xd8) != nullptr) {
        std::fprintf(stderr, "[GLProgramState] setNodeBinding: auto-binding resolvers are not ported\n");
        std::abort();
    }
}

// Node::setGLProgramState(GLProgramState*) (ELF 0x6ff624). Swaps the retained state at Node+0x1c0.
void valk_Node_setGLProgramState(void *self, void *state) {
    void *old = *reinterpret_cast<void **>(static_cast<char *>(self) + 0x1c0);
    if (old == state) {
        return;
    }
    if (old != nullptr) {
        cocos2d_Ref_release(reinterpret_cast<Ref *>(old));
    }
    *reinterpret_cast<void **>(static_cast<char *>(self) + 0x1c0) = state;
    if (state != nullptr) {
        cocos2d_Ref_retain(reinterpret_cast<Ref *>(state));
        valk_GLProgramState_setNodeBinding(state, self);
    }
}

// GLProgramState::getOrCreateWithGLProgramName(std::string const&, Texture2D*) (ELF 0x7727c8). The ETC1AS
// shader-name swap runs only when tex has an alpha companion. That path is not ported, so it aborts instead of
// silently using the base shader.
void *valk_GLProgramState_getOrCreateWithGLProgramNameAndTexture(void *name, Texture2D *tex) {
    if (tex != nullptr && cocos2d_Texture2D_getAlphaTextureName(tex) != 0) {
        std::fprintf(stderr, "[GLProgramState] getOrCreateWithGLProgramName: ETC1AS alpha variant is not ported\n");
        std::abort();
    }
    return valk_GLProgramState_getOrCreateWithGLProgramName(name);
}

}  // namespace

static lift_fn_register lift_reg_gl_program_state_get_or_create_name_and_texture(
    0x7727c8UL, reinterpret_cast<void *>(&valk_GLProgramState_getOrCreateWithGLProgramNameAndTexture));
static lift_fn_register lift_reg_gl_program_state_init(
    0x772af8UL, reinterpret_cast<void *>(&valk_GLProgramState_init));
static lift_fn_register lift_reg_gl_program_state_get_or_create_name(
    0x772a44UL, reinterpret_cast<void *>(&valk_GLProgramState_getOrCreateWithGLProgramName));
static lift_fn_register lift_reg_gl_program_state_cache_get_state(
    0x7791f4UL, reinterpret_cast<void *>(&valk_GLProgramStateCache_getGLProgramState));
static lift_fn_register lift_reg_gl_program_state_set_node_binding(
    0x775580UL, reinterpret_cast<void *>(&valk_GLProgramState_setNodeBinding));
static lift_fn_register lift_reg_node_set_gl_program_state(
    0x6ff624UL, reinterpret_cast<void *>(&valk_Node_setGLProgramState));
