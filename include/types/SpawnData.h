// SpawnData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class ActorCause;
class BGSHazard;
class EffectSetting;
class MagicItem;
class TESObjectCELL;

struct SpawnData
{
public:
    void InheritAndScale(MagicItem *, EffectSetting *, bool, float);

    BGSHazard *pHazard;   // 0x0
    TESObjectCELL *pCell;   // 0x8
    NiPoint3 Location;   // 0x10
    NiPoint3 ImpactNormal;   // 0x1c
    NiPoint3 ForwardVector;   // 0x28
    ActorCause *pActorCause;   // 0x38
    float fDuration;   // 0x40
    float fRadius;   // 0x44
    float fMagnitude;   // 0x48
    bool bMustSpawn;   // 0x4c
    bool bPersistent;   // 0x4d
    bool bIgnoreRadiusCheck;   // 0x4e
};   // 0x50
