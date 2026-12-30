// BSTaskletData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSTaskletData
{
public:
    virtual ~BSTaskletData();
    virtual bool OnStartup();
    virtual void Process();
    virtual void OnComplete();

    bool bYielding;   // 0x8
};   // 0x10
