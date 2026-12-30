// Message: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Message
{
public:
    char cMessage[512];   // 0x0
    char cMessage2[512];   // 0x200

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    char *GetMessageA();
    char *GetMessage2();
};   // 0x400
