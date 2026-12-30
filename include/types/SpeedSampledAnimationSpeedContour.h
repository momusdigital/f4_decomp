// SpeedSampledAnimationSpeedContour: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/AnimationSpeedContour.h"
#include "types/BSSpeedSampleStateData.h"

class NiBinaryStream;

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
public:
    virtual ~SpeedSampledAnimationSpeedContour();
    virtual void LoadBinaryImpl(NiBinaryStream &, const unsigned int);

    BSSpeedSampleStateData StoredSpeedData;   // 0x58
    __declspec(align(8)) uint8_t OptimalDirectionAndSpeedA[0x18];   // BSTArray<BSTTuple<float,float>,BSTArrayHeapAllocator>, 0x88
    bool DataZeroCentered;   // 0xa0
};   // 0xa8
