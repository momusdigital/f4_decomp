// BSTaskletGroupData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSTaskletGroupData
{
public:
    virtual ~BSTaskletGroupData();
    virtual void WaitForCompletion(bool);
    virtual void Cancel();
    virtual void ForceProcess(float);
    virtual void SetMaxConcurrent(unsigned int);

    bool bComplete;   // 0x8
};   // 0x10
