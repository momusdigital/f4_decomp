// Functions of bsshader/shaders/BSDFLightShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1428db980  bsshader/shaders/BSDFLightShaderCommon.cpp:31
// 0 for 0, otherwise the bit 1 << (value + 18).
uint32_t BSDFLightShaderCommonFeatures_ConvertFilterSettingToFeature(uint32_t auiSetting)
{
    if (!auiSetting) {
        return 0;
    }
    return 1 << (auiSetting + 18);
}

// @f4 0x1428db9a0  bsshader/shaders/BSDFLightShaderCommon.cpp:41
// BSDFLightShaderVertexConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSDFLightShaderVertexConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0:
        return "WorldViewProj";
    default:
        return "Add-your-constant-to-BSDFLightShaderVertexConstants::GetString()";
    }
}

// @f4 0x1428db9c0  bsshader/shaders/BSDFLightShaderCommon.cpp:54
// 4 for zero, 0 otherwise.
uint32_t BSDFLightShaderVertexConstants_GetSize(int32_t auiIndex)
{
    return auiIndex ? 0 : 4;
}

// @f4 0x1428db9e0  bsshader/shaders/BSDFLightShaderCommon.cpp:66
namespace BSDFLightShaderPixelConstants {
    const char* GetString(uint32_t index);
}

// Returns the shader constant name for a BSDF light pixel shader constant index.
// src: PC_PDB_2019 0x1428db9e0
const char* BSDFLightShaderPixelConstants::GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 1:
        return "LightVector";
    case 2:
        return "LightColor";
    case 3:
        return "LightAttenuation";
    case 4:
        return "ProjectedLightVector";
    case 5:
        return "SpotData";
    case 6:
        return "DirectionalAmbient";
    case 7:
        return "SplitDistances";
    case 8:
        return "FadeDistances";
    case 9:
        return "ShadowMapProj";
    case 10:
        return "ShadowSampleParam";
    case 11:
        return "ShadowWorldScale";
    case 12:
        return "ShadowFadeParam";
    case 13:
        return "ShadowLightParam";
    case 0:
        return "VPOSOffset";
    case 14:
        return "CharacterLightParams";
    case 15:
        return "DynamicResolutionParam";
    case 16:
        return "WorldRainLevel";
    default:
        return "Add-your-constant-to-BSDFLightShaderPixelConstants::GetString()";
    }
}

// @f4 0x1428dbae0  bsshader/shaders/BSDFLightShaderCommon.cpp:96
// Maps a type code (with its flag byte) to a category: 9 depends on flag bit 1
uint32_t BSDFLightShaderPixelConstants_GetSize(uint32_t auiIndex, uint8_t auiTechnique) {
    if (auiIndex == 9)
        return (auiTechnique & 2) | 4;
    switch (auiIndex) {
    case 0: case 1: case 2: case 3: case 4: case 5:
    case 7: case 8: case 10:
    case 12: case 13: case 14: case 15: case 16:
        return 1;
    case 6:
        return 4;
    case 9:
        return 6;
    case 11:
        return 2;
    default:
        return 0;
    }
}

// @f4 0x1428dbb70  bsshader/shaders/BSDFLightShaderCommon.cpp:135
extern unsigned char str_DiffuseAlbedoSpecPowSampler[];
extern unsigned char str_NormalSampler[];
extern unsigned char str_AmbientMatIDSampler[];
extern unsigned char str_DepthSampler[];
extern unsigned char str_ShadowMapSampler[];
extern unsigned char str_ShadowMapCompSampler[];
extern unsigned char str_AOSampler[];
extern unsigned char str_GoboSampler[];
extern unsigned char str_HDRLuminance[];
extern unsigned char str_Add_your_constant_to_BSDFLightShaderSamp[];

#if defined(__clang__) && defined(_WIN32)
// The result is a pointer. Visual C++ leaves all of it in rax; Clang cuts it to the declared type.
typedef unsigned __int64 Result;
Result BSDFLightShaderSamplers_GetString(uint64_t arg1)
    __asm__("?BSDFLightShaderSamplers_GetString@@YAI_K@Z");
#else
typedef unsigned int Result;
#endif
Result BSDFLightShaderSamplers_GetString(uint64_t auiIndex)
{
    switch (static_cast<uint32_t>(auiIndex)) {
    case 0: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_DiffuseAlbedoSpecPowSampler));
    }
    case 1: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_NormalSampler));
    }
    case 2: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_AmbientMatIDSampler));
    }
    case 3: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_DepthSampler));
    }
    case 4: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_ShadowMapSampler));
    }
    case 5: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_ShadowMapCompSampler));
    }
    case 6: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_AOSampler));
    }
    case 7: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_GoboSampler));
    }
    case 8: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_HDRLuminance));
    }
    default: {
        return static_cast<Result>(reinterpret_cast<uintptr_t>(str_Add_your_constant_to_BSDFLightShaderSamp));
    }
    }
}

// @f4 0x1428dbc10  bsshader/shaders/BSDFLightShaderCommon.cpp:160
// One keyword pair the light-keyword builder appends: a shader keyword and its
// value (the value is empty for boolean flags).  src: reasoned name from the
// keyword strings the builder emits.
struct LightKeyword {
    const char* keyword;
    const char* value;
};

extern unsigned char BSShaderManager_St_bDeferredRGBSpec;  // rgb specular keyword enabled

// Appends one keyword pair to the caller's list.  src: reasoned name.
inline void AddKeyword(LightKeyword* out, unsigned int& count, const char* keyword, const char* value)
{
    LightKeyword& slot = out[count++];
    slot.keyword = keyword;
    slot.value = value;
}

// Fills the caller's list with the shader keywords selected by a light's flag
// word and returns it.  src: reasoned name from the keyword strings it writes
// and the caller-supplied list it returns.
LightKeyword* BuildLightKeywordList(unsigned int auiTechniqueID, LightKeyword* apMacros)
{
    unsigned int count = 0;

    if (auiTechniqueID & 0x00000001) {
        AddKeyword(apMacros, count, "DIRECTIONAL", "");
    }
    if (auiTechniqueID & 0x00000002) {
        AddKeyword(apMacros, count, "DIRECTIONAL", "");
        AddKeyword(apMacros, count, "SHADOW", "");
    }
    if (auiTechniqueID & 0x00000004) {
        AddKeyword(apMacros, count, "POINTOMNI", "");
    }
    if (auiTechniqueID & 0x00000008) {
        AddKeyword(apMacros, count, "POINTOMNI", "");
        AddKeyword(apMacros, count, "SHADOW", "");
    }
    if (auiTechniqueID & 0x00002000) {
        AddKeyword(apMacros, count, "POINTOMNI", "");
        AddKeyword(apMacros, count, "HALFOMNI", "");
    }
    if (auiTechniqueID & 0x00000010) {
        AddKeyword(apMacros, count, "POINTOMNI", "");
        AddKeyword(apMacros, count, "SHADOW", "");
        AddKeyword(apMacros, count, "HALFOMNI", "");
    }
    if (auiTechniqueID & 0x00000020) {
        AddKeyword(apMacros, count, "POINTSPOT", "");
        AddKeyword(apMacros, count, "SHADOW", "");
    }
    if (auiTechniqueID & 0x00000140) {
        AddKeyword(apMacros, count, "OVERDRAW", "");
    }
    if (auiTechniqueID & 0x00000800) {
        AddKeyword(apMacros, count, "ATTENUATION_ONLY", "");
    } else if (auiTechniqueID & 0x00000200) {
        AddKeyword(apMacros, count, "SPECULAR", "");
    }
    if (auiTechniqueID & 0x00000400) {
        AddKeyword(apMacros, count, "SPOT", "");
    }
    if (auiTechniqueID & 0x00001000) {
        AddKeyword(apMacros, count, "GOBOPROJECTION", "");
    }
    if (auiTechniqueID & 0x00004000) {
        AddKeyword(apMacros, count, "IGNOREROUGHNESS", "");
    }
    if (auiTechniqueID & 0x00008000) {
        AddKeyword(apMacros, count, "IGNORERIM", "");
    }
    if (auiTechniqueID & 0x00020000) {
        AddKeyword(apMacros, count, "AMBIENT", "");
    }
    if (auiTechniqueID & 0x00040000) {
        AddKeyword(apMacros, count, "SHADOW_ONLY", "");
    }
    if (auiTechniqueID & 0x01000000) {
        AddKeyword(apMacros, count, "BLENDSPLIT", "");
    }
    if (auiTechniqueID & 0x00080000) {
        AddKeyword(apMacros, count, "FILTER_PCF1", "");
    } else if (auiTechniqueID & 0x00100000) {
        AddKeyword(apMacros, count, "FILTER_PCF9", "");
    } else if (auiTechniqueID & 0x00200000) {
        AddKeyword(apMacros, count, "FILTER_POISSON", "");
    } else if (auiTechniqueID & 0x00400000) {
        AddKeyword(apMacros, count, "FILTER_PCSS", "");
    } else if (auiTechniqueID & 0x00800000) {
        AddKeyword(apMacros, count, "FILTER_PCSSPOISSON", "");
    }
    if (auiTechniqueID & 0x04000000) {
        AddKeyword(apMacros, count, "CHARACTER_LIGHT", "");
    }
    if (BSShaderManager_St_bDeferredRGBSpec) {
        AddKeyword(apMacros, count, "RGBSPEC", "");
    }

    if (auiTechniqueID & 0x00010000) {
        AddKeyword(apMacros, count, "DIRSPLITS", "1");
    } else {
        AddKeyword(apMacros, count, "DIRSPLITS", (auiTechniqueID & 0x08000000) ? "3" : "2");
    }

    apMacros[count].keyword = 0;
    apMacros[count].value = 0;
    return apMacros;
}

// @f4 0x1428dbfb0  bsshader/shaders/BSDFLightShaderCommon.cpp:289
int BSDFLightShaderMacros_GetVertexShaderID()
{
    return 0;
}

// @f4 0x1428dbfc0  bsshader/shaders/BSDFLightShaderCommon.cpp:298
// name: caller BSDFLightShader::SetupTechnique

// src: reasoned name (clears the bits of a form's change flags that are not allowed to persist)
uint32_t BSDFLightShader_SanitizeTechniqueFlags(uint32_t auiID)
{
    if (auiID & 0x140)
        auiID &= 0xf801257f;
    if (!(auiID & 0x4003a))
        auiID &= 0xfc07ff7f;
    return auiID;
}

// @f4 0x1428dbff0  bsshader/shaders/BSDFLightShaderCommon.cpp:339
// Reports a zero result; the caller only reads the returned status.
int BSDFLightShaderMacros_GetShaderVersion(int status)
{
    (void)status;
    return 0;
}
