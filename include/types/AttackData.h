// AttackData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSKeyword;
class SpellItem;

struct AttackData
{
public:
    float fDamageMult;   // 0x0
    float fAttackChance;   // 0x4
    SpellItem *pAttackSpell;   // 0x8
    unsigned int uiFlags;   // 0x10
    float fAttackAngle;   // 0x14
    float fStrikeAngle;   // 0x18
    int iStaggerOffset;   // 0x1c
    BGSKeyword *pAttackType;   // 0x20
    float fKnockdown;   // 0x28
    float fRecoveryTime;   // 0x2c
    float fActionPointsMult;   // 0x30
};   // 0x38
