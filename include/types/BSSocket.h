// BSSocket: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSocketError;

class BSSocket
{
public:
    virtual BSSocketError Send(const unsigned char *, unsigned __int64);
    virtual BSSocketError Receive(unsigned char *, unsigned __int64, unsigned __int64 &);
    virtual void DoDisconnect();
    virtual void DoClose();
    void Close();

    unsigned __int64 Socket;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitSDM();
    static void KillSDM();
    static void Disconnect(unsigned __int64);
    void Disconnect();
};   // 0x10
