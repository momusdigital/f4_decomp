// SpawnExplosionData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"

class BGSExplosion;
class EffectItem;
class MagicCaster;
class MagicItem;
class TESObjectCELL;
class TESObjectREFR;

struct SpawnExplosionData
{
public:
    BGSExplosion *pExplosionBase;   // 0x0
    TESObjectCELL *pCell;   // 0x8
    TESObjectREFR *pOwnerRef;   // 0x10
    TESObjectREFR *pExplodedRef;   // 0x18
    TESObjectREFR *pSpawnRef;   // 0x20
    MagicItem *pSpell;   // 0x28
    EffectItem *pEffect;   // 0x30
    MagicCaster *pCaster;   // 0x38
    NiPoint3 Origin;   // 0x40
    NiMatrix3 Rotation;   // 0x50
    float fScale;   // 0x80
};   // 0x90
