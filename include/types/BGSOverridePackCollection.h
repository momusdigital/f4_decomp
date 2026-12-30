// BGSOverridePackCollection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSListForm;
class BaseFormComponent;
class TESFile;
class TESForm;

class TESQuest;
class BGSOverridePackCollection : public BaseFormComponent
{
public:
    virtual ~BGSOverridePackCollection();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    void LoadOverridePack(TESFile *);
    virtual void InitComponent(TESForm *);
    static bool ValidPackListForQuestFilter(TESForm *, __int64);

    BGSListForm *pSpectatorOverRidePackList;   // 0x8
    BGSListForm *pObserveCorpseOverRidePackList;   // 0x10
    BGSListForm *pGuardWarnOverRidePackList;   // 0x18
    BGSListForm *pEnterCombatOverRidePackList;   // 0x20
    BGSListForm *pFollowerCommandPackList;   // 0x28
    BGSListForm *pElevatorOverRidePackList;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ValidateDataForQuest(TESQuest *);
};   // 0x38
