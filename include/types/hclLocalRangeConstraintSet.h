// hclLocalRangeConstraintSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"
#include "types/hkBool.h"

class hclBufferUsageTracker;
class hclClothInstance;
class hclSimClothInstance;

class hclLocalRangeConstraintSet : public hclConstraintSet
{
public:
    virtual ~hclLocalRangeConstraintSet();
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;

    __declspec(align(8)) uint8_t m_localConstraints[0x10];   // hkArray<hclLocalRangeConstraintSet::LocalConstraint,hkContainerHeapAllocator>, 0x20
    unsigned int m_referenceMeshBufferIdx;   // 0x30
    float m_stiffness;   // 0x34
    __declspec(align(4)) uint8_t m_shapeType[0x4];   // hkEnum<enum hclLocalRangeConstraintSet::ShapeType,unsigned int>, 0x38
    hkBool m_applyNormalComponent;   // 0x3c
};   // 0x40
