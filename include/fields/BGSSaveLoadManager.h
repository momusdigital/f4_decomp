#pragma once
// The members of BGSSaveLoadManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSaveLoadManager
{
    char pad00[0x8];
    void *SaveGameListA_pBuffer;   // 0x08
    unsigned int SaveGameListA_iAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int SaveGameListA_iSize;   // 0x18
    char pad1c[0x4];
    bool bIsSaveListBuilt;   // 0x20
    char pad21[0x3];
    unsigned int iSaveGameCount;   // 0x24
    unsigned int iCurrentSaveGameNumber;   // 0x28
    char pad2c[0x4];
    unsigned __int64 SaveGameListBuildID;   // 0x30
    unsigned int uiCurrentAutoSaveNumber;   // 0x38
    bool bSimulatedMode;   // 0x3c
    bool bAutosaveDisabledForDiskspace;   // 0x3d
    char pad3e[0x2];
    unsigned int uiQueuedTasks;   // 0x40
    unsigned int SaveOperationDelayCounter;   // 0x44
    void *pQueuedEntryToLoad;   // 0x48
    unsigned __int64 uiLastSaveTime;   // 0x50
    bool bSavingAllowed;   // 0x58
    char pad59[0x7];
    void *pMostRecentSaveGame;   // 0x60
    int iMostRecentSaveGameDeviceID;   // 0x68
    char pad6c[0x10];
    unsigned int PlayerIDNameMap_uiSize;   // 0x7c
    unsigned int PlayerIDNameMap_uiFree;   // 0x80
    unsigned int PlayerIDNameMap_uiLastFree;   // 0x84
    void *PlayerIDNameMap_pTerminator;   // 0x88
    char pad90[0x8];
    void *PlayerIDNameMap_pTable;   // 0x98
    char pada0[0xc];
    unsigned int EditorIdLocationMap_uiSize;   // 0xac
    unsigned int EditorIdLocationMap_uiFree;   // 0xb0
    unsigned int EditorIdLocationMap_uiLastFree;   // 0xb4
    void *EditorIdLocationMap_pTerminator;   // 0xb8
    char padc0[0x8];
    void *EditorIdLocationMap_pTable;   // 0xc8
    unsigned __int64 CurrentPlayerID;   // 0xd0
    unsigned __int64 DisplayPlayerID;   // 0xd8
    void *SavefileNameToDelete_pData;   // 0xe0
    char pade8[0xc];
    unsigned int AutosaveFileNames_uiSize;   // 0xf4
    unsigned int AutosaveFileNames_uiFree;   // 0xf8
    unsigned int AutosaveFileNames_uiLastFree;   // 0xfc
    void *AutosaveFileNames_pTerminator;   // 0x100
    char pad108[0x8];
    void *AutosaveFileNames_pTable;   // 0x110
    void *QuicksaveFileName_pData;   // 0x118
    void *ExitsaveFileName_pData;   // 0x120
    bool bHasSaveData;   // 0x128
    char pad129[0x7];
    void *pSaveLoadFile;   // 0x130
    bool bReturnedFromSysUtil;   // 0x138
    bool bSysUtilLoadDataComplete;   // 0x139
    char pad13a[0x6];
    void *pSysUtilSaveCompleteCallback;   // 0x140
    void *pSysUtilLoadCompleteCallback;   // 0x148
    unsigned int SaveDataCreateImage_iSize;   // 0x150
    unsigned int SaveDataCreateImage_iWidth;   // 0x154
    unsigned int SaveDataCreateImage_iHeight;   // 0x158
    char pad15c[0x4];
    void *SaveDataCreateImage_pBuffer;   // 0x160
    unsigned int SaveDataBackgroundImage_iSize;   // 0x168
    unsigned int SaveDataBackgroundImage_iWidth;   // 0x16c
    unsigned int SaveDataBackgroundImage_iHeight;   // 0x170
    char pad174[0x4];
    void *SaveDataBackgroundImage_pBuffer;   // 0x178
    unsigned int SaveDataIconEncodedImage_iSize;   // 0x180
    unsigned int SaveDataIconEncodedImage_iWidth;   // 0x184
    unsigned int SaveDataIconEncodedImage_iHeight;   // 0x188
    char pad18c[0x4];
    void *SaveDataIconEncodedImage_pBuffer;   // 0x190
    char pad198[0x70];
    void *SaveLoadTasksThread_CriticalSection_CriticalSection_DebugInfo;   // 0x208
    long SaveLoadTasksThread_CriticalSection_CriticalSection_LockCount;   // 0x210
    long SaveLoadTasksThread_CriticalSection_CriticalSection_RecursionCount;   // 0x214
    void *SaveLoadTasksThread_CriticalSection_CriticalSection_OwningThread;   // 0x218
    void *SaveLoadTasksThread_CriticalSection_CriticalSection_LockSemaphore;   // 0x220
    unsigned __int64 SaveLoadTasksThread_CriticalSection_CriticalSection_SpinCount;   // 0x228
    void *SaveLoadTasksThread_m_ThreadHandle;   // 0x230
    void *SaveLoadTasksThread_m_ParentHandle;   // 0x238
    unsigned int SaveLoadTasksThread_m_ThreadID;   // 0x240
    unsigned int SaveLoadTasksThread_m_ParentID;   // 0x244
    bool SaveLoadTasksThread_bThreadIsActive;   // 0x248
    char pad249[0x7];
    bool SaveLoadTasksThread_IsRunnning;   // 0x250
    bool SaveLoadTasksThread_IsBusy;   // 0x251
    char pad252[0x6];
    void *SaveLoadTasksThread_HaveTask_hEvent;   // 0x258
    char pad260[0x6a0];
    void *SaveLoadTasksThread_AsyncSaveLoadOperationQueue_pLLQueue;   // 0x900
    char pad908[0x78];
};
}
