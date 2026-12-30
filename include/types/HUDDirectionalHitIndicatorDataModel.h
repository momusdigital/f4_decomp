// HUDDirectionalHitIndicatorDataModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/HUDModes.h"

struct HUDModeEvent;
class TESHitEvent;

class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent>
{
public:
    virtual ~HUDDirectionalHitIndicatorDataModel();
    void UpdateHUDModel();
    virtual int ProcessEvent(const TESHitEvent &, BSTEventSource<TESHitEvent> *);
    virtual int ProcessEvent(const HUDModeEvent &, BSTEventSource<HUDModeEvent> *);

    __declspec(align(8)) uint8_t CurrentDirectionalHitIndicators[0x30];   // BSTValueEventSource<DirectionalHitIndicatorResultEvent>, 0x10
    __declspec(align(8)) uint8_t QueuedHitSourcesA[0x18];   // BSTArray<BSTTuple<unsigned __int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > >,, 0x40
    HUDModes ValidHUDModes;   // 0x58
};   // 0x78
