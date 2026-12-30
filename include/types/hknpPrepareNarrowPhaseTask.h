// hknpPrepareNarrowPhaseTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTask.h"

class hknpMultithreadedSimulation;

class hknpPrepareNarrowPhaseTask : public hkTask
{
public:
    virtual ~hknpPrepareNarrowPhaseTask();
    virtual void process();

    __declspec(align(8)) uint8_t m_simulationContext[0x8];   // hknpSimulationContext &, 0x10
    hknpMultithreadedSimulation *m_simulation;   // 0x18
};   // 0x20
