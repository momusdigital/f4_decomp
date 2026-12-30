// TESActionData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSActionData.h"

class ActionQueue;
class ActorState;
class BGSActionData;
class BGSAnimationSequencer;

class TESActionData : public BGSActionData
{
public:
    virtual ~TESActionData();
    virtual BGSActionData *CreateCopy() const;
    virtual ActorState *GetActorState() const;
    virtual ActionQueue *GetActionQueue() const;
    virtual BGSAnimationSequencer *GetAnimationSequencer() const;
    virtual bool DoIt();
    void CopyTo(BGSActionData &) const;
};   // 0x60
