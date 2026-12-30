// hclBendStiffnessConstraintSetMx: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"
#include "types/hkBool.h"

class hclClothInstance;
class hclSimClothInstance;
class hkSimdFloat32;
class hkVector4f;

class hclBendStiffnessConstraintSetMx : public hclConstraintSet
{
public:
    virtual ~hclBendStiffnessConstraintSetMx();
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;
    void _solveSingles(hkVector4f *, const hkSimdFloat32 &) const;
    void _solveSinglesRestPoseConfig(hkVector4f *, const hkSimdFloat32 &) const;

    __declspec(align(8)) uint8_t m_batches[0x10];   // hkArray<hclBendStiffnessConstraintSetMx::Batch,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_singles[0x10];   // hkArray<hclBendStiffnessConstraintSetMx::Single,hkContainerHeapAllocator>, 0x30
    hkBool m_useRestPoseConfig;   // 0x40
};   // 0x48
