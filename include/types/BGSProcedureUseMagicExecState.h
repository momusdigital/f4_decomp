// BGSProcedureUseMagicExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcedureTravelExecState;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class MagicItem;
struct TESSpellCastEvent;

class BGSProcedureUseMagicExecState : public BGSTypedItem<BGSProcedureUseMagicExecState,IProcedureTreeExecState>, public BSTEventSink<TESSpellCastEvent>
{
public:
    // src: PC_PDB_2019
    enum USEMAGIC_MOVEMENT_STATE
    {
        MOVING,
        WAITING_FOR_TARGET,
        AIMING,
        MOVEMENT_READY,
        NUM_MOVEMENT_STATES,
    };

    // src: PC_PDB_2019
    enum USEMAGIC_CASTING_STATE
    {
        SELECTING,
        EQUIPPING,
        CASTING_READY,
        CASTING,
        COOLDOWN,
        BEGIN_COOLDOWN,
        WAIT_FOR_CAST_SUCCESS,
        NUM_CASTING_STATES,
    };

    // src: PC_PDB_2019
    enum USEMAGIC_FAILURE_REASON
    {
        NOCAST_OK,
        NOCAST_MAGICKA,
        NOCAST_POWERUSED,
        NOCAST_RANGEDUNDERWATER,
        NOCAST_MULTIPLECAST,
        NUM_FAILURE_REASONS,
    };

    virtual ~BGSProcedureUseMagicExecState();
    virtual int ProcessEvent(const TESSpellCastEvent &, BSTEventSource<TESSpellCastEvent> *);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);

    int eMovementState;   // 0x10
    int eCastingState;   // 0x14
    int eCastFailureInfo;   // 0x18
    const IAIWorldLocation *pLocation;   // 0x20
    const IAIWorldLocation *pTargetLocation;   // 0x28
    BGSProcedureTravelExecState *pTravelExecState;   // 0x30
    MagicItem *pMagic;   // 0x38
    unsigned int uiSpellType;   // 0x40
    __declspec(align(4)) uint8_t hCaster[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x44
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x48
    int eCastingSource;   // 0x4c
    short sSpellsToCast;   // 0x50
    float fTimer;   // 0x54
    float fMaxRange;   // 0x58
};   // 0x60
