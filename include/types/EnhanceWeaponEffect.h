// EnhanceWeaponEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "types/DualValueModifierEffect.h"

class ActiveEffect;
class Actor;
struct ActorInventoryEvent;
class ActorValueInfo;
class BGSLoadFormBuffer;
class EffectItem;
class MagicItem;

class EnchantmentItem;
class MagicCaster;
class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual ~EnhanceWeaponEffect();
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    virtual void ClearTargetImpl();
    virtual void Finish();
    virtual void Revert(BGSLoadFormBuffer *);

    const ActorValueInfo *pSecondaryActorValue;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool CheckCast(MagicCaster *, MagicItem *, EffectItem *, unsigned int &);
    static const char *GetNoWeaponString();
    static const char *GetWeaponEnchantedString();
    EnchantmentItem *GetAssociatedEnchantment();
    bool SetWeaponEnchantment();
    void ClearWeaponEnchantment();
};   // 0xc8
