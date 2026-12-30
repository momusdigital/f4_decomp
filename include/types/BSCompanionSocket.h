// BSCompanionSocket: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSSocket.h"

class BSSocketError;

class BSCompanionSocket : public BSSocket
{
public:
    virtual ~BSCompanionSocket();
    virtual BSSocketError Send(const unsigned char *, unsigned __int64);
    virtual void DoDisconnect();

    __declspec(align(8)) uint8_t onDisconnectedEventSource[0x58];   // BSTEventSource<OnCompanionDisconnected::Event>, 0x10
    bool bisConnected;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RegisterOnDisconnect(void *);
    void UnregisterOnDisconnect(void *);
    static bool IsDisconnectionError(BSSocketError, bool);
    bool QConnected() const;
    void NotifyOnDisconnect();
};   // 0x70
