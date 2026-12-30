// hkaParameterizeAnimationUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
struct hkResult;
class hkVector4f;
class hkaAnimatedReferenceFrame;

class hkQsTransformf;
class hkaParameterizeAnimationUtil
{
public:
    static void computeLinearSpeed(const hkaAnimatedReferenceFrame *, float &);
    static void computeLinearDirection(const hkaAnimatedReferenceFrame *, const hkVector4f &, const hkVector4f &, float &);
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame *, const hkVector4f &, hkVector4f &);
    static hkBool computeTurnParameters(const hkaAnimatedReferenceFrame *, const float, const hkVector4f &, const hkVector4f &, const hkVector4f &, float &, float &, hkVector4f &);
    static void computeTurnSpeed(float, float, float, float &, float &);
    static hkResult fitCircle(const hkVector4f *, int, const hkVector4f &, const hkVector4f &, hkVector4f &, float &);
    static void projectPointOntoCircle(const hkVector4f &, const hkVector4f &, const float, hkVector4f &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkQsTransformf sampleReferenceFrame(float, const hkQsTransformf *, int, float);
};   // 0x1
