// hclBonePlanesConstraintSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"

class hclBonePlanesConstraintSet : public hclConstraintSet
{
public:
    virtual ~hclBonePlanesConstraintSet();

    __declspec(align(8)) uint8_t m_bonePlanes[0x10];   // hkArray<hclBonePlanesConstraintSet::BonePlane,hkContainerHeapAllocator>, 0x20
    unsigned int m_transformSetIndex;   // 0x30
};   // 0x38
