#pragma once
// The members of PlayerCharacter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PlayerCharacter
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
    char pad48b[0x3d];
    unsigned int mLock_OwningThread_4c8;   // 0x4c8
    unsigned int mLock_uiLockCount_4cc;   // 0x4cc
    void *pSinksA_pBuffer_4d0;   // 0x4d0
    unsigned int pSinksA_iAllocSize_4d8;   // 0x4d8
    char pad4dc[0x4];
    unsigned int pSinksA_iSize_4e0;   // 0x4e0
    char pad4e4[0x4];
    void *pPendingRegistersA_pBuffer_4e8;   // 0x4e8
    unsigned int pPendingRegistersA_iAllocSize_4f0;   // 0x4f0
    char pad4f4[0x4];
    unsigned int pPendingRegistersA_iSize_4f8;   // 0x4f8
    char pad4fc[0x4];
    void *pPendingUnregistersA_pBuffer_500;   // 0x500
    unsigned int pPendingUnregistersA_iAllocSize_508;   // 0x508
    char pad50c[0x4];
    unsigned int pPendingUnregistersA_iSize_510;   // 0x510
    char pad514[0x4];
    unsigned char cNotifying_518;   // 0x518
    char pad519[0x7];
    unsigned int mLock_OwningThread_520;   // 0x520
    unsigned int mLock_uiLockCount_524;   // 0x524
    void *pSinksA_pBuffer_528;   // 0x528
    unsigned int pSinksA_iAllocSize_530;   // 0x530
    char pad534[0x4];
    unsigned int pSinksA_iSize_538;   // 0x538
    char pad53c[0x4];
    void *pPendingRegistersA_pBuffer_540;   // 0x540
    unsigned int pPendingRegistersA_iAllocSize_548;   // 0x548
    char pad54c[0x4];
    unsigned int pPendingRegistersA_iSize_550;   // 0x550
    char pad554[0x4];
    void *pPendingUnregistersA_pBuffer_558;   // 0x558
    unsigned int pPendingUnregistersA_iAllocSize_560;   // 0x560
    char pad564[0x4];
    unsigned int pPendingUnregistersA_iSize_568;   // 0x568
    char pad56c[0x4];
    unsigned char cNotifying_570;   // 0x570
    char pad571[0x7];
    unsigned int mLock_OwningThread_578;   // 0x578
    unsigned int mLock_uiLockCount_57c;   // 0x57c
    void *pSinksA_pBuffer_580;   // 0x580
    unsigned int pSinksA_iAllocSize_588;   // 0x588
    char pad58c[0x4];
    unsigned int pSinksA_iSize_590;   // 0x590
    char pad594[0x4];
    void *pPendingRegistersA_pBuffer_598;   // 0x598
    unsigned int pPendingRegistersA_iAllocSize_5a0;   // 0x5a0
    char pad5a4[0x4];
    unsigned int pPendingRegistersA_iSize_5a8;   // 0x5a8
    char pad5ac[0x4];
    void *pPendingUnregistersA_pBuffer_5b0;   // 0x5b0
    unsigned int pPendingUnregistersA_iAllocSize_5b8;   // 0x5b8
    char pad5bc[0x4];
    unsigned int pPendingUnregistersA_iSize_5c0;   // 0x5c0
    char pad5c4[0x4];
    unsigned char cNotifying_5c8;   // 0x5c8
    char pad5c9[0x7];
    unsigned int mLock_OwningThread_5d0;   // 0x5d0
    unsigned int mLock_uiLockCount_5d4;   // 0x5d4
    void *pSinksA_pBuffer_5d8;   // 0x5d8
    unsigned int pSinksA_iAllocSize_5e0;   // 0x5e0
    char pad5e4[0x4];
    unsigned int pSinksA_iSize_5e8;   // 0x5e8
    char pad5ec[0x4];
    void *pPendingRegistersA_pBuffer_5f0;   // 0x5f0
    unsigned int pPendingRegistersA_iAllocSize_5f8;   // 0x5f8
    char pad5fc[0x4];
    unsigned int pPendingRegistersA_iSize_600;   // 0x600
    char pad604[0x4];
    void *pPendingUnregistersA_pBuffer_608;   // 0x608
    unsigned int pPendingUnregistersA_iAllocSize_610;   // 0x610
    char pad614[0x4];
    unsigned int pPendingUnregistersA_iSize_618;   // 0x618
    char pad61c[0x4];
    unsigned char cNotifying_620;   // 0x620
    char pad621[0x7];
    unsigned int ActorToDisplayOnHUDLock_OwningThread;   // 0x628
    unsigned int ActorToDisplayOnHUDLock_uiLockCount;   // 0x62c
    unsigned int QuestTargetLock_OwningThread;   // 0x630
    unsigned int QuestTargetLock_uiLockCount;   // 0x634
    char pad638[0xc];
    unsigned int CrimeGoldMap_uiSize;   // 0x644
    unsigned int CrimeGoldMap_uiFree;   // 0x648
    unsigned int CrimeGoldMap_uiLastFree;   // 0x64c
    void *CrimeGoldMap_pTerminator;   // 0x650
    char pad658[0x8];
    void *CrimeGoldMap_pTable;   // 0x660
    char pad668[0xc];
    unsigned int StolenItemValueMap_uiSize;   // 0x674
    unsigned int StolenItemValueMap_uiFree;   // 0x678
    unsigned int StolenItemValueMap_uiLastFree;   // 0x67c
    void *StolenItemValueMap_pTerminator;   // 0x680
    char pad688[0x8];
    void *StolenItemValueMap_pTable;   // 0x690
    float CoverData_CoverLocation_x;   // 0x698
    float CoverData_CoverLocation_y;   // 0x69c
    float CoverData_CoverLocation_z;   // 0x6a0
    float CoverData_PeekLocation_x;   // 0x6a4
    float CoverData_PeekLocation_y;   // 0x6a8
    float CoverData_PeekLocation_z;   // 0x6ac
    float CoverData_fPeekTimer;   // 0x6b0
    float CoverData_fUpdateTimer;   // 0x6b4
    float CoverData_fBlockedTimer;   // 0x6b8
    int CoverData_ePeekState;   // 0x6bc
    bool CoverData_bGunBlocked;   // 0x6c0
    char pad6c1[0x3];
    unsigned int hCommandWaitMarker_iBits;   // 0x6c4
    char pad6c8[0xc];
    unsigned int FactionOwnerFriendsMap_uiSize;   // 0x6d4
    unsigned int FactionOwnerFriendsMap_uiFree;   // 0x6d8
    unsigned int FactionOwnerFriendsMap_uiLastFree;   // 0x6dc
    void *FactionOwnerFriendsMap_pTerminator;   // 0x6e0
    char pad6e8[0x8];
    void *FactionOwnerFriendsMap_pTable;   // 0x6f0
    char pad6f8[0x8];
    float LastKnownGoodPosition_x;   // 0x700
    float LastKnownGoodPosition_y;   // 0x704
    float LastKnownGoodPosition_z;   // 0x708
    char pad70c[0x4];
    float LastKnownGoodNavmeshPosition_x;   // 0x710
    float LastKnownGoodNavmeshPosition_y;   // 0x714
    float LastKnownGoodNavmeshPosition_z;   // 0x718
    char pad71c[0x4];
    float BulletAutoAim_x;   // 0x720
    float BulletAutoAim_y;   // 0x724
    float BulletAutoAim_z;   // 0x728
    float CachedVelocity_x;   // 0x72c
    float CachedVelocity_y;   // 0x730
    float CachedVelocity_z;   // 0x734
    void *CurrentMapMarkers_pBuffer;   // 0x738
    unsigned int CurrentMapMarkers_iAllocSize;   // 0x740
    char pad744[0x4];
    unsigned int CurrentMapMarkers_iSize;   // 0x748
    char pad74c[0x4];
    void *VelocityArray_pBuffer;   // 0x750
    unsigned int VelocityArray_iAllocSize;   // 0x758
    char pad75c[0x4];
    unsigned int VelocityArray_iSize;   // 0x760
    char pad764[0x4];
    void *RunesCast_pBuffer;   // 0x768
    unsigned int RunesCast_iAllocSize;   // 0x770
    char pad774[0x4];
    unsigned int RunesCast_iSize;   // 0x778
    char pad77c[0x4];
    void *pAnimationImageSpaceModifierA_pBuffer;   // 0x780
    unsigned int pAnimationImageSpaceModifierA_iAllocSize;   // 0x788
    char pad78c[0x4];
    unsigned int pAnimationImageSpaceModifierA_iSize;   // 0x790
    char pad794[0x4];
    void *pAnimationImageSpaceInstanceA_pBuffer;   // 0x798
    unsigned int pAnimationImageSpaceInstanceA_iAllocSize;   // 0x7a0
    char pad7a4[0x4];
    unsigned int pAnimationImageSpaceInstanceA_iSize;   // 0x7a8
    char pad7ac[0x4];
    void *PlayerLights_pBuffer;   // 0x7b0
    unsigned int PlayerLights_iAllocSize;   // 0x7b8
    char pad7bc[0x4];
    unsigned int PlayerLights_iSize;   // 0x7c0
    char pad7c4[0x4];
    void *listQuestLog_m_item;   // 0x7c8
    void *listQuestLog_m_pkNext;   // 0x7d0
    void *listObjectives_pBuffer;   // 0x7d8
    unsigned int listObjectives_iAllocSize;   // 0x7e0
    char pad7e4[0x4];
    unsigned int listObjectives_iSize;   // 0x7e8
    char pad7ec[0x10];
    unsigned int QuestTargets_uiSize;   // 0x7fc
    unsigned int QuestTargets_uiFree;   // 0x800
    unsigned int QuestTargets_uiLastFree;   // 0x804
    void *QuestTargets_pTerminator;   // 0x808
    char pad810[0x8];
    void *QuestTargets_pTable;   // 0x818
    char pad820[0xc];
    unsigned int CurrentSayOnceInfosMap_uiSize;   // 0x82c
    unsigned int CurrentSayOnceInfosMap_uiFree;   // 0x830
    unsigned int CurrentSayOnceInfosMap_uiLastFree;   // 0x834
    void *CurrentSayOnceInfosMap_pTerminator;   // 0x838
    char pad840[0x8];
    void *CurrentSayOnceInfosMap_pTable;   // 0x848
    char pad850[0xc];
    unsigned int CurrentSpeechRepeatMap_uiSize;   // 0x85c
    unsigned int CurrentSpeechRepeatMap_uiFree;   // 0x860
    unsigned int CurrentSpeechRepeatMap_uiLastFree;   // 0x864
    void *CurrentSpeechRepeatMap_pTerminator;   // 0x868
    char pad870[0x8];
    void *CurrentSpeechRepeatMap_pTable;   // 0x878
    unsigned int DroppedRefList_m_item_iBits;   // 0x880
    char pad884[0x4];
    void *DroppedRefList_m_pkNext;   // 0x888
    char pad890[0x8];
    unsigned int RandomDoorSpaceMap_m_uiHashSize;   // 0x898
    char pad89c[0x4];
    void *RandomDoorSpaceMap_m_ppkHashTable;   // 0x8a0
    unsigned int RandomDoorSpaceMap_m_kAllocator_m_uiCount;   // 0x8a8
    char pad8ac[0x4];
    void *pCachedWorldspace;   // 0x8b0
    float ExteriorPosition_x;   // 0x8b8
    float ExteriorPosition_y;   // 0x8bc
    float ExteriorPosition_z;   // 0x8c0
    char pad8c4[0x1c];
    unsigned int PipboyAnimSubGraph_iSize;   // 0x8e0
    char pad8e4[0x4];
    void *kQueuedTargetLoc_pWorld;   // 0x8e8
    void *kQueuedTargetLoc_pInterior;   // 0x8f0
    void *kQueuedTargetLoc_pTransitionTel;   // 0x8f8
    float kQueuedTargetLoc_Location_x;   // 0x900
    float kQueuedTargetLoc_Location_y;   // 0x904
    float kQueuedTargetLoc_Location_z;   // 0x908
    float kQueuedTargetLoc_Angle_x;   // 0x90c
    float kQueuedTargetLoc_Angle_y;   // 0x910
    float kQueuedTargetLoc_Angle_z;   // 0x914
    void *kQueuedTargetLoc_pWalkThroughDoor;   // 0x918
    void *kQueuedTargetLoc_pfnArrivalFunc;   // 0x920
    __int64 kQueuedTargetLoc_iArrivalFuncData;   // 0x928
    unsigned int kQueuedTargetLoc_hFurnitureRef_iBits;   // 0x930
    unsigned int kQueuedTargetLoc_hFastTravelMarker_iBits;   // 0x934
    float kQueuedTargetLoc_fFastTravelDist;   // 0x938
    bool kQueuedTargetLoc_bResetWeather;   // 0x93c
    bool kQueuedTargetLoc_bAllowAutoSave;   // 0x93d
    bool kQueuedTargetLoc_bPreventLoadMenu;   // 0x93e
    bool kQueuedTargetLoc_bSkyTransition;   // 0x93f
    bool kQueuedTargetLoc_bIsValid;   // 0x940
    char pad941[0x7];
    void *QueuedFlightLoc_pWorld;   // 0x948
    void *QueuedFlightLoc_pInterior;   // 0x950
    void *QueuedFlightLoc_pTransitionTel;   // 0x958
    float QueuedFlightLoc_Location_x;   // 0x960
    float QueuedFlightLoc_Location_y;   // 0x964
    float QueuedFlightLoc_Location_z;   // 0x968
    float QueuedFlightLoc_Angle_x;   // 0x96c
    float QueuedFlightLoc_Angle_y;   // 0x970
    float QueuedFlightLoc_Angle_z;   // 0x974
    void *QueuedFlightLoc_pWalkThroughDoor;   // 0x978
    void *QueuedFlightLoc_pfnArrivalFunc;   // 0x980
    __int64 QueuedFlightLoc_iArrivalFuncData;   // 0x988
    unsigned int QueuedFlightLoc_hFurnitureRef_iBits;   // 0x990
    unsigned int QueuedFlightLoc_hFastTravelMarker_iBits;   // 0x994
    float QueuedFlightLoc_fFastTravelDist;   // 0x998
    bool QueuedFlightLoc_bResetWeather;   // 0x99c
    bool QueuedFlightLoc_bAllowAutoSave;   // 0x99d
    bool QueuedFlightLoc_bPreventLoadMenu;   // 0x99e
    bool QueuedFlightLoc_bSkyTransition;   // 0x99f
    bool QueuedFlightLoc_bIsValid;   // 0x9a0
    char pad9a1[0xf];
    float FlightGridCenter_x;   // 0x9b0
    float FlightGridCenter_y;   // 0x9b4
    float FlightGridCenter_z;   // 0x9b8
    char pad9bc[0x4];
    void *pFlightMountPathingSolution;   // 0x9c0
    void *pFlightMountPreloadCell;   // 0x9c8
    unsigned int MagicFailureSound_iSoundID;   // 0x9d0
    bool MagicFailureSound_bAssumeSuccess;   // 0x9d4
    unsigned char MagicFailureSound_eState;   // 0x9d5
    char pad9d6[0x2];
    void *RumorTopicInfoList_pBuffer;   // 0x9d8
    unsigned int RumorTopicInfoList_iAllocSize;   // 0x9e0
    char pad9e4[0x4];
    unsigned int RumorTopicInfoList_iSize;   // 0x9e8
    char pad9ec[0x4];
    unsigned int TestChallangeInfoID;   // 0x9f0
    char pad9f4[0x4];
    void *pClosestConversation;   // 0x9f8
    void *pAIConversationRunning;   // 0xa00
    int iNumberofStealWarnings;   // 0xa08
    float fStealWarningTimer;   // 0xa0c
    int iNumberofPickpocketWarnings;   // 0xa10
    float fPickPocketWarningTimer;   // 0xa14
    float WarnToLeaveTimeStamp_fTimeStamp;   // 0xa18
    float UsingTeleportDoorTimeStamp_fTimeStamp;   // 0xa1c
    void *spIronsightsDOFInstance_m_pObject;   // 0xa20
    void *pCurrentPrisonFaction;   // 0xa28
    unsigned int iJailSentence;   // 0xa30
    char pada34[0x4];
    void *spAutoAimDebugSphere_m_pObject;   // 0xa38
    void *pCurrHolotape;   // 0xa40
    unsigned int soundHand_iSoundID;   // 0xa48
    bool soundHand_bAssumeSuccess;   // 0xa4c
    unsigned char soundHand_eState;   // 0xa4d
    char pada4e[0x2];
    int iVampireFeedDetection;   // 0xa50
    unsigned int uiMapMarkerIterator;   // 0xa54
    unsigned int hForceActivateRef_iBits;   // 0xa58
    unsigned int hLoopingActivateRef_iBits;   // 0xa5c
    unsigned int uiDialogueCameraLastSceneID;   // 0xa60
    char pada64[0xb4];
    int eMostRecentAction;   // 0xb18
    unsigned int hActorDoingPlayerCommand_iBits;   // 0xb1c
    char padb20[0xc];
    bool PlayerCurrentCommandType_OptionalValue_hasValue;   // 0xb2c
    char padb2d[0x3];
    unsigned int PlayerCurrentCommandType_DataLock_OwningThread;   // 0xb30
    unsigned int PlayerCurrentCommandType_DataLock_uiLockCount;   // 0xb34
    void *GrabSpringA_pBuffer;   // 0xb38
    unsigned int GrabSpringA_iAllocSize;   // 0xb40
    char padb44[0x4];
    unsigned int GrabSpringA_iSize;   // 0xb48
    char padb4c[0x4];
    float GrabUserRotation_x;   // 0xb50
    float GrabUserRotation_y;   // 0xb54
    float GrabUserRotation_z;   // 0xb58
    unsigned int hGrabbedObject_iBits;   // 0xb5c
    float fGrabObjectWeight;   // 0xb60
    float fGrabDistance;   // 0xb64
    unsigned int uiSecondsToSleepPerUpdate;   // 0xb68
    unsigned int uiSleepSeconds;   // 0xb6c
    void *sp1stPersonBipedAnim_pPtr;   // 0xb70
    void *sp1stPerson3D_m_pObject;   // 0xb78
    void *p1stPersonTorso;   // 0xb80
    void *p1stPersonEye;   // 0xb88
    float fEyeHeight;   // 0xb90
    float fGreetTimer;   // 0xb94
    float fEncumberedTimer;   // 0xb98
    float fPowerAttackTimer;   // 0xb9c
    float fAutoReloadTimer;   // 0xba0
    float fPivotToFaceCamera;   // 0xba4
    int ihourstosleep;   // 0xba8
    int iAmountStolenSold;   // 0xbac
    unsigned int uiValueStolen;   // 0xbb0
    unsigned int hLastRiddenMount_iBits;   // 0xbb4
    unsigned int hLightTarget_iBits;   // 0xbb8
    float fSortActorDistanceTimer;   // 0xbbc
    float fSitHeadingDelta;   // 0xbc0
    unsigned int hPlayerMapMarker_iBits;   // 0xbc4
    void *pPlayerMarkerPath;   // 0xbc8
    unsigned int uiSkillTrainingsThisLevel;   // 0xbd0
    char padbd4[0x4];
    void *pDefaultClass;   // 0xbd8
    char padbe0[0x20];
    void *pPendingPoison;   // 0xc00
    unsigned __int64 iLastPlayingTimeUpdate;   // 0xc08
    unsigned __int64 iTotalPlayingTime;   // 0xc10
    unsigned int iCharacterSeed;   // 0xc18
    char padc1c[0x4];
    void *pLastKnownGoodLocation;   // 0xc20
    void *sp1stPersonLight_m_pObject;   // 0xc28
    void *sp3rdPersonLight_m_pObject;   // 0xc30
    void *spPipboyLight_m_pObject;   // 0xc38
    void *spNiPipboyLight_m_pObject;   // 0xc40
    float fDropAngleMod;   // 0xc48
    float fLastDropAngleMod;   // 0xc4c
    char padc50[0xc];
    bool hAutoAimActor_OptionalValue_hasValue;   // 0xc5c
    char padc5d[0x3];
    unsigned int hAutoAimActor_DataLock_OwningThread;   // 0xc60
    unsigned int hAutoAimActor_DataLock_uiLockCount;   // 0xc64
    unsigned int hHomingTarget_iBits;   // 0xc68
    float fHomingTargetTimer;   // 0xc6c
    void *spTargeted3D_m_pObject;   // 0xc70
    void *pCombatGroup;   // 0xc78
    void *ActorsToDisplayOnTheHUDArray_pBuffer;   // 0xc80
    unsigned int ActorsToDisplayOnTheHUDArray_iAllocSize;   // 0xc88
    char padc8c[0x4];
    unsigned int ActorsToDisplayOnTheHUDArray_iSize;   // 0xc90
    char padc94[0x4];
    void *LastOneHandItemArray_pBuffer;   // 0xc98
    unsigned int LastOneHandItemArray_iAllocSize;   // 0xca0
    char padca4[0x4];
    unsigned int LastOneHandItemArray_iSize;   // 0xca8
    char padcac[0x4];
    unsigned int iTeammateCount;   // 0xcb0
    float fCombatTimer;   // 0xcb4
    float fYieldTimer;   // 0xcb8
    float fChaseTimer;   // 0xcbc
    float fDrawSheatheSafetyTimer;   // 0xcc0
    unsigned int uiActiveCombatantCount;   // 0xcc4
    void *pCurrentLocation;   // 0xcc8
    float fCachedVelocityTimeStamp_fTimeStamp;   // 0xcd0
    float fTelekinesisDistance;   // 0xcd4
    float fCommandTimer;   // 0xcd8
    float fDialogueCameraChangeRate;   // 0xcdc
    float fFireWeaponEventTimer;   // 0xce0
    int aeAnimationObjectAction;   // 0xce4
    int eGrabType;   // 0xce8
    unsigned int hAssumedIdentity_iBits;   // 0xcec
    char cMurder;   // 0xcf0
    unsigned char _PerkCount;   // 0xcf1
    unsigned char byCharGenFlag;   // 0xcf2
    char padcf3[0x5];
    void *pResistArrestCrime;   // 0xcf8
    void *pTintingData;   // 0xd00
    void *pComplexion;   // 0xd08
    void *pCharGenRace;   // 0xd10
    void *pCurrentAlchemyEffect;   // 0xd18
    void *pCurrentTemperingInventoryItem;   // 0xd20
    void *pCommandTarget;   // 0xd28
    void *pWalkThroughDoor;   // 0xd30
    int eCurrentCommand;   // 0xd38
    int ePlayerDialogueInput;   // 0xd3c
    void *pStimpakTarget;   // 0xd40
    float fVATSCriticalCharge;   // 0xd48
    unsigned int uiVATSCriticalCount;   // 0xd4c
    unsigned int uiMaxVATSCriticalCount;   // 0xd50
    float fTimeBlendingOutFirstPersonOffset;   // 0xd54
    unsigned int hLastMagnetismActor_iBits;   // 0xd58
    float MagnetismActorPos_x;   // 0xd5c
    float MagnetismActorPos_y;   // 0xd60
    float MagnetismActorPos_z;   // 0xd64
    unsigned int hWorkstationBeingLeft_iBits;   // 0xd68
    unsigned int hActorLeavingWorkstation_iBits;   // 0xd6c
    void *pAllowDialogueCameraScene;   // 0xd70
    unsigned int hHelloActor_iBits;   // 0xd78
    char padd7c[0x4];
    void *pWeaponAmmoRef;   // 0xd80
    int EquippingAmmoCount;   // 0xd88
    float fDialogueCameraResumeTimer;   // 0xd8c
    unsigned int hLastUsedPowerArmor_iBits;   // 0xd90
    char padd94[0x4];
    void *pLastUsedPowerArmorMarkerPath;   // 0xd98
    void *pLastUsedThrownWeapon;   // 0xda0
    unsigned int hPowerArmorInteriorSoundHandle_iSoundID;   // 0xda8
    bool hPowerArmorInteriorSoundHandle_bAssumeSuccess;   // 0xdac
    unsigned char hPowerArmorInteriorSoundHandle_eState;   // 0xdad
    char paddae[0x2];
    void *LockedTerminalsA_pBuffer;   // 0xdb0
    unsigned int LockedTerminalsA_iAllocSize;   // 0xdb8
    char paddbc[0x4];
    unsigned int LockedTerminalsA_iSize;   // 0xdc0
    char paddc4[0x4];
    void *BoneMapping1stTo3rdA_pBuffer;   // 0xdc8
    unsigned int BoneMapping1stTo3rdA_iAllocSize;   // 0xdd0
    char paddd4[0x4];
    unsigned int BoneMapping1stTo3rdA_iSize;   // 0xdd8
    char padddc[0x14];
    bool SyncedXPChange_hasValue;   // 0xdf0
    char paddf1[0x3];
    unsigned char eQueuedSwitch;   // 0xdf4
    char paddf5[0x3];
    unsigned int CharGenHUDMode;   // 0xdf8
    char paddfc[0x14];
};
}
