// SlowTimeEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTEventSink.h"
#include "shared/BSTAtomicValue.h"
#include "types/ScriptEffect.h"

class BGSSaveFormBuffer;
class MenuOpenCloseEvent;

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
class SlowTimeEffect : public ScriptEffect, public BSTEventSink<MenuOpenCloseEvent>
{
public:
    virtual ~SlowTimeEffect();
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void Finish();

    BSSoundHandle ActiveSound;   // 0xb0
    BSTAtomicValue<unsigned int> CurrUpdateStatus;   // 0xb8
    bool ShouldBlockEffect;   // 0xbc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    static const char *GetNoRecastString();
};   // 0xc0
