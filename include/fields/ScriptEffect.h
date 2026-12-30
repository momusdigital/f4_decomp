#pragma once
// The members of ScriptEffect by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ScriptEffect
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0xc];
    void *HitEffectController_pEffect;   // 0x18
    float HitEffectController_WindPoint_x;   // 0x20
    float HitEffectController_WindPoint_y;   // 0x24
    float HitEffectController_WindPoint_z;   // 0x28
    unsigned int HitEffectController_hTarget_iBits;   // 0x2c
    unsigned int PersistentSound_iSoundID;   // 0x30
    bool PersistentSound_bAssumeSuccess;   // 0x34
    unsigned char PersistentSound_eState;   // 0x35
    char pad36[0x2];
    unsigned int hCaster_iBits;   // 0x38
    char pad3c[0x4];
    void *spSourceNode_m_pObject;   // 0x40
    void *pSpell;   // 0x48
    void *pEffect;   // 0x50
    void *pTarget;   // 0x58
    void *pSource;   // 0x60
    void *pHitEffects;   // 0x68
    void *pDisplacementSpell;   // 0x70
    float fElapsedSeconds;   // 0x78
    float fDuration;   // 0x7c
    float fMagnitude;   // 0x80
    unsigned int uiFlags;   // 0x84
    int eConditionStatus;   // 0x88
    unsigned short usUniqueID;   // 0x8c
    char pad8e[0x2];
    int eCastingSource;   // 0x90
    char pad94[0x4];
    void *pScript;   // 0x98
    void *pEffectLocals;   // 0xa0
};
}
