// BGSQuestInstanceText: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BGSBaseAlias;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class TESGlobal;
class TESObjectREFR;
class TESQuest;

class BGSQuestInstanceText
{
public:
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    static BGSQuestInstanceText *CreateInstanceData(const TESQuest *, unsigned int);
    void AddAlias(const BGSBaseAlias *, const TESQuest *);
    void AddGlobal(const TESGlobal *);
    static unsigned int GetFullNameFormIDForAlias(const BGSBaseAlias *, const TESQuest *);
    static unsigned int GetFullNameFormIDForRef(const TESObjectREFR &);
    bool UpdateValueForGlobal(const TESGlobal *);
    void UpdateValueForAlias(const BGSBaseAlias *, const TESQuest *);
    static void ParseString(BSStringT<char,-1,DynamicMemoryManagementPol> &, const TESQuest *, unsigned int);

    unsigned int uiID;   // 0x0
    __declspec(align(8)) uint8_t StringDataA[0x18];   // BSTArray<BGSQuestInstanceText::StringData,BSTArrayHeapAllocator>, 0x8
    __declspec(align(8)) uint8_t ValueDataA[0x18];   // BSTArray<BGSQuestInstanceText::GlobalValueData,BSTArrayHeapAllocator>, 0x20
    unsigned short usJournalStage;   // 0x38
    unsigned char ucJournalStageItem;   // 0x3a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void GetJournalText(const TESQuest *, BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
};   // 0x40
