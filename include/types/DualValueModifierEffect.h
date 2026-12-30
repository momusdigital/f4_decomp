// DualValueModifierEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ValueModifierEffect.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;

class DualValueModifierEffect : public ValueModifierEffect
{
public:
    virtual ~DualValueModifierEffect();
    virtual const ActorValueInfo *GetAdditionalActorValue() const;
    virtual float GetSecondaryAVWeight() const;
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    float GetSecondaryMagnitude() const;
    virtual bool IsCausingHealthDamage();
    virtual void ModifyActorValue(Actor *, float, const ActorValueInfo *);

    const ActorValueInfo *pSecondaryActorValue;   // 0xa8
    float fSecondaryAVWeight;   // 0xb0
};   // 0xb8
