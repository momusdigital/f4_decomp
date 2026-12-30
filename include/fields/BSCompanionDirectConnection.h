#pragma once
// The members of BSCompanionDirectConnection by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSCompanionDirectConnection
{
    char pad00[0x8];
    __int64 KeepAliveReceiveTimer_iStartTime;   // 0x08
    __int64 KeepAliveReceiveTimer_iTargetTime;   // 0x10
    unsigned int SendQueueLock_OwningThread;   // 0x18
    unsigned int SendQueueLock_uiLockCount;   // 0x1c
    void *SendQueue_pList;   // 0x20
    unsigned int ReceptionQueueLock_OwningThread;   // 0x28
    unsigned int ReceptionQueueLock_uiLockCount;   // 0x2c
    void *ReceptionQueue_pList;   // 0x30
    void *SendSemaphore_hSemaphore;   // 0x38
    void *pSendMessageHeader;   // 0x40
    char pad48[0x8];
    void *ReceiveBuffer_Name_pData;   // 0x50
    float ReceiveBuffer_ExpansionFactor;   // 0x58
    char pad5c[0x4];
    void *ReceiveBuffer_pData;   // 0x60
    unsigned __int64 ReceiveBuffer_Capacity;   // 0x68
    unsigned __int64 ReceiveBuffer_Offset;   // 0x70
    char pad78[0x18];
    void *ReceiveCoreFunc__Impl;   // 0x90
    char pad98[0x8];
    unsigned __int64 Socket_Socket;   // 0xa0
    unsigned int Socket_onDisconnectedEventSource_mLock_OwningThread;   // 0xa8
    unsigned int Socket_onDisconnectedEventSource_mLock_uiLockCount;   // 0xac
    void *Socket_onDisconnectedEventSource_pSinksA_pBuffer;   // 0xb0
    unsigned int Socket_onDisconnectedEventSource_pSinksA_iAllocSize;   // 0xb8
    char padbc[0x4];
    unsigned int Socket_onDisconnectedEventSource_pSinksA_iSize;   // 0xc0
    char padc4[0x4];
    void *Socket_onDisconnectedEventSource_pPendingRegistersA_pBuffer;   // 0xc8
    unsigned int Socket_onDisconnectedEventSource_pPendingRegistersA_iAllocSize;   // 0xd0
    char padd4[0x4];
    unsigned int Socket_onDisconnectedEventSource_pPendingRegistersA_iSize;   // 0xd8
    char paddc[0x4];
    void *Socket_onDisconnectedEventSource_pPendingUnregistersA_pBuffer;   // 0xe0
    unsigned int Socket_onDisconnectedEventSource_pPendingUnregistersA_iAllocSize;   // 0xe8
    char padec[0x4];
    unsigned int Socket_onDisconnectedEventSource_pPendingUnregistersA_iSize;   // 0xf0
    char padf4[0x4];
    unsigned char Socket_onDisconnectedEventSource_cNotifying;   // 0xf8
    char padf9[0x7];
    bool Socket_bisConnected;   // 0x100
    char pad101[0x7];
};
}
