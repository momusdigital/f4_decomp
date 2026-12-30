// BGSScenePhase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/TESCondition.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSScene;
class TESFile;

class TESCondition;
class BGSScenePhase
{
public:
    bool Load(TESFile *);
    void InitItem(BGSScene *);
    void ClearData();
    void Copy(BGSScenePhase *);
    void RunEndScript(BGSScene *, unsigned int);
    void GetQuestStages(unsigned short &, unsigned short &) const;
    void SetQuestStages(unsigned short, unsigned short);
    bool StartPhase(BGSScene *, unsigned int);
    bool EndPhase(BGSScene *, unsigned int, bool);
    bool CheckStartConditions(BGSScene *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void SaveGame(BGSSaveFormBuffer *);
    void Revert(BGSLoadFormBuffer *);

    TESCondition StartConditions;   // 0x0
    TESCondition CompletionConditions;   // 0x8
    unsigned short iPhaseFlags;   // 0x10
    bool bActive;   // 0x12
    bool bScriptEndRun;   // 0x13
    bool bRunEnd;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const TESCondition &QStartConditions() const;
    const TESCondition &QCompletionConditions() const;
    bool QInheritPhase() const;
    bool QActive() const;
    bool HasScriptRun() const;
};   // 0x18
