// hclAntiPinchConstraintInstanceData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hclAntiPinchConstraintSet;

class hclAntiPinchConstraintInstanceData : public hkReferencedObject
{
public:
    virtual ~hclAntiPinchConstraintInstanceData();
    void step(float);

    __declspec(align(8)) uint8_t m_maxDistance[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_particleTimes[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_particleStates[0x10];   // hkArray<hkEnum<enum hclAntiPinchConstraintInstanceData::State,unsigned char>,hkContainerHe, 0x30
    const hclAntiPinchConstraintSet *m_owner;   // 0x40
};   // 0x48
