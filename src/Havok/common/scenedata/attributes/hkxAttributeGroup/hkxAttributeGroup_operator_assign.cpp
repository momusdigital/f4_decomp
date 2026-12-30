#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Assigning a scene attribute group: copy the name, empty the attribute list and insert the source's attributes.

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
    hkxAttributeGroup& operator=(const hkxAttributeGroup& other);

    hkStringPtr m_name;
    hkArray<hkxAttribute, ContainerHeap> m_attributes;
};

// The array's out-of-line insert, instantiated in another unit (this unit only calls it).
template <>
void hkArrayBase<hkxAttribute>::_insertAt(hkMemoryAllocator& alloc, int index, const hkxAttribute* p, int numtoinsert);

// src: PC_PDB_2019 0x141a99210
hkxAttributeGroup& hkxAttributeGroup::operator=(const hkxAttributeGroup& other)
{
    m_name = other.m_name;
    m_attributes.setSize(0);
    if (other.m_attributes.getSize())
        m_attributes.insertAt(0, other.m_attributes.begin(), other.m_attributes.getSize());
    return *this;
}
