// hkxEnum: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkResult;

class hkxEnum : public hkReferencedObject
{
public:
    virtual ~hkxEnum();
    hkResult getNameOfValue(int, const char **) const;
    hkResult getValueOfName(const char *, int *) const;

    __declspec(align(8)) uint8_t m_items[0x10];   // hkArray<hkxEnum::Item,hkContainerHeapAllocator>, 0x10
};   // 0x20
