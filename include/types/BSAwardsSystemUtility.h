// BSAwardsSystemUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSAwardsSystemUtility
{
public:
    virtual ~BSAwardsSystemUtility();
    virtual void DoInitialize();
    virtual void DoClearAward(int);
    virtual void DoDestroy();
    virtual void DoRegister();
    virtual void DoUnlockAward(int);
    virtual bool DoGetUltimateAwardEarned() const;
    void Initialize();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BSAwardsSystemUtility &QInstance();
};   // 0x8
