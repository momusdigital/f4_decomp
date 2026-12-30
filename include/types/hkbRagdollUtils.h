// hkbRagdollUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkaRagdollInstance;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbCharacter;
class hkbCharacterSetup;
class hkbPhysicsInterface;
class hkbRagdollController;
struct hkbRagdollControllerData;
struct hkbRagdollControllerInstanceSetup;
struct hkbRagdollControllerSetup;
class hkbRagdollInterface;

class hkbRagdollUtils
{
public:
    static void addCharacterPropertyToRagdollRigidBodies(hkbCharacter *, const unsigned int, int *, int);
    static void addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface *, hkbCharacter *, unsigned short, int *, int);
    static void scaleCharacter(hkbCharacterSetup &, hkaRagdollInstance *, hkaSkeleton *, float, float);
    static void scaleCharacter(hkbCharacterSetup &, hkbRagdollInterface *, hkaSkeleton *, float, float);
    static void setAnimationSkeletonClone(hkbCharacter *, const hkaSkeleton *);
    static void setPoseAndVelocitiesModelSpace(hkbPhysicsInterface *, hkbRagdollInterface *, const hkQsTransformf *, int, const hkQsTransformf &, const hkQsTransformf *, int, const hkQsTransformf &, float);
    static void getApproxCurrentPoseWorldSpace(hkbPhysicsInterface *, hkbRagdollInterface *, hkQsTransformf *, int, float);
    static void driveControllerToPose(hkbPhysicsInterface *, hkbRagdollControllerSetup &, hkbRagdollControllerInstanceSetup &, hkbRagdollControllerData &, hkBool, float *, int, float, const hkQsTransformf *, int, const hkQsTransformf &, hkbRagdollController *&);
    static void computeRagdollBoneCenterOfMassFromModelPose(int, hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &);
    static float computeRagdollCenterOfMassFromModelPose(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &);
    static float computeRagdollSubtreeCenterOfMassFromModelPose(int, hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &);
    static void accumulateRagdollBoneCenterOfMassFromModelPose(int, hkbPhysicsInterface &, const hkbRagdollInterface &, const hkQsTransformf *, const hkQsTransformf &, hkVector4f &, float &);
    static void computeRagdollBalancedCom(hkbPhysicsInterface *, const hkbRagdollInterface *, const hkQsTransformf *, const hkQsTransformf &, int, int, float, hkVector4f &);
    static float getRagdollRigidBodySpeedSum(hkbPhysicsInterface *, const hkbRagdollInterface *);
    static void mapAnimationPoseLocalToRagdollPoseModel(const hkQsTransformf *, const hkaSkeletonMapper *, hkQsTransformf *);
    static void getApproxCurrentPoseWorldSpaceInternal(hkbPhysicsInterface *, hkbRagdollInterface *, int, hkQsTransformf &, float);
};   // 0x1
