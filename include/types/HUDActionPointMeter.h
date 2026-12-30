// HUDActionPointMeter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSTValueEventSink.h"
#include "shared/ShowingWideSubtitleEvent.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDActorValueMeterBase.h"

class ActorValueInfo;
class HUDDataBase;
struct MeleeAttackJustReleasedEvent;

class HUDActionPointMeter : public HUDActorValueMeterBase, public BSTEventSink<MeleeAttackJustReleasedEvent>
{
public:
    virtual ~HUDActionPointMeter();
    virtual void UpdateDisplayObject();
    virtual bool CanBeVisible() const;
    virtual bool ProcessHUDMessage(const HUDDataBase &);
    virtual void SetColor();
    virtual const ActorValueInfo *GetValueInfo() const;
    virtual bool CanPlaySoundEffects() const;
    virtual void OnBeginFlashingMeter();
    virtual void SetPercent(bool);
    virtual int ProcessEvent(const MeleeAttackJustReleasedEvent &, BSTEventSource<MeleeAttackJustReleasedEvent> *);

    BSTValueEventSink<ShowingWideSubtitleEvent> ShowingWideSubtitle;   // 0x410
    BSGFxShaderFXTarget ActionPointSegments_mc;   // 0x428
    bool SuppressLowAPSoundEffect;   // 0x4d8
};   // 0x4e0
