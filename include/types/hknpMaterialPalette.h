// hknpMaterialPalette: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hknpMaterialPalette : public hkReferencedObject
{
public:
    virtual ~hknpMaterialPalette();

    __declspec(align(8)) uint8_t m_entries[0x10];   // hkArray<hknpMaterialDescriptor,hkContainerHeapAllocator>, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x20
