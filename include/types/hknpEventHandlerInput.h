// hknpEventHandlerInput: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpBinaryBodyEvent;
struct hknpBodyId;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpWorld;

struct hknpEventHandlerInput
{
public:
    hknpBodyId getThisBody(const hknpBinaryBodyEvent &) const;
    hknpBodyId getOtherBody(const hknpBinaryBodyEvent &) const;

    hknpWorld *m_world;   // 0x0
    hknpSolverData *m_solverData;   // 0x8
    void *m_commandWriter;   // hkBlockStream<hkCommand>::Writer *, 0x10
    hknpSimulationThreadContext *m_simulationThreadContext;   // 0x18
    unsigned int m_bodiesAreReversed;   // 0x20
};   // 0x28
