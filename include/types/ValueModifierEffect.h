// ValueModifierEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class EffectItem;
class MagicItem;

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual ~ValueModifierEffect();
    virtual bool ShouldModifyOnStart() const;
    virtual void ModifyOnStart();
    virtual bool ShouldModifyOnUpdate() const;
    virtual void ModifyOnUpdate(float);
    virtual bool ShouldModifyOnFinish() const;
    virtual void ModifyOnFinish(Actor *, Actor *, float);
    virtual void ModifyActorValue(Actor *, float, const ActorValueInfo *);
    virtual void ClearTargetImpl();
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    virtual bool IsCausingHealthDamage();
    Actor *GetTarget();
    virtual void Start();
    virtual void Update(float);
    virtual void Finish();
    virtual bool CheckCustomSkillUseConditions() const;
    float CheckAdjustNoNegativeMagnitude(float, Actor *);

    const ActorValueInfo *pWhichActorValue;   // 0x98
    float fLastAVDelta;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsZeroDurationException() const;
};   // 0xa8
