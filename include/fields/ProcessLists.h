#pragma once
// The members of ProcessLists by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ProcessLists
{
    char pad00[0x10];
    void *MovementSyncSema_hSemaphore;   // 0x10
    float fCrimeUpdateTimer;   // 0x18
    float fRemoveExcessDeadTimer;   // 0x1c
    int iNumberHighActors;   // 0x20
    int iNumberFullyEnabledHighActors;   // 0x24
    int iCrimeNumber;   // 0x28
    unsigned int hStatdetect_iBits;   // 0x2c
    bool bRunDetection;   // 0x30
    bool bShowDetectionStats;   // 0x31
    bool bProcessHigh;   // 0x32
    bool bProcessLow;   // 0x33
    bool bProcessMHigh;   // 0x34
    bool bProcessMLow;   // 0x35
    bool bProcessSche;   // 0x36
    bool bShowSubtitle;   // 0x37
    bool bUpdatingLowList;   // 0x38
    char pad39[0x3];
    float fSecondsPassedNoProcess;   // 0x3c
    void *HighActorHandleArray_pBuffer;   // 0x40
    unsigned int HighActorHandleArray_iAllocSize;   // 0x48
    char pad4c[0x4];
    unsigned int HighActorHandleArray_iSize;   // 0x50
    char pad54[0x4];
    void *LowActorHandleArray_pBuffer;   // 0x58
    unsigned int LowActorHandleArray_iAllocSize;   // 0x60
    char pad64[0x4];
    unsigned int LowActorHandleArray_iSize;   // 0x68
    char pad6c[0x4];
    void *MiddleHighActorHandleArray_pBuffer;   // 0x70
    unsigned int MiddleHighActorHandleArray_iAllocSize;   // 0x78
    char pad7c[0x4];
    unsigned int MiddleHighActorHandleArray_iSize;   // 0x80
    char pad84[0x4];
    void *MiddleLowActorHandleArray_pBuffer;   // 0x88
    unsigned int MiddleLowActorHandleArray_iAllocSize;   // 0x90
    char pad94[0x4];
    unsigned int MiddleLowActorHandleArray_iSize;   // 0x98
    char pad9c[0x5c];
    void *GlobalTempEffectA_pBuffer;   // 0xf8
    unsigned int GlobalTempEffectA_iAllocSize;   // 0x100
    char pad104[0x4];
    unsigned int GlobalTempEffectA_iSize;   // 0x108
    char pad10c[0x4];
    unsigned int GlobalEffectsLock_OwningThread;   // 0x110
    unsigned int GlobalEffectsLock_uiLockCount;   // 0x114
    void *MagicEffectA_pBuffer;   // 0x118
    unsigned int MagicEffectA_iAllocSize;   // 0x120
    char pad124[0x4];
    unsigned int MagicEffectA_iSize;   // 0x128
    char pad12c[0x4];
    unsigned int MagicEffectsLock_OwningThread;   // 0x130
    unsigned int MagicEffectsLock_uiLockCount;   // 0x134
    void *InterfaceEffectA_pBuffer;   // 0x138
    unsigned int InterfaceEffectA_iAllocSize;   // 0x140
    char pad144[0x4];
    unsigned int InterfaceEffectA_iSize;   // 0x148
    char pad14c[0x4];
    unsigned int InterfaceEffectsLock_OwningThread;   // 0x150
    unsigned int InterfaceEffectsLock_uiLockCount;   // 0x154
    void *ReferenceMuzzleFlashList_m_item;   // 0x158
    void *ReferenceMuzzleFlashList_m_pkNext;   // 0x160
    void *TempShouldMoveArray_pBuffer;   // 0x168
    unsigned int TempShouldMoveArray_iAllocSize;   // 0x170
    char pad174[0x4];
    unsigned int TempShouldMoveArray_iSize;   // 0x178
    char pad17c[0x4];
    unsigned int AliveActorList_m_item_iBits;   // 0x180
    char pad184[0x4];
    void *AliveActorList_m_pkNext;   // 0x188
    unsigned int IdleChatterActorList_m_item_iBits;   // 0x190
    char pad194[0x4];
    void *IdleChatterActorList_m_pkNext;   // 0x198
    unsigned int RandomDialogueActorList_m_item_iBits;   // 0x1a0
    char pad1a4[0x4];
    void *RandomDialogueActorList_m_pkNext;   // 0x1a8
    void *InitPackageLocationsQueue_pBuffer;   // 0x1b0
    unsigned int InitPackageLocationsQueue_iAllocSize;   // 0x1b8
    char pad1bc[0x4];
    unsigned int InitPackageLocationsQueue_iSize;   // 0x1c0
    char pad1c4[0x4];
    unsigned int PackageLocationsQueueLock_OwningThread;   // 0x1c8
    unsigned int PackageLocationsQueueLock_uiLockCount;   // 0x1cc
    void *InitAnimPositionQueue_pBuffer;   // 0x1d0
    unsigned int InitAnimPositionQueue_iAllocSize;   // 0x1d8
    char pad1dc[0x4];
    unsigned int InitAnimPositionQueue_iSize;   // 0x1e0
    char pad1e4[0x4];
    void *SyncPositionQueue_pBuffer;   // 0x1e8
    unsigned int SyncPositionQueue_iAllocSize;   // 0x1f0
    char pad1f4[0x4];
    unsigned int SyncPositionQueue_iSize;   // 0x1f8
    char pad1fc[0x4];
    float fPlayerActionCommentTimer;   // 0x200
    float fPlayerKnockObjectCommentTimer;   // 0x204
    unsigned int iCurrentLowActor;   // 0x208
    unsigned int iCurrentMiddleHighActor;   // 0x20c
    unsigned int iCurrentMiddleLowActor;   // 0x210
    bool bRunSchedules;   // 0x214
    bool bRunMovement;   // 0x215
    bool bRunAnimations;   // 0x216
    bool bUpdateActorsInPlayerCell;   // 0x217
};
}
