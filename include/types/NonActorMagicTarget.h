// NonActorMagicTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "MagicTarget.h"
#include "types/ActiveEffectList.h"

class TESObjectREFR;

class NonActorMagicTarget : public BSExtraData, public MagicTarget
{
public:
    virtual ~NonActorMagicTarget();

    TESObjectREFR *pTargetObject;   // 0x30
    ActiveEffectList lActiveEffectList;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetTargetStatsObject(TESObjectREFR *);
};   // 0x58
