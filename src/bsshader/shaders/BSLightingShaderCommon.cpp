// Functions of bsshader/shaders/BSLightingShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>

// @f4 0x1428bd460  bsshader/shaders/BSLightingShaderCommon.cpp:35
extern "C" const char str_Add_your_constant_to_BSLightingShaderVer[];

extern "C" const char* BSLightingShaderVertexConstants_GetString(uint32_t index)
{
    switch (index) {
    case 0: return "WorldViewProj";
    case 1: return "World";
    case 2: return "Bones";
    case 3: return "EyePosition";
    case 4: return "LandBlendParams";
    case 5: return "TexcoordOffset";
    case 6: return "TreeParams";
    case 7: return "IndexScale";
    case 8: return "HighDetailRange";
    case 9: return "TextureProj";
    case 10: return "LeftEyeCenter";
    case 11: return "RightEyeCenter";
    case 12: return "WorldMapOverlayParameters";
    default: return str_Add_your_constant_to_BSLightingShaderVer;
    }
}

// @f4 0x1428bd530  bsshader/shaders/BSLightingShaderCommon.cpp:60
// Maps a kind to a value (0 -> 4; 1,9 -> 3; 3,4,6 -> 1; anything else -> 0). Real names unknown.

int32_t BSLightingShaderVertexConstants_GetPerGeometryRegisterCount(uint32_t kind)
{
    switch (kind) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 9:
        return 3;
    case 3:
        return 1;
    case 4:
        return 1;
    case 6:
        return 1;
    case 2:
        return 0;
    case 5:
        return 0;
    case 7:
        return 0;
    case 8:
        return 0;
    case 10:
        return 0;
    case 11:
        return 0;
    case 12:
        return 0;
    default:
        return 0;
    }
}

// @f4 0x1428bd5a0  bsshader/shaders/BSLightingShaderCommon.cpp:86
namespace ns_BSLightingShaderPixelConstants_GetString {
extern const char str_PointLightPosition[];  // "PointLightPosition"
extern const char str_PointLightColor[];  // "PointLightColor"
extern const char str_DirLightDirection[];  // "DirLightDirection"
extern const char str_DirLightColor[];  // "DirLightColor"
extern const char str_DirectionalAmbient[];  // "DirectionalAmbient"
extern const char str_AmbientSpecularTintAndFresnelPower[];  // "AmbientSpecularTintAndFresnelPower"
extern const char str_MaterialData[];  // "MaterialData"
extern const char str_SpecularParam[];  // "SpecularParam"
extern const char str_ShadowSampleParam[];  // "ShadowSampleParam"
extern const char str_ShadowLightCounts[];  // "ShadowLightCounts"
extern const char str_DirShadowMapProj[];  // "DirShadowMapProj"
extern const char str_SplitDistances[];  // "SplitDistances"
extern const char str_AmbientColor[];  // "AmbientColor"
extern const char str_EmitColor[];  // "EmitColor"
extern const char str_SpecularColor[];  // "SpecularColor"
extern const char str_EnvmapData[];  // "EnvmapData"
extern const char str_ParallaxOccData[];  // "ParallaxOccData"
extern const char str_LODTexParams[];  // "LODTexParams"
extern const char str_MultiLayerParallaxData[];  // "MultiLayerParallaxData"
extern const char str_LightingEffectParams[];  // "LightingEffectParams"
extern const char str_MenuScreenParams[];  // "MenuScreenParams"
extern const char str_AlphaTestRef[];  // "AlphaTestRef"
extern const char str_VPOSOffset[];  // "VPOSOffset"
extern const char str_ProjectedUVParams[];  // "ProjectedUVParams"
extern const char str_ProjectedUVParams2[];  // "ProjectedUVParams2"
extern const char str_TintColor[];  // "TintColor"
extern const char str_WorldWetnessLevel[];  // "WorldWetnessLevel"
extern const char str_WorldRainLevel[];  // "WorldRainLevel"
extern const char str_SplitDistance[];  // "SplitDistance"
extern const char str_Add_your_constant_to_BSLightingShaderPix[];  // "Add-your-constant-to-BSLightingShaderPixelConstants::GetString"

namespace BSLightingShaderPixelConstants {

const char* GetString(unsigned int auiIndex)  // src: PC_PDB_2019 0x1428bd5a0
{
    switch (auiIndex)
    {
    case 0:  return str_PointLightPosition;   // PointLightPosition
    case 1:  return str_PointLightColor;   // PointLightColor
    case 2:  return str_DirLightDirection;   // DirLightDirection
    case 3:  return str_DirLightColor;   // DirLightColor
    case 4:  return str_DirectionalAmbient;   // DirectionalAmbient
    case 5:  return str_AmbientSpecularTintAndFresnelPower;   // AmbientSpecularTintAndFresnelPower
    case 6:  return str_MaterialData;   // MaterialData
    case 14: return str_SpecularParam;   // SpecularParam
    case 15: return str_ShadowSampleParam;   // ShadowSampleParam
    case 13: return str_ShadowLightCounts;   // ShadowLightCounts
    case 16: return str_DirShadowMapProj;   // DirShadowMapProj
    case 17: return str_SplitDistances;   // SplitDistances
    case 18: return str_AmbientColor;   // AmbientColor
    case 7:  return str_EmitColor;   // EmitColor
    case 25: return str_SpecularColor;   // SpecularColor
    case 19: return str_EnvmapData;   // EnvmapData
    case 20: return str_ParallaxOccData;   // ParallaxOccData
    case 24: return str_LODTexParams;   // LODTexParams
    case 26: return str_MultiLayerParallaxData;   // MultiLayerParallaxData
    case 27: return str_LightingEffectParams;   // LightingEffectParams
    case 28: return str_MenuScreenParams;   // MenuScreenParams
    case 8:  return str_AlphaTestRef;   // AlphaTestRef
    case 9:  return str_VPOSOffset;   // VPOSOffset
    case 10: return str_ProjectedUVParams;   // ProjectedUVParams
    case 11: return str_ProjectedUVParams2;   // ProjectedUVParams2
    case 21: return str_TintColor;   // TintColor
    case 22: return str_WorldWetnessLevel;   // WorldWetnessLevel
    case 23: return str_WorldRainLevel;   // WorldRainLevel
    case 12: return str_SplitDistance;   // SplitDistance
    default: return str_Add_your_constant_to_BSLightingShaderPix;   // Add-your-constant...
    }
}

}  // namespace BSLightingShaderPixelConstants
}   // namespace ns_BSLightingShaderPixelConstants_GetString

// @f4 0x1428bd730  bsshader/shaders/BSLightingShaderCommon.cpp:132
namespace ns_BSLightingShaderPixelConstants_GetSize {
namespace BSLightingShaderPixelConstants {
    unsigned int GetSize(unsigned int auiIndex, unsigned int auiTechnique);
}

// src: PC_PDB_2019 0x1428bd730
unsigned int BSLightingShaderPixelConstants::GetSize(unsigned int auiIndex, unsigned int auiTechnique)
{
    switch (auiIndex) {
    case 4:
        return 3;
    case 0:
        return 6;
    case 1:
        return 6;
    case 16:
        return 12;
    case 5:
        return 0;
    case 18:
        return 0;
    case 19:
        return 0;
    case 20:
        return 0;
    case 21:
        return 0;
    case 24:
        return 0;
    case 25:
        return 0;
    case 26:
        return 0;
    case 27:
        return 0;
    case 28:
        return 0;
    default:
        return 1;
    }
}
}   // namespace ns_BSLightingShaderPixelConstants_GetSize

// @f4 0x1428bd7f0  bsshader/shaders/BSLightingShaderCommon.cpp:169
struct ShaderMacro {
    const char* name;
    const char* definition;
};

ShaderMacro* BSLightingShaderMacros_Get(unsigned flags, ShaderMacro* macros)
{
    unsigned count = 0;
    if (flags & 0x1) {
        ShaderMacro& macro = macros[count++];
        macro.name = "VC";
        macro.definition = "";
    }
    if (flags & 0x2) {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKINNED";
        macro.definition = "";
    }
    if (flags & 0x4) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MODELSPACENORMALS";
        macro.definition = "";
    }
    if (flags & 0x8) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PROJECTED_UV";
        macro.definition = "";
    }
    if (flags & 0x10) {
        ShaderMacro& macro = macros[count++];
        macro.name = "ANISO_LIGHTING";
        macro.definition = "";
    }
    if (flags & 0x20) {
        ShaderMacro& macro = macros[count++];
        macro.name = "PIPBOY_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x80) {
        ShaderMacro& macro = macros[count++];
        macro.name = "MENU_SCREEN";
        macro.definition = "";
    }
    if (flags & 0x40) {
        ShaderMacro& macro = macros[count++];
        macro.name = "GRADIENT_REMAP";
        macro.definition = "";
    }
    switch ((flags >> 8) & 0x3f) {
    case 1: {
        ShaderMacro& macro = macros[count++];
        macro.name = "ENVMAP";
        macro.definition = "";
        break;
    }
    case 2: {
        ShaderMacro& macro = macros[count++];
        macro.name = "GLOWMAP";
        macro.definition = "";
        break;
    }
    case 3: {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARALLAX";
        macro.definition = "";
        break;
    }
    case 4: {
        ShaderMacro& macro = macros[count++];
        macro.name = "FACE";
        macro.definition = "";
        break;
    }
    case 5: {
        ShaderMacro& macro = macros[count++];
        macro.name = "SKIN_TINT";
        macro.definition = "";
        break;
    }
    case 6: {
        ShaderMacro& macro = macros[count++];
        macro.name = "HAIR";
        macro.definition = "";
        break;
    }
    case 7: {
        ShaderMacro& macro = macros[count++];
        macro.name = "PARALLAX_OCC";
        macro.definition = "";
        break;
    }
    case 14: {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTI_INDEX";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "SPARKLE";
        extraMacro.definition = "";
        break;
    }
    case 9: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODLANDSCAPE";
        macro.definition = "";
        break;
    }
    case 18: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODLANDSCAPE";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "LODLANDNOISE";
        extraMacro.definition = "";
        break;
    }
    case 13: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODOBJECTS";
        macro.definition = "";
        break;
    }
    case 15: {
        ShaderMacro& macro = macros[count++];
        macro.name = "LODOBJECTSHD";
        macro.definition = "";
        break;
    }
    case 11: {
        ShaderMacro& macro = macros[count++];
        macro.name = "MULTI_LAYER_PARALLAX";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "ENVMAP";
        extraMacro.definition = "";
        break;
    }
    case 12: {
        ShaderMacro& macro = macros[count++];
        macro.name = "TREE_ANIM";
        macro.definition = "";
        break;
    }
    case 16: {
        ShaderMacro& macro = macros[count++];
        macro.name = "EYE";
        macro.definition = "";
        break;
    }
    case 17: {
        ShaderMacro& macro = macros[count++];
        macro.name = "CLOUD";
        macro.definition = "";
        ShaderMacro& extraMacro = macros[count++];
        extraMacro.name = "INSTANCED";
        extraMacro.definition = "";
        break;
    }
    }
    macros[count].name = "DIRSPLITS";
    macros[count++].definition = "2";
    ShaderMacro& end = macros[count++];
    end.name = 0;
    end.definition = 0;
    return macros;
}

// @f4 0x1428bda90  bsshader/shaders/BSLightingShaderCommon.cpp:263
uint32_t BSLightingShaderMacros_GetVertexShaderID(uint32_t value)
{
    return value & 0x3f0f;
}

// @f4 0x1428bdaa0  bsshader/shaders/BSLightingShaderCommon.cpp:293
uint32_t BSLightingShaderMacros_GetHullShaderID(uint32_t value)
{
    return value;
}

// @f4 0x1428bdab0  bsshader/shaders/BSLightingShaderCommon.cpp:298
int BSLightingShaderMacros_GetDomainShaderID(int value)
{
    return value;
}

// @f4 0x1428bdac0  bsshader/shaders/BSLightingShaderCommon.cpp:281
// Reasoned: sets flag 1, and clears flag 2 unless flag 4 is set.
uint32_t BSLightingShaderMacros_GetPixelShaderID(uint32_t flags)
{
    if (!(flags & 4))
        flags &= ~2u;
    flags |= 1;
    return flags;
}

// @f4 0x1428bdae0  bsshader/shaders/BSLightingShaderCommon.cpp:304
uint32_t BSLightingShaderMacros_GetBaseID(uint32_t value)
{
    return value;
}

// @f4 0x1428bdaf0  bsshader/shaders/BSLightingShaderCommon.cpp:314
char* BSLightingShaderMacros_GetBaseIDName(unsigned flags, char* name, unsigned capacity)
{
    name[0] = '\0';
    if (flags == 0xffffffffu) {
        strcat_s(name, capacity, "Required ");
        return name;
    }

    switch ((flags >> 8) & 0x3f) {
    case 0:
        strcat_s(name, capacity, "None ");
        break;
    case 1:
        strcat_s(name, capacity, "EnvMap ");
        break;
    case 2:
        strcat_s(name, capacity, "Glowmap ");
        break;
    case 3:
        strcat_s(name, capacity, "Parallax ");
        break;
    case 4:
        strcat_s(name, capacity, "Face ");
        break;
    case 5:
        strcat_s(name, capacity, "SkinTint");
        break;
    case 6:
        strcat_s(name, capacity, "HairTint ");
        break;
    case 7:
        strcat_s(name, capacity, "ParallaxOcc ");
        break;
    case 9:
        strcat_s(name, capacity, "LODLand ");
        break;
    case 18:
        strcat_s(name, capacity, "LODLandNoise ");
        break;
    case 15:
        strcat_s(name, capacity, "LODObjectsHD ");
        break;
    case 11:
        strcat_s(name, capacity, "MultiLayerParallax ");
        break;
    case 14:
        strcat_s(name, capacity, "MultiIndexTriShapeSnow ");
        break;
    case 12:
        strcat_s(name, capacity, "TreeAnim ");
        break;
    case 16:
        strcat_s(name, capacity, "Eye ");
        break;
    case 17:
        strcat_s(name, capacity, "Cloud");
        break;
    case 20:
        strcat_s(name, capacity, "Dismember");
        break;
    default:
        strcat_s(name, capacity, "UNKNOWN ");
        break;
    }
    strcat_s(name, capacity, " - ");
    if (flags & 0x4)
        strcat_s(name, capacity, "Msn ");
    if (flags & 0x8)
        strcat_s(name, capacity, "Projuv ");
    if (flags & 0x10)
        strcat_s(name, capacity, "Aniso ");
    if (flags & 0x40)
        strcat_s(name, capacity, "GradientRemap ");
    return name;
}
