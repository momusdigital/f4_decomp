// BSCompanionDirectConnection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSCompanionConnection.h"
#include "types/BSCompanionSocket.h"

class BSCompanionDirectConnection : public BSCompanionConnection
{
public:
    virtual ~BSCompanionDirectConnection();
    virtual bool IsConnected() const;
    virtual void RegisterOnDisconnect(void *);
    virtual void UnregisterOnDisconnect(void *);
    virtual void SendCore(const unsigned char *, unsigned __int64);
    virtual void ReceiveCore(unsigned char *, unsigned __int64, unsigned __int64 &);
    virtual bool RequiresKeepAlive() const;
    virtual void Disconnect();

    BSCompanionSocket Socket;   // 0x98
};   // 0x108
