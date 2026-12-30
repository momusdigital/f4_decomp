// BSWin32TaskletData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "types/BSTaskletData.h"

class BSWin32TaskletGroupData;

class BSWin32TaskletData : public BSTaskletData
{
public:
    virtual ~BSWin32TaskletData();

    BSWin32TaskletGroupData *pGroupData;   // 0x10
    bool bRunOnStartup;   // 0x18
    BSNonReentrantSpinLock TaskDataLock;   // 0x1c
    BSWin32TaskletData *pLink;   // 0x20
};   // 0x28
