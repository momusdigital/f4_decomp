// BSWin32GameDataSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGameDataSystemUtility.h"

class BSWin32GameDataSystemUtility : public BSGameDataSystemUtility
{
public:
    virtual ~BSWin32GameDataSystemUtility();
    virtual void EnumerateDLCPackages(bool);
};   // 0x6e0
