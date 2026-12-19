// Engine entry points the SpriteStudio runtime (ss::CustomSprite / ss::CellCache) needs whose generated bodies
// are libc++ unordered_map internals or use bare member names Ghidra could not qualify:
//   cocos2d::GLProgram::createWithByteArrays(char const*, char const*)                       ELF 0x76a148
//   cocos2d::GLProgram::createWithByteArrays(char const*, char const*, std::string const&)  ELF 0x76a154
//   cocos2d::GLProgramCache::addGLProgram(GLProgram*, std::string const&)                   ELF 0x771020
//   cocos2d::TextureCache::removeTexture(Texture2D*)                                       ELF 0x7896f4
#include <string>

#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/ndk_umap.h"

std::string lift_string_to_std(const void *blob);
bool cocos2d_GLProgram_link(GLProgram *self);
void cocos2d_GLProgram_updateUniforms(GLProgram *self);

namespace {

constexpr unsigned long kGLProgramSize = 0xd8;
constexpr unsigned long kProgramCacheTable = 0x10;   // GLProgramCache::_programs
constexpr unsigned long kTextureCacheTable = 0x130;  // TextureCache::_textures

ndk_umap::Table *table_at(void *object, unsigned long offset) {
    return reinterpret_cast<ndk_umap::Table *>(static_cast<unsigned char *>(object) + offset);
}

// The compile-time defines string is accepted and ignored: the hand-ported initWithByteArrays prepends none, and
// the SS5 shader passes an empty string.
GLProgram *create_with_byte_arrays(char *vert, char *frag) {
    auto *p = reinterpret_cast<GLProgram *>(lift_new(kGLProgramSize));
    cocos2d_GLProgram_GLProgram(p);
    cocos2d_GLProgram_initWithByteArrays(p, vert, frag);
    cocos2d_GLProgram_link(p);
    cocos2d_GLProgram_updateUniforms(p);
    cocos2d_Ref_autorelease(reinterpret_cast<Ref *>(p));
    return p;
}

GLProgram *create_with_byte_arrays_defines(char *vert, char *frag, void * /*defines*/) {
    return create_with_byte_arrays(vert, frag);
}

void add_gl_program(GLProgramCache *self, GLProgram *program, void *key_blob) {
    const std::string key = lift_string_to_std(key_blob);
    ndk_umap::Table *table = table_at(self, kProgramCacheTable);
    auto *entry = ndk_umap::find<std::string, GLProgram *>(table, key, ndk_umap::hash_of(key));
    if (entry != nullptr && entry->value == program) {
        return;
    }
    if (program != nullptr) {
        cocos2d_Ref_retain(reinterpret_cast<Ref *>(program));
    }
    if (entry != nullptr) {
        if (entry->value != nullptr) {
            cocos2d_Ref_release(reinterpret_cast<Ref *>(entry->value));
        }
        entry->value = program;
        return;
    }
    ndk_umap::emplace_unique<std::string, GLProgram *>(table, key, program);
}

void remove_texture(TextureCache *self, Texture2D *texture) {
    if (texture == nullptr) {
        return;
    }
    ndk_umap::Table *table = table_at(self, kTextureCacheTable);
    for (ndk_umap::Link *p = table->first; p != nullptr; p = p->next) {
        auto *entry = reinterpret_cast<ndk_umap::Entry<std::string, void *> *>(p);
        if (entry->value == texture) {
            ndk_umap::erase(table, entry);
            cocos2d_Ref_release(reinterpret_cast<Ref *>(texture));
            return;
        }
    }
}

}  // namespace

static lift_fn_register lift_reg_gl_program_create_with_byte_arrays(
    0x76a148UL, reinterpret_cast<void *>(&create_with_byte_arrays));
static lift_fn_register lift_reg_gl_program_create_with_byte_arrays_defines(
    0x76a154UL, reinterpret_cast<void *>(&create_with_byte_arrays_defines));
static lift_fn_register lift_reg_gl_program_cache_add_gl_program(0x771020UL, reinterpret_cast<void *>(&add_gl_program));
static lift_fn_register lift_reg_texture_cache_remove_texture(0x7896f4UL, reinterpret_cast<void *>(&remove_texture));
