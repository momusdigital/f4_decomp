// StimpakEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/DualValueModifierEffect.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;

class StimpakEffect : public DualValueModifierEffect
{
public:
    virtual ~StimpakEffect();
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void Start();
    virtual void Finish();
    virtual void ModifyActorValue(Actor *, float, const ActorValueInfo *);

    bool EssentialTeammate;   // 0xb8
};   // 0xc0
