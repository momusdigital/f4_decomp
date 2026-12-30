// TESPatrolPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESPackageData.h"

class TESForm;
class TESPackageData;

class TESPatrolPackageData : public TESPackageData
{
public:
    virtual ~TESPatrolPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData *);
    virtual void InitItem(TESForm *);

    bool bRepeatable;   // 0x8
    bool bStartAtNearestPoint;   // 0x9
};   // 0x10
