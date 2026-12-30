// hknpBSMaterialProperties: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
struct hknpBSMaterialProperties : public hkReferencedObject
{
public:
    virtual ~hknpBSMaterialProperties();

    __declspec(align(8)) uint8_t m_MaterialA[0x10];   // hkArray<hknpBSMaterial,hkContainerHeapAllocator>, 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    static void postFinish(void *);
};   // 0x20
