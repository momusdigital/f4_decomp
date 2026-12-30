// hkbBlenderGeneratorInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbBlenderGeneratorInternalState : public hkReferencedObject
{
public:
    virtual ~hkbBlenderGeneratorInternalState();

    __declspec(align(8)) uint8_t m_childrenInternalStates[0x10];   // hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_sortedChildren[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x20
    float m_endIntervalWeight;   // 0x30
    int m_numActiveChildren;   // 0x34
    short m_beginIntervalIndex;   // 0x38
    short m_endIntervalIndex;   // 0x3a
    hkBool m_initSync;   // 0x3c
    hkBool m_doSubtractiveBlend;   // 0x3d
};   // 0x40
