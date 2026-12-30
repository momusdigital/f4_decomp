// BGSAIWorldLocationPrimitive: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "shared/BGSAIWorldLocation.h"
#include "shared/BGSTypedItem.h"

class BGSPrimitive;
class BGSSaveFormBuffer;
class IAIWorldLocation;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class BGSAIWorldLocationPrimitive : public BGSTypedItem<BGSAIWorldLocationPrimitive,BGSAIWorldLocation>
{
public:
    virtual ~BGSAIWorldLocationPrimitive();
    virtual IAIWorldLocation *Clone() const;
    virtual float GetRefDistanceSqFrom(TESObjectREFR *) const;
    virtual bool IsRefAt(TESObjectREFR *) const;
    virtual float GetOrientation() const;
    virtual const NiPoint3 &GetLocationCoord() const;
    virtual TESObjectCELL *GetParentCell() const;
    virtual TESWorldSpace *GetWorldSpace() const;
    virtual float GetOuterBoundRadius() const;
    virtual float GetRadius() const;
    virtual bool IsMobile() const;
    virtual bool GetPathingShouldOrientAtEnd() const;
    virtual bool IsValid() const;
    virtual float GetHeight() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    static BGSAIWorldLocationPrimitive *Allocate(const NiPointer<TESObjectREFR> &);
    void Setup();
    bool Resolve() const;

    __declspec(align(4)) uint8_t hRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    BGSPrimitive *pPrim;   // 0x10
    NiPoint3 Point;   // 0x18
    NiTransform InvTransform;   // 0x30
    bool bResolved;   // 0x70
};   // 0x80
