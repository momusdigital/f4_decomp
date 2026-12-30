#pragma once
// The members of BSLightingShaderProperty by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSLightingShaderProperty
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_kName_pData;   // 0x10
    void *m_spControllers_m_pObject;   // 0x18
    void *pExtra;   // 0x20
    float fAlpha;   // 0x28
    int iLastRenderPassState;   // 0x2c
    unsigned __int64 ulFlags;   // 0x30
    void *kRenderPassList_pPassList;   // 0x38
    void *kDebugRenderPassList_pPassList;   // 0x40
    void *pFadeNode;   // 0x48
    void *pEffectData;   // 0x50
    void *pMaterial;   // 0x58
    unsigned int uiLastAccumTime;   // 0x60
    float fLODFade;   // 0x64
    unsigned int ClearRenderPassesLock_uiLock;   // 0x68
    char pad6c[0x4];
    float kProjectedUVParams_r;   // 0x70
    float kProjectedUVParams_g;   // 0x74
    float kProjectedUVParams_b;   // 0x78
    float kProjectedUVParams_a;   // 0x7c
    float kProjectedUVColor_r;   // 0x80
    float kProjectedUVColor_g;   // 0x84
    float kProjectedUVColor_b;   // 0x88
    float kProjectedUVColor_a;   // 0x8c
    char pad90[0x18];
    void *pDepthRenderPass;   // 0xa8
    void *kForwardPassList_pPassList;   // 0xb0
    void *pEmitColor;   // 0xb8
    void *rootName_pData;   // 0xc0
    float fEmitColorScale;   // 0xc8
    float fForcedDarkness;   // 0xcc
    float fSpecularLODFade;   // 0xd0
    float fEnvmapLODFade;   // 0xd4
    unsigned int uiBaseTechniqueID;   // 0xd8
    unsigned int ClearCommandBufferCount;   // 0xdc
    unsigned short usDebugTintIndex;   // 0xe0
    unsigned short uiStencilRef;   // 0xe2
    char pade4[0x4];
};
}
