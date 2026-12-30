// PlayerSleepWaitMovementControllerAdapter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"

struct PositionPlayerEvent;
struct TESSleepStartEvent;
struct TESSleepStopEvent;
struct TESWaitStartEvent;
struct TESWaitStopEvent;

class PlayerSleepWaitMovementControllerAdapter : public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    virtual ~PlayerSleepWaitMovementControllerAdapter();
    virtual int ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
    virtual int ProcessEvent(const TESWaitStopEvent &, BSTEventSource<TESWaitStopEvent> *);
    virtual int ProcessEvent(const TESWaitStartEvent &, BSTEventSource<TESWaitStartEvent> *);
    virtual int ProcessEvent(const TESSleepStopEvent &, BSTEventSource<TESSleepStopEvent> *);
    virtual int ProcessEvent(const TESSleepStartEvent &, BSTEventSource<TESSleepStartEvent> *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SwitchToLoadedSet();
    void SwitchToUnloadedSet();
};   // 0x28
