#include <string>
#include <unordered_map>
#include <vector>

#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/ndk_umap.h"

// PTR slots referenced by this port, mapped into the data image (Ghidra address minus 0x100000).
#define PTR_ccPosition_uColor_vert_00bc5a38 LIFT_DATA_AT(0xac5a38)
#define PTR_ccPosition_uColor_frag_00bc5720 LIFT_DATA_AT(0xac5720)
#define PTR_cc3D_PositionNormalTex_vert_00bc4fe8 LIFT_DATA_AT(0xac4fe8)
#define PTR_cc3D_ColorNormal_frag_00bc1670 LIFT_DATA_AT(0xac1670)
#define PTR_cc3D_ColorNormalTex_frag_00bc39c0 LIFT_DATA_AT(0xac39c0)
#define PTR_cc3D_SkinPositionNormalTex_vert_00bc2b60 LIFT_DATA_AT(0xac2b60)
#define PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_00bc4bb8 LIFT_DATA_AT(0xac4bb8)
#define PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP_00bc1d38 LIFT_DATA_AT(0xac1d38)
#define PTR_SHADER_NAME_POSITION_TEXTURE_ALPHA_TEST_00bc3160 LIFT_DATA_AT(0xac3160)
#define PTR_SHADER_NAME_POSITION_TEXTURE_ALPHA_TEST_NO_MV_00bc1bb8 LIFT_DATA_AT(0xac1bb8)
#define PTR_SHADER_NAME_POSITION_COLOR_00bc5d00 LIFT_DATA_AT(0xac5d00)
#define PTR_SHADER_NAME_POSITION_COLOR_TEXASPOINTSIZE_00bc10b0 LIFT_DATA_AT(0xac10b0)
#define PTR_SHADER_NAME_POSITION_COLOR_NO_MVP_00bc4c48 LIFT_DATA_AT(0xac4c48)
#define PTR_SHADER_NAME_POSITION_TEXTURE_U_COLOR_00bc3498 LIFT_DATA_AT(0xac3498)
#define PTR_SHADER_NAME_POSITION_TEXTURE_A8_COLOR_00bc3248 LIFT_DATA_AT(0xac3248)
#define PTR_SHADER_NAME_POSITION_LENGTH_TEXTURE_COLOR_00bc0810 LIFT_DATA_AT(0xac0810)
#define PTR_SHADER_NAME_LABEL_DISTANCEFIELD_NORMAL_00bc1180 LIFT_DATA_AT(0xac1180)
#define PTR_SHADER_NAME_LABEL_DISTANCEFIELD_GLOW_00bc3a30 LIFT_DATA_AT(0xac3a30)
#define PTR_SHADER_NAME_POSITION_GRAYSCALE_00bc4e58 LIFT_DATA_AT(0xac4e58)
#define PTR_SHADER_NAME_LABEL_NORMAL_00bc1688 LIFT_DATA_AT(0xac1688)
#define PTR_SHADER_NAME_LABEL_OUTLINE_00bc1ea0 LIFT_DATA_AT(0xac1ea0)
#define PTR_SHADER_3D_POSITION_00bc50b8 LIFT_DATA_AT(0xac50b8)
#define PTR_SHADER_3D_POSITION_TEXTURE_00bc1c00 LIFT_DATA_AT(0xac1c00)
#define PTR_SHADER_3D_SKINPOSITION_TEXTURE_00bc5348 LIFT_DATA_AT(0xac5348)
#define PTR_SHADER_3D_POSITION_NORMAL_00bc5d30 LIFT_DATA_AT(0xac5d30)
#define PTR_SHADER_3D_POSITION_NORMAL_TEXTURE_00bc0fe8 LIFT_DATA_AT(0xac0fe8)
#define PTR_SHADER_3D_SKINPOSITION_NORMAL_TEXTURE_00bc1888 LIFT_DATA_AT(0xac1888)
#define PTR_SHADER_3D_POSITION_BUMPEDNORMAL_TEXTURE_00bc52f0 LIFT_DATA_AT(0xac52f0)
#define PTR_SHADER_3D_SKINPOSITION_BUMPEDNORMAL_TEXTURE_00bc20d0 LIFT_DATA_AT(0xac20d0)
#define PTR_SHADER_3D_PARTICLE_TEXTURE_00bc1828 LIFT_DATA_AT(0xac1828)
#define PTR_SHADER_3D_PARTICLE_COLOR_00bc0ed8 LIFT_DATA_AT(0xac0ed8)
#define PTR_SHADER_3D_SKYBOX_00bc2278 LIFT_DATA_AT(0xac2278)
#define PTR_SHADER_3D_TERRAIN_00bc21c8 LIFT_DATA_AT(0xac21c8)
#define PTR_SHADER_CAMERA_CLEAR_00bc27a8 LIFT_DATA_AT(0xac27a8)
#define PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_GRAY_00bbffa8 LIFT_DATA_AT(0xabffa8)
#define PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_GRAY_NO_MVP_00bc2618 LIFT_DATA_AT(0xac2618)
#define PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_COLOR_00bc4320 LIFT_DATA_AT(0xac4320)
#define PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_COLOR_NO_MVP_00bc4cd0 LIFT_DATA_AT(0xac4cd0)
#define PTR_ccPositionTextureColor_vert_00bc08a8 LIFT_DATA_AT(0xac08a8)
#define PTR_ccPositionTextureColor_frag_00bc2938 LIFT_DATA_AT(0xac2938)
#define PTR_ccPositionTextureColor_noMVP_vert_00bc5250 LIFT_DATA_AT(0xac5250)
#define PTR_ccPositionTextureColor_noMVP_frag_00bc50d8 LIFT_DATA_AT(0xac50d8)
#define PTR_ccPositionTextureColorAlphaTest_frag_00bbfeb0 LIFT_DATA_AT(0xabfeb0)
#define PTR_ccPositionColor_vert_00bc0970 LIFT_DATA_AT(0xac0970)
#define PTR_ccPositionColor_frag_00bc48e0 LIFT_DATA_AT(0xac48e0)
#define PTR_ccPositionColorTextureAsPointsize_vert_00bc4b08 LIFT_DATA_AT(0xac4b08)
#define PTR_ccPositionTexture_vert_00bc2d50 LIFT_DATA_AT(0xac2d50)
#define PTR_ccPositionTexture_frag_00bc0f38 LIFT_DATA_AT(0xac0f38)
#define PTR_ccPositionTexture_uColor_vert_00bc4928 LIFT_DATA_AT(0xac4928)
#define PTR_ccPositionTexture_uColor_frag_00bc1a28 LIFT_DATA_AT(0xac1a28)
#define PTR_ccPositionTextureA8Color_vert_00bc1970 LIFT_DATA_AT(0xac1970)
#define PTR_ccPositionTextureA8Color_frag_00bc1260 LIFT_DATA_AT(0xac1260)
#define PTR_ccPositionColorLengthTexture_vert_00bc5bb0 LIFT_DATA_AT(0xac5bb0)
#define PTR_ccPositionColorLengthTexture_frag_00bc4378 LIFT_DATA_AT(0xac4378)
#define PTR_ccLabel_vert_00bc0638 LIFT_DATA_AT(0xac0638)
#define PTR_ccLabelDistanceFieldNormal_frag_00bc5e10 LIFT_DATA_AT(0xac5e10)
#define PTR_ccLabelDistanceFieldGlow_frag_00bc5ee8 LIFT_DATA_AT(0xac5ee8)
#define PTR_ccPositionTexture_GrayScale_frag_00bc31e0 LIFT_DATA_AT(0xac31e0)
#define PTR_ccLabelNormal_frag_00bc2548 LIFT_DATA_AT(0xac2548)
#define PTR_ccLabelOutline_frag_00bc5c40 LIFT_DATA_AT(0xac5c40)
#define PTR_cc3D_PositionTex_vert_00bc5f00 LIFT_DATA_AT(0xac5f00)
#define PTR_cc3D_Color_frag_00bc2870 LIFT_DATA_AT(0xac2870)
#define PTR_cc3D_ColorTex_frag_00bc3508 LIFT_DATA_AT(0xac3508)
#define PTR_cc3D_SkinPositionTex_vert_00bc40a8 LIFT_DATA_AT(0xac40a8)
#define PTR_cc3D_Particle_vert_00bc4a00 LIFT_DATA_AT(0xac4a00)
#define PTR_cc3D_Particle_tex_frag_00bc1768 LIFT_DATA_AT(0xac1768)
#define PTR_cc3D_Particle_color_frag_00bc2e30 LIFT_DATA_AT(0xac2e30)
#define PTR_cc3D_Skybox_vert_00bc3bb0 LIFT_DATA_AT(0xac3bb0)
#define PTR_cc3D_Skybox_frag_00bc1e48 LIFT_DATA_AT(0xac1e48)
#define PTR_cc3D_Terrain_vert_00bc30b8 LIFT_DATA_AT(0xac30b8)
#define PTR_cc3D_Terrain_frag_00bc4d08 LIFT_DATA_AT(0xac4d08)
#define PTR_ccCameraClearVert_00bc1aa8 LIFT_DATA_AT(0xac1aa8)
#define PTR_ccCameraClearFrag_00bc5e70 LIFT_DATA_AT(0xac5e70)
#define PTR_ccETC1ASPositionTextureColor_frag_00bc3f70 LIFT_DATA_AT(0xac3f70)
#define PTR_ccETC1ASPositionTextureGray_frag_00bc1c88 LIFT_DATA_AT(0xac1c88)

// Typed GLProgram entry points. Their generated thunks live in native_port/lift/generated.
void cocos2d_GLProgram_reset(GLProgram *self);
void cocos2d_GLProgram_initWithByteArrays(GLProgram *self, char *vert, char *frag);
bool cocos2d_GLProgram_link(GLProgram *self);
void cocos2d_GLProgram_updateUniforms(GLProgram *self);

// PTR_ data slots hold a pointer to a char* (the string table entry), so the text is one level further.
static char *slot_string(void *slot) {
    return *reinterpret_cast<char **>(*reinterpret_cast<void **>(slot));
}

static void link_and_update(GLProgram *p) {
    cocos2d_GLProgram_link(p);
    cocos2d_GLProgram_updateUniforms(p);
}

// The program map sits at cache+0x10 in the libc++ layout that ndk_umap models. Lookups must go through ndk_umap
// (not a host std::unordered_map), which the loader also uses to insert.
static GLProgram *lookup_program(GLProgramCache *cache, void *keySlot) {
    auto *table = reinterpret_cast<ndk_umap::Table *>(reinterpret_cast<unsigned char *>(cache) + 0x10);
    std::string key(slot_string(keySlot));
    auto *entry = ndk_umap::find<std::string, GLProgram *>(table, key, ndk_umap::hash_of(key));
    return entry ? entry->value : nullptr;
}

static std::string light_define() {
    void *cfg = reinterpret_cast<void *>(lift_icall(&PTR_getInstance_00bbcde8));
    long dir = lift_icall(&PTR_getMaxSupportDirLightInShader_00bb5638, cfg);
    long point = lift_icall(&PTR_getMaxSupportPointLightInShader_00bbe800, cfg);
    long spot = lift_icall(&PTR_getMaxSupportSpotLightInShader_00bb2a50, cfg);
    char buf[0xff];
    std::snprintf(buf, sizeof buf,
                  "\n#define MAX_DIRECTIONAL_LIGHT_NUM %d \n\n#define MAX_POINT_LIGHT_NUM %d \n\n#define MAX_SPOT_LIGHT_NUM %d \n",
                  (int)dir, (int)point, (int)spot);
    return std::string(buf);
}

// The define block comes first, then the normal-mapping define, then the shader source.
static void build_program(GLProgram *p, void *vertSlot, void *fragSlot, bool normalMapping) {
    std::string define = light_define();
    if (normalMapping) {
        define += "\n#define USE_NORMAL_MAPPING 1 \n";
    }
    std::string vert = define + slot_string(vertSlot);
    std::string frag = define + slot_string(fragSlot);
    cocos2d_GLProgram_initWithByteArrays(p, &vert[0], &frag[0]);
    link_and_update(p);
}

void cocos2d_GLProgramCache_loadDefaultGLProgram(GLProgramCache *, GLProgram *p, int id) {
    void *vert = &PTR_ccPositionTextureColor_noMVP_vert_00bc5250;
    void *frag = &PTR_ccPositionColor_frag_00bc48e0;
    switch (id) {
    case 0x0:
        vert = &PTR_ccPositionTextureColor_vert_00bc08a8;
        frag = &PTR_ccPositionTextureColor_frag_00bc2938;
        break;
    case 0x1:
        frag = &PTR_ccPositionTextureColor_noMVP_frag_00bc50d8;
        break;
    case 0x2:
        vert = &PTR_ccPositionTextureColor_vert_00bc08a8;
        frag = &PTR_ccPositionTextureColorAlphaTest_frag_00bbfeb0;
        break;
    case 0x3:
        frag = &PTR_ccPositionTextureColorAlphaTest_frag_00bbfeb0;
        break;
    case 0x4:
        vert = &PTR_ccPositionColor_vert_00bc0970;
        break;
    case 0x5:
        vert = &PTR_ccPositionColorTextureAsPointsize_vert_00bc4b08;
        break;
    case 0x6:
        break;
    case 0x7:
        vert = &PTR_ccPositionTexture_vert_00bc2d50;
        frag = &PTR_ccPositionTexture_frag_00bc0f38;
        break;
    case 0x8:
        vert = &PTR_ccPositionTexture_uColor_vert_00bc4928;
        frag = &PTR_ccPositionTexture_uColor_frag_00bc1a28;
        break;
    case 0x9:
        vert = &PTR_ccPositionTextureA8Color_vert_00bc1970;
        frag = &PTR_ccPositionTextureA8Color_frag_00bc1260;
        break;
    case 0xa: {
        cocos2d_GLProgram_initWithByteArrays(p, slot_string(&PTR_ccPosition_uColor_vert_00bc5a38),
                                             slot_string(&PTR_ccPosition_uColor_frag_00bc5720));
        std::string attrib("aVertex");
        lift_icall(&PTR_bindAttribLocation_00bbc738, p, &attrib, 0u);
        link_and_update(p);
        return;
    }
    case 0xb:
        vert = &PTR_ccPositionColorLengthTexture_vert_00bc5bb0;
        frag = &PTR_ccPositionColorLengthTexture_frag_00bc4378;
        break;
    case 0xc:
        vert = &PTR_ccLabel_vert_00bc0638;
        frag = &PTR_ccLabelDistanceFieldNormal_frag_00bc5e10;
        break;
    case 0xd:
        vert = &PTR_ccLabel_vert_00bc0638;
        frag = &PTR_ccLabelDistanceFieldGlow_frag_00bc5ee8;
        break;
    case 0xe:
        frag = &PTR_ccPositionTexture_GrayScale_frag_00bc31e0;
        break;
    case 0xf:
        vert = &PTR_ccLabel_vert_00bc0638;
        frag = &PTR_ccLabelNormal_frag_00bc2548;
        break;
    case 0x10:
        vert = &PTR_ccLabel_vert_00bc0638;
        frag = &PTR_ccLabelOutline_frag_00bc5c40;
        break;
    case 0x11:
        vert = &PTR_cc3D_PositionTex_vert_00bc5f00;
        frag = &PTR_cc3D_Color_frag_00bc2870;
        break;
    case 0x12:
        vert = &PTR_cc3D_PositionTex_vert_00bc5f00;
        frag = &PTR_cc3D_ColorTex_frag_00bc3508;
        break;
    case 0x13:
        vert = &PTR_cc3D_SkinPositionTex_vert_00bc40a8;
        frag = &PTR_cc3D_ColorTex_frag_00bc3508;
        break;
    case 0x14:
        build_program(p, &PTR_cc3D_PositionNormalTex_vert_00bc4fe8, &PTR_cc3D_ColorNormal_frag_00bc1670, false);
        return;
    case 0x15:
        build_program(p, &PTR_cc3D_PositionNormalTex_vert_00bc4fe8, &PTR_cc3D_ColorNormalTex_frag_00bc39c0, false);
        return;
    case 0x16:
        build_program(p, &PTR_cc3D_SkinPositionNormalTex_vert_00bc2b60, &PTR_cc3D_ColorNormalTex_frag_00bc39c0, false);
        return;
    case 0x17:
        build_program(p, &PTR_cc3D_PositionNormalTex_vert_00bc4fe8, &PTR_cc3D_ColorNormalTex_frag_00bc39c0, true);
        return;
    case 0x18:
        build_program(p, &PTR_cc3D_SkinPositionNormalTex_vert_00bc2b60, &PTR_cc3D_ColorNormalTex_frag_00bc39c0, true);
        return;
    case 0x19:
        vert = &PTR_cc3D_Particle_vert_00bc4a00;
        frag = &PTR_cc3D_Particle_tex_frag_00bc1768;
        break;
    case 0x1a:
        vert = &PTR_cc3D_Particle_vert_00bc4a00;
        frag = &PTR_cc3D_Particle_color_frag_00bc2e30;
        break;
    case 0x1b:
        vert = &PTR_cc3D_Skybox_vert_00bc3bb0;
        frag = &PTR_cc3D_Skybox_frag_00bc1e48;
        break;
    case 0x1c:
        vert = &PTR_cc3D_Terrain_vert_00bc30b8;
        frag = &PTR_cc3D_Terrain_frag_00bc4d08;
        break;
    case 0x1d:
        vert = &PTR_ccCameraClearVert_00bc1aa8;
        frag = &PTR_ccCameraClearFrag_00bc5e70;
        break;
    case 0x1e:
        vert = &PTR_ccPositionTextureColor_vert_00bc08a8;
        frag = &PTR_ccETC1ASPositionTextureColor_frag_00bc3f70;
        break;
    case 0x1f:
        frag = &PTR_ccETC1ASPositionTextureColor_frag_00bc3f70;
        break;
    case 0x20:
        vert = &PTR_ccPositionTextureColor_vert_00bc08a8;
        // Falls through to 0x21 on purpose: both cases set frag.
    case 0x21:
        frag = &PTR_ccETC1ASPositionTextureGray_frag_00bc1c88;
        break;
    default:
        return;
    }
    cocos2d_GLProgram_initWithByteArrays(p, slot_string(vert), slot_string(frag));
    link_and_update(p);
}

namespace {
struct ShaderBlock {
    void *key;
    void *vert;
    void *frag;
    int loadId;
    bool reset;
};
}

// Rows follow the order of the reloadDefaultGLPrograms blocks. Rows with a loadId build through
// loadDefaultGLProgram instead of taking explicit sources. The table is built on first use: its
// entries hold data-image slot addresses, which are only valid after lift_data_base is set.
static const std::vector<ShaderBlock> &reload_blocks() {
    static const std::vector<ShaderBlock> kReloadBlocks = {
    {&PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_00bc4bb8, &PTR_ccPositionTextureColor_vert_00bc08a8, &PTR_ccPositionTextureColor_frag_00bc2938, -1, true},
    {&PTR_SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP_00bc1d38, &PTR_ccPositionTextureColor_noMVP_vert_00bc5250, &PTR_ccPositionTextureColor_noMVP_frag_00bc50d8, -1, true},
    {&PTR_SHADER_NAME_POSITION_TEXTURE_ALPHA_TEST_00bc3160, &PTR_ccPositionTextureColor_vert_00bc08a8, &PTR_ccPositionTextureColorAlphaTest_frag_00bbfeb0, -1, true},
    {&PTR_SHADER_NAME_POSITION_TEXTURE_ALPHA_TEST_NO_MV_00bc1bb8, &PTR_ccPositionTextureColor_noMVP_vert_00bc5250, &PTR_ccPositionTextureColorAlphaTest_frag_00bbfeb0, -1, true},
    {&PTR_SHADER_NAME_POSITION_COLOR_00bc5d00, &PTR_ccPositionColor_vert_00bc0970, &PTR_ccPositionColor_frag_00bc48e0, -1, true},
    {&PTR_SHADER_NAME_POSITION_COLOR_TEXASPOINTSIZE_00bc10b0, &PTR_ccPositionColorTextureAsPointsize_vert_00bc4b08, &PTR_ccPositionColor_frag_00bc48e0, -1, true},
    {&PTR_SHADER_NAME_POSITION_COLOR_NO_MVP_00bc4c48, &PTR_ccPositionTextureColor_noMVP_vert_00bc5250, &PTR_ccPositionColor_frag_00bc48e0, -1, false},
    {&PTR_SHADER_NAME_POSITION_TEXTURE_00bc45a0, &PTR_ccPositionTexture_vert_00bc2d50, &PTR_ccPositionTexture_frag_00bc0f38, -1, true},
    {&PTR_SHADER_NAME_POSITION_TEXTURE_U_COLOR_00bc3498, &PTR_ccPositionTexture_uColor_vert_00bc4928, &PTR_ccPositionTexture_uColor_frag_00bc1a28, -1, true},
    {&PTR_SHADER_NAME_POSITION_TEXTURE_A8_COLOR_00bc3248, &PTR_ccPositionTextureA8Color_vert_00bc1970, &PTR_ccPositionTextureA8Color_frag_00bc1260, -1, true},
    {&PTR_SHADER_NAME_POSITION_U_COLOR_00bc5e00, nullptr, nullptr, 0xa, true},
    {&PTR_SHADER_NAME_POSITION_LENGTH_TEXTURE_COLOR_00bc0810, &PTR_ccPositionColorLengthTexture_vert_00bc5bb0, &PTR_ccPositionColorLengthTexture_frag_00bc4378, -1, true},
    {&PTR_SHADER_NAME_LABEL_DISTANCEFIELD_NORMAL_00bc1180, &PTR_ccLabel_vert_00bc0638, &PTR_ccLabelDistanceFieldNormal_frag_00bc5e10, -1, true},
    {&PTR_SHADER_NAME_LABEL_DISTANCEFIELD_GLOW_00bc3a30, &PTR_ccLabel_vert_00bc0638, &PTR_ccLabelDistanceFieldGlow_frag_00bc5ee8, -1, true},
    {&PTR_SHADER_NAME_POSITION_GRAYSCALE_00bc4e58, &PTR_ccPositionTextureColor_noMVP_vert_00bc5250, &PTR_ccPositionTexture_GrayScale_frag_00bc31e0, -1, true},
    {&PTR_SHADER_NAME_LABEL_NORMAL_00bc1688, &PTR_ccLabel_vert_00bc0638, &PTR_ccLabelNormal_frag_00bc2548, -1, true},
    {&PTR_SHADER_NAME_LABEL_OUTLINE_00bc1ea0, &PTR_ccLabel_vert_00bc0638, &PTR_ccLabelOutline_frag_00bc5c40, -1, true},
    {&PTR_SHADER_3D_POSITION_00bc50b8, &PTR_cc3D_PositionTex_vert_00bc5f00, &PTR_cc3D_Color_frag_00bc2870, -1, true},
    {&PTR_SHADER_3D_POSITION_TEXTURE_00bc1c00, &PTR_cc3D_PositionTex_vert_00bc5f00, &PTR_cc3D_ColorTex_frag_00bc3508, -1, true},
    {&PTR_SHADER_3D_SKINPOSITION_TEXTURE_00bc5348, &PTR_cc3D_SkinPositionTex_vert_00bc40a8, &PTR_cc3D_ColorTex_frag_00bc3508, -1, true},
    {&PTR_SHADER_3D_POSITION_NORMAL_00bc5d30, nullptr, nullptr, 0x14, true},
    {&PTR_SHADER_3D_POSITION_NORMAL_TEXTURE_00bc0fe8, nullptr, nullptr, 0x15, true},
    {&PTR_SHADER_3D_SKINPOSITION_NORMAL_TEXTURE_00bc1888, nullptr, nullptr, 0x16, true},
    {&PTR_SHADER_3D_POSITION_BUMPEDNORMAL_TEXTURE_00bc52f0, nullptr, nullptr, 0x17, true},
    {&PTR_SHADER_3D_SKINPOSITION_BUMPEDNORMAL_TEXTURE_00bc20d0, nullptr, nullptr, 0x18, true},
    {&PTR_SHADER_3D_PARTICLE_TEXTURE_00bc1828, &PTR_cc3D_Particle_vert_00bc4a00, &PTR_cc3D_Particle_tex_frag_00bc1768, -1, true},
    {&PTR_SHADER_3D_PARTICLE_COLOR_00bc0ed8, &PTR_cc3D_Particle_vert_00bc4a00, &PTR_cc3D_Particle_color_frag_00bc2e30, -1, true},
    {&PTR_SHADER_3D_SKYBOX_00bc2278, &PTR_cc3D_Skybox_vert_00bc3bb0, &PTR_cc3D_Skybox_frag_00bc1e48, -1, true},
    {&PTR_SHADER_3D_TERRAIN_00bc21c8, &PTR_cc3D_Terrain_vert_00bc30b8, &PTR_cc3D_Terrain_frag_00bc4d08, -1, true},
    {&PTR_SHADER_CAMERA_CLEAR_00bc27a8, &PTR_ccCameraClearVert_00bc1aa8, &PTR_ccCameraClearFrag_00bc5e70, -1, true},
    };
    return kReloadBlocks;
}

void cocos2d_GLProgramCache_reloadDefaultGLPrograms(GLProgramCache *self) {
    for (const ShaderBlock &b : reload_blocks()) {
        GLProgram *p = lookup_program(self, b.key);
        if (b.reset) {
            cocos2d_GLProgram_reset(p);
        }
        if (b.loadId >= 0) {
            cocos2d_GLProgramCache_loadDefaultGLProgram(self, p, b.loadId);
            continue;
        }
        cocos2d_GLProgram_initWithByteArrays(p, slot_string(b.vert), slot_string(b.frag));
        link_and_update(p);
    }
}

// Rows the reload table cannot reach because they are created, not reloaded: the ETC1AS programs.
static const std::vector<ShaderBlock> &etc1as_create_blocks() {
    static const std::vector<ShaderBlock> kEtc1asCreateBlocks = {
    {&PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_COLOR_00bc4320, &PTR_ccPositionTextureColor_vert_00bc08a8, &PTR_ccETC1ASPositionTextureColor_frag_00bc3f70, -1, false},
    {&PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_COLOR_NO_MVP_00bc4cd0, &PTR_ccPositionTextureColor_noMVP_vert_00bc5250, &PTR_ccETC1ASPositionTextureColor_frag_00bc3f70, -1, false},
    {&PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_GRAY_00bbffa8, &PTR_ccPositionTextureColor_vert_00bc08a8, &PTR_ccETC1ASPositionTextureGray_frag_00bc1c88, -1, false},
    {&PTR_SHADER_NAME_ETC1AS_POSITION_TEXTURE_GRAY_NO_MVP_00bc2618, &PTR_ccPositionTextureColor_noMVP_vert_00bc5250, &PTR_ccETC1ASPositionTextureGray_frag_00bc1c88, -1, false},
    };
    return kEtc1asCreateBlocks;
}

// Creates a program for a block and records it in the cache's hash table at self+0x10.
// Unlike reload, the object is new, so there is no reset step. The constructor must run: it sets the Director
// pointer at +0xc8 that setUniformsForBuiltins reads.
static void create_program(GLProgramCache *self, const ShaderBlock &b) {
    GLProgram *p = reinterpret_cast<GLProgram *>(lift_new(0xd8));
    cocos2d_GLProgram_GLProgram(p);
    if (b.loadId >= 0) {
        cocos2d_GLProgramCache_loadDefaultGLProgram(self, p, b.loadId);
    } else {
        cocos2d_GLProgram_initWithByteArrays(p, slot_string(b.vert), slot_string(b.frag));
        link_and_update(p);
    }
    auto *table = reinterpret_cast<ndk_umap::Table *>(reinterpret_cast<unsigned char *>(self) + 0x10);
    ndk_umap::emplace_unique(table, std::string(slot_string(b.key)), p);
}

void cocos2d_GLProgramCache_loadDefaultGLPrograms(GLProgramCache *self) {
    for (const ShaderBlock &b : reload_blocks()) {
        create_program(self, b);
    }
    for (const ShaderBlock &b : etc1as_create_blocks()) {
        create_program(self, b);
    }
}

// GLProgramCache::getGLProgram(std::string const&) at ELF 0x770d0c. Returns null when the name is not cached.
// The guest string is an NDK libc++ blob, so it is converted to a host std::string before the lookup.
std::string lift_string_to_std(const void *blob);

static GLProgram *valk_GLProgramCache_getGLProgram(GLProgramCache *cache, const void *name) {
    auto *table = reinterpret_cast<ndk_umap::Table *>(reinterpret_cast<unsigned char *>(cache) + 0x10);
    const std::string key = lift_string_to_std(name);
    auto *entry = ndk_umap::find<std::string, GLProgram *>(table, key, ndk_umap::hash_of(key));
    return entry ? entry->value : nullptr;
}

static lift_fn_register lift_reg_gl_program_cache_get_gl_program(
    0x770d0cUL, reinterpret_cast<void *>(&valk_GLProgramCache_getGLProgram));
