// CombatTacticalUtilities: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class CombatRange;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;
class TESObjectREFR;

class CombatTacticalUtilities
{
public:
    static bool IsSuppressing(Actor *);
    static bool CanRequestSuppressiveFire(Actor *);
    static bool CheckSuppressiveFireAvailable(CombatSuppressiveFireRequest &);
    static CombatSuppressiveFireBehavior *RequestSuppressiveFireBehavior(CombatSuppressiveFireRequest &);
    static TESObjectREFR *FindAlternateTarget(Actor &, Actor &, const CombatRange &);
    static bool CheckAlternateTarget(Actor &, Actor &, TESObjectREFR &, const CombatRange &);
    static float CalculateAlternateTargetDPS(Actor &, Actor &, TESObjectREFR &, const CombatRange &);
    static bool CheckPartnerMovement(Actor &, Actor &);
    static CombatSuppressiveFireBehavior *FindSuppressor(CombatSuppressiveFireRequest &);
};   // 0x1
