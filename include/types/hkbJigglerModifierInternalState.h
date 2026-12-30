// hkbJigglerModifierInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbJigglerModifierInternalState : public hkReferencedObject
{
public:
    virtual ~hkbJigglerModifierInternalState();

    __declspec(align(8)) uint8_t m_currentVelocitiesWS[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_currentPositions[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x20
    float m_timeStep;   // 0x30
    hkBool m_initNextModify;   // 0x34
};   // 0x38
