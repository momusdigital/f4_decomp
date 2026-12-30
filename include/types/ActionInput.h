// ActionInput: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class ActionQueue;
class ActorState;
class BGSAction;
class BGSAnimationSequencer;
class TESObjectREFR;

class ActionInput
{
public:
    // src: PC_PDB_2019
    enum ACTIONPRIORITY
    {
        AP_IMPERATIVE,
        AP_QUEUE,
        AP_TRY,
    };

    virtual ~ActionInput();
    virtual ActorState *GetActorState() const;
    virtual ActionQueue *GetActionQueue() const;
    virtual BGSAnimationSequencer *GetAnimationSequencer() const;
    void SetRef(TESObjectREFR *);
    const NiPointer<TESObjectREFR> &QRef() const;
    void SetTargetRef(TESObjectREFR *);
    const NiPointer<TESObjectREFR> &QTargetRef() const;
    void SetAction(BGSAction *);
    BGSAction *QAction() const;
    void SetPriority(int);
    int QPriority() const;
    void CopyTo(ActionInput &) const;

    NiPointer<TESObjectREFR> spRef;   // 0x8
    NiPointer<TESObjectREFR> spTargetRef;   // 0x10
    BGSAction *pAction;   // 0x18
    int ePriority;   // 0x20
    __declspec(align(4)) uint8_t ActionData[0x4];   // ActionInput::Data, 0x24
};   // 0x28
