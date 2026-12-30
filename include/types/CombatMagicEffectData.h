// CombatMagicEffectData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "Setting.h"

struct CombatMagicEffectData
{
public:
    int eArchetype;   // 0x0
    unsigned int ActorValueID;   // 0x4
    bool bSelf;   // 0x8
    bool bHostile;   // 0x9
    float fScoreMult;   // 0xc
    SettingT<GameSettingCollection> *pMinimumCastTime;   // 0x10
    void *CreateItem;   // function *, 0x18
    void *GetEffectMagnitude;   // function *, 0x20
    void *GetEffectScore;   // function *, 0x28
};   // 0x30
