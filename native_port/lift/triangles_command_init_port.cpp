#include <cstdint>

#include "native_port/lift/fn_table.h"
#include "native_port/lift/ghidra_shim.h"

namespace {

constexpr unsigned long kTexture2DGetName = 0x782364UL;
constexpr unsigned long kTexture2DGetAlphaTextureName = 0x78236cUL;
constexpr unsigned long kTrianglesCommandInitGlName = 0x78be88UL;

// Hand port of cocos2d::TrianglesCommand::init(float, Texture2D*, GLProgramState*, BlendFunc, Triangles const&,
// Mat4 const&, unsigned) (vaddr 0x78c084). Resolves the texture's GL name, forwards to the GL-name overload, then
// stores the alpha texture name at +0x90.
void triangles_command_init(void *self, float z, void *texture, void *state, uint64_t blend, const void *triangles,
                            const void *mat, unsigned int flags) {
    uint32_t gl_name = static_cast<uint32_t>(lift_fcall(kTexture2DGetName, texture));
    lift_fcall(kTrianglesCommandInitGlName, self, z, gl_name, state, blend, triangles, mat, flags);
    uint32_t alpha_name = static_cast<uint32_t>(lift_fcall(kTexture2DGetAlphaTextureName, texture));
    *reinterpret_cast<uint32_t *>(static_cast<unsigned char *>(self) + 0x90) = alpha_name;
}

}  // namespace

static lift_fn_register lift_reg_triangles_command_init(0x78c084UL,
                                                        reinterpret_cast<void *>(&triangles_command_init));
