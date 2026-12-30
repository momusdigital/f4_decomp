// hkClassEnum: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkCustomAttributes;
struct hkResult;
class hkStreamWriter;

class hkClass;
class hkClassEnum
{
public:
    const char *getName() const;
    hkResult getNameOfValue(int, const char **) const;
    hkResult getValueOfName(const char *, int *) const;
    void writeSignature(hkStreamWriter *) const;

    const char *m_name;   // 0x0
    void *m_items;   // const hkClassEnum::Item *, 0x8
    int m_numItems;   // 0x10
    hkCustomAttributes *m_attributes;   // 0x18
    __declspec(align(4)) uint8_t m_flags[0x4];   // hkFlags<enum hkClassEnum::FlagValues,unsigned int>, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
    unsigned int getSignature() const;
};   // 0x28
