#include "f4_common.h"
#include "ActorValue.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "ENUM_FORM_ID.h"
#include "TESObjectREFR.h"
#include "shared/PipboyDataGroup.h"

class ActorValueInfo;

namespace BGSInventoryListEvent
{
    struct Event;
}

namespace ActorEquipManagerEvent
{
    struct Event;
}

enum BSEventNotifyControl
{
    kEvent_Notify_Continue = 0,
    kEvent_Notify_Handled = 1
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent
    {
        const ActorValueInfo& rActorValue;
        TESObjectREFR* pOwnerOfValue;
    };
}

bool HC_ActorValueCausesAlchemyItemRepopulate(const ActorValueInfo& rActorValueInfo);

extern TESObjectREFR* pPlayer_2;


class ActorValueChangedEventSink
{
public:
    virtual ~ActorValueChangedEventSink();
    virtual BSEventNotifyControl ProcessEvent(
        const ActorValueEvents::ActorValueChangedEvent& rEvent,
        BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* pSource) = 0;
};

class PipboyInventoryData
    : public PipboyDataGroup
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public BSTEventSink<ActorEquipManagerEvent::Event>
    , public ActorValueChangedEventSink
{
protected:
    virtual BSEventNotifyControl ProcessEvent(
        const ActorValueEvents::ActorValueChangedEvent& rEvent,
        BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* pSource);

private:
    void QueueItemCardRepopulate(ENUM_FORM_ID eID);
};

// src: PC_PDB_2019 0x140c0d3d0
BSEventNotifyControl PipboyInventoryData::ProcessEvent(
    const ActorValueEvents::ActorValueChangedEvent& rEvent,
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent>*)
{
    if (rEvent.pOwnerOfValue == pPlayer_2)
    {
        ENUM_FORM_ID eCategory = NO_FORM;
        if (&rEvent.rActorValue == ActorValue::QInstance().pSTRENGTH
            || &rEvent.rActorValue == ActorValue::QInstance().pATTACK_DAMAGE_MULT)
        {
            // Q14: 1-element loop preserves the loop-header alignment nop at +0x5d before WEAP_ID (+0x60).
            const ENUM_FORM_ID aWeaponCategories[] = { WEAP_ID };
            for (ENUM_FORM_ID eFormID : aWeaponCategories)
            {
                eCategory = eFormID;
            }
        }
        else
        {
            // Q14: binding QInstance() first prevents hoisting the rActorValue load before the call.
            ActorValue& rActorValue = ActorValue::QInstance();
            if (&rEvent.rActorValue == rActorValue.pRAD_INGESTION_RESISTANCE
                || HC_ActorValueCausesAlchemyItemRepopulate(rEvent.rActorValue))
            {
                eCategory = ALCH_ID;
            }
            else
            {
                return kEvent_Notify_Continue;
            }
        }
        QueueItemCardRepopulate(eCategory);
    }
    return kEvent_Notify_Continue;
}
