#pragma once
// The members of hkDataClassDict by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkDataClassDict
{
    char pad00[0x8];
    unsigned int m_memSizeAndExternalCount;   // 0x08
    int m_count;   // 0x0c
    void *m_world;   // 0x10
    void *m_name_m_cached_m_pntr;   // 0x18
    int m_version;   // 0x20
    char pad24[0x4];
    void *m_parent_m_pntr;   // 0x28
    void *m_enums_m_data;   // 0x30
    int m_enums_m_size;   // 0x38
    int m_enums_m_capacityAndFlags;   // 0x3c
    void *m_memberInfo_m_data;   // 0x40
    int m_memberInfo_m_size;   // 0x48
    int m_memberInfo_m_capacityAndFlags;   // 0x4c
    void *m_hiddenMemberInfo_m_data;   // 0x50
    int m_hiddenMemberInfo_m_size;   // 0x58
    int m_hiddenMemberInfo_m_capacityAndFlags;   // 0x5c
};
}
