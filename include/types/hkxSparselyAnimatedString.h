// hkxSparselyAnimatedString: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkxSparselyAnimatedString : public hkReferencedObject
{
public:
    virtual ~hkxSparselyAnimatedString();

    __declspec(align(8)) uint8_t m_strings[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_times[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x20
};   // 0x30
