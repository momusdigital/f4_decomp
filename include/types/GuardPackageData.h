// GuardPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESPackageData.h"

class GuardPackageData : public TESPackageData
{
public:
    virtual ~GuardPackageData();

    float fTimeBetweenWarnings;   // 0x8
    int iWarningMaxCount;   // 0xc
    bool bGuardLinkedRef;   // 0x10
};   // 0x18
