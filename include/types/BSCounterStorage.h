// BSCounterStorage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSStorage.h"

class BSCounterStorage : public BSStorage
{
public:
    virtual ~BSCounterStorage();
    virtual int Seek(__int64, int) const;

    unsigned __int64 uiBufferSize;   // 0x20
    unsigned __int64 uiCurrentPos;   // 0x28
};   // 0x30
