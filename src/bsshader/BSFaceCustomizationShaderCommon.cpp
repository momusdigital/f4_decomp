// Functions of bsshader/BSFaceCustomizationShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428defc0  bsshader/BSFaceCustomizationShaderCommon.cpp:31
extern const char str_Add_your_constant_to_BSFaceCustomization[];

// The name of constant index (0 "World", 1 "QuadTransform").
const char* BSFaceCustomizationShaderVertexConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "World";
    case 1:
        return "QuadTransform";
    }
    return str_Add_your_constant_to_BSFaceCustomization;
}

// @f4 0x1428deff0  bsshader/BSFaceCustomizationShaderCommon.cpp:44
// 4 for 0, 1 for 1, 0 otherwise.
uint32_t BSFaceCustomizationShaderVertexConstants_GetSize(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return 4;
    case 1:
        return 1;
    }
    return 0;
}

// @f4 0x1428df010  bsshader/BSFaceCustomizationShaderCommon.cpp:58
extern const char str_Add_your_constant_to_BSDFLightShaderPixe[];

const char* BSFaceCustomizationShaderPixelConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "Params";
    case 1:
        return "TextureFlags";
    case 2:
        return "TintColors";
    case 3:
        return "BlendMult";
    case 4:
        return "MapIndex";
    default:
        return str_Add_your_constant_to_BSDFLightShaderPixe;
    }
}

// @f4 0x1428df060  bsshader/BSFaceCustomizationShaderCommon.cpp:73
int BSFaceCustomizationShaderPixelConstants_GetSize(int auiIndex)
{
    switch (auiIndex) {
    case 0:
        return 1;
    case 1:
        return 0;
    case 2:
        return 0;
    case 3:
        return 0;
    case 4:
        return 0;
    default:
        return 0;
    }
}

// @f4 0x1428df080  bsshader/BSFaceCustomizationShaderCommon.cpp:91
extern const char str_Add_your_constant_to_BSFaceCustomization_2[];

const char* BSFaceCustomizationShaderSamplers_GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0:
        return "MaskSampler";
    case 1:
        return "DiffuseSampler";
    case 2:
        return "NormalSampler";
    case 3:
        return "SmoothSpecMaskSampler";
    case 4:
        return "ColorLookupSampler";
    default:
        return str_Add_your_constant_to_BSFaceCustomization_2;
    }
}

// @f4 0x1428df0d0  bsshader/BSFaceCustomizationShaderCommon.cpp:112
struct Obj {
    char m_pad[1];
};
void* BSFaceCustomizationShaderMacros_Get(Obj* auiTechniqueID, void** apMacros) { apMacros[0] = 0; apMacros[1] = 0; return apMacros; }

// @f4 0x1428df0f0  bsshader/BSFaceCustomizationShaderCommon.cpp:122
// Returns the value it was given unchanged.
int BSFaceCustomizationShaderMacros_GetVertexShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428df100  bsshader/BSFaceCustomizationShaderCommon.cpp:128
// Returns the value it was given unchanged.
int BSFaceCustomizationShaderMacros_GetPixelShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428df110  bsshader/BSFaceCustomizationShaderCommon.cpp:134
// Reports that no element was found.
int BSFaceCustomizationShaderMacros_GetShaderVersion(int value)
{
    (void)value;
    return 0;
}
