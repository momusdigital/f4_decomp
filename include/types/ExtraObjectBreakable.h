// ExtraObjectBreakable: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSExtraData;
class NiAVObject;
class TESObjectREFR;
class bhkNPCollisionObject;

class ExtraObjectBreakable : public BSExtraData
{
public:
    virtual ~ExtraObjectBreakable();
    static void InitializeBreakableData(TESObjectREFR &);
    static bool ContainsBreakableData(NiAVObject &);
    bool DamageBodyHealth(float, const TESObjectREFR &, NiAVObject &);
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(TESObjectREFR &);
    void Revert(TESObjectREFR &);
    virtual bool CompareImpl(const BSExtraData &) const;
    bool AttachBodiesBasedOnHealth(NiAVObject &) const;
    void BreakOffBody(bhkNPCollisionObject &) const;

    BSTArray<float,BSTArrayHeapAllocator> BodyHealthA;   // 0x18
};   // 0x30
