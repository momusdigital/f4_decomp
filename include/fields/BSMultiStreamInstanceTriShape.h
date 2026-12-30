#pragma once
// The members of BSMultiStreamInstanceTriShape by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSMultiStreamInstanceTriShape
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
    float kModelBound_m_kCenter_x;   // 0x120
    float kModelBound_m_kCenter_y;   // 0x124
    float kModelBound_m_kCenter_z;   // 0x128
    int kModelBound_m_iRadiusAsInt;   // 0x12c
    char pad130[0x10];
    void *spSkinInstance_m_pObject;   // 0x140
    void *pRendererData;   // 0x148
    unsigned __int64 uiVertexDesc;   // 0x150
    unsigned char ucType;   // 0x158
    bool Registered;   // 0x159
    char pad15a[0x6];
    unsigned int TriangleCount;   // 0x160
    unsigned short VertexCount;   // 0x164
    char pad166[0xa];
    void *GroupsA_pBuffer;   // 0x170
    unsigned int GroupsA_iAllocSize;   // 0x178
    char pad17c[0x4];
    unsigned int GroupsA_iSize;   // 0x180
    char pad184[0x4];
    unsigned int uiNumTrianglesPerInstance;   // 0x188
    unsigned int uiMaxInstancesPerGroup;   // 0x18c
    float fMaxFar;   // 0x190
    char pad194[0x4];
    void *pfInstanceDataBuffer;   // 0x198
    unsigned int uiCurrentGroupInstanceCount;   // 0x1a0
    unsigned int uiCurrentGroupFloatsPerInstance;   // 0x1a4
    unsigned int uiActiveGroupCount;   // 0x1a8
    char pad1ac[0x4];
};
}
