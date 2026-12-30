// hknpSimulationContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
struct hkTaskGraph;
class hkThreadLocalBlockStreamAllocator;
class hknpEventDispatcher;
class hknpSimulationThreadContext;
struct hknpStepInput;
class hknpWorld;

class hknpSimulationContext
{
public:
    static int getCurrentThreadNumber();
    void init(hknpWorld *, const hknpStepInput &, hkBlockStreamAllocator *);
    void clear();
    int getNumCpuThreads() const;
    int getNumSpuThreads() const;
    int getNumThreads() const;
    hknpSimulationThreadContext *getThreadContext(int);
    hknpSimulationThreadContext *getThreadContext();
    void dispatchCommands(hkPrimaryCommandDispatcher *);
    void dispatchPostCollideCommands(hkPrimaryCommandDispatcher *, hknpEventDispatcher *);

    hkTaskGraph *m_taskGraph;   // 0x0
    int m_numCpuThreads;   // 0x8
    int m_numSpuThreads;   // 0xc
    hknpSimulationThreadContext m_threadContexts[12];   // 0x10
    __declspec(align(8)) uint8_t m_commandGrid[0x10];   // hknpCommandGrid, 0x2e90
    __declspec(align(8)) uint8_t m_deferredCommandStream[0x100];   // hkBlockStream<hkCommand>, 0x2ea0
    hkThreadLocalBlockStreamAllocator *m_deferredCommandStreamAllocator;   // 0x2fa0
};   // 0x2fb0
