// BSCompanionConnection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/BSSemaphore.h"
#include "types/BSByteBuffer.h"

class BSCompanionConnection
{
public:
    // src: PC_PDB_2019
    enum MESSAGE_TYPE : unsigned char
    {
        KEEP_ALIVE,
        CONNECTION_ACCEPTED,
        CONNECTION_REFUSED,
        DATA_UPDATE,
        LOCAL_MAP_UPDATE,
        COMMAND,
        COMMAND_RESULT,
        COUNT,
    };

    virtual ~BSCompanionConnection();
    virtual bool IsConnected() const;
    virtual void Disconnect();
    virtual void RegisterOnDisconnect(void *);
    virtual void UnregisterOnDisconnect(void *);
    virtual void SendCore(const unsigned char *, unsigned __int64);
    virtual void ReceiveCore(unsigned char *, unsigned __int64, unsigned __int64 &);
    virtual bool RequiresKeepAlive() const;
    void ReceiveRoutine();
    void SendRoutine();
    void QueueMessage(const unsigned char *, unsigned __int64, unsigned char);
    bool IsReceptionQueueEmpty();
    void ClearReceptionQueue();
    void Receive();
    void Send();
    bool IsSendQueueEmpty();

    BSPrecisionTimer KeepAliveReceiveTimer;   // 0x8
    BSSpinLock SendQueueLock;   // 0x18
    __declspec(align(8)) uint8_t SendQueue[0x8];   // BSTList<BSCompanionConnection::BSCompanionMessage,BSTListHeapAllocator>, 0x20
    BSSpinLock ReceptionQueueLock;   // 0x28
    __declspec(align(8)) uint8_t ReceptionQueue[0x8];   // BSTList<Json::Value,BSTListHeapAllocator>, 0x30
    BSSemaphore SendSemaphore;   // 0x38
    unsigned char *pSendMessageHeader;   // 0x40
    BSByteBuffer ReceiveBuffer;   // 0x48
    __declspec(align(8)) uint8_t ReceiveCoreFunc[0x20];   // std::function<void __cdecl(unsigned char *,unsigned __int64,unsigned __int64 &)>, 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void End();
    void QueueMessageNoCopy(const unsigned char *, unsigned __int64, unsigned char);
    void SyncSendMessage(const unsigned char *, unsigned __int64, unsigned char);
    void PrepareHeader(unsigned char, unsigned __int64, unsigned char *);
    void ParseHeader(const unsigned char *, unsigned __int64 &, unsigned char &) const;
    void QueueReceivedMessage(const unsigned char *, const unsigned char *);
};   // 0x98
