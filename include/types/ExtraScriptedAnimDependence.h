// ExtraScriptedAnimDependence: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESObjectREFR;

class ExtraScriptedAnimDependence : public BSExtraData
{
public:
    virtual ~ExtraScriptedAnimDependence();
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *) const;
    void Revert(TESObjectREFR &);
    void FinishLoadGame(TESObjectREFR &);

    __declspec(align(8)) uint8_t DependentManagerA[0x18];   // BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,unsigned in, 0x18
};   // 0x30
