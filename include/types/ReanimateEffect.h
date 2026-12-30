// ReanimateEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CommandEffect.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EffectItem;
class MagicItem;

class ReanimateEffect : public CommandEffect
{
public:
    virtual ~ReanimateEffect();
    virtual void Update(float);
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    static ActiveEffect *InstantiatePermanent(Actor *, MagicItem *, EffectItem *);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual bool ShouldDispelOnDeath() const;
    virtual void Start();
    virtual void Finish();

    bool bGettingUp;   // 0xa0
    bool bPermanent;   // 0xa1
};   // 0xa8
