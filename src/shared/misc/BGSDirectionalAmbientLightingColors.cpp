// Functions of shared/misc/BGSDirectionalAmbientLightingColors in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "BSSpinLock.h"
#include "fields/BGSDirectionalAmbientLightingColors.h"

class TESFile;
// @f4 0x14018b4c0  shared/misc/BGSDirectionalAmbientLightingColors.cpp:17
uint64_t * BGSDirectionalAmbientLightingColors_ctor(uint64_t *self)

{

  *self = 0xffffff00ffffff;

  self[1] = 0xffffff00ffffff;

  self[2] = 0xffffff00ffffff;

  *(uint32_t *)(self + 3) = 0;

  *(uint32_t *)&((fields::BGSDirectionalAmbientLightingColors *)self)->fFresnelPower = 0x3f800000;

  return self;

}

// @f4 0x14018b4f0  shared/misc/BGSDirectionalAmbientLightingColors.cpp:28
void TESFile_GetChunkData_uint(void*, void*, int);

void BGSDirectionalAmbientLightingColors_Load(void* apArg1, void* apFile)
{
    TESFile_GetChunkData_uint(apFile, apArg1, 0x20);
}

// @f4 0x14018b510  shared/misc/BGSDirectionalAmbientLightingColors.cpp:42
struct BGSDirectionalAmbientLightingColors
{
    void* first;        // 0x00
    void* second;       // 0x08
    void* third;        // 0x10
    uint32_t value;     // 0x18
    void Copy(const BGSDirectionalAmbientLightingColors& source);
};

// Copies the record.
void BGSDirectionalAmbientLightingColors::Copy(const BGSDirectionalAmbientLightingColors& aCopy)
{
    first = aCopy.first;
    second = aCopy.second;
    third = aCopy.third;
    value = aCopy.value;
}

// @f4 0x14018b540  shared/misc/BGSDirectionalAmbientLightingColors.cpp:48
extern "C" {
    int32_t memcmp_2(const void* param1, const void* param2, size_t param3);
}

bool BGSDirectionalAmbientLightingColors_Compare(const void* self, const void* aComp, const void* param_rdx)
{
    uint32_t compare_size = 0x20;
    int32_t result = memcmp_2(self, aComp, compare_size);

    return (result != 0);
}
