// hkVariant: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;

struct hkVariant
{
public:
    void *m_object;   // 0x0
    const hkClass *m_class;   // 0x8
};   // 0x10
