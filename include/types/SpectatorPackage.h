// SpectatorPackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/TESPackage.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSPathingAvoidNodeArray;
class NiPoint3;
class SpectatorThreatInfo;
class TESForm;

class TESObjectREFR;
class SpectatorPackage : public TESPackage
{
public:
    virtual ~SpectatorPackage();
    virtual void Copy(TESForm *);
    bool IsComplete() const;
    void Update(Actor *);
    void MakeCombatComment(Actor *, bool);
    void LookAtCombatants(Actor *, bool);
    bool IsActorWithinThreatArea(Actor &) const;
    void AddThreatFromActorToCombatTarget(Actor &);
    void RemoveActorAsThreatSourceOrTarget(Actor &);
    BSPathingAvoidNodeArray *CreateAvoidNodeArray() const;
    NiPoint3 GetEventCenter() const;
    float GetEventRadius() const;
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    void ComputeCenterPoint();

    unsigned __int64 iLastPathRequestTime;   // 0xc8
    float fTimer;   // 0xd0
    float fConversationTimer;   // 0xd4
    float fEventRadius;   // 0xd8
    bool bFlagCompleted;   // 0xdc
    NiPoint3 EventCenter;   // 0xe0
    BSTArray<SpectatorThreatInfo,BSTArrayHeapAllocator> ThreatInfoList;   // 0xf0
    NiPointer<NiAVObject> spDebugGeometry;   // 0x108

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddThreatFromObject(TESObjectREFR &);
};   // 0x110
