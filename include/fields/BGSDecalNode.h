#pragma once
// The members of BGSDecalNode by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSDecalNode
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
    char pad120[0x8];
    void *m_kChildren_m_pBase;   // 0x128
    unsigned short m_kChildren_m_usMaxSize;   // 0x130
    unsigned short m_kChildren_m_usSize;   // 0x132
    unsigned short m_kChildren_m_usESize;   // 0x134
    unsigned short m_kChildren_m_usGrowBy;   // 0x136
    unsigned int DirtyState_Value;   // 0x138
    float fMeshLODFadeAmount;   // 0x13c
    void *DecalA_pBuffer;   // 0x140
    unsigned int DecalA_iAllocSize;   // 0x148
    char pad14c[0x4];
    unsigned int DecalA_iSize;   // 0x150
    char pad154[0x4];
    void *DecalCreationFrameA_pBuffer;   // 0x158
    unsigned int DecalCreationFrameA_iAllocSize;   // 0x160
    char pad164[0x4];
    unsigned int DecalCreationFrameA_iSize;   // 0x168
    char pad16c[0x4];
    bool bSkinnedNode;   // 0x170
    char pad171[0xf];
};
}
