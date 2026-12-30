// BGSPerk: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/TESCondition.h"
#include "types/BSFixedStringCS.h"
#include "types/PerkData.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"
#include "types/TESIcon.h"

class Actor;
class ActorValueInfo;
class BGSPerkEntry;
class BGSSoundDescriptorForm;
class TESObjectREFR;

class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESIcon
{
public:
    virtual ~BGSPerk();
    static void ValidatePerkChains();
    virtual void InitializeData();
    bool AddPerkEntry(BGSPerkEntry *);
    void RemovePerkEntry(BGSPerkEntry *);
    bool GetIsPlayable() const;
    bool IsPerkAttainable(TESObjectREFR *) const;
    static int PerkEntryRankSortFunction(BGSPerkEntry *, BGSPerkEntry *);
    void ApplyPerk(Actor *, unsigned char, unsigned char);
    void RemovePerk(Actor *);
    void AddPerkEntryPoints(Actor *, unsigned char);
    void BuildDescriptionString(BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    void GetSPECIALForPerk(ActorValueInfo *&, unsigned int &) const;

    PerkData Data;   // 0x58
    TESCondition PerkConditions;   // 0x60
    BSTArray<BGSPerkEntry *,BSTArrayHeapAllocator> PerkEntries;   // 0x68
    BGSPerk *pNextPerk;   // 0x80
    BGSSoundDescriptorForm *pSound;   // 0x88
    BSFixedStringCS SWFFile;   // 0x90

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Init();
    static void Kill();
    unsigned char GetNumRanks() const;
    char GetLevel() const;
    void SetNextPerk(BGSPerk *);
    static int PerkEntryPrioritySortFunction(BGSPerkEntry *, BGSPerkEntry *);
};   // 0x98
