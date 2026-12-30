// Functions of shared/tesforms/gameplay/DecalData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x1404c48c0  shared/tesforms/gameplay/DecalData.cpp:31
// src: reasoned name - init of a bounds/limits record, returns the object

struct DecalData {
    float Data_fDecalMinWidth;      // 0x00
    float Data_fDecalMaxWidth;      // 0x04
    float Data_fDecalMinHeight;      // 0x08
    float Data_fDecalMaxHeight;      // 0x0c
    float Data_fDepth;     // 0x10
    float Data_fShininess;      // 0x14
    float Data_fParallaxScale;     // 0x18
    uint8_t  Data_cParallaxPasses;   // 0x1c
    uint8_t  Data_cFlags;  // 0x1d
    uint16_t reserved1e;
    uint32_t Data_iColor; // 0x20
};

DecalData* DecalData_ctor(DecalData* self)
{
    self->Data_fDecalMinHeight = 8.0f;
    self->Data_fDecalMaxHeight = 32.0f;
    self->Data_fDecalMinWidth = 8.0f;
    self->Data_fDecalMaxWidth = 32.0f;
    self->Data_cParallaxPasses = 0x48;
    self->Data_cFlags = 0;
    self->Data_fParallaxScale = 1.0f;
    self->Data_fDepth = 32.0f;
    self->Data_fShininess = 4.0f;
    self->Data_iColor = 0xffffffff;
    return self;
}

// @f4 0x1404c4910  shared/tesforms/gameplay/DecalData.cpp:46
// Does nothing (an empty override or callback).
void DecalData_dtor()
{
}

// @f4 0x1404c4920  shared/tesforms/gameplay/DecalData.cpp:63
void DecalData_Copy(uint64_t self, uint64_t apCopy)
{
    if (!(apCopy == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(apCopy);
        *reinterpret_cast<uint64_t*>(self) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(apCopy + 0x8);
        *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(apCopy + 0x10);
        *reinterpret_cast<uint64_t*>(self + 0x10) = value5;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(apCopy + 0x18);
        *reinterpret_cast<uint64_t*>(self + 0x18) = value7;
        const uint32_t value9 = *reinterpret_cast<const uint32_t*>(apCopy + 0x20);
        *reinterpret_cast<uint32_t*>(self + 0x20) = value9;
    }
}

// @f4 0x1404c4960  shared/tesforms/gameplay/DecalData.cpp:51
class DecalData;
class TESFile;
bool TESFile_GetChunkData_uint(TESFile* file, void* destination, uint32_t maxSize);

// src: BGSImpactData and BGSTextureSet load their DecalData from a 36-byte chunk.
bool LoadDecalData(DecalData& decal, TESFile* apFile)
{
    const uint32_t decalDataSize = 36;
    return TESFile_GetChunkData_uint(apFile, &decal, decalDataSize);
}

// @f4 0x1429d0be0  shared/tesforms/gameplay/DecalData.cpp:26
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_DecalData_DefaultDecalData();

void init_DecalData_DefaultDecalData()
{
    atexit_atonexit(atexit_DecalData_DefaultDecalData);
}

// @f4 0x142b6c0f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_DecalData_DefaultDecalData()
{
}
