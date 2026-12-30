// hkCustomAttributes: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkVariant;
class hkCustomAttributes
{
public:
    void *m_attributes;   // const hkCustomAttributes::Attribute *, 0x0
    int m_numAttributes;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const hkVariant *getAttribute(const char *) const;
};   // 0x10
