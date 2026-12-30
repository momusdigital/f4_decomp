#pragma once
// The members of ActorKnowledge by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ActorKnowledge
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned int hOwner_iBits;   // 0x10
    unsigned int hTarget_iBits;   // 0x14
    int eFactionFightReaction;   // 0x18
    float fShouldAttackTargetTimeStamp_fTimeStamp;   // 0x1c
    float fDamagePerSecond;   // 0x20
    char pad24[0x4];
    void *spDetectionState_m_pObject;   // 0x28
    void *ListenerArray_pBuffer;   // 0x30
    unsigned int ListenerArray_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int ListenerArray_iSize;   // 0x40
    char pad44[0x4];
    int iFlags;   // 0x48
    float fDetectionQueuedTimeStamp_fTimeStamp;   // 0x4c
    unsigned int Lock_OwningThread;   // 0x50
    unsigned int Lock_uiLockCount;   // 0x54
};
}
