#pragma once
// The members of BSSkyShaderProperty by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSSkyShaderProperty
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
    float VertexColor_r;   // 0x70
    float VertexColor_g;   // 0x74
    float VertexColor_b;   // 0x78
    float VertexColor_a;   // 0x7c
    char pad80[0x18];
    void *TextureFilename_pData;   // 0x98
    float fBlendValue;   // 0xa0
    unsigned short usCloudLayer;   // 0xa4
    bool bFadeSecondTexture;   // 0xa6
    char pada7[0x1];
    int SkyObjectType;   // 0xa8
    char padac[0x4];
};
}
