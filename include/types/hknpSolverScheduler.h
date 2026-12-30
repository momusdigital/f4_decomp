// hknpSolverScheduler: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpSimulationThreadContext;
struct hknpSolverSchedulerTaskData;
class hknpSolverStepInfo;

class hknpSolverScheduler
{
public:
    static bool executeTask(const hknpSimulationThreadContext &, hknpSolverStepInfo *, int, int, int, const hknpSolverSchedulerTaskData &);
};   // 0x1
