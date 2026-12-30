// hknpMotionUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkAabb;
class hkIntSpaceUtil;
class hkQuaternionf;
class hkSimdFloat32;
class hkTransformf;
class hkVector4f;
class hknpBody;
struct hknpBodyId;
class hknpBodyQuality;
class hknpMotion;
struct hknpMotionId;
class hknpShape;
class hknpSimulationThreadContext;
struct hknpSolverInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpWorld;

class hknpMotionUtil
{
public:
    static int calcAngleAndConvertToAngularTIM(const hkVector4f &, const hkVector4f &);
    static void convertDistanceToLinearTIM(const hknpSolverInfo &, const hkSimdFloat32 &, unsigned short &);
    static void calcStaticBodyAabb(const hknpBody &, const hkSimdFloat32 &, hkAabb *);
    static void calcSweepExpansion(const hknpBody *, const hknpMotion &, const hkSimdFloat32 &, const hknpSolverInfo &, hkVector4f *, hkVector4f *, hkSimdFloat32 *, hkSimdFloat32 *);
    static void calcFutureAabb(const hknpBody &, const hknpShape *, const hknpMotion &, const hkSimdFloat32 &, hkAabb *);
    static void _sweepBodyAndCalcAabb(hknpBody *, const hknpShape *, const hknpMotion &, const hknpBodyQuality &, const hkSimdFloat32 &, const hknpSolverInfo &, const hkAabb &, hkAabb *);
    static void calcSweptBodyAabb(hknpBody *, const hknpMotion &, const hknpBodyQuality &, const hkSimdFloat32 &, const hknpSolverInfo &, hkIntSpaceUtil &);
    static void _predictMotionTransform(const hkSimdFloat32 &, const hknpMotion &, hkVector4f *, hkQuaternionf *);
    static void _reconstructMotionTransform(const hkSimdFloat32 &, const hknpMotion &, hkVector4f *, hkQuaternionf *);
    static void _calculateBodyTransform(const hknpBody &, const hkVector4f &, const hkQuaternionf &, hkTransformf *);
    static void gatherSolverVelocities(hknpSimulationThreadContext *, hknpWorld *, const hknpMotionId *, int, hknpSolverVelocity *, hknpSolverSumVelocity *);
    static void integrateMotionTransform(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hknpMotion *);
    static void updateBodyAfterMotionIntegration(hknpWorld *, hknpBodyId);
    static void updateAllBodies(const hknpSimulationThreadContext *, const hknpBodyId *, int, hknpBody *, hknpMotion *, const hknpBodyQuality *, const hknpSolverInfo &, const hkIntSpaceUtil &);
    static void updateCellIdx(hknpWorld *, hknpMotion *, hknpMotionId);
};   // 0x1
