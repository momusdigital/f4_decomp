// BGSRefCollectionAlias: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSRefAlias.h"

class BGSBaseAlias;

class BGSRefCollectionAlias : public BGSRefAlias
{
public:
    virtual ~BGSRefCollectionAlias();
    static const BGSRefCollectionAlias *IsRefCollectionAlias(const BGSBaseAlias *);
    static BGSRefCollectionAlias *IsRefCollectionAlias(BGSBaseAlias *);
    virtual void UpdateFromExternalAlias() const;

    unsigned char ucMaxInitialCount;   // 0x48
};   // 0x50
