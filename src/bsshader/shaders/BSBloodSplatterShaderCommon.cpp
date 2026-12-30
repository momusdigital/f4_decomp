// Functions of bsshader/shaders/BSBloodSplatterShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

// @f4 0x1428dc000  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:29
extern const char str_Add_your_constant_to_BSLightingShaderTec[];

// The name of texture slot index (0 "Splatter", 1 "Flare").
const char* BSBloodSplatterShaderTechniques_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "Splatter";
    case 1:
        return "Flare";
    }
    return str_Add_your_constant_to_BSLightingShaderTec;
}

// @f4 0x1428dc030  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:43
extern const char str_Add_your_constant_to_BSLightingShaderVer[];

// The name of constant index (0 "WorldViewProj", 1 "LightLoc", 2 "Ctrl").
const char* BSBloodSplatterShaderVertexConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "WorldViewProj";
    case 1:
        return "LightLoc";
    case 2:
        return "Ctrl";
    }
    return str_Add_your_constant_to_BSLightingShaderVer;
}

// @f4 0x1428dc070  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:58
// 4 for 0, 1 for 1 or 2, 0 otherwise.
uint32_t BSBloodSplatterShaderVertexConstants_GetSize(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return 4;
    case 1:
        return 1;
    case 2:
        return 1;
    }
    return 0;
}

// @f4 0x1428dc0a0  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:73
// BSBloodSplatterShaderPixelConstants_GetString: returns the name of a shader constant by its index; an index without a name gets the text asking
// for the constant to be added.

const char* BSBloodSplatterShaderPixelConstants_GetString(uint32_t auiIndex)
{
    switch (auiIndex)
    {
    case 0:
        return "Alpha";
    default:
        return "Add-your-constant-to-BSLightingShaderPixelConstants::GetString()";
    }
}

// @f4 0x1428dc0c0  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:86
// BSBloodSplatterShaderPixelConstants_GetSize: returns 1 when a_value is zero, otherwise 0.

int BSBloodSplatterShaderPixelConstants_GetSize(int auiIndex)
{
    return auiIndex == 0;
}

// @f4 0x1428dc0d0  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:99
extern const char str_Add_your_constant_to_BSLightingShaderSam[];

// The name of texture index (0 "BloodColor", 1 "BloodAlpha", 2 "FlareColor", 3 "FlareHDR").
const char* BSBloodSplatterShaderSamplers_GetString(uint32_t auiIndex)
{
    switch (auiIndex) {
    case 0:
        return "BloodColor";
    case 1:
        return "BloodAlpha";
    case 2:
        return "FlareColor";
    case 3:
        return "FlareHDR";
    }
    return str_Add_your_constant_to_BSLightingShaderSam;
}

// @f4 0x1428dc110  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:121
extern char str_empty[];
struct Names {
    const char* name;
    const char* detail;
    void* a;
    void* b;
};

// The names of decal pass index (0 SPLATTER, 1 FLARE; empty otherwise).
Names* BSBloodSplatterShaderMacros_Get(uint32_t auiTechniqueID, Names* apMacros)
{
    const char* name;
    switch (auiTechniqueID) {
    case 0:
        name = "SPLATTER";
        break;
    case 1:
        name = "FLARE";
        break;
    default:
        apMacros->name = str_empty;
        apMacros->detail = str_empty;
        apMacros->a = 0;
        apMacros->b = 0;
        return apMacros;
    }
    apMacros->name = name;
    apMacros->detail = str_empty;
    apMacros->a = 0;
    apMacros->b = 0;
    return apMacros;
}

// @f4 0x1428dc170  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:142
// Returns the value it was given unchanged.
int BSBloodSplatterShaderMacros_GetVertexShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428dc180  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:148
// Returns the handle it was given unchanged.
int BSBloodSplatterShaderMacros_GetPixelShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428dc190  bsshader/shaders/BSBloodSplatterShaderCommon.cpp:154
int BSBloodSplatterShaderMacros_GetShaderVersion(void* self) { return 1; }
