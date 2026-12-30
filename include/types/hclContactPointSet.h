// hclContactPointSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclSimClothInstance;
class hkBool;

class hclContactPointSet
{
public:
    void apply(hclSimClothInstance *, float) const;

    void *m_contactPoints;   // hclContactPointSet::ContactPoint *, 0x0
    unsigned short *m_particleIndices;   // 0x8
    hkBool *m_contactEnabled;   // 0x10
    hkBool *m_particlePinched;   // 0x18
    signed char *m_contactPinchPriority;   // 0x20
    int m_numContactPoints;   // 0x28
};   // 0x30
