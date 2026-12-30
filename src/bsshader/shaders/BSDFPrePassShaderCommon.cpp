// Functions of bsshader/shaders/BSDFPrePassShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>

// @f4 0x1428ddfd0  bsshader/shaders/BSDFPrePassShaderCommon.cpp:231
namespace ns_BSDFPrePassShaderMacros_Get {
// One preprocessor define handed to the shader compiler: a name and its value, the list ending with an
// all-null entry.
struct ShaderMacro
{
    const char* Name;        // 0x00
    const char* Definition;  // 0x08
};

extern char buffer_BSDFPrePassShaderCommon[20];         // text of the batch instance limit
extern const char* maxInstances_BSDFPrePassShaderCommon;      // points at that text once it is built
extern uint32_t S4_BSDFPrePassShaderCommon;         // bit 0: the text has been built
extern bool BSShaderManager_St_bDeferredRGBEmit;             // emissive output goes to its own render target

int snprintf_s_20(char* buffer, size_t bufferSize, const char* format, ...);

// Fills the define list for a lighting shader technique from its flag bits and returns the list.
ShaderMacro* BSDFPrePassShaderMacros_Get(uint32_t auiTechniqueID, ShaderMacro* apMacros)
{
    uint32_t count = 0;

    if (auiTechniqueID & 0x1)
    {
        count = 1;
        apMacros[0].Name = "VC";
        apMacros[0].Definition = "";
    }
    if (auiTechniqueID & 0x2)
    {
        apMacros[count].Name = "TEXTURE";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x4)
    {
        apMacros[count].Name = "SKINNED";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x8)
    {
        apMacros[count].Name = "NORMALS";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x10)
    {
        apMacros[count].Name = "BINORMAL_TANGENT";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x20)
    {
        apMacros[count].Name = "LANDSCAPE";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x40)
    {
        apMacros[count].Name = "EYE";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x80)
    {
        apMacros[count].Name = "GRASS";
        apMacros[count].Definition = "";
        ++count;
        apMacros[count].Name = "MAX_ACTOR_VEGETATION_COLLISION";
        apMacros[count].Definition = "4";
        ++count;
    }
    if (auiTechniqueID & 0x100)
    {
        apMacros[count].Name = "ALPHA_TEST";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x200)
    {
        apMacros[count].Name = "LOD_LANDSCAPE";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x400)
    {
        if (auiTechniqueID & 0x800000)
        {
            apMacros[count].Definition = "";
            apMacros[count].Name = "SPLINE";
            ++count;
        }
        else
        {
            apMacros[count].Definition = "";
            apMacros[count].Name = "TREE_ANIM";
            ++count;
        }
    }
    if (auiTechniqueID & 0x1000)
    {
        apMacros[count].Name = "CHARACTER_LIGHT_MASK";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x2000)
    {
        apMacros[count].Name = "MODELSPACENORMALS";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x4000)
    {
        apMacros[count].Name = "GLOWMAP";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x8000)
    {
        apMacros[count].Name = "BLEND";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x800)
    {
        if (auiTechniqueID & 0x10000)
        {
            apMacros[count].Definition = "";
            apMacros[count].Name = "SKEW_SPECULAR_ALPHA";
            ++count;
        }
        else
        {
            apMacros[count].Definition = "";
            apMacros[count].Name = "LOD_OBJECT_INSTANCED";
            ++count;
        }
    }
    if ((auiTechniqueID & 0x10000) && !(auiTechniqueID & 0x800))
    {
        apMacros[count].Name = "MENU_SCREEN";
        apMacros[count].Definition = "";
        ++count;
    }
    if ((auiTechniqueID & 0x800000) && !(auiTechniqueID & 0x400))
    {
        apMacros[count].Name = "PIPBOY_SCREEN";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x40000)
    {
        apMacros[count].Name = "SKIN_TINT";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x80000)
    {
        apMacros[count].Name = "TESSELLATE_DISP_HEIGHT";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x100000)
    {
        apMacros[count].Name = "TESSELLATE_DISP_NORMALS";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x200000)
    {
        apMacros[count].Name = "DISMEMBERMENT";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x400000)
    {
        apMacros[count].Name = "DISMEMBERMENT_MEATCUFF";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x1000000)
    {
        apMacros[count].Name = "ADDITIONAL_ALPHA_MASK";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x2000000)
    {
        apMacros[count].Name = "LAND_LOD_BLEND";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x8000000)
    {
        if (auiTechniqueID & 0x10000000)
        {
            apMacros[count].Name = "MERGE_INSTANCED";
            apMacros[count].Definition = "";
            ++count;
        }
        else
        {
            apMacros[count].Name = "INSTANCED";
            apMacros[count].Definition = "";
            ++count;
            if (!(S4_BSDFPrePassShaderCommon & 1))
            {
                S4_BSDFPrePassShaderCommon |= 1;
                snprintf_s_20(buffer_BSDFPrePassShaderCommon, sizeof(buffer_BSDFPrePassShaderCommon), "%u", 455);
                maxInstances_BSDFPrePassShaderCommon = buffer_BSDFPrePassShaderCommon;
            }
            apMacros[count].Definition = maxInstances_BSDFPrePassShaderCommon;
            apMacros[count].Name = "WIN32_MAX_BATCH_INSTANCES";
            ++count;
        }
    }
    else if (auiTechniqueID & 0x10000000)
    {
        apMacros[count].Definition = "";
        apMacros[count].Name = "COMBINED";
        ++count;
    }
    if (auiTechniqueID & 0x4000000)
    {
        apMacros[count].Name = "GRADIENT_REMAP";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x20000000)
    {
        apMacros[count].Name = "CLIP_VOLUME";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x40000000)
    {
        apMacros[count].Name = "BONE_TINTING";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x80000000)
    {
        apMacros[count].Name = "FACE";
        apMacros[count].Definition = "";
        ++count;
    }
    if (auiTechniqueID & 0x20000)
    {
        apMacros[count].Name = "HAIR";
        apMacros[count].Definition = "";
        ++count;
    }
    if (BSShaderManager_St_bDeferredRGBEmit)
    {
        apMacros[count].Name = "RGBEMIT";
        apMacros[count].Definition = "";
        ++count;
    }
    apMacros[count].Name = "MOTION_VECTORS";
    apMacros[count].Definition = "";
    const uint32_t end = count + 1;
    apMacros[end].Name = NULL;
    apMacros[end].Definition = NULL;
    return apMacros;
}
}   // namespace ns_BSDFPrePassShaderMacros_Get

// @f4 0x1428de4c0  bsshader/shaders/BSDFPrePassShaderCommon.cpp:390
uint32_t BSDFPrePassShaderMacros_GetVertexShaderID(uint32_t flags)
{
    flags &= 0xffff2fff;
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    return flags;
}

// @f4 0x1428de4f0  bsshader/shaders/BSDFPrePassShaderCommon.cpp:406
uint32_t BSDFPrePassShaderMacros_GetHullShaderID(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}

// @f4 0x1428de520  bsshader/shaders/BSDFPrePassShaderCommon.cpp:422
uint32_t BSDFPrePassShaderMacros_GetDomainShaderID(uint32_t flags)
{
    if ((flags & 0x10000) && (flags & 0x800))
        flags &= 0xfffef7ff;
    if ((flags & 0x80000) || (flags & 0x100000))
        return flags;
    return 0;
}

// @f4 0x1428de550  bsshader/shaders/BSDFPrePassShaderCommon.cpp:438
uint32_t BSDFPrePassShaderMacros_GetPixelShaderID(uint32_t value)
{
    return value & 0xffffefe7;
}

// @f4 0x1428de560  bsshader/shaders/BSDFPrePassShaderCommon.cpp:449
// Reports a zero result for a lookup that found nothing.
int BSDFPrePassShaderMacros_GetShaderVersion(int handle)
{
    (void)handle;
    return 0;
}

// @f4 0x1428de570  bsshader/shaders/BSDFPrePassShaderCommon.cpp:325
extern unsigned char buffer_BSDFPrePassShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSDFPrePassShaderCommon_lambda_6a812fae_operator_call()
{
    snprintf_s_20(buffer_BSDFPrePassShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSDFPrePassShaderCommon;
}

// @f4 0x1428de5b0  bsshader/shaders/BSDFPrePassShaderCommon.cpp:329
extern unsigned char buffer_BSDFPrePassShaderCommon[];
void snprintf_s_20(void*, int, const char*, int);

void* BSDFPrePassShaderCommon_lambda_6a812fae_helper_func_cdecl()
{
    snprintf_s_20(buffer_BSDFPrePassShaderCommon, 0x14, "%u", 0x1c7);
    return buffer_BSDFPrePassShaderCommon;
}

// @f4 0x1428de600  VC/stdio.h:305
// Formats into a 20-character buffer.
int snprintf_s_20(char* buffer, size_t count, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    return _vsnprintf_s(buffer, 0x14, count, format, args);
}
