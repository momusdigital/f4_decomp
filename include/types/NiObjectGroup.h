// NiObjectGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiObjectGroup
{
public:
    void *Allocate(unsigned int);
    void DecRefCount();
    void SetSize(unsigned int);
    unsigned int GetSize() const;

    unsigned int m_uiSize;   // 0x0
    void *m_pvBuffer;   // 0x8
    void *m_pvFree;   // 0x10
    unsigned int m_uiRefCount;   // 0x18
};   // 0x20
