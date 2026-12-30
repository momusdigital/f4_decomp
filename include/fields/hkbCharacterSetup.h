#pragma once
// The members of hkbCharacterSetup by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbCharacterSetup
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_retargetingSkeletonMappers_m_data;   // 0x10
    int m_retargetingSkeletonMappers_m_size;   // 0x18
    int m_retargetingSkeletonMappers_m_capacityAndFlags;   // 0x1c
    void *m_animationSkeleton_m_pntr;   // 0x20
    void *m_ragdollToAnimationSkeletonMapper_m_pntr;   // 0x28
    void *m_animationToRagdollSkeletonMapper_m_pntr;   // 0x30
    void *m_animationBindingSet_m_pntr;   // 0x38
    void *m_data_m_pntr;   // 0x40
    void *m_unscaledAnimationSkeleton_m_pntr;   // 0x48
    void *m_mirroredSkeleton_m_pntr;   // 0x50
    void *m_characterPropertyIdMap_m_pntr;   // 0x58
    void *m_criticalSection;   // 0x60
};
}
