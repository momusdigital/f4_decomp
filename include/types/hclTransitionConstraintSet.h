// hclTransitionConstraintSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"

class hclBufferUsageTracker;
class hclClothInstance;
class hclSimClothInstance;
class hkReferencedObject;

class hclTransitionConstraintSet : public hclConstraintSet
{
public:
    virtual ~hclTransitionConstraintSet();
    virtual hkReferencedObject *createInstanceData(const hclSimClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;

    __declspec(align(8)) uint8_t m_perParticleData[0x10];   // hkArray<hclTransitionConstraintSet::PerParticle,hkContainerHeapAllocator>, 0x20
    float m_toAnimPeriod;   // 0x30
    float m_toAnimPlusDelayPeriod;   // 0x34
    float m_toSimPeriod;   // 0x38
    float m_toSimPlusDelayPeriod;   // 0x3c
    unsigned int m_referenceMeshBufferIdx;   // 0x40
};   // 0x48
