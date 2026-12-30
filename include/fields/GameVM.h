#pragma once
// The members of GameVM by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct GameVM
{
    char pad00[0x58];
    unsigned int mLock_OwningThread;   // 0x58
    unsigned int mLock_uiLockCount;   // 0x5c
    void *pSinksA_pBuffer;   // 0x60
    unsigned int pSinksA_iAllocSize;   // 0x68
    char pad6c[0x4];
    unsigned int pSinksA_iSize;   // 0x70
    char pad74[0x4];
    void *pPendingRegistersA_pBuffer;   // 0x78
    unsigned int pPendingRegistersA_iAllocSize;   // 0x80
    char pad84[0x4];
    unsigned int pPendingRegistersA_iSize;   // 0x88
    char pad8c[0x4];
    void *pPendingUnregistersA_pBuffer;   // 0x90
    unsigned int pPendingUnregistersA_iAllocSize;   // 0x98
    char pad9c[0x4];
    unsigned int pPendingUnregistersA_iSize;   // 0xa0
    char pada4[0x4];
    unsigned char cNotifying;   // 0xa8
    char pada9[0x7];
    void *pImpl_pPtr;   // 0xb0
    void *pSaveLoadInterface;   // 0xb8
    void *pDebugInterface;   // 0xc0
    char padc8[0x8];
    unsigned int kMemoryPagePolicy_uiMinPageSizeC;   // 0xd0
    unsigned int kMemoryPagePolicy_uiMaxPageSizeC;   // 0xd4
    unsigned int kMemoryPagePolicy_uiMaxAllocatedMemoryC;   // 0xd8
    unsigned int kMemoryPagePolicy_MaxStackDepthC;   // 0xdc
    bool kMemoryPagePolicy_bIgnoreMemoryLimit;   // 0xe0
    bool kMemoryPagePolicy_bOutOfMemory;   // 0xe1
    char pade2[0x2];
    unsigned int kMemoryPagePolicy_kDataLock_OwningThread;   // 0xe4
    unsigned int kMemoryPagePolicy_kDataLock_uiLockCount;   // 0xe8
    unsigned int kMemoryPagePolicy_uiCurrentMemorySize;   // 0xec
    unsigned int kMemoryPagePolicy_uiMaxAdditionalAllocations;   // 0xf0
    char padf4[0xc];
    void *kScriptLoader_rErrorHandler;   // 0x100
    void *kScriptLoader_pScriptStore_pPtr;   // 0x108
    void *kScriptLoader_StringTable_spScrapPages__Myptr;   // 0x110
    void *kScriptLoader_StringTable_spEntries__Myptr;   // 0x118
    int kScriptLoader_StringTable_IndexSize;   // 0x120
    char pad124[0x4];
    unsigned char kScriptLoader_ucFileMajorVersion;   // 0x128
    unsigned char kScriptLoader_ucFileMinorVersion;   // 0x129
    unsigned char kScriptLoader_ucLoadFlags;   // 0x12a
    char pad12b[0xd];
    unsigned int kLogger_mLock_OwningThread;   // 0x138
    unsigned int kLogger_mLock_uiLockCount;   // 0x13c
    void *kLogger_pSinksA_pBuffer;   // 0x140
    unsigned int kLogger_pSinksA_iAllocSize;   // 0x148
    char pad14c[0x4];
    unsigned int kLogger_pSinksA_iSize;   // 0x150
    char pad154[0x4];
    void *kLogger_pPendingRegistersA_pBuffer;   // 0x158
    unsigned int kLogger_pPendingRegistersA_iAllocSize;   // 0x160
    char pad164[0x4];
    unsigned int kLogger_pPendingRegistersA_iSize;   // 0x168
    char pad16c[0x4];
    void *kLogger_pPendingUnregistersA_pBuffer;   // 0x170
    unsigned int kLogger_pPendingUnregistersA_iAllocSize;   // 0x178
    char pad17c[0x4];
    unsigned int kLogger_pPendingUnregistersA_iSize;   // 0x180
    char pad184[0x4];
    unsigned char kLogger_cNotifying;   // 0x188
    char pad189[0x7];
    void *kLogger_sLogName_pData;   // 0x190
    unsigned int kLogger_DataLock_OwningThread;   // 0x198
    unsigned int kLogger_DataLock_uiLockCount;   // 0x19c
    char pad1a0[0xc];
    unsigned int kLogger_ThreadErrors_uiSize;   // 0x1ac
    unsigned int kLogger_ThreadErrors_uiFree;   // 0x1b0
    unsigned int kLogger_ThreadErrors_uiLastFree;   // 0x1b4
    void *kLogger_ThreadErrors_pTerminator;   // 0x1b8
    char pad1c0[0x8];
    void *kLogger_ThreadErrors_pTable;   // 0x1c8
    void *kLogger_sLogFolder_pData;   // 0x1d0
    void *kLogger_pLog;   // 0x1d8
    char pad1e0[0x8];
    unsigned int kHandlePolicy_kPersistLock_OwningThread;   // 0x1e8
    unsigned int kHandlePolicy_kPersistLock_uiLockCount;   // 0x1ec
    char pad1f0[0xc];
    unsigned int kHandlePolicy_kPersistRefCount_uiSize;   // 0x1fc
    unsigned int kHandlePolicy_kPersistRefCount_uiFree;   // 0x200
    unsigned int kHandlePolicy_kPersistRefCount_uiLastFree;   // 0x204
    void *kHandlePolicy_kPersistRefCount_pTerminator;   // 0x208
    char pad210[0x8];
    void *kHandlePolicy_kPersistRefCount_pTable;   // 0x218
    char pad220[0xc];
    unsigned int kHandlePolicy_kQueuedPromotes_uiSize;   // 0x22c
    unsigned int kHandlePolicy_kQueuedPromotes_uiFree;   // 0x230
    unsigned int kHandlePolicy_kQueuedPromotes_uiLastFree;   // 0x234
    void *kHandlePolicy_kQueuedPromotes_pTerminator;   // 0x238
    char pad240[0x8];
    void *kHandlePolicy_kQueuedPromotes_pTable;   // 0x248
    unsigned int kHandlePolicy_RemapLock_OwningThread;   // 0x250
    unsigned int kHandlePolicy_RemapLock_uiLockCount;   // 0x254
    char pad258[0xc];
    unsigned int kHandlePolicy_ChangedFormIDs_uiSize;   // 0x264
    unsigned int kHandlePolicy_ChangedFormIDs_uiFree;   // 0x268
    unsigned int kHandlePolicy_ChangedFormIDs_uiLastFree;   // 0x26c
    void *kHandlePolicy_ChangedFormIDs_pTerminator;   // 0x270
    char pad278[0x8];
    void *kHandlePolicy_ChangedFormIDs_pTable;   // 0x280
    char pad288[0x8];
    void *kObjectBindPolicy_pVM;   // 0x290
    void *kObjectBindPolicy_pBindInterface;   // 0x298
    unsigned int kObjectBindPolicy_kAttachedScriptsLock_OwningThread;   // 0x2a0
    unsigned int kObjectBindPolicy_kAttachedScriptsLock_uiLockCount;   // 0x2a4
    char pad2a8[0xc];
    unsigned int kObjectBindPolicy_kAttachedScripts_uiSize;   // 0x2b4
    unsigned int kObjectBindPolicy_kAttachedScripts_uiFree;   // 0x2b8
    unsigned int kObjectBindPolicy_kAttachedScripts_uiLastFree;   // 0x2bc
    void *kObjectBindPolicy_kAttachedScripts_pTerminator;   // 0x2c0
    char pad2c8[0x8];
    void *kObjectBindPolicy_kAttachedScripts_pTable;   // 0x2d0
    unsigned int kObjectBindPolicy_kQueueLock_OwningThread;   // 0x2d8
    unsigned int kObjectBindPolicy_kQueueLock_uiLockCount;   // 0x2dc
    bool kObjectBindPolicy_bResolveCalled;   // 0x2e0
    bool kObjectBindPolicy_bIgnoringClear;   // 0x2e1
    bool kObjectBindPolicy_bInitialLoadDone;   // 0x2e2
    char pad2e3[0x11];
    unsigned int kObjectBindPolicy_kQueuedObjects_uiSize;   // 0x2f4
    unsigned int kObjectBindPolicy_kQueuedObjects_uiFree;   // 0x2f8
    unsigned int kObjectBindPolicy_kQueuedObjects_uiLastFree;   // 0x2fc
    void *kObjectBindPolicy_kQueuedObjects_pTerminator;   // 0x300
    char pad308[0x8];
    void *kObjectBindPolicy_kQueuedObjects_pTable;   // 0x310
    void *kObjectBindPolicy_kQueuedAliases_pBuffer;   // 0x318
    unsigned int kObjectBindPolicy_kQueuedAliases_iAllocSize;   // 0x320
    char pad324[0x4];
    unsigned int kObjectBindPolicy_kQueuedAliases_iSize;   // 0x328
    char pad32c[0x10];
    unsigned int kObjectBindPolicy_kInitiallyLoadedObjects_uiSize;   // 0x33c
    unsigned int kObjectBindPolicy_kInitiallyLoadedObjects_uiFree;   // 0x340
    unsigned int kObjectBindPolicy_kInitiallyLoadedObjects_uiLastFree;   // 0x344
    void *kObjectBindPolicy_kInitiallyLoadedObjects_pTerminator;   // 0x348
    char pad350[0x8];
    void *kObjectBindPolicy_kInitiallyLoadedObjects_pTable;   // 0x358
    void *pScriptStore_pPtr;   // 0x360
    char pad368[0xc];
    unsigned int kFragmentSystem_kQuestFragments_uiSize;   // 0x374
    unsigned int kFragmentSystem_kQuestFragments_uiFree;   // 0x378
    unsigned int kFragmentSystem_kQuestFragments_uiLastFree;   // 0x37c
    void *kFragmentSystem_kQuestFragments_pTerminator;   // 0x380
    char pad388[0x8];
    void *kFragmentSystem_kQuestFragments_pTable;   // 0x390
    unsigned int kFragmentSystem_kQuestFragmentSpinLock_OwningThread;   // 0x398
    unsigned int kFragmentSystem_kQuestFragmentSpinLock_uiLockCount;   // 0x39c
    char pad3a0[0xc];
    unsigned int kFragmentSystem_kTopicInfoFragments_uiSize;   // 0x3ac
    unsigned int kFragmentSystem_kTopicInfoFragments_uiFree;   // 0x3b0
    unsigned int kFragmentSystem_kTopicInfoFragments_uiLastFree;   // 0x3b4
    void *kFragmentSystem_kTopicInfoFragments_pTerminator;   // 0x3b8
    char pad3c0[0x8];
    void *kFragmentSystem_kTopicInfoFragments_pTable;   // 0x3c8
    unsigned int kFragmentSystem_kTopicInfoFragmentSpinLock_OwningThread;   // 0x3d0
    unsigned int kFragmentSystem_kTopicInfoFragmentSpinLock_uiLockCount;   // 0x3d4
    char pad3d8[0xc];
    unsigned int kFragmentSystem_kSceneFragments_uiSize;   // 0x3e4
    unsigned int kFragmentSystem_kSceneFragments_uiFree;   // 0x3e8
    unsigned int kFragmentSystem_kSceneFragments_uiLastFree;   // 0x3ec
    void *kFragmentSystem_kSceneFragments_pTerminator;   // 0x3f0
    char pad3f8[0x8];
    void *kFragmentSystem_kSceneFragments_pTable;   // 0x400
    unsigned int kFragmentSystem_kSceneFragmentSpinLock_OwningThread;   // 0x408
    unsigned int kFragmentSystem_kSceneFragmentSpinLock_uiLockCount;   // 0x40c
    char pad410[0xc];
    unsigned int kFragmentSystem_kPackageFragments_uiSize;   // 0x41c
    unsigned int kFragmentSystem_kPackageFragments_uiFree;   // 0x420
    unsigned int kFragmentSystem_kPackageFragments_uiLastFree;   // 0x424
    void *kFragmentSystem_kPackageFragments_pTerminator;   // 0x428
    char pad430[0x8];
    void *kFragmentSystem_kPackageFragments_pTable;   // 0x438
    unsigned int kFragmentSystem_kPackageFragmentSpinLock_OwningThread;   // 0x440
    unsigned int kFragmentSystem_kPackageFragmentSpinLock_uiLockCount;   // 0x444
    char pad448[0xc];
    unsigned int kFragmentSystem_kPerkFragments_uiSize;   // 0x454
    unsigned int kFragmentSystem_kPerkFragments_uiFree;   // 0x458
    unsigned int kFragmentSystem_kPerkFragments_uiLastFree;   // 0x45c
    void *kFragmentSystem_kPerkFragments_pTerminator;   // 0x460
    char pad468[0x8];
    void *kFragmentSystem_kPerkFragments_pTable;   // 0x470
    unsigned int kFragmentSystem_kPerkFragmentSpinLock_OwningThread;   // 0x478
    unsigned int kFragmentSystem_kPerkFragmentSpinLock_uiLockCount;   // 0x47c
    char pad480[0xc];
    unsigned int kFragmentSystem_kTerminalFragments_uiSize;   // 0x48c
    unsigned int kFragmentSystem_kTerminalFragments_uiFree;   // 0x490
    unsigned int kFragmentSystem_kTerminalFragments_uiLastFree;   // 0x494
    void *kFragmentSystem_kTerminalFragments_pTerminator;   // 0x498
    char pad4a0[0x8];
    void *kFragmentSystem_kTerminalFragments_pTable;   // 0x4a8
    unsigned int kFragmentSystem_kTerminalFragmentSpinLock_OwningThread;   // 0x4b0
    unsigned int kFragmentSystem_kTerminalFragmentSpinLock_uiLockCount;   // 0x4b4
    char pad4b8[0xc];
    unsigned int kFragmentSystem_kBoundScripts_uiSize;   // 0x4c4
    unsigned int kFragmentSystem_kBoundScripts_uiFree;   // 0x4c8
    unsigned int kFragmentSystem_kBoundScripts_uiLastFree;   // 0x4cc
    void *kFragmentSystem_kBoundScripts_pTerminator;   // 0x4d0
    char pad4d8[0x8];
    void *kFragmentSystem_kBoundScripts_pTable;   // 0x4e0
    unsigned int kFragmentSystem_kBindInfoSpinLock_OwningThread;   // 0x4e8
    unsigned int kFragmentSystem_kBindInfoSpinLock_uiLockCount;   // 0x4ec
    char pad4f0[0x8];
    unsigned int kProfiler_kDataLock_OwningThread;   // 0x4f8
    unsigned int kProfiler_kDataLock_uiLockCount;   // 0x4fc
    void *kProfiler_pGlobalProfilingLog;   // 0x500
    char pad508[0xc];
    unsigned int kProfiler_kWatchedStacks_uiSize;   // 0x514
    unsigned int kProfiler_kWatchedStacks_uiFree;   // 0x518
    unsigned int kProfiler_kWatchedStacks_uiLastFree;   // 0x51c
    void *kProfiler_kWatchedStacks_pTerminator;   // 0x520
    char pad528[0x8];
    void *kProfiler_kWatchedStacks_pTable;   // 0x530
    char pad538[0xc];
    unsigned int kProfiler_kWatchedScripts_uiSize;   // 0x544
    unsigned int kProfiler_kWatchedScripts_uiFree;   // 0x548
    unsigned int kProfiler_kWatchedScripts_uiLastFree;   // 0x54c
    void *kProfiler_kWatchedScripts_pTerminator;   // 0x550
    char pad558[0x8];
    void *kProfiler_kWatchedScripts_pTable;   // 0x560
    char pad568[0xc];
    unsigned int kProfiler_kWatchedObjects_uiSize;   // 0x574
    unsigned int kProfiler_kWatchedObjects_uiFree;   // 0x578
    unsigned int kProfiler_kWatchedObjects_uiLastFree;   // 0x57c
    void *kProfiler_kWatchedObjects_pTerminator;   // 0x580
    char pad588[0x8];
    void *kProfiler_kWatchedObjects_pTable;   // 0x590
    void *kProfiler_WatchedStackRoots_pBuffer;   // 0x598
    unsigned int kProfiler_WatchedStackRoots_iAllocSize;   // 0x5a0
    char pad5a4[0x4];
    unsigned int kProfiler_WatchedStackRoots_iSize;   // 0x5a8
    char pad5ac[0x4];
    __int64 kProfiler_ktimer_iHighPrecisionInitTime;   // 0x5b0
    float kProfiler_ktimer_fClamp;   // 0x5b8
    float kProfiler_ktimer_fClampRemainder;   // 0x5bc
    float kProfiler_ktimer_fDelta;   // 0x5c0
    float kProfiler_ktimer_fRealTimeDelta;   // 0x5c4
    unsigned __int64 kProfiler_ktimer_uiLastTime;   // 0x5c8
    unsigned __int64 kProfiler_ktimer_uiFirstTime;   // 0x5d0
    unsigned __int64 kProfiler_ktimer_uiDisabledLastTime;   // 0x5d8
    unsigned __int64 kProfiler_ktimer_uiDisabledFirstTime;   // 0x5e0
    unsigned int kProfiler_ktimer_uiDisableCounter;   // 0x5e8
    bool kProfiler_ktimer_bUseGlobalTimeMultiplierTarget;   // 0x5ec
    char pad5ed[0xb];
    unsigned int kFreezeLock_OwningThread;   // 0x5f8
    unsigned int kFreezeLock_uiLockCount;   // 0x5fc
    bool bFrozen;   // 0x600
    char pad601[0x3];
    unsigned int kVMTimeLock_OwningThread;   // 0x604
    unsigned int kVMTimeLock_uiLockCount;   // 0x608
    unsigned int uiCurrentTime;   // 0x60c
    unsigned int uiCurrentMenuModeTime;   // 0x610
    unsigned int uiCurrentGameTime;   // 0x614
    bool bUpdateHasBeenRun;   // 0x618
    bool bSaveLoad;   // 0x619
    char pad61a[0xe];
    unsigned int kRenderSafeFunctorPool1_uiLock;   // 0x628
    char pad62c[0x4];
    void *kRenderSafeFunctorPool1_pFree;   // 0x630
    char pad638[0x2008];
    unsigned int kRenderSafeFunctorQueue1_uiLock;   // 0x2640
    char pad2644[0x4];
    void *kRenderSafeFunctorQueue1_pFreeList;   // 0x2648
    void *kRenderSafeFunctorQueue1_pHead;   // 0x2650
    void *kRenderSafeFunctorQueue1_ppTail;   // 0x2658
    char pad2660[0x8];
    unsigned int kRenderSafeFunctorPool2_uiLock;   // 0x2668
    char pad266c[0x4];
    void *kRenderSafeFunctorPool2_pFree;   // 0x2670
    char pad2678[0x2008];
    unsigned int kRenderSafeFunctorQueue2_uiLock;   // 0x4680
    char pad4684[0x4];
    void *kRenderSafeFunctorQueue2_pFreeList;   // 0x4688
    void *kRenderSafeFunctorQueue2_pHead;   // 0x4690
    void *kRenderSafeFunctorQueue2_ppTail;   // 0x4698
    char pad46a0[0x8];
    unsigned int kPostRenderFunctorPool1_uiLock;   // 0x46a8
    char pad46ac[0x4];
    void *kPostRenderFunctorPool1_pFree;   // 0x46b0
    char pad46b8[0x2008];
    unsigned int kPostRenderFunctorQueue1_uiLock;   // 0x66c0
    char pad66c4[0x4];
    void *kPostRenderFunctorQueue1_pFreeList;   // 0x66c8
    void *kPostRenderFunctorQueue1_pHead;   // 0x66d0
    void *kPostRenderFunctorQueue1_ppTail;   // 0x66d8
    char pad66e0[0x8];
    unsigned int kPostRenderFunctorPool2_uiLock;   // 0x66e8
    char pad66ec[0x4];
    void *kPostRenderFunctorPool2_pFree;   // 0x66f0
    char pad66f8[0x2008];
    unsigned int kPostRenderFunctorQueue2_uiLock;   // 0x8700
    char pad8704[0x4];
    void *kPostRenderFunctorQueue2_pFreeList;   // 0x8708
    void *kPostRenderFunctorQueue2_pHead;   // 0x8710
    void *kPostRenderFunctorQueue2_ppTail;   // 0x8718
    unsigned int kRenderSafeQueueLock_OwningThread;   // 0x8720
    unsigned int kRenderSafeQueueLock_uiLockCount;   // 0x8724
    void *pRenderSafeQueueToReadFrom;   // 0x8728
    void *pRenderSafeQueueToWriteTo;   // 0x8730
    unsigned int kPostRenderQueueLock_OwningThread;   // 0x8738
    unsigned int kPostRenderQueueLock_uiLockCount;   // 0x873c
    void *pPostRenderQueueToReadFrom;   // 0x8740
    void *pPostRenderQueueToWriteTo;   // 0x8748
    unsigned int kUserLogLock_OwningThread;   // 0x8750
    unsigned int kUserLogLock_uiLockCount;   // 0x8754
    char pad8758[0xc];
    unsigned int kUserLogs_uiSize;   // 0x8764
    unsigned int kUserLogs_uiFree;   // 0x8768
    unsigned int kUserLogs_uiLastFree;   // 0x876c
    void *kUserLogs_pTerminator;   // 0x8770
    char pad8778[0x8];
    void *kUserLogs_pTable;   // 0x8780
    unsigned int kStatsWarningLock_OwningThread;   // 0x8788
    unsigned int kStatsWarningLock_uiLockCount;   // 0x878c
    unsigned int uiInitialSuspendOverageTime;   // 0x8790
    unsigned int uiInitialRunningOverageTime;   // 0x8794
    unsigned int uiInitialStackMemoryOverageTime;   // 0x8798
    unsigned int uiLastWarningTime;   // 0x879c
    unsigned int uiOverflowFlags;   // 0x87a0
    char pad87a4[0x4];
};
}
