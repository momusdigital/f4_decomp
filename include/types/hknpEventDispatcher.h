// hknpEventDispatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSecondaryCommandDispatcher.h"

class hkCommand;
class hkOstream;
struct hknpBodyId;
struct hknpEventSignal;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpWorld;

class hknpEventDispatcher : public hkSecondaryCommandDispatcher
{
public:
    virtual ~hknpEventDispatcher();
    virtual void flushRemainingEvents();
    hknpEventSignal &getSignal(int, hknpBodyId);
    hknpEventSignal &getSignal(int);
    void unsubscribeAllSignals(hknpBodyId);
    void beginDispatch(hknpSolverData *, hknpSimulationThreadContext *);
    void endDispatch();
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;
    void *allocateEntry(hknpBodyId);

    hknpWorld *m_world;   // 0x10
    hknpSolverData *m_solverData;   // 0x18
    void *m_commandWriter;   // hkBlockStream<hkCommand>::Writer *, 0x20
    hknpSimulationThreadContext *m_simulationThreadContext;   // 0x28
    unsigned short m_firstFreeElement;   // 0x30
    __declspec(align(8)) uint8_t m_entryPool[0x10];   // hkArray<hknpEventDispatcher::Entry,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_bodyToEntryMap[0x10];   // hkArray<unsigned short,hkContainerHeapAllocator>, 0x48
};   // 0x58
