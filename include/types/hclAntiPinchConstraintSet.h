// hclAntiPinchConstraintSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"

class hclClothInstance;
class hclSimClothInstance;

class hclAntiPinchConstraintSet : public hclConstraintSet
{
public:
    virtual ~hclAntiPinchConstraintSet();
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;

    __declspec(align(8)) uint8_t m_perParticleData[0x10];   // hkArray<hclAntiPinchConstraintSet::PerParticle,hkContainerHeapAllocator>, 0x20
    float m_toAnimPeriod;   // 0x30
    float m_toSimPeriod;   // 0x34
    float m_toSimMaxDistance;   // 0x38
    unsigned int m_referenceMeshBufferIdx;   // 0x3c
};   // 0x40
