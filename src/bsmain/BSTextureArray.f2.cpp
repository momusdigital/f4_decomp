// Functions of bsmain/BSTextureArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x141ce5c60  bsmain/BSTextureArray.cpp:1135
// Reasoned: sets a value (stored as float) and marks the set dirty (0x58) when it changes.
struct Texture
{
    void BSTextureArray_Texture_SetLODLevel(uint32_t index, uint32_t value);

    uint8_t unk00[0x48];
    float*  pfLODLevel; // 0x48
    uint8_t unk50[8];
    bool    bDirty;  // 0x58
};

void Texture::BSTextureArray_Texture_SetLODLevel(uint32_t auiIndex, uint32_t auiLODLevel)
{
    float f = (float)auiLODLevel;
    if (f != pfLODLevel[auiIndex])
    {
        pfLODLevel[auiIndex] = f;
        bDirty = true;
    }
}
