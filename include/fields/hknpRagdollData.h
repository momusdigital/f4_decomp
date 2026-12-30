#pragma once
// The members of hknpRagdollData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpRagdollData
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_materials_m_data;   // 0x10
    int m_materials_m_size;   // 0x18
    int m_materials_m_capacityAndFlags;   // 0x1c
    void *m_motionProperties_m_data;   // 0x20
    int m_motionProperties_m_size;   // 0x28
    int m_motionProperties_m_capacityAndFlags;   // 0x2c
    void *m_motionCinfos_m_data;   // 0x30
    int m_motionCinfos_m_size;   // 0x38
    int m_motionCinfos_m_capacityAndFlags;   // 0x3c
    void *m_bodyCinfos_m_data;   // 0x40
    int m_bodyCinfos_m_size;   // 0x48
    int m_bodyCinfos_m_capacityAndFlags;   // 0x4c
    void *m_constraintCinfos_m_data;   // 0x50
    int m_constraintCinfos_m_size;   // 0x58
    int m_constraintCinfos_m_capacityAndFlags;   // 0x5c
    void *m_referencedObjects_m_data;   // 0x60
    int m_referencedObjects_m_size;   // 0x68
    int m_referencedObjects_m_capacityAndFlags;   // 0x6c
    void *m_name_m_stringAndFlag;   // 0x70
    void *m_skeleton_m_pntr;   // 0x78
    void *m_boneToBodyMap_m_data;   // 0x80
    int m_boneToBodyMap_m_size;   // 0x88
    int m_boneToBodyMap_m_capacityAndFlags;   // 0x8c
};
}
