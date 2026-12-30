// hknpMxContactSolverSetup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkSimdFloat32;
class hknpBody;
struct hknpManifold;
class hknpMaterial;
class hknpMotion;
class hknpSimulationThreadContext;
struct hknpSolverInfo;

class hknpMxContactSolverSetup
{
public:
    static void initConstants(float, float);
    static void getConstants(hkSimdFloat32 &, hkSimdFloat32 &);
    static void buildContactJacobianWithCache(const hknpSimulationThreadContext *, const hknpManifold &, const hknpSolverInfo &, void *, const hknpBody *, const hknpMotion *, const hknpMaterial *, const hknpBody *, const hknpMotion *, const hknpMaterial *, void *, void *, int);
};   // 0x1
