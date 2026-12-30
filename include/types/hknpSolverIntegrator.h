// hknpSolverIntegrator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpDeactivationState;
class hknpMotion;
class hknpMotionProperties;
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
struct hknpSpaceSplitterData;

class hknpSolverIntegrator
{
public:
    static void subIntegrate(const hknpSimulationThreadContext &, const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, int, const hknpSolverInfo &, const hknpMotionProperties *);
    static void subIntegrateBatch(const hknpSimulationThreadContext *, const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, int, const hknpSolverInfo &, const hknpMotionProperties *);
    static void subIntegrateLastStep(const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, int, hknpMotion *, hknpDeactivationState *, const hknpMotionProperties *, hknpSolverStepInfo *, const hknpSimulationThreadContext &, hknpSpaceSplitterData *, unsigned int *, int, int);
    static void integrateMotions(const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, hknpMotion *, hknpDeactivationState *, const int *, const hknpMotionProperties *, hknpSolverStepInfo *, const hknpSimulationThreadContext &, hknpSpaceSplitterData *, unsigned int *);
};   // 0x1
