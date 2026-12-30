#pragma once
// The members of BSShaderAccumulator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSShaderAccumulator
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_pkCamera;   // 0x10
    void *m_kItems_m_pkHead;   // 0x18
    void *m_kItems_m_pkTail;   // 0x20
    unsigned int m_kItems_m_kAllocator_m_uiCount;   // 0x28
    char pad2c[0x4];
    int m_iNumItems;   // 0x30
    int m_iMaxItems;   // 0x34
    void *m_ppkItems;   // 0x38
    void *m_pfDepths;   // 0x40
    int m_iCurrItem;   // 0x48
    char pad4c[0x4];
    bool m_bObserveNoSortHint;   // 0x50
    bool m_bSortByClosestPoint;   // 0x51
    bool m_bInterfaceSort;   // 0x52
    char pad53[0x5];
    unsigned int uiSunPixelCount;   // 0x58
    bool bWaitingForSunQueury;   // 0x5c
    char pad5d[0x3];
    float fPercentSunOccludedStored;   // 0x60
    char pad64[0x4c];
    bool b1stPerson;   // 0xb0
    bool bZPrePass;   // 0xb1
    char padb2[0x2];
    float kSilhouetteColor_r;   // 0xb4
    float kSilhouetteColor_g;   // 0xb8
    float kSilhouetteColor_b;   // 0xbc
    float kSilhouetteColor_a;   // 0xc0
    bool bRenderDecals;   // 0xc4
    char padc5[0x34b];
    unsigned int BatchRenderer_uiCurrentFirstPass;   // 0x410
    unsigned int BatchRenderer_uiCurrentLastPass;   // 0x414
    bool BatchRenderer_bAutoClearPasses;   // 0x418
    char pad419[0xbf];
    void *BatchRenderer_pAlphaGroup;   // 0x4d8
    unsigned int BatchRenderer_uiGroupingAlphasGroupCount;   // 0x4e0
    char pad4e4[0x4];
    void *BatchRenderer_pGroupingAlphasGroup;   // 0x4e8
    void *BatchRenderer_CommandBufferPassesA_pBuffer;   // 0x4f0
    unsigned int BatchRenderer_CommandBufferPassesA_iAllocSize;   // 0x4f8
    char pad4fc[0x4];
    unsigned int BatchRenderer_CommandBufferPassesA_iSize;   // 0x500
    char pad504[0xc];
    void *BatchRenderer_CommandBufferPasses_pTableA;   // 0x510
    unsigned int BatchRenderer_CommandBufferPasses_uiSize;   // 0x518
    unsigned int BatchRenderer_CommandBufferPasses_uiMask;   // 0x51c
    unsigned int BatchRenderer_CommandBufferPasses_uiAvail;   // 0x520
    unsigned int BatchRenderer_CommandBufferPasses_uiLastFree;   // 0x524
    void *BatchRenderer_pBufferPassesCurr;   // 0x528
    void *BatchRenderer_pBufferPassesHead;   // 0x530
    void *BatchRenderer_ppBufferPassesTail;   // 0x538
    unsigned int BatchRenderer_BufferPassesCurrAllocFrame;   // 0x540
    char pad544[0x4];
    unsigned int uicurrentPass;   // 0x548
    unsigned int icurrentBucket;   // 0x54c
    bool bcurrentActiveA;   // 0x550
    char pad551[0x7];
    void *pActiveShadowSceneNode;   // 0x558
    int eRenderMode;   // 0x560
    char pad564[0x4];
    void *spShadowLight_m_pObject;   // 0x568
    float kEyePosition_x;   // 0x570
    float kEyePosition_y;   // 0x574
    float kEyePosition_z;   // 0x578
    char pad57c[0x4];
    unsigned int uiDepthPassIndex;   // 0x580
    char pad584[0xc];
};
}
