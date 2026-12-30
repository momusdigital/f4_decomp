#pragma once
// The members of hkProcessFactory by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkProcessFactory
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    int m_freeTag;   // 0x10
    char pad14[0x4];
    void *m_name2creationFunction_m_data;   // 0x18
    int m_name2creationFunction_m_size;   // 0x20
    int m_name2creationFunction_m_capacityAndFlags;   // 0x24
    void *m_criticalSection;   // 0x28
};
}
