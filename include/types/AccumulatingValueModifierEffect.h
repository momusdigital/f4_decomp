// AccumulatingValueModifierEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ValueModifierEffect.h"

class Actor;

class ActiveEffect;
class EffectItem;
class MagicItem;
class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    virtual ~AccumulatingValueModifierEffect();
    void BeginHold();
    virtual void Start();
    virtual void Finish();
    virtual bool ShouldModifyOnStart() const;
    virtual bool ShouldModifyOnUpdate() const;
    virtual void ModifyOnUpdate(float);
    virtual void ModifyOnFinish(Actor *, Actor *, float);

    float fAccumulatedMagnitude;   // 0xa8
    float fMaximumMagnitude;   // 0xac
    float fHoldTimer;   // 0xb0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
};   // 0xb8
