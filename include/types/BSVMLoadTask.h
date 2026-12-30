// BSVMLoadTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IOTask.h"

class TESFile;

class BSVMLoadTask : public IOTask
{
public:
    virtual ~BSVMLoadTask();
    virtual bool GetDescription(char *, unsigned int) const;
    virtual void Run();

    void *pBuffer;   // 0x40
    TESFile *pDestFile;   // 0x48
    unsigned __int64 uiBufferSize;   // 0x50
    unsigned __int64 kObjHandle;   // 0x58
};   // 0x60
