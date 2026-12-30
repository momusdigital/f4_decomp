// TESQuestTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESCondition.h"

class BGSKeyword;
struct ConditionCheckParams;
class TESForm;
class TESObjectREFR;
class TESQuest;

class TESCondition;
class TESFile;
class TESQuestTarget
{
public:
    void InitItem(TESForm *);
    void UpdateTargetArray(const TESQuest &, ConditionCheckParams *, bool);
    void UpdateTargetRef(TESObjectREFR *);

    unsigned char cFlags;   // 0x0
    TESCondition objConditions;   // 0x8
    unsigned int uiTargetAlias;   // 0x10
    BGSKeyword *pKeyword;   // 0x18
    __declspec(align(8)) uint8_t TargetA[0x18];   // BSTArray<TESQuestTarget::REF_DATA *,BSTArrayHeapAllocator>, 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Load(TESFile *);
    void SetConditions(TESCondition *);
    void *GetRefData(unsigned int) const;
};   // 0x38
