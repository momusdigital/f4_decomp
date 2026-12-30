#pragma once
// The members of BShkbAnimationGraph by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BShkbAnimationGraph
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned int mLock_OwningThread;   // 0x10
    unsigned int mLock_uiLockCount;   // 0x14
    void *pSinksA_pBuffer;   // 0x18
    unsigned int pSinksA_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int pSinksA_iSize;   // 0x28
    char pad2c[0x4];
    void *pPendingRegistersA_pBuffer;   // 0x30
    unsigned int pPendingRegistersA_iAllocSize;   // 0x38
    char pad3c[0x4];
    unsigned int pPendingRegistersA_iSize;   // 0x40
    char pad44[0x4];
    void *pPendingUnregistersA_pBuffer;   // 0x48
    unsigned int pPendingUnregistersA_iAllocSize;   // 0x50
    char pad54[0x4];
    unsigned int pPendingUnregistersA_iSize;   // 0x58
    char pad5c[0x4];
    unsigned char cNotifying;   // 0x60
    char pad61[0x7];
    unsigned int mLock_OwningThread_68;   // 0x68
    unsigned int mLock_uiLockCount_6c;   // 0x6c
    void *pSinksA_pBuffer_70;   // 0x70
    unsigned int pSinksA_iAllocSize_78;   // 0x78
    char pad7c[0x4];
    unsigned int pSinksA_iSize_80;   // 0x80
    char pad84[0x4];
    void *pPendingRegistersA_pBuffer_88;   // 0x88
    unsigned int pPendingRegistersA_iAllocSize_90;   // 0x90
    char pad94[0x4];
    unsigned int pPendingRegistersA_iSize_98;   // 0x98
    char pad9c[0x4];
    void *pPendingUnregistersA_pBuffer_a0;   // 0xa0
    unsigned int pPendingUnregistersA_iAllocSize_a8;   // 0xa8
    char padac[0x4];
    unsigned int pPendingUnregistersA_iSize_b0;   // 0xb0
    char padb4[0x4];
    unsigned char cNotifying_b8;   // 0xb8
    char padb9[0x7];
    unsigned int mLock_OwningThread_c0;   // 0xc0
    unsigned int mLock_uiLockCount_c4;   // 0xc4
    void *pSinksA_pBuffer_c8;   // 0xc8
    unsigned int pSinksA_iAllocSize_d0;   // 0xd0
    char padd4[0x4];
    unsigned int pSinksA_iSize_d8;   // 0xd8
    char paddc[0x4];
    void *pPendingRegistersA_pBuffer_e0;   // 0xe0
    unsigned int pPendingRegistersA_iAllocSize_e8;   // 0xe8
    char padec[0x4];
    unsigned int pPendingRegistersA_iSize_f0;   // 0xf0
    char padf4[0x4];
    void *pPendingUnregistersA_pBuffer_f8;   // 0xf8
    unsigned int pPendingUnregistersA_iAllocSize_100;   // 0x100
    char pad104[0x4];
    unsigned int pPendingUnregistersA_iSize_108;   // 0x108
    char pad10c[0x4];
    unsigned char cNotifying_110;   // 0x110
    char pad111[0x7];
    unsigned int mLock_OwningThread_118;   // 0x118
    unsigned int mLock_uiLockCount_11c;   // 0x11c
    void *pSinksA_pBuffer_120;   // 0x120
    unsigned int pSinksA_iAllocSize_128;   // 0x128
    char pad12c[0x4];
    unsigned int pSinksA_iSize_130;   // 0x130
    char pad134[0x4];
    void *pPendingRegistersA_pBuffer_138;   // 0x138
    unsigned int pPendingRegistersA_iAllocSize_140;   // 0x140
    char pad144[0x4];
    unsigned int pPendingRegistersA_iSize_148;   // 0x148
    char pad14c[0x4];
    void *pPendingUnregistersA_pBuffer_150;   // 0x150
    unsigned int pPendingUnregistersA_iAllocSize_158;   // 0x158
    char pad15c[0x4];
    unsigned int pPendingUnregistersA_iSize_160;   // 0x160
    char pad164[0x4];
    unsigned char cNotifying_168;   // 0x168
    char pad169[0x7];
    unsigned int mLock_OwningThread_170;   // 0x170
    unsigned int mLock_uiLockCount_174;   // 0x174
    void *pSinksA_pBuffer_178;   // 0x178
    unsigned int pSinksA_iAllocSize_180;   // 0x180
    char pad184[0x4];
    unsigned int pSinksA_iSize_188;   // 0x188
    char pad18c[0x4];
    void *pPendingRegistersA_pBuffer_190;   // 0x190
    unsigned int pPendingRegistersA_iAllocSize_198;   // 0x198
    char pad19c[0x4];
    unsigned int pPendingRegistersA_iSize_1a0;   // 0x1a0
    char pad1a4[0x4];
    void *pPendingUnregistersA_pBuffer_1a8;   // 0x1a8
    unsigned int pPendingUnregistersA_iAllocSize_1b0;   // 0x1b0
    char pad1b4[0x4];
    unsigned int pPendingUnregistersA_iSize_1b8;   // 0x1b8
    char pad1bc[0x4];
    unsigned char cNotifying_1c0;   // 0x1c0
    char pad1c1[0xf];
    unsigned int CharacterInstance_m_memSizeAndRefCount;   // 0x1d0
    char pad1d4[0x4];
    void *CharacterInstance_m_nearbyCharacters_m_data;   // 0x1d8
    int CharacterInstance_m_nearbyCharacters_m_size;   // 0x1e0
    int CharacterInstance_m_nearbyCharacters_m_capacityAndFlags;   // 0x1e4
    unsigned __int64 CharacterInstance_m_userData;   // 0x1e8
    short CharacterInstance_m_currentLod;   // 0x1f0
    short CharacterInstance_m_numTracksInLod;   // 0x1f2
    char pad1f4[0x4];
    void *CharacterInstance_m_generatorOutput;   // 0x1f8
    void *CharacterInstance_m_name_m_stringAndFlag;   // 0x200
    void *CharacterInstance_m_ragdollDriver_m_pntr;   // 0x208
    void *CharacterInstance_m_ragdollInterface_m_pntr;   // 0x210
    void *CharacterInstance_m_characterControllerDriver_m_pntr;   // 0x218
    void *CharacterInstance_m_footIkDriver_m_pntr;   // 0x220
    void *CharacterInstance_m_handIkDriver_m_pntr;   // 0x228
    void *CharacterInstance_m_dockingDriver_m_pntr;   // 0x230
    void *CharacterInstance_m_aiControlDriver_m_pntr;   // 0x238
    void *CharacterInstance_m_setup_m_pntr;   // 0x240
    void *CharacterInstance_m_behaviorGraph_m_pntr;   // 0x248
    void *CharacterInstance_m_projectData_m_pntr;   // 0x250
    void *CharacterInstance_m_animationBindingSet_m_pntr;   // 0x258
    void *CharacterInstance_m_spatialQueryInterface;   // 0x260
    void *CharacterInstance_m_world;   // 0x268
    void *CharacterInstance_m_boneAttachments_m_data;   // 0x270
    int CharacterInstance_m_boneAttachments_m_size;   // 0x278
    int CharacterInstance_m_boneAttachments_m_capacityAndFlags;   // 0x27c
    void *CharacterInstance_m_eventQueue;   // 0x280
    void *CharacterInstance_m_characterLuaState;   // 0x288
    void *CharacterInstance_m_assetManager;   // 0x290
    int CharacterInstance_m_capabilities;   // 0x298
    int CharacterInstance_m_effectiveCapabilities;   // 0x29c
    void *BoneMappingA_pBuffer;   // 0x2a0
    unsigned int BoneMappingA_iAllocSize;   // 0x2a8
    char pad2ac[0x4];
    unsigned int BoneMappingA_iSize;   // 0x2b0
    char pad2b4[0x4];
    void *NonTransControllerA_pBuffer;   // 0x2b8
    unsigned int NonTransControllerA_iAllocSize;   // 0x2c0
    char pad2c4[0x4];
    unsigned int NonTransControllerA_iSize;   // 0x2c8
    char pad2cc[0x4];
    void *BoneLODA_pBuffer;   // 0x2d0
    unsigned int BoneLODA_iAllocSize;   // 0x2d8
    char pad2dc[0x4];
    unsigned int BoneLODA_iSize;   // 0x2e0
    char pad2e4[0x14];
    unsigned int LoadedEventPayloadA_iSize;   // 0x2f8
    char pad2fc[0x24];
    unsigned int iStateQueueA_iSize;   // 0x320
    char pad324[0x24];
    unsigned int SpeedContourQueueA_iSize;   // 0x348
    char pad34c[0xc];
    unsigned int SwapDataLock_OwningThread;   // 0x358
    unsigned int SwapDataLock_uiLockCount;   // 0x35c
    void *ProjectName_pData;   // 0x360
    void *ProjectHandle_pEntry;   // 0x368
    void *pProjectDBData;   // 0x370
    void *sphkbBehaviorGraph_m_pntr;   // 0x378
    unsigned __int64 uiHolderID;   // 0x380
    void *spSkeletonRoot_m_pObject;   // 0x388
    void *pOutput;   // 0x390
    void *pLastOutput;   // 0x398
    void *pSwapData;   // 0x3a0
    float fTimestep;   // 0x3a8
    float fCurrentOutputWeight;   // 0x3ac
    float fPreviousOutputWeight;   // 0x3b0
    char pad3b4[0x4];
    void *pPhysicsWorld;   // 0x3b8
    unsigned short usNumBones;   // 0x3c0
    bool bDirtyNonTransTargets;   // 0x3c2
    bool bIsInLoad;   // 0x3c3
    bool bIsInActivate;   // 0x3c4
    bool bUpdate;   // 0x3c5
    bool bGenerate;   // 0x3c6
    bool bUseBoneLOD;   // 0x3c7
    bool bControlsGamebryoAnimation;   // 0x3c8
    bool bFootIKEnabled;   // 0x3c9
    bool bQueuedRelinkGlobalTransitions;   // 0x3ca
    char pad3cb[0x5];
};
}
