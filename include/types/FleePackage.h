// FleePackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/TESPackage.h"

class Actor;
class BGSSaveFormBuffer;
class BSPathingAvoidNodeArray;
class NiPoint3;
class TESObjectREFR;

class FleePackage : public TESPackage
{
public:
    virtual ~FleePackage();
    NiPoint3 CalculateFleePointInterior(Actor *, TESObjectREFR *, bool);
    bool FindTeleportDoor(Actor *, TESObjectREFR *);
    void UpdateAvoidedRefList(Actor &);
    bool ShouldShutDown();
    void FindGuardFriend(Actor *);
    void SetRefFleeTo(TESObjectREFR *);
    static bool EvaluateReferenceforTeleportDoor(TESObjectREFR *, __int64);
    static bool EvaluateReferenceforGuardorFriend(TESObjectREFR *, __int64);
    void SetTeleportDoor(TESObjectREFR *);
    BSPathingAvoidNodeArray *CreateAvoidNodeArray();
    virtual void SaveGame(BGSSaveFormBuffer *);

    __declspec(align(8)) uint8_t AvoidRefsA[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0xc8
    NiPoint3 pFleePoint;   // 0xe0
    float fFleeTimer;   // 0xec
    __declspec(align(4)) uint8_t hTeleportDoor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xf0
    __declspec(align(4)) uint8_t hRefFleeTo[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xf4
    bool bEvaluatePoint;   // 0xf8
    bool bCombatMode;   // 0xf9
    bool bFleeSucceeded;   // 0xfa
    bool bknowstarget;   // 0xfb
    bool busehorse;   // 0xfc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiPoint3 CalculateFleePointExterior(Actor *, TESObjectREFR *, bool);
    void ModFleeTimer(float);
    void SetFleeSucceeded(bool);
    void SetCombatMode(bool);
    void SetKnowsTarget(bool);
};   // 0x100
