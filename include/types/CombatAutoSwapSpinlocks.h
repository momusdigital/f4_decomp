// CombatAutoSwapSpinlocks: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSpinLock;

struct CombatAutoSwapSpinlocks
{
public:
    void Lock(BSSpinLock &, BSSpinLock &);
    void Unlock();

    BSSpinLock *pSpinLock1;   // 0x0
    BSSpinLock *pSpinLock2;   // 0x8
};   // 0x10
