// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141981f20); algorithm per Havok 2014.1 SDK Common/Base/Container/Array/hkArray.inl:118 (copyFromArray, TypeIsClass).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;     // 0x0
        Item* m_prev;     // 0x8
        Item() {}
        Item(const Item&) {}
        Item& operator=(const Item&) { return *this; }
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];         // 0x20
        float m_scratch;    // 0x2c
        int m_refs;         // 0x30
        int m_index;        // 0x34
    };
};

template hkArrayBase<hkgpConvexHullImpl::Vertex>& hkArrayBase<hkgpConvexHullImpl::Vertex>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkgpConvexHullImpl::Vertex>& a, hkTrait::TypeIsClass);
