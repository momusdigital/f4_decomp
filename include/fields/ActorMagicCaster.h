#pragma once
// The members of ActorMagicCaster by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ActorMagicCaster
{
    char pad00[0x8];
    void *hSounds_pBuffer;   // 0x08
    unsigned int hSounds_iAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int hSounds_iSize;   // 0x18
    char pad1c[0x4];
    unsigned int hDesiredTarget_iBits;   // 0x20
    char pad24[0x4];
    void *pCurrentSpell;   // 0x28
    int eState;   // 0x30
    float fCastingTimer;   // 0x34
    float fCurrentSpellCost;   // 0x38
    float fMagnitudeOverride;   // 0x3c
    float fNextTargetUpdate;   // 0x40
    float fProjectileTimer;   // 0x44
    char pad48[0x8];
    void *spAnimationGraphManager_pPtr;   // 0x50
    void *spLoadingTask_m_pObject;   // 0x58
    char pad60[0x10];
    void *CastingArtData_spRoot_m_pObject;   // 0x70
    void *CastingArtData_spAttaching_m_pObject;   // 0x78
    unsigned int CastingArtData_uiAttachPoint;   // 0x80
    char pad84[0x4];
    void *CastingArtData_pObject;   // 0x88
    void *CastingArtData_pRace;   // 0x90
    void *CastingArtData_pHavokWorld;   // 0x98
    unsigned int CastingArtData_uiCollisionGroup;   // 0xa0
    char pada4[0x4];
    void *CastingArtData_TechniqueSuffix_pData;   // 0xa8
    void *spCloneTask_m_pObject;   // 0xb0
    void *pCasterActor;   // 0xb8
    void *pMagicNode;   // 0xc0
    void *spLight_m_pObject;   // 0xc8
    void *pfInterruptHandler;   // 0xd0
    void *LoadGameSubBuffer_Buffer_pBuffer;   // 0xd8
    void *pWaitingForCastingArt;   // 0xe0
    void *pWeaponEnchantmentController;   // 0xe8
    float fCostCharged;   // 0xf0
    int eCastingSource;   // 0xf4
    unsigned int uiFlags;   // 0xf8
    char padfc[0x4];
};
}
