// Functions of bsshader/shaders/BSSkyShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>

// @f4 0x1428def90  bsshader/shaders/BSSkyShaderCommon.cpp:181
// Returns the index it was given unchanged.
int BSSkyShaderMacros_GetVertexShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428defa0  bsshader/shaders/BSSkyShaderCommon.cpp:187
// Returns the identifier it was given unchanged.
int BSSkyShaderMacros_GetPixelShaderID(unsigned int auiID)
{
    return auiID;
}

// @f4 0x1428defb0  bsshader/shaders/BSSkyShaderCommon.cpp:193
int BSSkyShaderMacros_GetShaderVersion(void* self) { return 15; }
