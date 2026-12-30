// hkbBehaviorGraphStringData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorGraphStringData();

    __declspec(align(8)) uint8_t m_eventNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_attributeNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_variableNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_characterPropertyNames[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x50
