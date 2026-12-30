// hkbAnimationBindingSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbAnimationBindingSet : public hkReferencedObject
{
public:
    virtual ~hkbAnimationBindingSet();
    void clear();

    __declspec(align(8)) uint8_t m_bindings[0x10];   // hkArray<hkbAnimationBindingWithTriggers *,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_assetBundles[0x10];   // hkArray<hkRefPtr<hkbAssetBundle>,hkContainerHeapAllocator>, 0x20
};   // 0x30
