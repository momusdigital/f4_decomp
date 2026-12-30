// hkBsdSocket: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSocket.h"

class hkBool;
struct hkResult;
class hkSocket;

class hkBsdSocket : public hkSocket
{
public:
    virtual ~hkBsdSocket();
    virtual hkBool isOk() const;
    virtual void close();
    virtual int read(void *, int);
    virtual int write(const void *, int);
    virtual bool canRead();
    virtual hkSocket *pollForNewClient();
    hkResult setBlocking(hkBool);
    hkResult createSocket();

    unsigned __int64 m_socket;   // 0x40
};   // 0x48
