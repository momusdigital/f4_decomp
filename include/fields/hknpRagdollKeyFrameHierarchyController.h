#pragma once
// The members of hknpRagdollKeyFrameHierarchyController by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpRagdollKeyFrameHierarchyController
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_ragdoll;   // 0x10
    float m_strength;   // 0x18
    char pad1c[0x4];
    void *m_desiredPose_m_data;   // 0x20
    int m_desiredPose_m_size;   // 0x28
    int m_desiredPose_m_capacityAndFlags;   // 0x2c
    void *m_boneStrengths_m_data;   // 0x30
    int m_boneStrengths_m_size;   // 0x38
    int m_boneStrengths_m_capacityAndFlags;   // 0x3c
    void *m_controlDatas_m_data;   // 0x40
    int m_controlDatas_m_size;   // 0x48
    int m_controlDatas_m_capacityAndFlags;   // 0x4c
    void *m_ragdollControl_m_ragdoll;   // 0x50
    void *m_ragdollControl_m_rwWorld;   // 0x58
    float m_ragdollControl_m_deltaTime;   // 0x60
    char pad64[0x4];
    void *m_ragdollControl_m_boneIndexToDataIndexMap;   // 0x68
    void *m_ragdollControl_m_boneWeights;   // 0x70
    char pad78[0x38];
    void *m_keyFrameData_m_desiredPoseLocalSpace;   // 0xb0
    void *m_keyFrameData_m_workElements;   // 0xb8
    void *m_buffer_m_data;   // 0xc0
    int m_buffer_m_size;   // 0xc8
    int m_buffer_m_capacityAndFlags;   // 0xcc
    void *m_latestOutput_m_data;   // 0xd0
    int m_latestOutput_m_size;   // 0xd8
    int m_latestOutput_m_capacityAndFlags;   // 0xdc
};
}
