// hkbClipTriggerArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    virtual ~hkbClipTriggerArray();

    __declspec(align(8)) uint8_t m_triggers[0x10];   // hkArray<hkbClipTrigger,hkContainerHeapAllocator>, 0x10
};   // 0x20
