// MemoryManagerFile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSSystemFile.h"
#include "types/IMemoryManagerFile.h"

class MemoryManagerFile : public IMemoryManagerFile
{
public:
    virtual ~MemoryManagerFile();
    virtual int Read(void *, unsigned __int64);
    virtual int Write(const void *, unsigned __int64);
    virtual int Size();
    virtual void Seek(int);

    BSSystemFile File;   // 0x8
};   // 0x18
