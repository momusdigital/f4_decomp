// hclBendStiffnessConstraintSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"
#include "types/hkBool.h"

class hclClothInstance;
class hclSimClothInstance;

class hclBendStiffnessConstraintSet : public hclConstraintSet
{
public:
    virtual ~hclBendStiffnessConstraintSet();
    virtual void apply(hclSimClothInstance *, const hclClothInstance *, int, float, bool) const;

    __declspec(align(8)) uint8_t m_links[0x10];   // hkArray<hclBendStiffnessConstraintSet::Link,hkContainerHeapAllocator>, 0x20
    hkBool m_useRestPoseConfig;   // 0x30
};   // 0x38
