// Functions of bsshader/shaders/BSGrassShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142825230  bsshader/shaders/BSGrassShaderCommon.cpp:143
struct GrassParam {
    void* pcGeomFilename;         // 00
    void* b;         // 08
    void* c;         // 10
    uint32_t fWaveOffsetRange;      // 18
    float fWavePeriod;     // 1C
    uint32_t e;      // 20
};

// Initializes to zero with a scale of 1.
GrassParam* GrassParam_ctor(GrassParam* object)
{
    *reinterpret_cast<uint64_t*>(&object->fWavePeriod) = 0x3F800000;
    object->b = 0;
    object->c = 0;
    object->pcGeomFilename = 0;
    object->fWaveOffsetRange = 0;
    return object;
}

// @f4 0x142825260  bsshader/shaders/BSGrassShaderCommon.cpp:165
struct ShaderMacro {
    const char* Name;
    const char* Definition;
};
ShaderMacro* BSGrassShaderMacros_Get(unsigned auiTechniqueID, ShaderMacro* apMacros)
{
    unsigned count = 0;
    switch (auiTechniqueID) {
    case 0:
        apMacros[count].Name = "VERTLIT";
        apMacros[count++].Definition = "";
        break;
    case 2:
        apMacros[count].Name = "SLOPE";
        apMacros[count++].Definition = "";
        break;
    case 3:
        apMacros[count].Name = "VERTLIT";
        apMacros[count++].Definition = "";
        apMacros[count].Name = "SLOPE";
        apMacros[count++].Definition = "";
        break;
    case 4:
        apMacros[count].Name = "VERTLIT";
        apMacros[count++].Definition = "";
        apMacros[count].Name = "SLOPE";
        apMacros[count++].Definition = "";
        apMacros[count].Name = "BILLBOARD";
        apMacros[count++].Definition = "";
        break;
    case 5:
        apMacros[count].Name = "BILLBOARD";
        apMacros[count++].Definition = "";
        break;
    case 6:
        apMacros[count].Name = "SLOPE";
        apMacros[count++].Definition = "";
        apMacros[count].Name = "BILLBOARD";
        apMacros[count++].Definition = "";
        break;
    case 7:
        apMacros[count].Name = "VERTLIT";
        apMacros[count++].Definition = "";
        apMacros[count].Name = "SLOPE";
        apMacros[count++].Definition = "";
        apMacros[count].Name = "BILLBOARD";
        apMacros[count++].Definition = "";
    case 8:
        apMacros[count].Name = "RENDER_DEPTH";
        apMacros[count++].Definition = "";
        break;
    }
    apMacros[count].Name = 0;
    apMacros[count].Definition = 0;
    return apMacros;
}

// @f4 0x142825470  bsshader/shaders/BSGrassShaderCommon.cpp:229
int BSGrassShaderMacros_GetVertexShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x142825480  bsshader/shaders/BSGrassShaderCommon.cpp:235
int BSGrassShaderMacros_GetPixelShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x142825490  bsshader/shaders/BSGrassShaderCommon.cpp:241
int BSGrassShaderMacros_GetShaderVersion(void* self) { return 9; }
