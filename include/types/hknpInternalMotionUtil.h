// hknpInternalMotionUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkSimdFloat32;
class hkVector4f;
class hknpBody;
class hknpMotion;
class hknpShape;
struct hknpSolverInfo;
class hknpSolverSumVelocity;

class hknpInternalMotionUtil
{
public:
    static void _integrateMotionTransform(const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkVector4f *, hknpMotion *);
    static void integrateBodyAndMotionfterSolverAfterSubStep(hknpBody *, const hknpShape *, hknpMotion *, const hknpSolverInfo *, const hkSimdFloat32 &, const hknpSolverSumVelocity *);
};   // 0x1
