// ISequentialStream: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUnknown.h"

struct ISequentialStream : public IUnknown
{
public:
    virtual long Read(void *, unsigned long, unsigned long *);
    virtual long Write(const void *, unsigned long, unsigned long *);
};   // 0x8
