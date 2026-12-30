#pragma once
// The members of DynamicNavmesh by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct DynamicNavmesh
{
    char pad00[0x8];
    void *PrecutTogglesA_pBuffer;   // 0x08
    unsigned int PrecutTogglesA_iAllocSize;   // 0x10
    char pad14[0x4];
    unsigned int PrecutTogglesA_iSize;   // 0x18
    char pad1c[0x4];
    void *NewNavmeshesToPrecutA_pBuffer;   // 0x20
    unsigned int NewNavmeshesToPrecutA_iAllocSize;   // 0x28
    char pad2c[0x4];
    unsigned int NewNavmeshesToPrecutA_iSize;   // 0x30
    char pad34[0x10];
    unsigned int ActivePrecutIDsA_uiSize;   // 0x44
    unsigned int ActivePrecutIDsA_uiFree;   // 0x48
    unsigned int ActivePrecutIDsA_uiLastFree;   // 0x4c
    void *ActivePrecutIDsA_pTerminator;   // 0x50
    char pad58[0x8];
    void *ActivePrecutIDsA_pTable;   // 0x60
    void *OperationsA_pBuffer;   // 0x68
    unsigned int OperationsA_iAllocSize;   // 0x70
    char pad74[0x4];
    unsigned int OperationsA_iSize;   // 0x78
    char pad7c[0x4];
    unsigned int kUpdatePrecutLock_OwningThread;   // 0x80
    unsigned int kUpdatePrecutLock_uiLockCount;   // 0x84
    unsigned int kUpdateOperationsLock_OwningThread;   // 0x88
    unsigned int kUpdateOperationsLock_uiLockCount;   // 0x8c
    void *pBuildThread;   // 0x90
    float LastModificationTime;   // 0x98
    bool bNeedsBuild;   // 0x9c
    bool bWaitingForPathManager;   // 0x9d
    char pad9e[0x2];
};
}
