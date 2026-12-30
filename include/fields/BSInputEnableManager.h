#pragma once
// The members of BSInputEnableManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSInputEnableManager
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
    unsigned int mLock_OwningThread_60;   // 0x60
    unsigned int mLock_uiLockCount_64;   // 0x64
    void *pSinksA_pBuffer_68;   // 0x68
    unsigned int pSinksA_iAllocSize_70;   // 0x70
    char pad74[0x4];
    unsigned int pSinksA_iSize_78;   // 0x78
    char pad7c[0x4];
    void *pPendingRegistersA_pBuffer_80;   // 0x80
    unsigned int pPendingRegistersA_iAllocSize_88;   // 0x88
    char pad8c[0x4];
    unsigned int pPendingRegistersA_iSize_90;   // 0x90
    char pad94[0x4];
    void *pPendingUnregistersA_pBuffer_98;   // 0x98
    unsigned int pPendingUnregistersA_iAllocSize_a0;   // 0xa0
    char pada4[0x4];
    unsigned int pPendingUnregistersA_iSize_a8;   // 0xa8
    char padac[0x4];
    unsigned char cNotifying_b0;   // 0xb0
    char padb1[0x7];
    unsigned int mLock_OwningThread_b8;   // 0xb8
    unsigned int mLock_uiLockCount_bc;   // 0xbc
    void *pSinksA_pBuffer_c0;   // 0xc0
    unsigned int pSinksA_iAllocSize_c8;   // 0xc8
    char padcc[0x4];
    unsigned int pSinksA_iSize_d0;   // 0xd0
    char padd4[0x4];
    void *pPendingRegistersA_pBuffer_d8;   // 0xd8
    unsigned int pPendingRegistersA_iAllocSize_e0;   // 0xe0
    char pade4[0x4];
    unsigned int pPendingRegistersA_iSize_e8;   // 0xe8
    char padec[0x4];
    void *pPendingUnregistersA_pBuffer_f0;   // 0xf0
    unsigned int pPendingUnregistersA_iAllocSize_f8;   // 0xf8
    char padfc[0x4];
    unsigned int pPendingUnregistersA_iSize_100;   // 0x100
    char pad104[0x4];
    unsigned char cNotifying_108;   // 0x108
    char pad109[0x7];
    unsigned int kCacheLock_OwningThread;   // 0x110
    unsigned int kCacheLock_uiLockCount;   // 0x114
    unsigned int uiCachedInputUserEventsFlags;   // 0x118
    unsigned int uiCachedOtherInputEventsFlags;   // 0x11c
    unsigned int uiForceEnableInputUserEventsFlags;   // 0x120
    unsigned int uiForceOtherInputEventsFlags;   // 0x124
    unsigned int kLayerLock_OwningThread;   // 0x128
    unsigned int kLayerLock_uiLockCount;   // 0x12c
    void *kLayers_pBuffer;   // 0x130
    unsigned int kLayers_iAllocSize;   // 0x138
    char pad13c[0x4];
    unsigned int kLayers_iSize;   // 0x140
    char pad144[0x4];
    void *kLayerWrappers_pBuffer;   // 0x148
    unsigned int kLayerWrappers_iAllocSize;   // 0x150
    char pad154[0x4];
    unsigned int kLayerWrappers_iSize;   // 0x158
    char pad15c[0x4];
    void *kDebugNames_pBuffer;   // 0x160
    unsigned int kDebugNames_iAllocSize;   // 0x168
    char pad16c[0x4];
    unsigned int kDebugNames_iSize;   // 0x170
    char pad174[0x4];
    bool IsCurrentlyInSaveLoad;   // 0x178
    char pad179[0x7];
};
}
