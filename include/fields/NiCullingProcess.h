#pragma once
// The members of NiCullingProcess by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiCullingProcess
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
};
}
