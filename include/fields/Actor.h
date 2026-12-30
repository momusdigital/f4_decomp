#pragma once
// The members of Actor by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct Actor
{
    char pad00[0x8];
    void *SourceFiles_pArray;   // 0x08
    unsigned int iFormFlags;   // 0x10
    unsigned int iFormID;   // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;   // 0x1a
    char pad1b[0xd];
    unsigned int m_uiRefCount;   // 0x28
    char pad2c[0x34];
    unsigned int mLock_OwningThread;   // 0x60
    unsigned int mLock_uiLockCount;   // 0x64
    void *pSinksA_pBuffer;   // 0x68
    unsigned int pSinksA_iAllocSize;   // 0x70
    char pad74[0x4];
    unsigned int pSinksA_iSize;   // 0x78
    char pad7c[0x4];
    void *pPendingRegistersA_pBuffer;   // 0x80
    unsigned int pPendingRegistersA_iAllocSize;   // 0x88
    char pad8c[0x4];
    unsigned int pPendingRegistersA_iSize;   // 0x90
    char pad94[0x4];
    void *pPendingUnregistersA_pBuffer;   // 0x98
    unsigned int pPendingUnregistersA_iAllocSize;   // 0xa0
    char pada4[0x4];
    unsigned int pPendingUnregistersA_iSize;   // 0xa8
    char padac[0x4];
    unsigned char cNotifying;   // 0xb0
    char padb1[0x7];
    void *pParentCell;   // 0xb8
    float data_Angle_x;   // 0xc0
    float data_Angle_y;   // 0xc4
    float data_Angle_z;   // 0xc8
    char padcc[0x4];
    float data_Location_x;   // 0xd0
    float data_Location_y;   // 0xd4
    float data_Location_z;   // 0xd8
    char paddc[0x4];
    void *data_pObjectReference;   // 0xe0
    char pade8[0x8];
    void *pLoadedData;   // 0xf0
    void *pInventoryList;   // 0xf8
    void *spExtraList_pPtr;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    char pad10c[0xc];
    void *pPostUpdateDispelList;   // 0x118
    unsigned char ucFlags;   // 0x120
    char pad121[0x4f];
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
    char pad1c1[0x7];
    unsigned int mLock_OwningThread_1c8;   // 0x1c8
    unsigned int mLock_uiLockCount_1cc;   // 0x1cc
    void *pSinksA_pBuffer_1d0;   // 0x1d0
    unsigned int pSinksA_iAllocSize_1d8;   // 0x1d8
    char pad1dc[0x4];
    unsigned int pSinksA_iSize_1e0;   // 0x1e0
    char pad1e4[0x4];
    void *pPendingRegistersA_pBuffer_1e8;   // 0x1e8
    unsigned int pPendingRegistersA_iAllocSize_1f0;   // 0x1f0
    char pad1f4[0x4];
    unsigned int pPendingRegistersA_iSize_1f8;   // 0x1f8
    char pad1fc[0x4];
    void *pPendingUnregistersA_pBuffer_200;   // 0x200
    unsigned int pPendingUnregistersA_iAllocSize_208;   // 0x208
    char pad20c[0x4];
    unsigned int pPendingUnregistersA_iSize_210;   // 0x210
    char pad214[0x4];
    unsigned char cNotifying_218;   // 0x218
    char pad219[0x7];
    unsigned int mLock_OwningThread_220;   // 0x220
    unsigned int mLock_uiLockCount_224;   // 0x224
    void *pSinksA_pBuffer_228;   // 0x228
    unsigned int pSinksA_iAllocSize_230;   // 0x230
    char pad234[0x4];
    unsigned int pSinksA_iSize_238;   // 0x238
    char pad23c[0x4];
    void *pPendingRegistersA_pBuffer_240;   // 0x240
    unsigned int pPendingRegistersA_iAllocSize_248;   // 0x248
    char pad24c[0x4];
    unsigned int pPendingRegistersA_iSize_250;   // 0x250
    char pad254[0x4];
    void *pPendingUnregistersA_pBuffer_258;   // 0x258
    unsigned int pPendingUnregistersA_iAllocSize_260;   // 0x260
    char pad264[0x4];
    unsigned int pPendingUnregistersA_iSize_268;   // 0x268
    char pad26c[0x4];
    unsigned char cNotifying_270;   // 0x270
    char pad271[0x7];
    unsigned int mLock_OwningThread_278;   // 0x278
    unsigned int mLock_uiLockCount_27c;   // 0x27c
    void *pSinksA_pBuffer_280;   // 0x280
    unsigned int pSinksA_iAllocSize_288;   // 0x288
    char pad28c[0x4];
    unsigned int pSinksA_iSize_290;   // 0x290
    char pad294[0x4];
    void *pPendingRegistersA_pBuffer_298;   // 0x298
    unsigned int pPendingRegistersA_iAllocSize_2a0;   // 0x2a0
    char pad2a4[0x4];
    unsigned int pPendingRegistersA_iSize_2a8;   // 0x2a8
    char pad2ac[0x4];
    void *pPendingUnregistersA_pBuffer_2b0;   // 0x2b0
    unsigned int pPendingUnregistersA_iAllocSize_2b8;   // 0x2b8
    char pad2bc[0x4];
    unsigned int pPendingUnregistersA_iSize_2c0;   // 0x2c0
    char pad2c4[0x4];
    unsigned char cNotifying_2c8;   // 0x2c8
    char pad2c9[0x7];
    unsigned int m_uFlags_Flags;   // 0x2d0
    float fUpdateTargetTimer;   // 0x2d4
    float EditorLocCoord_x;   // 0x2d8
    float EditorLocCoord_y;   // 0x2dc
    float EditorLocCoord_z;   // 0x2e0
    float EditorLocRot_x;   // 0x2e4
    float EditorLocRot_y;   // 0x2e8
    float EditorLocRot_z;   // 0x2ec
    void *pEditorLocForm;   // 0x2f0
    void *pEditorLocation;   // 0x2f8
    void *pCurrentProcess;   // 0x300
    void *pActorMover;   // 0x308
    void *pSpeakingAnimArchType;   // 0x310
    void *spMovementController_pPtr;   // 0x318
    void *pInitialPackage;   // 0x320
    void *pCombatController;   // 0x328
    void *pVendorFaction;   // 0x330
    void *AVStorage_BaseValuesA_pBuffer;   // 0x338
    unsigned int AVStorage_BaseValuesA_iAllocSize;   // 0x340
    char pad344[0x4];
    unsigned int AVStorage_BaseValuesA_iSize;   // 0x348
    char pad34c[0x4];
    void *AVStorage_ModifiersA_pBuffer;   // 0x350
    unsigned int AVStorage_ModifiersA_iAllocSize;   // 0x358
    char pad35c[0x4];
    unsigned int AVStorage_ModifiersA_iSize;   // 0x360
    char pad364[0x4];
    unsigned int AVStorage_AVLock_uiWriterThread;   // 0x368
    unsigned int AVStorage_AVLock_uiLock;   // 0x36c
    void *pExclusiveBranch;   // 0x370
    int eCriticalStage;   // 0x378
    unsigned int hDialogueItemTarget_iBits;   // 0x37c
    unsigned int hCurrentCombatTarget_iBits;   // 0x380
    unsigned int hMyKiller_iBits;   // 0x384
    float fCheckMyDeadBodyTimer;   // 0x388
    float fVoiceTimer;   // 0x38c
    float fVoiceLengthTotal;   // 0x390
    float fUnderWaterTimer;   // 0x394
    int iThiefCrimeStamp;   // 0x398
    int iActionValue;   // 0x39c
    float fTimeronAction;   // 0x3a0
    float fCalculateVendorFactionTimer_fTimeStamp;   // 0x3a4
    unsigned int iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;   // 0x3ac
    char pad3b0[0x10];
    unsigned int AddedSpellsA_iSize;   // 0x3c0
    char pad3c4[0x44];
    void *pCastPowerItems;   // 0x408
    void *pSelectedPower;   // 0x410
    void *pRace;   // 0x418
    void *pPerks;   // 0x420
    void *spBiped_pPtr;   // 0x428
    unsigned int AddingToOrRemovingFromScene_uiLock;   // 0x430
    unsigned int PerkArrayLock_uiWriterThread;   // 0x434
    unsigned int PerkArrayLock_uiLock;   // 0x438
    unsigned int uiFlags;   // 0x43c
    unsigned int uiMoreFlags;   // 0x440
    char pad444[0x30];
    float fLastUpdate;   // 0x474
    unsigned int iLastSeenTime;   // 0x478
    float fArmorRating;   // 0x47c
    float fArmorBaseFactorSum;   // 0x480
    char pad484[0x5];
    char cSoundCallBackSet;   // 0x489
    bool bTrespassing;   // 0x48a
    char pad48b[0x5];
};
}
