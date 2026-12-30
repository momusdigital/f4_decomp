#pragma once
// The members of hkaSkeleton by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkaSkeleton
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_name_m_stringAndFlag;   // 0x10
    void *m_parentIndices_m_data;   // 0x18
    int m_parentIndices_m_size;   // 0x20
    int m_parentIndices_m_capacityAndFlags;   // 0x24
    void *m_bones_m_data;   // 0x28
    int m_bones_m_size;   // 0x30
    int m_bones_m_capacityAndFlags;   // 0x34
    void *m_referencePose_m_data;   // 0x38
    int m_referencePose_m_size;   // 0x40
    int m_referencePose_m_capacityAndFlags;   // 0x44
    void *m_referenceFloats_m_data;   // 0x48
    int m_referenceFloats_m_size;   // 0x50
    int m_referenceFloats_m_capacityAndFlags;   // 0x54
    void *m_floatSlots_m_data;   // 0x58
    int m_floatSlots_m_size;   // 0x60
    int m_floatSlots_m_capacityAndFlags;   // 0x64
    void *m_localFrames_m_data;   // 0x68
    int m_localFrames_m_size;   // 0x70
    int m_localFrames_m_capacityAndFlags;   // 0x74
    void *m_partitions_m_data;   // 0x78
    int m_partitions_m_size;   // 0x80
    int m_partitions_m_capacityAndFlags;   // 0x84
};
}
