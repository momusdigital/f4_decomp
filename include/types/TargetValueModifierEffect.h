// TargetValueModifierEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ValueModifierEffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;

class TargetValueModifierEffect : public ValueModifierEffect
{
public:
    virtual ~TargetValueModifierEffect();
    virtual float GetTargetValue() const;
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    virtual bool GetAllowMultipleCastingSourceStacking() const;
    virtual void Start();
};   // 0xa8
