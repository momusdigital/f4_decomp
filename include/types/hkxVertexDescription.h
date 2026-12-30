// hkxVertexDescription: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkxVertexDescription
{
public:
    // src: PC_PDB_2019
    enum DataUsage
    {
        HKX_DU_NONE,
        HKX_DU_POSITION,
        HKX_DU_COLOR,
        HKX_DU_NORMAL = 4,
        HKX_DU_TANGENT = 8,
        HKX_DU_BINORMAL = 0x10,
        HKX_DU_TEXCOORD = 0x20,
        HKX_DU_BLENDWEIGHTS = 0x40,
        HKX_DU_BLENDINDICES = 0x80,
        HKX_DU_USERDATA = 0x100,
    };

    void *getElementDecl(int, int);
    void *getElementDecl(int, int) const;
    unsigned int getByteSizeForType(int, int) const;

    __declspec(align(8)) uint8_t m_decls[0x10];   // hkArray<hkxVertexDescription::ElementDecl,hkContainerHeapAllocator>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
