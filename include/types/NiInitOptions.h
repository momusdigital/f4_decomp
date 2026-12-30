// NiInitOptions: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAllocator;

class NiInitOptions
{
public:
    NiAllocator *GetAllocator() const;

    NiAllocator *m_pkAllocator;   // 0x0
    bool m_bAllocatedInternally;   // 0x8
};   // 0x10
