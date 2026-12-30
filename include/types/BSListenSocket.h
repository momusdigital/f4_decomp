// BSListenSocket: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSSocket.h"

class BSSocketError;

class BSListenSocket : public BSSocket
{
public:
    void Renew();
    BSSocketError Accept(unsigned __int64 &) const;
    void Initialize();
    void Create();
    void SetOptions() const;
    void Bind() const;

    BSFixedString Name;   // 0x10
    unsigned short Port;   // 0x18
    int AcceptTimeoutMs;   // 0x1c
    int SendTimeoutMs;   // 0x20
    int ReceiveTimeoutMs;   // 0x24
};   // 0x28
