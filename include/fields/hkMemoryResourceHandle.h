#pragma once
// The members of hkMemoryResourceHandle by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMemoryResourceHandle
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_variant_m_pntr;   // 0x10
    void *m_name_m_stringAndFlag;   // 0x18
    void *m_references_m_data;   // 0x20
    int m_references_m_size;   // 0x28
    int m_references_m_capacityAndFlags;   // 0x2c
};
}
