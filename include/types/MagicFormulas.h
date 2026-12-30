// MagicFormulas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ActorValueInfo;
class ActorValueOwner;

class MagicFormulas
{
public:
    static float GetMagicEffectCost(float, int, int, float, bool, bool);
    static int CalcWortcraftMagnitude(float, int);
    static float CalcAccumulatingModifierEffectRate(const ActorValueInfo &, float, float);
    static float CalcActiveEffectMagnitude(float, float, float, float, float);
    static float CalcDualCastCost(ActorValueOwner *, float);
    static int GetActorSoulLevel(unsigned int, bool);
    static unsigned int CalcMaxPlayerRunes();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float AdjustMagicSpellCost(ActorValueOwner *, float, int);
    static float GetEnchantmentCharge(float);
    static float CheckExplosionStrength(int, int, float, int, int);
    static float CalcMagickaReturn(int, int, float);
    static float GetWortcraftChance(int, int, int);
    static float GetWortcraftEffectStrength(float);
    static int CalcWortcraftDuration(float);
    static float CalcConstantEffectEnchantmentDrain(float);
    static float CalcConstantEffectMagnitude(float, float, int);
    static float CalcDiseaseTransferChance(int);
    static float CalcDualCastingTime(ActorValueOwner *, float);
    static float CalcDualCastingEffectivenessMult(ActorValueOwner *, float);
};   // 0x1
