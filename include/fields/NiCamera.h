#pragma once
// The members of NiCamera by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiCamera
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_kName_pData;   // 0x10
    void *m_spControllers_m_pObject;   // 0x18
    void *pExtra;   // 0x20
    void *m_pkParent;   // 0x28
    char pad30[0x30];
    float m_kLocal_m_Translate_x;   // 0x60
    float m_kLocal_m_Translate_y;   // 0x64
    float m_kLocal_m_Translate_z;   // 0x68
    float m_kLocal_m_fScale;   // 0x6c
    char pad70[0x30];
    float m_kWorld_m_Translate_x;   // 0xa0
    float m_kWorld_m_Translate_y;   // 0xa4
    float m_kWorld_m_Translate_z;   // 0xa8
    float m_kWorld_m_fScale;   // 0xac
    float m_kWorldBound_m_kCenter_x;   // 0xb0
    float m_kWorldBound_m_kCenter_y;   // 0xb4
    float m_kWorldBound_m_kCenter_z;   // 0xb8
    int m_kWorldBound_m_iRadiusAsInt;   // 0xbc
    char padc0[0x30];
    float m_kPreviousWorld_m_Translate_x;   // 0xf0
    float m_kPreviousWorld_m_Translate_y;   // 0xf4
    float m_kPreviousWorld_m_Translate_z;   // 0xf8
    float m_kPreviousWorld_m_fScale;   // 0xfc
    void *m_spCollisionObject_m_pObject;   // 0x100
    unsigned __int64 m_uFlags_Flags;   // 0x108
    unsigned __int64 uiUserData;   // 0x110
    float fFadeAmount;   // 0x118
    unsigned char eMultType;   // 0x11c
    unsigned char cMeshLODFadingLevel;   // 0x11d
    unsigned char ucCurrentMeshLODLevel;   // 0x11e
    unsigned char ucPreviousMeshLODLevel;   // 0x11f
    char pad120[0x40];
    float m_kViewFrustum_m_fLeft;   // 0x160
    float m_kViewFrustum_m_fRight;   // 0x164
    float m_kViewFrustum_m_fTop;   // 0x168
    float m_kViewFrustum_m_fBottom;   // 0x16c
    float m_kViewFrustum_m_fNear;   // 0x170
    float m_kViewFrustum_m_fFar;   // 0x174
    bool m_kViewFrustum_m_bOrtho;   // 0x178
    char pad179[0x3];
    float m_fMinNearPlaneDist;   // 0x17c
    float m_fMaxFarNearRatio;   // 0x180
    float m_kPort_m_left;   // 0x184
    float m_kPort_m_right;   // 0x188
    float m_kPort_m_top;   // 0x18c
    float m_kPort_m_bottom;   // 0x190
    float m_fLODAdjust;   // 0x194
    char pad198[0x8];
};
}
