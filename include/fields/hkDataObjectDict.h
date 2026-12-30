#pragma once
// The members of hkDataObjectDict by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkDataObjectDict
{
    char pad00[0x8];
    unsigned int m_memSizeAndExternalCount;   // 0x08
    int m_count;   // 0x0c
    void *m_class_m_pntr;   // 0x10
    void *m_memberData_m_data;   // 0x18
    int m_memberData_m_size;   // 0x20
    int m_memberData_m_capacityAndFlags;   // 0x24
    unsigned int m_createdDuringPatching;   // 0x28
    char pad2c[0x4];
};
}
