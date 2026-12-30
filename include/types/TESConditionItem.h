// TESConditionItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CONDITION_ITEM_DATA.h"

class BGSRefAlias;
struct ConditionCheckParams;
class TESFile;
class TESObjectREFR;

class TESForm;
class TESGlobal;
class TESConditionItem
{
public:
    void Load(TESFile *);
    float GetComparisonValue() const;
    bool IsTrue(float) const;
    bool IsTrue(ConditionCheckParams &) const;
    bool IsTrue(TESObjectREFR *, TESObjectREFR *) const;
    bool IsTrue(TESObjectREFR *, TESObjectREFR *, BGSRefAlias *) const;

    TESConditionItem *pNext;   // 0x0
    CONDITION_ITEM_DATA Data;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitItem(TESForm *);
    bool Compare(const TESConditionItem *) const;
    void SetHasAliasParams(bool);
    void SetHasPackDataParams(bool);
    void SetValueIsGlobal(bool);
    TESGlobal *GetComparisonValueGlobal() const;
    void SetComparisonValueFloat(float);
    void SetComparisonValueGlobal(TESGlobal *);
    void SetComparisonCondition(int);
};   // 0x38
