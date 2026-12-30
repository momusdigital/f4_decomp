// hclTransitionConstraintInstanceData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hclTransitionConstraintSet;

class hclTransitionConstraintInstanceData : public hkReferencedObject
{
public:
    virtual ~hclTransitionConstraintInstanceData();
    void forceAnimate();

    __declspec(align(8)) uint8_t m_maxDistance[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x10
    int m_state;   // 0x20
    float m_time;   // 0x24
    const hclTransitionConstraintSet *m_owner;   // 0x28
};   // 0x30
