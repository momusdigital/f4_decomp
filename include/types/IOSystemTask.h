// IOSystemTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

class IOSystemTask : public BSIntrusiveRefCounted
{
public:
    virtual ~IOSystemTask();
    virtual bool Run();

    IOSystemTask *pLeft;   // 0x10
    IOSystemTask *pRight;   // 0x18
};   // 0x20
