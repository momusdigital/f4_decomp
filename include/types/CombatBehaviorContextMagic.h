// CombatBehaviorContextMagic: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class ActorMagicCaster;
class BGSLoadFormBuffer;
class CombatMagicCaster;
class CombatProjectileAimController;
class MagicItem;

class BGSSaveFormBuffer;
class CombatBehaviorContextMagic : public CombatBehaviorContext<CombatBehaviorContextMagic>
{
public:
    bool CastSpell(bool) const;
    void ReadyCast() const;
    void ReleaseCast() const;
    int GetCastingType() const;
    bool CheckStartCast() const;
    bool CheckDetection() const;
    bool CheckAim(float) const;
    float CalcCastMagicChance() const;
    float CalcDualCastMagicChance() const;
    bool CheckDualCastSpells() const;
    bool CheckDualCastCost() const;
    void LoadGame(BGSLoadFormBuffer *);

    ActorMagicCaster *pMagicCaster;   // 0x0
    MagicItem *pMagic;   // 0x8
    NiPointer<CombatMagicCaster> spCaster;   // 0x10
    NiPointer<CombatProjectileAimController> spAimController;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void StopCast() const;
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x20
