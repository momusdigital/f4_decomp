// hknpInternalCommandProcessor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkSecondaryCommandDispatcher.h"

class hkCommand;
class hkOstream;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpWorld;

class hknpInternalCommandProcessor : public hkSecondaryCommandDispatcher
{
public:
    virtual ~hknpInternalCommandProcessor();
    void beginDispatch(hknpSolverData *, hknpSimulationThreadContext *);
    void endDispatch();
    virtual void exec(const hkCommand &);
    virtual void print(const hkCommand &, hkOstream &) const;

    hknpWorld *m_world;   // 0x10
    hknpSolverData *m_solverData;   // 0x18
    hknpSimulationThreadContext *m_simulationThreadContext;   // 0x20
};   // 0x28
