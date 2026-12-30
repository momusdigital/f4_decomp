// ExtraInteriorLODWorldspace: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"

class BSExtraData;
class TESWorldSpace;

class ExtraInteriorLODWorldspace : public BSExtraData
{
public:
    virtual ~ExtraInteriorLODWorldspace();
    virtual bool CompareImpl(const BSExtraData &) const;

    TESWorldSpace *pWorldSpace;   // 0x18
    NiPoint3 kOffset;   // 0x20
};   // 0x30
