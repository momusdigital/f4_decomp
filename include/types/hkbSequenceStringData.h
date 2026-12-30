// hkbSequenceStringData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbSequenceStringData : public hkReferencedObject
{
public:
    virtual ~hkbSequenceStringData();

    __declspec(align(8)) uint8_t m_eventNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_variableNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x20
};   // 0x30
