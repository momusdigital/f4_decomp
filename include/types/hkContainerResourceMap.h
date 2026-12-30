// hkContainerResourceMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkResourceMap.h"

class hkClass;

class hkContainerResourceMap : public hkResourceMap
{
public:
    virtual ~hkContainerResourceMap();
    virtual void *findObjectByName(const char *, const hkClass **) const;

    __declspec(align(8)) uint8_t m_resources[0x18];   // hkStringMap<hkResourceHandle *,hkContainerHeapAllocator>, 0x8
};   // 0x20
