#pragma once
#include "f4_common.h"

// A list of conditions.  src: PC_PDB_2019 TESCondition
struct ConditionCheckParams;
class TESConditionItem;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESCondition {
public:
    void* pHead;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Load(TESFile *);
    void InitItem(TESForm *);
    void LoadCompact(TESFile *);
    void Copy(const TESCondition *, TESForm *);
    bool MoveConditionItem(TESConditionItem *, bool);
    void ClearAllConditionItems();
    bool IsTrue(ConditionCheckParams &) const;
    bool IsTrue(TESObjectREFR *, TESObjectREFR *) const;
    bool IsTrueForAllButFunction(ConditionCheckParams &, unsigned int) const;
    bool IsEmpty() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Compare(const TESCondition *) const;
    void RemoveConditionItem(int);
    void RemoveConditionItem(TESConditionItem *);
    static bool CheckValue(int, float, float);
    const TESConditionItem *GetConditionItem(int) const;
};
