#pragma once
// The members of BSXAudio2StreamState by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSXAudio2StreamState
{
    unsigned int uiRefCount;   // 0x00
    char pad04[0x4];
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
    char pad59[0x1f];
    void *rDataSrc;   // 0x78
    unsigned int uiCurrentDataOffset;   // 0x80
    int iDesiredDataOffset;   // 0x84
    unsigned int uiLoopStartDataOffset;   // 0x88
    unsigned int uiLoopEndDataOffset;   // 0x8c
    unsigned int uiSubmitOrdinal;   // 0x90
    unsigned char LoopState;   // 0x94
    char cActivePacketIndex;   // 0x95
    bool bResetQueued;   // 0x96
    bool bStopped;   // 0x97
};
}
