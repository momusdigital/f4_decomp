#pragma once
// The members of hkStorageSkinnedMeshShape by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkStorageSkinnedMeshShape
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_bonesBuffer_m_data;   // 0x10
    int m_bonesBuffer_m_size;   // 0x18
    int m_bonesBuffer_m_capacityAndFlags;   // 0x1c
    void *m_boneSets_m_data;   // 0x20
    int m_boneSets_m_size;   // 0x28
    int m_boneSets_m_capacityAndFlags;   // 0x2c
    void *m_boneSections_m_data;   // 0x30
    int m_boneSections_m_size;   // 0x38
    int m_boneSections_m_capacityAndFlags;   // 0x3c
    void *m_parts_m_data;   // 0x40
    int m_parts_m_size;   // 0x48
    int m_parts_m_capacityAndFlags;   // 0x4c
    void *m_name_m_stringAndFlag;   // 0x50
};
}
