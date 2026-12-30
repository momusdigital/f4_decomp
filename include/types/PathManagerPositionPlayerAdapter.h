// PathManagerPositionPlayerAdapter: class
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

class PathManagerPositionPlayerAdapter : public BSTEventSink<PositionPlayerEvent>, public BSTEventSink<TESSleepStartEvent>, public BSTEventSink<TESSleepStopEvent>, public BSTEventSink<TESWaitStartEvent>, public BSTEventSink<TESWaitStopEvent>
{
public:
    virtual ~PathManagerPositionPlayerAdapter();
    virtual int ProcessEvent(const TESWaitStopEvent &, BSTEventSource<TESWaitStopEvent> *);
    virtual int ProcessEvent(const TESWaitStartEvent &, BSTEventSource<TESWaitStartEvent> *);
    virtual int ProcessEvent(const TESSleepStopEvent &, BSTEventSource<TESSleepStopEvent> *);
    virtual int ProcessEvent(const TESSleepStartEvent &, BSTEventSource<TESSleepStartEvent> *);
    virtual int ProcessEvent(const PositionPlayerEvent &, BSTEventSource<PositionPlayerEvent> *);
};   // 0x28
