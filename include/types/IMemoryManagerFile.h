// IMemoryManagerFile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class IMemoryManagerFile
{
public:
    virtual ~IMemoryManagerFile();
    virtual int Read(void *, unsigned __int64);
    virtual int Write(const void *, unsigned __int64);
    virtual int Size();
    virtual void Seek(int);
};   // 0x8
