// hknpSolverUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;
struct hkcdManifold4;
class hknpCsAbstractJacGrid;
class hknpCsJacGridSchedulerInfo;
class hknpMotion;
class hknpSimulationContext;
class hknpSimulationThreadContext;
class hknpSolverData;
class hknpSolverSumVelocity;
class hknpSolverVelocity;

class hknpSolverUtil
{
public:
    static void initSolverJacGrids(hknpSolverData *, hknpCsAbstractJacGrid *, hknpCsJacGridSchedulerInfo *);
    static void solveSt(hknpSimulationContext &, hknpSimulationThreadContext &, const hknpCsJacGridSchedulerInfo *, hknpCsAbstractJacGrid *, hknpSolverVelocity *, hknpSolverSumVelocity *, int, void *, void *);
    static void allocateSolverTemps(const hknpSimulationThreadContext &, const hknpCsJacGridSchedulerInfo *, hknpCsAbstractJacGrid *, const int, void *, void *);
    static void calculateProjectedPointVelocitiesUsingIntegratedVelocities(const hkcdManifold4 &, const hknpMotion *, const hknpMotion *, hkVector4f *);
    static void calculateProjectedPointVelocities(const hkcdManifold4 &, const hknpMotion *, const hknpMotion *, hkVector4f *);
};   // 0x1
