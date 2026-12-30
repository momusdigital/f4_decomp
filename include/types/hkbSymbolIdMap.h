// hkbSymbolIdMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual ~hkbSymbolIdMap();
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;

    __declspec(align(8)) uint8_t m_internalToExternalMap[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_externalToInternalMap[0x10];   // hkPointerMap<int,int,hkContainerHeapAllocator>, 0x20
};   // 0x30
