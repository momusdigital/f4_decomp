// CombatDialogueManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class Actor;
class CombatBlackboard;
class CombatController;
struct CombatDialogueTopicData;
class TESObjectREFR;
class TESTopicInfo;

class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool StartDialogue(Actor *, TESObjectREFR *, int, int, TESTopicInfo *, float) const;
    bool StartDialogue(Actor *, TESObjectREFR *, int, int, bool, float) const;
    bool StartDialogue(CombatController *, int, int, bool, float) const;
    TESTopicInfo *FindDialogue(Actor *, TESObjectREFR *, int, int, bool, float) const;
    bool CheckDialogueTimer(CombatController *, const CombatDialogueTopicData *, float) const;
    bool CheckDialogueTimer(CombatController *, int, int, float) const;
    void SetDialogueTimer(CombatController *, const CombatDialogueTopicData *, bool, float) const;
    void SetDialogueTimer(CombatBlackboard *, int, int, float) const;
    void SetDialogueTimer(CombatController *, int, int, bool, float) const;
    bool StartPlayerDialogue(TESObjectREFR *, int, TESTopicInfo *) const;

    BSReadWriteLock Lock;   // 0x4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckCanSpeak(Actor *, bool) const;
};   // 0xc
