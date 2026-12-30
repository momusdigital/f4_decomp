// Functions of bsshader/shaders/BSEffectShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428df120  bsshader/shaders/BSEffectShaderCommon.cpp:29
extern uint8_t str_World[];
extern uint8_t str_WorldViewProj[];
extern uint8_t str_Bones[];
extern uint8_t str_EyePosition[];
extern uint8_t str_TexcoordOffset[];
extern uint8_t str_VertexAttribOffsets1[];
extern uint8_t str_VertexAttribOffsets2[];
extern uint8_t str_PreviousBones[];
extern uint8_t str_FalloffData[];
extern uint8_t str_SoftMaterialVSParams[];
extern uint8_t str_TexcoordOffsetMembrane[];
extern uint8_t str_SubTexOffset[];
extern uint8_t str_PosAdjust[];
extern uint8_t str_MatProj[];
extern uint8_t str_ScaleAdjust[];
extern uint8_t str_EnvcubeParticleOffset_RotationOffset[];
extern uint8_t str_EnvcubeCameraOffset_Alpha[];
extern uint8_t str_EnvcubeSize[];
extern uint8_t str_EnvcubeVelocity[];
extern uint8_t str_EyeCenterLeft[];
extern uint8_t str_EyeCenterRight[];
extern uint8_t str_OcclusionWorldViewProj[];
extern uint8_t str_Add_your_constant_to_BSXShaderVertexCons[];

uint8_t * BSEffectShaderVertexConstants_GetString(uint32_t auiIndex)

{
  switch(auiIndex) {
  case 0:
    return str_WorldViewProj;
  case 1:
    return str_World;
  case 2:
    return str_Bones;
  case 3:
    return str_PreviousBones;
  case 4:
    return str_EyePosition;
  case 5:
    return str_FalloffData;
  case 6:
    return str_SoftMaterialVSParams;
  case 7:
    return str_TexcoordOffset;
  case 8:
    return str_TexcoordOffsetMembrane;
  case 9:
    return str_SubTexOffset;
  case 10:
    return str_PosAdjust;
  case 0xb:
    return str_MatProj;
  case 0xc:
    return str_ScaleAdjust;
  case 0xd:
    return str_EnvcubeParticleOffset_RotationOffset;
  case 0xe:
    return str_EnvcubeCameraOffset_Alpha;
  case 0xf:
    return str_EnvcubeSize;
  case 0x10:
    return str_EnvcubeVelocity;
  case 0x11:
    return str_EyeCenterLeft;
  case 0x12:
    return str_EyeCenterRight;
  case 0x13:
    return str_VertexAttribOffsets1;
  case 0x14:
    return str_VertexAttribOffsets2;
  case 0x15:
    return str_OcclusionWorldViewProj;
  default:
    return str_Add_your_constant_to_BSXShaderVertexCons;
  }
}

// @f4 0x1428df260  bsshader/shaders/BSEffectShaderCommon.cpp:71
int BSEffectShaderVertexConstants_GetPerGeometryRegisterCount(uint32_t auiIndex) {
    switch (auiIndex) {
    case 0: return 4;
    case 21: return 4;
    case 4: return 1;
    case 10: return 1;
    case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: return 1;
    case 1: return 3;
    case 11: return 3;
    default: return 0;
    }
}

// @f4 0x1428df2f0  bsshader/shaders/BSEffectShaderCommon.cpp:112
// src: PC_PDB_2019 0x1428df2f0
namespace BSEffectShaderPixelConstants
{
const char* GetString(unsigned int auiIndex)
{
    switch (auiIndex)
    {
    case 18:
        return "BaseColor";
    case 19:
        return "BaseColorScale";
    case 0:
        return "PropertyColor";
    case 1:
        return "AlphaTestRef";
    case 2:
        return "MembraneRimColor";
    case 3:
        return "MembraneVars";
    case 4:
        return "PLightPositionX";
    case 5:
        return "PLightPositionY";
    case 6:
        return "PLightPositionZ";
    case 7:
        return "PSpotDirX";
    case 8:
        return "PSpotDirY";
    case 9:
        return "PSpotDirZ";
    case 10:
        return "PSpotPower";
    case 11:
        return "PSpotAngle";
    case 12:
        return "PLightingRadiusInverseSquared";
    case 13:
        return "PLightColorR";
    case 14:
        return "PLightColorG";
    case 15:
        return "PLightColorB";
    case 16:
        return "DLightColor";
    case 17:
        return "CameraData";
    case 20:
        return "LightingInfluence";
    case 21:
        return "EnvmapScale";
    case 22:
        return "PipboyParams";
    case 23:
        return "UIMaskRectParams";
    case 24:
        return "UIMaskRects";
    case 25:
        return "UIMaskRectColors";
    case 26:
        return "OcclusionMapSize";
    default:
        return "Add-your-constant-to-BSXShaderPixelConstants::GetString()";
    }
}
}

// @f4 0x1428df470  bsshader/shaders/BSEffectShaderCommon.cpp:153
uint32_t BSEffectShaderPixelConstants_GetSize(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0:  return 1;
    case 1:  return 1;
    case 2:  return 1;
    case 3:  return 1;
    case 4:  return 1;
    case 5:  return 1;
    case 6:  return 1;
    case 7:  return 1;
    case 8:  return 1;
    case 9:  return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    case 14: return 1;
    case 15: return 1;
    case 16: return 1;
    case 22: return 1;
    case 23: return 1;
    case 24: return 0x10;
    case 25: return 0x10;
    case 26: return 0;
    default: return 0;
    }
}

// @f4 0x1428df510  bsshader/shaders/BSEffectShaderCommon.cpp:194
extern const char str_Add_your_constant_to_BSXShaderSamplers_G[];

const char* BSEffectShaderSamplers_GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0: return "BaseSampler";
    case 1: return "NormalSampler";
    case 2: return "NoiseSampler";
    case 3: return "DepthSampler";
    case 4: return "GrayscaleSampler";
    case 5: return "EnvmapSampler";
    case 6: return "PipboyScreenSampler";
    case 7: return "EnvmapMaskSampler";
    case 8: return "OcclusionSampler";
    default: return str_Add_your_constant_to_BSXShaderSamplers_G;
    }
}

// @f4 0x1428df5b0  bsshader/shaders/BSEffectShaderCommon.cpp:228
struct ShaderMacro {
    const char* name;
    const char* definition;
};

ShaderMacro* BSEffectShaderMacros_Get(unsigned auiTechniqueID, ShaderMacro* apMacros)
{
    unsigned count = 0;
    if (auiTechniqueID & 0x1) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x2) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "SKINNED";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x4) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "TEXTURE";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x8) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "INDEXED_TEXTURE";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x10) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "FALLOFF";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x200000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "RGB_FALLOFF";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x20) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "ADDBLEND";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x40) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "MULTBLEND";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x80) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "PARTICLES";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x100) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "STRIP_PARTICLES";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x200) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "MEMBRANE";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x400) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "LIGHTING";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x800) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "PROJECTED_UV";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x1000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "SOFT";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x2000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "GRAYSCALE_TO_COLOR";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x4000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "GRAYSCALE_TO_ALPHA";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x8000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "IGNORE_TEX_ALPHA";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x10000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "MULTBLEND_DECAL";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x20000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "ALPHA_TEST";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x40000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "SKY_OBJECT";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x80000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "ENVMAP";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x100000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "PIPBOY_SCREEN";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x400000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "PARTICLE_DISTORTION";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x800000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "NORMALS";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x1000000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "ENVCUBE_RAIN";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x2000000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "ENVCUBE_SNOW";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x4000000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "EYE";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x8000000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "UI_MASK_RECTS";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x10000000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "DECAL";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x20000000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "MERGE_INSTANCED";
        macro.definition = "";
    }
    if (auiTechniqueID & 0x40000000) {
        ShaderMacro& macro = apMacros[count++];
        macro.name = "PREMULTIPLY_ALPHA";
        macro.definition = "";
    }
    apMacros[count].name = 0;
    apMacros[count].definition = 0;
    return apMacros;
}

// @f4 0x1428df990  bsshader/shaders/BSEffectShaderCommon.cpp:306
uint32_t BSEffectShaderMacros_GetVertexShaderID(uint32_t auiID)
{
    return auiID & 0xb7ff1fff;
}

// @f4 0x1428df9a0  bsshader/shaders/BSEffectShaderCommon.cpp:320
uint32_t BSEffectShaderMacros_GetPixelShaderID(uint32_t auiID)
{
    if ((auiID & 0x200) == 0)
        auiID &= 0xfffffffd;
    return auiID & 0xdffbffff;
}

// @f4 0x1428df9c0  bsshader/shaders/BSEffectShaderCommon.cpp:351
int BSEffectShaderMacros_GetShaderVersion(void* self) { return 27; }
