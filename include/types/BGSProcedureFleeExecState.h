// BGSProcedureFleeExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcedureTravelExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class BSPathingAvoidNodeArray;
class CustomActorPackageData;
class IAIWorldLocation;
class NiPoint3;
class TESObjectREFR;

class BGSProcedureFleeExecState : public BGSTypedItem<BGSProcedureFleeExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureFleeExecState();
    void ProcessHigh(BGSProcessContext &, bool);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    NiPoint3 CalculateFleePointInterior(Actor *, TESObjectREFR *, bool);
    bool FindTeleportDoor(Actor *, TESObjectREFR *);
    BSPathingAvoidNodeArray *CreateAvoidNodeArray(const Actor &);
    static bool EvaluateReferenceforTeleportDoor(TESObjectREFR *, __int64);
    void StartFleeDialogue(BGSProcessContext &);
    void BuildPath(BGSProcessContext &, bool);

    const IAIWorldLocation *pLocation;   // 0x8
    BGSProcedureTravelExecState *pTravelExecState;   // 0x10
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x18
    NiPoint3 pFleePoint;   // 0x20
    float fFleeDist;   // 0x2c
    float fFleeDestinationRadius;   // 0x30
    float fAvoidNodeRadius;   // 0x34
    float fDialogueTimer;   // 0x38
    float fMaxDistRemaining;   // 0x3c
    __declspec(align(8)) uint8_t AvoidRefsA[0x18];   // BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocato, 0x40
    __declspec(align(4)) uint8_t hTeleportDoor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x58
    __declspec(align(4)) uint8_t hRefFleeTo[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x5c
    bool bFleeSucceeded;   // 0x60
    bool bUseDynamicGoalLocation;   // 0x61
    bool bForgetDeadThreats;   // 0x62
    bool bQuiet;   // 0x63
    bool bFaceFleeTarget;   // 0x64

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiPoint3 CalculateFleePointExterior(Actor *, TESObjectREFR *, bool);
    bool GetFleeSucceeded();
    void SetFleeSucceeded(bool);
    void UpdateAvoidedRefList(Actor &);
    void SetRefFleeTo(TESObjectREFR *);
    void SetTeleportDoor(TESObjectREFR *);
};   // 0x68
