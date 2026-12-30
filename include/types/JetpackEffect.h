// JetpackEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTEventSink.h"
#include "types/BSInputEventSingleUser.h"
#include "types/ValueModifierEffect.h"

class ButtonEvent;
class InputEvent;
class MenuModeChangeEvent;

class ActiveEffect;
class Actor;
class EffectItem;
class MagicItem;
class JetpackEffect : public ValueModifierEffect, public BSInputEventSingleUser, public BSTEventSink<MenuModeChangeEvent>
{
public:
    virtual ~JetpackEffect();
    virtual bool ShouldHandleEvent(const InputEvent *);
    virtual void HandleEvent(const ButtonEvent *);
    void JetpackStart();
    void JetpackStop();
    void UpdateJetpack(float &);

    float fVelocityModAccumulated;   // 0xd0
    float fJetpackActiveTime;   // 0xd4
    bool bJetpackThrustActive;   // 0xd8
    BSSoundHandle JetpackThrustSound;   // 0xdc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    void RegisterHandlers();
    void UnregisterHandlers();
};   // 0xe8
