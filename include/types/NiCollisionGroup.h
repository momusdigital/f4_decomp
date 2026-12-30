// NiCollisionGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiCollisionGroup
{
public:
    __declspec(align(8)) uint8_t m_kColliders[0x18];   // NiTPrimitiveArray<NiCollisionGroup::Record *>, 0x0
    __declspec(align(8)) uint8_t m_kCollidees[0x18];   // NiTPrimitiveArray<NiCollisionGroup::Record *>, 0x18
};   // 0x30
