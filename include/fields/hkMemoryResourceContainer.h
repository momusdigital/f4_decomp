#pragma once
// The members of hkMemoryResourceContainer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMemoryResourceContainer
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_name_m_stringAndFlag;   // 0x10
    void *m_parent;   // 0x18
    void *m_resourceHandles_m_data;   // 0x20
    int m_resourceHandles_m_size;   // 0x28
    int m_resourceHandles_m_capacityAndFlags;   // 0x2c
    void *m_children_m_data;   // 0x30
    int m_children_m_size;   // 0x38
    int m_children_m_capacityAndFlags;   // 0x3c
};
}
