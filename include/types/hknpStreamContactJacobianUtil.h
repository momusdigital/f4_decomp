// hknpStreamContactJacobianUtil: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkSimdFloat32;
class hkVector4f;
struct hkcdManifold4;
struct hknpBodyId;
class hknpMotion;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;

class hknpWorld;
struct hknpStreamContactJacobianUtil
{
public:
    static void *getJacModHdr(const hknpStreamContactJacobian *);
    static void *getJacModSurfaceVel(void *);
    static void *getJacModInertiaFactor(void *);
    static void *getJacModMfoldData(void *);
    static void getProjVelDiff(const hknpStreamContactJacobian *, int, const hknpMotion &, const hknpMotion &, hkSimdFloat32 *);
    static void setMaxImpulse(hknpStreamContactJacobian *, float);
    static void scaleEffectiveMass(hknpStreamContactJacobian *, float);
    static void scaleAngularPart(hknpStreamContactJacobian *, hknpBodyId, float, float);
    static void setSurfaceVelocity(const hknpSolverInfo &, hknpStreamContactJacobian *, const hkVector4f &, const hkVector4f &);
    static void calculateContactPointsPosition(const hknpSolverInfo &, const hknpStreamContactJacobian *, const hknpMotion &, const hknpMotion &, hkcdManifold4 *);
    static void calcDistances(const hknpStreamContactJacobian *, const hknpSolverInfo &, float *);
    static void setDistances(const hknpSolverInfo &, const float *, hknpStreamContactJacobian *);
    static int getTotalSize(const hknpStreamContactJacobian *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float *getPointEffMass(hknpStreamContactJacobian *, int);
    static int getPointEffMassStride();
    static float *getPointRhs(hknpStreamContactJacobian *, int);
    static void scaleFriction(hknpStreamContactJacobian *, float, float);
    static void disableContact(hknpStreamContactJacobian *);
    static void scalePenetrations(hknpStreamContactJacobian *, float);
    static unsigned char getCellIndexA(const hknpWorld *, const hknpStreamContactJacobian *);
    static unsigned char getCellIndexB(const hknpWorld *, const hknpStreamContactJacobian *);
};   // 0x1
