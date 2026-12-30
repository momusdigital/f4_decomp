// Functions of bsshader/shaders/BSDistantTreeShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/ShaderMacro.h"

// @f4 0x1428df9d0  bsshader/shaders/BSDistantTreeShaderCommon.cpp:23
extern const char str_Add_your_constant_to_BSDistantTreeShader[];

// The name of slot index (0 "DistantTreeBlock", 1 "Depth").
const char* BSDistantTreeShaderTechniques_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "DistantTreeBlock";
    case 1:
        return "Depth";
    }
    return str_Add_your_constant_to_BSDistantTreeShader;
}

// @f4 0x1428dfa00  bsshader/shaders/BSDistantTreeShaderCommon.cpp:36
extern const char str_Add_your_constant_to_BSDistantTreeShader_2[];

const char* BSDistantTreeShaderVertexConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0: return "InstanceData";
    case 1: return "WorldViewProj";
    case 2: return "FogParam";
    case 3: return "FogNearColor";
    case 4: return "FogFarColor";
    case 5: return "DiffuseDir";
    case 6: return "IndexScale";
    }
    return str_Add_your_constant_to_BSDistantTreeShader_2;
}

// @f4 0x1428dfa80  bsshader/shaders/BSDistantTreeShaderCommon.cpp:54
// src: reasoned name (maps a small type code to its value; unknown codes give 0)
int BSDistantTreeShaderVertexConstants_GetSize(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 1:
        return 4;
    case 2:
        return 1;
    case 3:
        return 1;
    case 4:
        return 1;
    case 5:
        return 1;
    case 0:
        return 0x96;
    }
    return 0;
}

// @f4 0x1428dfad0  bsshader/shaders/BSDistantTreeShaderCommon.cpp:71
extern const char str_Add_your_constant_to_BSDistantTreeShader_3[];

// The name of constant index (0 "DiffuseColor", 1 "AmbientColor").
const char* BSDistantTreeShaderPixelConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "DiffuseColor";
    case 1:
        return "AmbientColor";
    }
    return str_Add_your_constant_to_BSDistantTreeShader_3;
}

// @f4 0x1428dfb00  bsshader/shaders/BSDistantTreeShaderCommon.cpp:84
// 1 for the values 0 and 1, 0 otherwise.
uint32_t BSDistantTreeShaderPixelConstants_GetSize(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return 1;
    case 1:
        return 1;
    }
    return 0;
}

// @f4 0x1428dfb20  bsshader/shaders/BSDistantTreeShaderCommon.cpp:97
// src: an error string in the executable names BSDistantTreeShaderSamplers::GetString().
class BSDistantTreeShaderSamplers
{
public:
    static const char* GetString(uint32_t index);
};

const char* BSDistantTreeShaderSamplers::GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0:
        return "Diffuse";
    default:
        return "Add-your-constant-to-BSDistantTreeShaderSamplers::GetString()";
    }
}

// @f4 0x1428dfb40  bsshader/shaders/BSDistantTreeShaderCommon.cpp:115

ShaderMacro* BSDistantTreeShaderMacros_Get(uint32_t auiTechniqueID, ShaderMacro* apMacros)
{
    uint32_t count = 0;
    if (auiTechniqueID == 1)
    {
        count = auiTechniqueID;
        apMacros[0].name = "RENDER_DEPTH";
        apMacros[0].value = "";
    }
    apMacros[count].name = 0;
    apMacros[count].value = 0;
    return apMacros;
}

// @f4 0x1428dfb80  bsshader/shaders/BSDistantTreeShaderCommon.cpp:129
// Returns the value it was given unchanged.
int BSDistantTreeShaderMacros_GetVertexShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428dfb90  bsshader/shaders/BSDistantTreeShaderCommon.cpp:135
// Returns the value it was given unchanged.
int BSDistantTreeShaderMacros_GetPixelShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428dfba0  bsshader/shaders/BSDistantTreeShaderCommon.cpp:141
int BSDistantTreeShaderMacros_GetShaderVersion(void* self) { return 7; }
