// Functions of game/interface/hud/HUDDirectionalHitIndicatorDataModel in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTEventSource.h"
#include <new>
#include "types/HUDModeInitParams.h"
#include "types/TESHitEvent.h"
#include "types/DirectionalHitIndicatorResultEvent.h"

// @f4 0x140a26db0  game/interface/hud/HUDDirectionalHitIndicatorDataModel.cpp:32
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

struct HUDModeEvent;

// src: PC_PDB_2019 (class key, ctor 0x140a28d00); size 0x30
template <class T>
class BSTValueEventSource
{
public:
    BSTValueEventSource();
    ~BSTValueEventSource();

    char acData[0x30];
};

// the queued hit sources (BSTArray<BSTTuple<unsigned __int64, ActorHandle> >); only what this function needs
struct QueuedHitSourceArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};


// src: PC_PDB_2019 (class key, ctor 0x140a4eef0); size 0x20
class HUDModes
{
public:
    HUDModes(const HUDModeInitParams& arParams);
    ~HUDModes();

    char acData[0x20];
};

const HUDModeInitParams& nsHUDModes_QDirectionalHitIndicatorsModesA();   // nsHUDModes::QDirectionalHitIndicatorsModesA

namespace BSTGlobalEvent {
// src: PC_PDB_2019 (class key); only what this function needs
class KillSDMEventSource
{
    char acData[0x8];
};

// src: PC_PDB_2019 (class key, ctor 0x140a28d70); only what this function needs
template <class T>
class EventSource
{
public:
    EventSource(KillSDMEventSource* apKillSource);

    char acUnknown00[0x10];
    BSTEventSource<T> kSource;   // 0x10
};
}

extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;   // the HUD-mode global event source, made on first use
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent[];                                        // its storage
// the singleton that owns the global events' kill source (only what this function needs)
struct GlobalEventKillOwner
{
    char acUnknown00[0x10];
    BSTGlobalEvent::KillSDMEventSource kKillSource;   // 0x10
};
extern GlobalEventKillOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSTEventSource_HUDModeEvent_RegisterSink(BSTEventSource<HUDModeEvent>* apSource, BSTEventSink<HUDModeEvent>* apSink);   // BSTEventSource<HUDModeEvent>::RegisterSink
void TESObjectREFR_Events_RegisterForHit(BSTEventSink<TESHitEvent>* apSink);                                            // TESObjectREFR_Events hit-sink registration

// src: PC_PDB_2019 (class key and layout)
class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent>
{
public:
    HUDDirectionalHitIndicatorDataModel();

    BSTValueEventSource<DirectionalHitIndicatorResultEvent> CurrentDirectionalHitIndicators;   // 0x10
    QueuedHitSourceArray QueuedHitSourcesA;                                                     // 0x40
    HUDModes ValidHUDModes;                                                                     // 0x58
};

// src: PC_PDB_2019 0x140a26db0
HUDDirectionalHitIndicatorDataModel::HUDDirectionalHitIndicatorDataModel()
    : ValidHUDModes(nsHUDModes_QDirectionalHitIndicatorsModesA())
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDModeEvent)
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent) BSTGlobalEvent::EventSource<HUDModeEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->kKillSource);
    BSTEventSource_HUDModeEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_HUDModeEvent->kSource, this);
    TESObjectREFR_Events_RegisterForHit(this);
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
