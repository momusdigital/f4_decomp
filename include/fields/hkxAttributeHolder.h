#pragma once
// The members of hkxAttributeHolder by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkxAttributeHolder
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_attributeGroups_m_data;   // 0x10
    int m_attributeGroups_m_size;   // 0x18
    int m_attributeGroups_m_capacityAndFlags;   // 0x1c
};
}
