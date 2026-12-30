#pragma once
// The members of ShaderReferenceEffect by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ShaderReferenceEffect
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float fLifetime;   // 0x10
    char pad14[0x4];
    void *pCell;   // 0x18
    float fAge;   // 0x20
    bool bInitialized;   // 0x24
    char pad25[0x3];
    unsigned int uiEffectID;   // 0x28
    char pad2c[0x4];
    void *pController;   // 0x30
    unsigned int hTarget_iBits;   // 0x38
    unsigned int hAimAtTarget_iBits;   // 0x3c
    bool bFinished;   // 0x40
    bool bOwnController;   // 0x41
    char pad42[0x6];
    void *Particles_spProtoSystem_pEntry;   // 0x48
    void *Particles_spParticlesRoot_m_pObject;   // 0x50
    bool Particles_bHasData;   // 0x58
    bool Particles_bAttached;   // 0x59
    bool Particles_bStopped;   // 0x5a
    bool Particles_bUseSizeAdjustments;   // 0x5b
    char pad5c[0x4];
    void *Particles_pFilter;   // 0x60
    void *TextureRequestA_pBuffer;   // 0x68
    unsigned int TextureRequestA_iAllocSize;   // 0x70
    char pad74[0x4];
    unsigned int TextureRequestA_iSize;   // 0x78
    char pad7c[0x4];
    void *AddOnObjects_pBuffer;   // 0x80
    unsigned int AddOnObjects_iAllocSize;   // 0x88
    char pad8c[0x4];
    unsigned int AddOnObjects_iSize;   // 0x90
    char pad94[0x4];
    void *ModelHandlesA_pBuffer;   // 0x98
    unsigned int ModelHandlesA_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int ModelHandlesA_iSize;   // 0xa8
    char padac[0x4];
    void *TargetArray_pBuffer;   // 0xb0
    unsigned int TargetArray_iAllocSize;   // 0xb8
    char padbc[0x4];
    unsigned int TargetArray_iSize;   // 0xc0
    char padc4[0x4];
    unsigned int hSoundHandle_iSoundID;   // 0xc8
    bool hSoundHandle_bAssumeSuccess;   // 0xcc
    unsigned char hSoundHandle_eState;   // 0xcd
    char padce[0x2];
    void *spTextureShaderTexture_m_pObject;   // 0xd0
    void *spTextureBlockOutTexture_m_pObject;   // 0xd8
    void *spTexturePaletteTexture_m_pObject;   // 0xe0
    void *pWornObject;   // 0xe8
    void *pEffectData;   // 0xf0
    void *pEffectShaderData;   // 0xf8
    void *spLastRootNode_m_pObject;   // 0x100
    float fAlphaTimer;   // 0x108
    float fAddonAlpha;   // 0x10c
    float fAddonScale;   // 0x110
    float fEffectShaderAge;   // 0x114
    unsigned int uiFlags;   // 0x118
    unsigned int uiPushCount;   // 0x11c
};
}
