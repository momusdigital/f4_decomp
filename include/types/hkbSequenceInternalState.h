// hkbSequenceInternalState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkbSequenceInternalState : public hkReferencedObject
{
public:
    virtual ~hkbSequenceInternalState();

    __declspec(align(8)) uint8_t m_nextSampleEvents[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_nextSampleReals[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_nextSampleBools[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_nextSampleInts[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x40
    float m_time;   // 0x50
    hkBool m_isEnabled;   // 0x54
};   // 0x58
