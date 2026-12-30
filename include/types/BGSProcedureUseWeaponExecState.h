// BGSProcedureUseWeaponExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcedureCleanUpContext;
class BGSProcedureTravelExecState;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class TESBoundObject;
class WeaponFiredEvent;

class BGSProcedureUseWeaponExecState : public BGSTypedItem<BGSProcedureUseWeaponExecState,IProcedureTreeExecState>, public BSTEventSink<WeaponFiredEvent>
{
public:
    virtual ~BGSProcedureUseWeaponExecState();
    virtual int ProcessEvent(const WeaponFiredEvent &, BSTEventSource<WeaponFiredEvent> *);
    virtual void CleanUp(BGSProcedureCleanUpContext &);
    virtual void RecycleChildren();
    bool QInitialized() const;
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);

    const IAIWorldLocation *pLocation;   // 0x10
    const IAIWorldLocation *pTargetLocation;   // 0x18
    BGSProcedureTravelExecState *pTravelExecState;   // 0x20
    TESBoundObject *pWeaponObject;   // 0x28
    unsigned int uiWeaponType;   // 0x30
    __declspec(align(4)) uint8_t hAttacker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x34
    __declspec(align(4)) uint8_t hAttackTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x38
    unsigned int eUseWeaponStatus;   // 0x3c
    float fUseItemTimer;   // 0x40
    short sShotsToFire;   // 0x44
    short sShotsFired;   // 0x46
    short sVolleysFired;   // 0x48
    unsigned char ucPowerAttacks;   // 0x4a
    unsigned char ucNormalAttacks;   // 0x4b
};   // 0x50
