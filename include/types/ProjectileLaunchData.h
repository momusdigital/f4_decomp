// ProjectileLaunchData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class AlchemyItem;
class BGSProjectile;
class CombatController;
class MagicItem;
class TESAmmo;
class TESObjectCELL;
class TESObjectREFR;

class ProjectileLaunchData
{
public:
    NiPoint3 Origin;   // 0x0
    NiPoint3 ContactNormal;   // 0xc
    BGSProjectile *pProjectileBase;   // 0x18
    TESObjectREFR *pShooter;   // 0x20
    CombatController *pShooterCombatController;   // 0x28
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;   // 0x30
    TESAmmo *pFromAmmo;   // 0x40
    BGSEquipIndex EquipIndex;   // 0x48
    float fZAngle;   // 0x4c
    float fXAngle;   // 0x50
    float fYAngle;   // 0x54
    TESObjectREFR *pHomingTarget;   // 0x58
    TESObjectCELL *pParentCell;   // 0x60
    MagicItem *pSpell;   // 0x68
    int eCastingSource;   // 0x70
    AlchemyItem *pPoison;   // 0x78
    int iArea;   // 0x80
    float fPower;   // 0x84
    float fScale;   // 0x88
    float fConeOfFireRadiusMult;   // 0x8c
    int eTargetLimb;   // 0x90
    bool bAlwaysHit;   // 0x94
    bool bNoDamageOutsideCombat;   // 0x95
    bool bAutoAim;   // 0x96
    bool bUseOrigin;   // 0x97
    bool bDeferInitialization;   // 0x98
    bool bTracer;   // 0x99
    bool bForceConeOfFire;   // 0x9a
    bool bIntentionalMiss;   // 0x9b
    bool bAllow3D;   // 0x9c
    bool bPenetrates;   // 0x9d
    bool bIgnoreNearCollisions;   // 0x9e
};   // 0xa0
