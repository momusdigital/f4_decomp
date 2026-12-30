#pragma once
// The members of PipboyMapData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PipboyMapData
{
    char pad00[0x8];
    unsigned int mLock_OwningThread;   // 0x08
    unsigned int mLock_uiLockCount;   // 0x0c
    void *pSinksA_pBuffer;   // 0x10
    unsigned int pSinksA_iAllocSize;   // 0x18
    char pad1c[0x4];
    unsigned int pSinksA_iSize;   // 0x20
    char pad24[0x4];
    void *pPendingRegistersA_pBuffer;   // 0x28
    unsigned int pPendingRegistersA_iAllocSize;   // 0x30
    char pad34[0x4];
    unsigned int pPendingRegistersA_iSize;   // 0x38
    char pad3c[0x4];
    void *pPendingUnregistersA_pBuffer;   // 0x40
    unsigned int pPendingUnregistersA_iAllocSize;   // 0x48
    char pad4c[0x4];
    unsigned int pPendingUnregistersA_iSize;   // 0x50
    char pad54[0x4];
    unsigned char cNotifying;   // 0x58
    char pad59[0x7];
    void *PipboyDataMutex_CriticalSection_DebugInfo;   // 0x60
    long PipboyDataMutex_CriticalSection_LockCount;   // 0x68
    long PipboyDataMutex_CriticalSection_RecursionCount;   // 0x6c
    void *PipboyDataMutex_CriticalSection_OwningThread;   // 0x70
    void *PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x78
    unsigned __int64 PipboyDataMutex_CriticalSection_SpinCount;   // 0x80
    void *rThrottleManager;   // 0x88
    void *rRootValue;   // 0x90
    char pad98[0x50];
    void *rMapObject;   // 0xe8
    char padf0[0xc];
    unsigned int TravelLocationsMarkers_uiSize;   // 0xfc
    unsigned int TravelLocationsMarkers_uiFree;   // 0x100
    unsigned int TravelLocationsMarkers_uiLastFree;   // 0x104
    void *TravelLocationsMarkers_pTerminator;   // 0x108
    char pad110[0x8];
    void *TravelLocationsMarkers_pTable;   // 0x118
    char pad120[0xc];
    unsigned int TravelLocationRefrHandles_uiSize;   // 0x12c
    unsigned int TravelLocationRefrHandles_uiFree;   // 0x130
    unsigned int TravelLocationRefrHandles_uiLastFree;   // 0x134
    void *TravelLocationRefrHandles_pTerminator;   // 0x138
    char pad140[0x8];
    void *TravelLocationRefrHandles_pTable;   // 0x148
    void *DoorMarkers_pBuffer;   // 0x150
    unsigned int DoorMarkers_iAllocSize;   // 0x158
    char pad15c[0x4];
    unsigned int DoorMarkers_iSize;   // 0x160
    char pad164[0x4];
    void *DoorRefrHandles_pBuffer;   // 0x168
    unsigned int DoorRefrHandles_iAllocSize;   // 0x170
    char pad174[0x4];
    unsigned int DoorRefrHandles_iSize;   // 0x178
    char pad17c[0x10];
    unsigned int LocalQuestMarkers_uiSize;   // 0x18c
    unsigned int LocalQuestMarkers_uiFree;   // 0x190
    unsigned int LocalQuestMarkers_uiLastFree;   // 0x194
    void *LocalQuestMarkers_pTerminator;   // 0x198
    char pad1a0[0x8];
    void *LocalQuestMarkers_pTable;   // 0x1a8
    char pad1b0[0xc];
    unsigned int WorldQuestMarkers_uiSize;   // 0x1bc
    unsigned int WorldQuestMarkers_uiFree;   // 0x1c0
    unsigned int WorldQuestMarkers_uiLastFree;   // 0x1c4
    void *WorldQuestMarkers_pTerminator;   // 0x1c8
    char pad1d0[0x8];
    void *WorldQuestMarkers_pTable;   // 0x1d8
    float PlayerLastLocalPosition_x;   // 0x1e0
    float PlayerLastLocalPosition_y;   // 0x1e4
    float PlayerLastLocalPosition_z;   // 0x1e8
    float PlayerLastWorldPosition_x;   // 0x1ec
    float PlayerLastWorldPosition_y;   // 0x1f0
    float PlayerLastWorldPosition_z;   // 0x1f4
    void *pLocalPlayerMarker;   // 0x1f8
    void *pWorldPlayerMarker;   // 0x200
    void *pLocalCustomMarker;   // 0x208
    void *pWorldCustomMarker;   // 0x210
    void *pLocalPowerArmorMarker;   // 0x218
    void *pWorldPowerArmorMarker;   // 0x220
    void *pWorldMapExtents;   // 0x228
    void *pLocalMapExtents;   // 0x230
};
}
