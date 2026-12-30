// ExtraGroupConstraint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"
#include "NiPoint3.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESObjectREFR;

class ExtraGroupConstraint : public BSExtraData
{
public:
    virtual ~ExtraGroupConstraint();
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *) const;
    void FinishLoadGame(TESObjectREFR *);
    void Revert(TESObjectREFR *);

    int iConstraintType;   // 0x18
    __declspec(align(4)) uint8_t hEntityB[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1c
    BSFixedString AttachNodeNameA;   // 0x20
    BSFixedString AttachNodeNameB;   // 0x28
    NiPoint3 ConstraintOffsetA;   // 0x30
    NiPoint3 ConstraintOffsetB;   // 0x3c
    unsigned int uiOriginalCollisionGroupB;   // 0x48
    float fDynamicMassScaleB;   // 0x4c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ConfigureConstraint(TESObjectREFR *, bool);
};   // 0x50
