// BGSAIWorldLocationPointRadius: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BGSAIWorldLocation.h"
#include "shared/BGSTypedItem.h"

class IAIWorldLocation;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class BGSAIWorldLocationPointRadius : public BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>
{
public:
    virtual ~BGSAIWorldLocationPointRadius();
    virtual IAIWorldLocation *Clone() const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR *) const;
    virtual float GetOrientation() const;
    static BGSAIWorldLocationPointRadius *Allocate(const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float);
    static BGSAIWorldLocationPointRadius *Allocate(const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float, float);

    NiPoint3 Point;   // 0x8
    TESObjectCELL *pParentCell;   // 0x18
    TESWorldSpace *pWorldSpace;   // 0x20
    float fRadius;   // 0x28
    float fOrientation;   // 0x2c
    bool bShouldOrient;   // 0x30
    bool bPreferSoftPathing;   // 0x31
};   // 0x38
