// CureEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;

class CureEffect : public ActiveEffect
{
public:
    virtual ~CureEffect();
    static ActiveEffect *InstantiateCureDisease(Actor *, MagicItem *, EffectItem *);
    static ActiveEffect *InstantiateCureParalysis(Actor *, MagicItem *, EffectItem *);
    static ActiveEffect *InstantiateCurePoison(Actor *, MagicItem *, EffectItem *);
    virtual void Start();

    int eSpellType;   // 0x98
    int eArchetypeID;   // 0x9c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *InstantiateCureAddiction(Actor *, MagicItem *, EffectItem *);
};   // 0xa0
