// ExtraDistantData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"

class NiPoint3;
class TESObjectLAND;
class ExtraDistantData : public BSExtraData
{
public:
    virtual ~ExtraDistantData();

    NiPoint3 LandNormal;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateFromLand(TESObjectLAND *, const NiPoint3 &);
};   // 0x28
