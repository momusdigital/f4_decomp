// hclStandardLinkConstraintSetMx: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"

class hclClothInstance;
class hclSimClothInstance;
class hkSimdFloat32;
class hkVector4f;

class hclStandardLinkConstraintSetMx : public hclConstraintSet
{
public:
    virtual ~hclStandardLinkConstraintSetMx();
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    void _solveSingles(hkVector4f *, const hkSimdFloat32 &) const;

    __declspec(align(8)) uint8_t m_batches[0x10];   // hkArray<hclStandardLinkConstraintSetMx::Batch,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_singles[0x10];   // hkArray<hclStandardLinkConstraintSetMx::Single,hkContainerHeapAllocator>, 0x30
};   // 0x40
