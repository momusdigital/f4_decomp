// SpawnHazardEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/ActiveEffect.h"

class ActiveEffect;
class Actor;
class ActorCause;
class EffectItem;
class MagicItem;

class SpawnHazardEffect : public ActiveEffect
{
public:
    virtual ~SpawnHazardEffect();
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    virtual void HandleQueuedStart();
    void SpawnHazard();
    virtual void Finish();

    NiPointer<ActorCause> spActorCause;   // 0x98
    __declspec(align(4)) uint8_t hHazard[0x4];   // BSPointerHandle<Hazard,BSUntypedPointerHandle<21,5> >, 0xa0
};   // 0xa8
