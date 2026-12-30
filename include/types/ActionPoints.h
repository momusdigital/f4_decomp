// ActionPoints: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class ActionPoints
{
public:
    // src: PC_PDB_2019
    enum Action
    {
        ACTION_ATTACK_UNARMED,
        ACTION_ATTACK_ONE_HAND_MELEE,
        ACTION_ATTACK_TWO_HAND_MELEE,
        ACTION_ATTACK_MAGIC,
        ACTION_ATTACK_RANGED,
        ACTION_RELOAD,
        ACTION_SWITCH_WEAPON,
        ACTION_TOGGLE_WEAPON_DRAWN,
        ACTION_HEAL,
        ACTION_PLAYER_VATS_DEATH,
        ACTION_PLAYER_DIALOGUE,
        ACTION_SIGHTED_ENTER,
        ACTION_COUNT,
    };

    static float GetActionPoints(int, bool, bool);
    static float GetWeaponAttackActionPoints(BGSObjectInstanceT<TESObjectWEAP>, bool, bool);
    static float AdjustActionPoints(int, float, bool, bool);
    static bool IsAttackAction(int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float GetBaseActionPoints(int);
    static bool IsMeleeAttackAction(int);
};   // 0x1
