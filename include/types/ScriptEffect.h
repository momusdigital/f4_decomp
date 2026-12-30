// ScriptEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActiveEffect.h"

class BGSSaveFormBuffer;
class Script;
class ScriptLocals;

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
class ScriptEffect : public ActiveEffect
{
public:
    virtual ~ScriptEffect();
    virtual void Finish();
    virtual void SaveGame(BGSSaveFormBuffer *) const;

    Script *pScript;   // 0x98
    ScriptLocals *pEffectLocals;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
};   // 0xa8
