#pragma once
// The members of NonActorMagicCaster by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NonActorMagicCaster
{
    char pad00[0x8];
    void *pNext;   // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char cEtype;   // 0x12
    char pad13[0xd];
    void *hSounds_pBuffer;   // 0x20
    unsigned int hSounds_iAllocSize;   // 0x28
    char pad2c[0x4];
    unsigned int hSounds_iSize;   // 0x30
    char pad34[0x4];
    unsigned int hDesiredTarget_iBits;   // 0x38
    char pad3c[0x4];
    void *pCurrentSpell;   // 0x40
    int eState;   // 0x48
    float fCastingTimer;   // 0x4c
    float fCurrentSpellCost;   // 0x50
    float fMagnitudeOverride;   // 0x54
    float fNextTargetUpdate;   // 0x58
    float fProjectileTimer;   // 0x5c
    void *pCasterObject;   // 0x60
    unsigned int hBlameActor_iBits;   // 0x68
    char pad6c[0x4];
};
}
