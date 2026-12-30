// BGSInstancedQuestObjective: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BGSLoadFormBuffer;
class BGSQuestObjective;
class BGSSaveFormBuffer;
class TESQuest;

class BGSInstancedQuestObjective
{
public:
    void RefreshState();
    BGSQuestObjective *QObjective() const;
    unsigned int QInstanceID() const;
    int QState() const;
    TESQuest *QOwner() const;
    void GetDisplayText(BSStringT<char,-1,DynamicMemoryManagementPol> &) const;
    bool CheckState(int) const;
    bool QCompleted() const;
    bool QFailed() const;
    bool QDisplayed() const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    bool IsValid() const;

    BGSQuestObjective *pObjective;   // 0x0
    unsigned int uiInstanceID;   // 0x8
    int eInstanceState;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetInstanceID(unsigned int);
};   // 0x10
