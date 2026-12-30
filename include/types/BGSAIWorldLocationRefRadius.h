// BGSAIWorldLocationRefRadius: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "shared/BGSAIWorldLocation.h"
#include "shared/BGSTypedItem.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IAIWorldLocation;
class TESObjectREFR;
class TESWorldSpace;

class BGSAIWorldLocationRefRadius : public BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>
{
public:
    virtual ~BGSAIWorldLocationRefRadius();
    virtual IAIWorldLocation *Clone() const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR *) const;
    virtual bool IsRefAt(TESObjectREFR *) const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool IsValid() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    static BGSAIWorldLocationRefRadius *Allocate(const NiPointer<TESObjectREFR> &, float, float);
    static BGSAIWorldLocationRefRadius *Allocate(const NiPointer<TESObjectREFR> &, float);

    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    float fRadius;   // 0xc
    float fHeight;   // 0x10
    float fAngleTolerance;   // 0x14
    bool bPreferSoftPathing;   // 0x18
};   // 0x20
