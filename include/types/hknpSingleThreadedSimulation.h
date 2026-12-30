// hknpSingleThreadedSimulation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hknpSimulation.h"

class hknpSimulationContext;
class hknpSolverData;

class hknpSingleThreadedSimulation : public hknpSimulation
{
public:
    virtual ~hknpSingleThreadedSimulation();
    virtual void collide(hknpSimulationContext &, hknpSolverData *&);
    virtual void solve(hknpSimulationContext &, hknpSolverData *);
};   // 0x8
