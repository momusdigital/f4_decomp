// hkbPhysicsUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQuaternionf;
class hkReferencedObject;
class hkVector4f;
class hkbContext;
class hkbGenerator;
class hkbPhysicsInterface;

class hkbPhysicsUtils
{
public:
    static void applyHardKeyFrame(hkbPhysicsInterface *, const hkVector4f &, const hkQuaternionf &, float, hkReferencedObject *);
    static void computeComVelocity(hkbGenerator *, hkbContext &, const float, const float, hkVector4f &);
    static void computeRadialComVelocity(hkbGenerator *, hkbContext &, const float, const float, const int, const int, float &, float &);
};   // 0x1
