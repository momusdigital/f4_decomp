// ExtraPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ActorPackageData;

class ExtraPackageData : public BSExtraData
{
public:
    virtual ~ExtraPackageData();

    ActorPackageData *pActorPackageData;   // 0x18
};   // 0x20
