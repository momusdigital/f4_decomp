#pragma once
// The members of CstringArrayImplementation by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct CstringArrayImplementation
{
    char pad00[0x8];
    unsigned int m_memSizeAndExternalCount;   // 0x08
    int m_count;   // 0x0c
    void *m_data_m_data;   // 0x10
    int m_data_m_size;   // 0x18
    int m_data_m_capacityAndFlags;   // 0x1c
    void *m_world;   // 0x20
    void *m_type;   // 0x28
};
}
