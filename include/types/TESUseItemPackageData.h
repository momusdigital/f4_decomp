// TESUseItemPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESPackageData.h"

class BGSSaveFormBuffer;
class PackageLocation;
class TESForm;
class TESPackageData;

class TESUseItemPackageData : public TESPackageData
{
public:
    virtual ~TESUseItemPackageData();
    virtual void Copy(TESPackageData *, TESForm *);
    virtual bool Compare(TESPackageData *);
    virtual void InitItem(TESForm *);
    virtual void SaveGame(BGSSaveFormBuffer *);

    PackageLocation *pSearchLocation;   // 0x8
};   // 0x10
