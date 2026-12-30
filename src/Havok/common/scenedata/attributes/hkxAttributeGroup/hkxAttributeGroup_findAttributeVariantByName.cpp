#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Looking up an attribute's value by name in a scene attribute group: an empty variant when there is no such attribute.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkxAttribute
{
    hkxAttribute();

    hkStringPtr m_name;
    hkRefVariant m_value;
};

struct hkxAttributeGroup
{
    int findAttributeIndexByName(const char* name) const;
    hkRefVariant findAttributeVariantByName(const char* name) const;

    hkStringPtr m_name;
    hkArray<hkxAttribute, ContainerHeap> m_attributes;
};

// src: PC_PDB_2019 0x141a99cb0
hkRefVariant hkxAttributeGroup::findAttributeVariantByName(const char* name) const
{
    const int index = findAttributeIndexByName(name);
    hkVariant v;
    v.m_object = 0;
    v.m_class = 0;
    return (index < 0) ? hkRefVariant(v) : m_attributes[index].m_value;
}
