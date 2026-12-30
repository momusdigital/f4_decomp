// ExtraInteraction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESObjectREFR;

class ExtraInteraction : public BSExtraData
{
public:
    virtual ~ExtraInteraction();
    bool ShouldSave(TESObjectREFR *);
    void SaveGame(BGSSaveFormBuffer *);
    static void LoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(Actor *);

    __declspec(align(8)) uint8_t InteractionsA[0x18];   // BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAll, 0x18
};   // 0x30
