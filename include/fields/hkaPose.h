#pragma once
// The members of hkaPose by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkaPose
{
    void *m_skeleton;   // 0x00
    void *m_localPose_m_data;   // 0x08
    int m_localPose_m_size;   // 0x10
    int m_localPose_m_capacityAndFlags;   // 0x14
    void *m_modelPose_m_data;   // 0x18
    int m_modelPose_m_size;   // 0x20
    int m_modelPose_m_capacityAndFlags;   // 0x24
    void *m_boneFlags_m_data;   // 0x28
    int m_boneFlags_m_size;   // 0x30
    int m_boneFlags_m_capacityAndFlags;   // 0x34
    char m_modelInSync_m_bool;   // 0x38
    char m_localInSync_m_bool;   // 0x39
    char pad3a[0x6];
    void *m_floatSlotValues_m_data;   // 0x40
    int m_floatSlotValues_m_size;   // 0x48
    int m_floatSlotValues_m_capacityAndFlags;   // 0x4c
};
}
