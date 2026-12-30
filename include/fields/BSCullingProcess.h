#pragma once
// The members of BSCullingProcess by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSCullingProcess
{
    char pad00[0x8];
    bool m_bUseVirtualAppend;   // 0x08
    char pad09[0x7];
    void *m_pkVisibleSet;   // 0x10
    void *m_pkCamera;   // 0x18
    float m_kFrustum_m_fLeft;   // 0x20
    float m_kFrustum_m_fRight;   // 0x24
    float m_kFrustum_m_fTop;   // 0x28
    float m_kFrustum_m_fBottom;   // 0x2c
    float m_kFrustum_m_fNear;   // 0x30
    float m_kFrustum_m_fFar;   // 0x34
    bool m_kFrustum_m_bOrtho;   // 0x38
    char pad39[0x63];
    unsigned int m_kPlanes_m_uiActivePlanes;   // 0x9c
    unsigned int m_kPlanes_m_uiBasePlaneStates;   // 0xa0
    char pada4[0x68];
    unsigned int kCustomCullPlanes_m_uiActivePlanes;   // 0x10c
    unsigned int kCustomCullPlanes_m_uiBasePlaneStates;   // 0x110
    char pad114[0x8];
    bool m_bCameraRelatedUpdates;   // 0x11c
    bool bUpdateAccumulateFlag;   // 0x11d
    bool bIgnorePreprocess;   // 0x11e
    bool bCustomCullPlanes;   // 0x11f
    char pad120[0xc];
    unsigned int kRoomSharedMap_uiSize;   // 0x12c
    unsigned int kRoomSharedMap_uiFree;   // 0x130
    unsigned int kRoomSharedMap_uiLastFree;   // 0x134
    void *kRoomSharedMap_pTerminator;   // 0x138
    char pad140[0x8];
    void *kRoomSharedMap_pTable;   // 0x148
    void *pPortalGraphEntry;   // 0x150
    int kCullMode;   // 0x158
    char pad15c[0x28];
    unsigned int iCTStackIndex;   // 0x184
    void *pCompoundFrustum;   // 0x188
    void *spAccumulator_m_pObject;   // 0x190
    bool bRecurseToGeometry;   // 0x198
    char pad199[0x7];
};
}
