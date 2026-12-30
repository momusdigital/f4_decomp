// hkSimplePropertyValue: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
struct hkSimplePropertyValue
{
public:
    void setReal(const float);

    unsigned __int64 m_data;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x8
