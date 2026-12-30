// hclStretchLinkConstraintSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"

class hclStretchLinkConstraintSet : public hclConstraintSet
{
public:
    virtual ~hclStretchLinkConstraintSet();

    __declspec(align(8)) uint8_t m_links[0x10];   // hkArray<hclStretchLinkConstraintSet::Link,hkContainerHeapAllocator>, 0x20
};   // 0x30
