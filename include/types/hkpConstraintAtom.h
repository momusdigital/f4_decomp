// hkpConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkpConstraintAtom
{
public:
    uint8_t m_type[0x2];   // hkEnum<enum hkpConstraintAtom::AtomType,unsigned short>, 0x0
};   // 0x2
