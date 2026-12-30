// BSSocketServer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSSocket.h"

class BSSocketServer : public BSSocket
{
public:
    void Connect(unsigned int);

    unsigned __int64 ServerSocket;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Create();
    void Bind(unsigned int);
    void Accept();
};   // 0x18
