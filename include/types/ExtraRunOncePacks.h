// ExtraRunOncePacks: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"

struct RunOncePackage;
class TESPackage;

class ExtraRunOncePacks : public BSExtraData
{
public:
    virtual ~ExtraRunOncePacks();
    void AddRunOncePack(TESPackage *, char);

    BSSimpleList<RunOncePackage *> *pPackageList;   // 0x18
};   // 0x20
