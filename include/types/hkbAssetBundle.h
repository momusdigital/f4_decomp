// hkbAssetBundle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkbAssetBundle : public hkReferencedObject
{
public:
    virtual ~hkbAssetBundle();

    __declspec(align(8)) uint8_t m_assets[0x10];   // hkArray<hkRefVariant,hkContainerHeapAllocator>, 0x10
    hkStringPtr m_name;   // 0x20
    uint8_t m_type[0x1];   // hkEnum<enum hkbAssetBundle::BundleType,signed char>, 0x28
};   // 0x30
