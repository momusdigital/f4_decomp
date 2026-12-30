// hkRootLevelContainer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;

class hkRootLevelContainer
{
public:
    static const hkClass &staticClass();
    void *findObjectByType(const char *, const void *) const;
    void *findObjectByName(const char *, const void *) const;

    __declspec(align(8)) uint8_t m_namedVariants[0x10];   // hkArray<hkRootLevelContainer::NamedVariant,hkContainerHeapAllocator>, 0x0
};   // 0x10
