#pragma once
// The members of ShadowSceneNode by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ShadowSceneNode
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
    bool bFrustumAddedToVis;   // 0x140
    char pad141[0x3];
    float fStoredFarClip;   // 0x144
    unsigned int uiVisibleNonShadowLights;   // 0x148
    unsigned int uiVisibleShadowLights;   // 0x14c
    unsigned int uiVisibleAmbientLights;   // 0x150
    char pad154[0x4];
    void *lLightList_pBuffer;   // 0x158
    unsigned int lLightList_iAllocSize;   // 0x160
    char pad164[0x4];
    unsigned int lLightList_iSize;   // 0x168
    char pad16c[0x4];
    void *lShadowLightList_pBuffer;   // 0x170
    unsigned int lShadowLightList_iAllocSize;   // 0x178
    char pad17c[0x4];
    unsigned int lShadowLightList_iSize;   // 0x180
    char pad184[0x4];
    void *lAmbientLightList_pBuffer;   // 0x188
    unsigned int lAmbientLightList_iAllocSize;   // 0x190
    char pad194[0x4];
    unsigned int lAmbientLightList_iSize;   // 0x198
    char pad19c[0x4];
    void *lLightQueueAdd_pBuffer;   // 0x1a0
    unsigned int lLightQueueAdd_iAllocSize;   // 0x1a8
    char pad1ac[0x4];
    unsigned int lLightQueueAdd_iSize;   // 0x1b0
    char pad1b4[0x4];
    void *lLightQueueRemove_pBuffer;   // 0x1b8
    unsigned int lLightQueueRemove_iAllocSize;   // 0x1c0
    char pad1c4[0x4];
    unsigned int lLightQueueRemove_iSize;   // 0x1c8
    char pad1cc[0x4];
    unsigned int SSNLightQueueCrit_OwningThread;   // 0x1d0
    unsigned int SSNLightQueueCrit_uiLockCount;   // 0x1d4
    void *DecalList_pBuffer;   // 0x1d8
    unsigned int DecalList_iAllocSize;   // 0x1e0
    char pad1e4[0x4];
    unsigned int DecalList_iSize;   // 0x1e8
    char pad1ec[0x4];
    unsigned int DecalListLock_uiLock;   // 0x1f0
    char pad1f4[0x4];
    void *pSunLight;   // 0x1f8
    void *pCloudSunLight;   // 0x200
    void *pSunShadowLight;   // 0x208
    void *pLocalSunLight;   // 0x210
    float AverageLightPos_x;   // 0x218
    float AverageLightPos_y;   // 0x21c
    float AverageLightPos_z;   // 0x220
    unsigned char cSceneGraphIndex;   // 0x224
    bool bDisableLightUpdate;   // 0x225
    bool bWireframe;   // 0x226
    bool bOpaqueWireframe;   // 0x227
    bool bAlwaysUpdateLights;   // 0x228
    char pad229[0x7];
    void *spFog_m_pObject;   // 0x230
    void *pBSPortalGraph;   // 0x238
    void *lShadowLightAccum_pBuffer;   // 0x240
    unsigned int lShadowLightAccum_iAllocSize;   // 0x248
    char pad24c[0x4];
    unsigned int lShadowLightAccum_iSize;   // 0x250
    char pad254[0x4];
    unsigned int ui1stPersonShadowMask;   // 0x258
    char pad25c[0x98];
    unsigned int uiPrevTransformIndex;   // 0x2f4
    float fWorldWetnessLevel;   // 0x2f8
    float fWorldRainLevel;   // 0x2fc
    float kLightingOffset_x;   // 0x300
    float kLightingOffset_y;   // 0x304
    float kLightingOffset_z;   // 0x308
    float kEyePosition_x;   // 0x30c
    float kEyePosition_y;   // 0x310
    float kEyePosition_z;   // 0x314
    bool bAllowLightRemoveQueues;   // 0x318
    char pad319[0x7];
    void *spWetnessEnvMap_m_pObject;   // 0x320
    float fWindMagnitude;   // 0x328
    char pad32c[0x4];
};
}
