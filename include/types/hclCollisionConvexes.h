// hclCollisionConvexes: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkAabb.h"

class hclCollisionConvexes : public hkReferencedObject
{
public:
    virtual ~hclCollisionConvexes();

    __declspec(align(8)) uint8_t m_convexes[0x10];   // hkArray<hclCollisionConvexes::Convex,hkContainerHeapAllocator>, 0x10
    hkAabb m_aabb;   // 0x20
};   // 0x40
