// hkProcessContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVisualDebugger;

class hkProcessContext
{
public:
    virtual ~hkProcessContext();
    virtual const char *getType();
    virtual void setOwner(hkVisualDebugger *);

    hkVisualDebugger *m_owner;   // 0x8
    __declspec(align(8)) uint8_t m_monitorStreamBegins[0x40];   // hkInplaceArray<char const *,6,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_monitorStreamEnds[0x40];   // hkInplaceArray<char const *,6,hkContainerHeapAllocator>, 0x50
};   // 0x90
