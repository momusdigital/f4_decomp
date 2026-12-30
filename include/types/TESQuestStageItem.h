// TESQuestStageItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSLocalizedStringDL.h"
#include "shared/TESCondition.h"

class TESForm;
class TESQuest;
class TESQuestStage;

class TESCondition;
class TESFile;
class TESQuestStageItem
{
public:
    void InitItem(TESForm *, TESQuestStage *);
    bool GetEndQuest() const;
    const char *GetLogEntry(const TESQuest *) const;
    void Resolve(bool);

    TESCondition objConditions;   // 0x0
    TESQuest *m_pNextQuest;   // 0x8
    BGSLocalizedStringDL LogEntry;   // 0x10
    unsigned char m_Data;   // 0x14
    unsigned char ucIndex;   // 0x15
    bool m_bHasLogEntry;   // 0x16
    TESQuest *m_pOwner;   // 0x18
    TESQuestStage *pOwningStage;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Load(TESFile *);
    void LoadLogEntry(TESFile &);
    void SetConditions(TESCondition *);
    bool GetFailQuest() const;
    void SetHasLogEntry(bool);
    TESQuest *GetOwner() const;
    void SetIndex(unsigned char);
    unsigned char GetIndex() const;
};   // 0x28
