// Functions of Havok/physics/internal/dynamics/motion/hknpMotionUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x141751350  Havok/physics/internal/dynamics/motion/hknpMotionUtil.cpp:216
class hknpWorld;
// src: PDB 1.10.155
class hknpSolverVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hkHalf m_invInertiaTensor[3];
    hkHalf m_invMassIntertia;
};
// src: PDB 1.10.155
class hknpSolverSumVelocity
{
public:
    float m_linearVelocity[3];
    float m_angularVelocity[3];
    hknpMotionId m_originalMotionId;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_angularSpeedLimit;
};

class hknpMotionUtil
{
public:
    static void buildSolverVelocities(
        hknpSimulationThreadContext* tl,
        hknpWorld* world,
        const hkArray<hknpMotionId, hkContainerHeapAllocator>& solverIdToMotionId,
        hkArray<hknpSolverVelocity, hkContainerHeapAllocator>& solverVelocities,
        hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>& solverSumVelocities);
    static void gatherSolverVelocities(hknpSimulationThreadContext* tl, hknpWorld* world, const hknpMotionId* motionIds,
        int numMotions, hknpSolverVelocity* __restrict solverVel, hknpSolverSumVelocity* __restrict solverSumVel);   // src: map 0x141751480
};

// `anonymous namespace'::zeroSolverVelocities (no bindable name)
// @f4-second-body 0x141752d60
static void zeroSolverVelocities(hknpSolverVelocity* solverVel, hknpSolverSumVelocity* solverSumVel, int numMotions)
{
    hkVector4f* vel = reinterpret_cast<hkVector4f*>(solverVel);
    hkVector4f* sumVel = reinterpret_cast<hkVector4f*>(solverSumVel);
    for (int i = 0; i < numMotions; i++)
    {
        vel[0].setZero();
        vel[1].setZero();
        sumVel[0].setZero();
        sumVel[1].setZero();
        vel += 2;
        sumVel += 2;
    }
}

// src: PC_PDB_2019 0x141751350
void hknpMotionUtil::buildSolverVelocities(
    hknpSimulationThreadContext* tl,
    hknpWorld* world,
    const hkArray<hknpMotionId, hkContainerHeapAllocator>& solverIdToMotionId,
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator>& solverVelocities,
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator>& solverSumVelocities)
{
    int numMotions = solverIdToMotionId.getSize();
    int numActiveMotions = ((numMotions + 3) & ~3) - numMotions;
    int numPaddedMotions = numActiveMotions + numMotions;
    solverVelocities.reserve(numPaddedMotions);
    solverVelocities.setSizeUnchecked(numPaddedMotions);
    solverSumVelocities.reserve(numPaddedMotions);
    solverSumVelocities.setSizeUnchecked(numPaddedMotions);
    hknpSolverVelocity* solverVel = solverVelocities.begin();
    hknpSolverSumVelocity* solverSumVel = solverSumVelocities.begin();
    zeroSolverVelocities(solverVel, solverSumVel, 1);
    gatherSolverVelocities(tl, world, solverIdToMotionId.begin() + 1, numMotions - 1, solverVel + 1, solverSumVel + 1);
    zeroSolverVelocities(solverVel + numMotions, solverSumVel + numMotions, numActiveMotions);
}
