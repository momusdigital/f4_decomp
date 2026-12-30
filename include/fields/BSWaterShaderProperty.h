#pragma once
// The members of BSWaterShaderProperty by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSWaterShaderProperty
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
    unsigned int uiWaterFlags;   // 0x70
    unsigned int iStencilMask;   // 0x74
    float kWaterPlane_m_kNormal_x;   // 0x78
    float kWaterPlane_m_kNormal_y;   // 0x7c
    float kWaterPlane_m_kNormal_z;   // 0x80
    float kWaterPlane_m_fConstant;   // 0x84
    void *kSimpleRenderPassArray_pPassList;   // 0x88
    void *kRainOcclusionMapRenderPassList_pPassList;   // 0x90
    unsigned int kLightData_uiLightListFence;   // 0x98
    unsigned int kLightData_uiShadowAccumFlags;   // 0x9c
    unsigned int kLightData_uiLightListChanged;   // 0xa0
    char pada4[0x4];
    void *kLightData_lLightList_pBuffer;   // 0xa8
    unsigned int kLightData_lLightList_iAllocSize;   // 0xb0
    char padb4[0x4];
    unsigned int kLightData_lLightList_iSize;   // 0xb8
    char padbc[0x4];
};
}
