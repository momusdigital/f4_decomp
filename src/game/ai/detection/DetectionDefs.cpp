// Functions of game/ai/detection/DetectionDefs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x140f5f440  game/ai/detection/DetectionDefs.cpp:30
class DetectionLevels {
public:
    short sVisualLevel;
    short sSoundLevel;

    short GetMaxLevel() const {
        return sVisualLevel > sSoundLevel ? sVisualLevel : sSoundLevel;
    }

    bool IsOutrankedBy(DetectionLevels aOther) const {
        short myMax = GetMaxLevel();
        return aOther.GetMaxLevel() >= myMax;
    }

    bool Merge(DetectionLevels aDetectionLevel);
};

// src: PC_PDB_2019 0x140f5f440
bool DetectionLevels::Merge(DetectionLevels aDetectionLevel) {
    sVisualLevel = sVisualLevel > aDetectionLevel.sVisualLevel ? sVisualLevel : aDetectionLevel.sVisualLevel;
    sSoundLevel = sSoundLevel > aDetectionLevel.sSoundLevel ? sSoundLevel : aDetectionLevel.sSoundLevel;
    return (aDetectionLevel.sVisualLevel > 0 && aDetectionLevel.sVisualLevel >= sVisualLevel) || IsOutrankedBy(aDetectionLevel);
}

// @f4 0x140f5f4a0  game/ai/detection/DetectionDefs.cpp:41
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct BGSSaveGameBuffer {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void DetectionLevels_SaveGame(uint16_t* src, BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t edi = apSaveGameBuffer->iBufferPosition + 2;
    uint16_t bp = src[0];
    if (edi > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
    }
    uint32_t ecx = apSaveGameBuffer->iBufferPosition;
    uint8_t* rax = apSaveGameBuffer->Buffer;
    *reinterpret_cast<uint16_t*>(rax + ecx) = bp;
    apSaveGameBuffer->iBufferPosition = edi;
    uint16_t si = src[1];
    edi += 2;
    if (edi > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, edi);
    }
    uint32_t ecx2 = apSaveGameBuffer->iBufferPosition;
    uint8_t* rax2 = apSaveGameBuffer->Buffer;
    *reinterpret_cast<uint16_t*>(rax2 + ecx2) = si;
    apSaveGameBuffer->iBufferPosition = edi;
}

// @f4 0x140f5f520  game/ai/detection/DetectionDefs.cpp:49
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, const void* src, uint32_t a, uint32_t b);

extern "C" void DetectionLevels_LoadGame(void* self, void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, static_cast<uint8_t*>(self) + 2, 2, 2);
}

// @f4 0x140f5f570  game/ai/detection/DetectionDefs.cpp:59
uint32_t * DetectionFormulaData_ctor(uint32_t *self)

{

  *self = 0;

  self[1] = 0xff7fffff;

  *(uint64_t *)(self + 2) = 0;

  *(uint64_t *)(self + 4) = 0;

  *(uint64_t *)(self + 6) = 0;

  *(uint64_t *)(self + 8) = 0;

  *(uint64_t *)(self + 10) = 0;

  *(uint64_t *)(self + 0xc) = 0;

  *(uint64_t *)(self + 0xe) = 0;

  *(uint64_t *)(self + 0x10) = 0;

  *(uint64_t *)(self + 0x12) = 0;

  *(uint64_t *)(self + 0x14) = 0;

  *(uint64_t *)(self + 0x18) = 0;

  *(uint64_t *)(self + 0x1a) = 0;

  *(uint16_t *)(self + 0x1c) = 0;

  *(uint64_t *)(self + 0x16) = 0x3f800000;

  return self;

}

// @f4 0x140f5f5d0  game/ai/detection/DetectionDefs.cpp:64
class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    NiPoint3& operator=(const NiPoint3& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        return *this;
    }
};

extern NiPoint3 NiPoint3_ZERO;

// Search record built on the stack by its owner.
struct DetectionData
{
    uint32_t eLOSLocation;
    float fTimeStamp;
    void* links[10];
    float fTargetVisibility;
    uint32_t fVisualDetectionLevel;
    void* unk60;
    void* unk68;
    bool bCombatTarget;
    bool bFlying;
    NiPoint3 DetectedLocation;
    int16_t DetectionLevel_sVisualLevel;
    int16_t DetectionLevel_sSoundLevel;
    uint32_t eDetectionType;

    DetectionData* DetectionData_ctor_DetectionDefs();
};

// Constructor body: clears the record with the lowest score, unit scale, the default position and -1000 levels.
DetectionData* DetectionData::DetectionData_ctor_DetectionDefs()
{
    eLOSLocation = 0;
    float* slot = &fTimeStamp;
    *slot = -FLT_MAX;
    for (int i = 0; i < 10; ++i)
        links[i] = 0;
    fTargetVisibility = 1.0f;
    fVisualDetectionLevel = 0;
    unk60 = 0;
    unk68 = 0;
    bCombatTarget = false;
    bFlying = false;
    DetectedLocation = NiPoint3_ZERO;
    DetectionLevel_sVisualLevel = -1000;
    DetectionLevel_sSoundLevel = -1000;
    eDetectionType = 0;
    return this;
}
