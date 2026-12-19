#include <cstdint>
#include <cstring>
#include <string>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/gl_program_state_tables.h"

// Hand ports of cocos2d::GLProgramState::updateUniformsAndAttributes (ELF 0x773bf4) and
// cocos2d::GLProgramState::setUniformFloat (ELF 0x774178). The tables are built by valk_GLProgramState_init.

namespace {

using NameEntry = ndk_umap::Entry<std::string, int>;
using AttribEntry = ndk_umap::Entry<std::string, valk_gl::VertexAttribValue>;

void update_uniforms_and_attributes(void *self) {
    auto *state = static_cast<unsigned char *>(self);
    if (state[0xc] == 0) {
        return;
    }
    void *program = *reinterpret_cast<void **>(state + 0xb8);

    for (auto *n = valk_gl::list_head<NameEntry>(valk_gl::table_at(state, 0x10)); n != nullptr;
         n = valk_gl::list_next(n)) {
        valk_gl::SlotValue *slot = valk_gl::program_slot(program, 0x50, n->key);
        auto *loc = ndk_umap::emplace_unique(&valk_gl::table_at(state, 0x38), n->value, valk_gl::UniformValue{});
        loc->value.uniform = slot;
    }

    auto *mask = reinterpret_cast<std::uint32_t *>(state + 0xb4);
    *mask = 0;
    for (auto *a = valk_gl::list_head<AttribEntry>(valk_gl::table_at(state, 0x60)); a != nullptr;
         a = valk_gl::list_next(a)) {
        valk_gl::SlotValue *slot = valk_gl::program_slot(program, 0x78, a->key);
        a->value.slot = slot;
        // A missing attribute has no location to mask; the lifted body would dereference null here.
        if (a->value.enabled != 0 && slot != nullptr) {
            *mask |= 1u << (static_cast<unsigned int>(slot->location) & 0x1f);
        }
    }
    state[0xc] = 0;
}

}  // namespace

namespace valk_gl {

void set_uniform_float(void *self, const std::string &name, float value) {
    update_uniforms_and_attributes(self);
    auto *state = static_cast<unsigned char *>(self);
    auto *named = ndk_umap::find<std::string, int>(&table_at(state, 0x10), name, ndk_umap::hash_of(name));
    if (named == nullptr) {
        return;
    }
    auto *loc = ndk_umap::emplace_unique(&table_at(state, 0x38), named->value, UniformValue{});
    loc->value.kind = 0;
    loc->value.payload[0] = value;
}

// GLProgramState::setUniformInt(const std::string&, int) (ELF 0x7742f4): same slot, integer payload.
void set_uniform_int(void *self, const std::string &name, int value) {
    update_uniforms_and_attributes(self);
    auto *state = static_cast<unsigned char *>(self);
    auto *named = ndk_umap::find<std::string, int>(&table_at(state, 0x10), name, ndk_umap::hash_of(name));
    if (named == nullptr) {
        return;
    }
    auto *loc = ndk_umap::emplace_unique(&table_at(state, 0x38), named->value, UniformValue{});
    loc->value.kind = 0;
    std::memcpy(&loc->value.payload[0], &value, sizeof value);
}

// GLProgramState::setUniformTexture(const std::string&, GLuint) (ELF 0x7750fc). The sampler payload is
// {textureId, textureUnit}; units are handed out per uniform name from _textureUnitIndex (+0xb0) and remembered
// in _boundTextureUnits (+0x88).
void set_uniform_texture(void *self, const std::string &name, std::uint32_t textureId) {
    update_uniforms_and_attributes(self);
    auto *state = static_cast<unsigned char *>(self);
    auto *named = ndk_umap::find<std::string, int>(&table_at(state, 0x10), name, ndk_umap::hash_of(name));
    if (named == nullptr) {
        return;
    }
    auto *loc = ndk_umap::emplace_unique(&table_at(state, 0x38), named->value, UniformValue{});
    auto *bound = ndk_umap::find<std::string, int>(&table_at(state, 0x88), name, ndk_umap::hash_of(name));
    int unit;
    if (bound != nullptr) {
        unit = bound->value;
    } else {
        auto *index = reinterpret_cast<int *>(state + 0xb0);
        unit = *index;
        ndk_umap::emplace_unique<std::string, int>(&table_at(state, 0x88), name, unit);
        *index = unit + 1;
    }
    loc->value.kind = 0;
    std::memcpy(&loc->value.payload[0], &textureId, sizeof textureId);
    std::memcpy(&loc->value.payload[1], &unit, sizeof unit);
}

}  // namespace valk_gl

namespace {

void cocos2d_GLProgramState_setUniformFloat_str(void *self, void *name, float value) {
    valk_gl::set_uniform_float(self, valk_gl::lift_name(name), value);
}

void cocos2d_GLProgramState_setUniformInt_str(void *self, void *name, int value) {
    valk_gl::set_uniform_int(self, valk_gl::lift_name(name), value);
}

void cocos2d_GLProgramState_setUniformTexture_str_id(void *self, void *name, std::uint32_t textureId) {
    valk_gl::set_uniform_texture(self, valk_gl::lift_name(name), textureId);
}

// setUniformTexture(const std::string&, Texture2D*) (ELF 0x7750c8): the GL name is Texture2D::_name.
void cocos2d_GLProgramState_setUniformTexture_str_tex(void *self, void *name, Texture2D *texture) {
    std::uint32_t id = texture ? static_cast<std::uint32_t>(cocos2d_Texture2D_getName(texture)) : 0;
    valk_gl::set_uniform_texture(self, valk_gl::lift_name(name), id);
}

}  // namespace

static lift_fn_register lift_reg_gl_program_state_set_uniform_int(
    0x7742f4UL, reinterpret_cast<void *>(&cocos2d_GLProgramState_setUniformInt_str));
static lift_fn_register lift_reg_gl_program_state_set_uniform_texture_id(
    0x7750fcUL, reinterpret_cast<void *>(&cocos2d_GLProgramState_setUniformTexture_str_id));
static lift_fn_register lift_reg_gl_program_state_set_uniform_texture_tex(
    0x7750c8UL, reinterpret_cast<void *>(&cocos2d_GLProgramState_setUniformTexture_str_tex));

static lift_fn_register lift_reg_gl_program_state_update_uniforms(
    0x773bf4UL, reinterpret_cast<void *>(&update_uniforms_and_attributes));
static lift_fn_register lift_reg_gl_program_state_set_uniform_float(
    0x774178UL, reinterpret_cast<void *>(&cocos2d_GLProgramState_setUniformFloat_str));
