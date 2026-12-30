// hkaSkeletonUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkAabb;
class hkBool;
class hkQsTransformf;
struct hkResult;
class hkVector4f;
class hkaAnimation;
class hkaAnimationBinding;
class hkaSkeleton;

class hkaSkeletonUtils
{
public:
    static void transformLocalPoseToModelPose(int, const short *, const hkQsTransformf *, hkQsTransformf *);
    static void transformLocalBoneToModelBone(int, const short *, const hkQsTransformf *, hkQsTransformf &);
    static void transformModelPoseToLocalPose(int, const short *, const hkQsTransformf *, hkQsTransformf *);
    static void transformModelPoseToWorldPose(int, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void transformWorldPoseToModelPose(int, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void transformLocalPoseToWorldPose(int, const short *, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void transformWorldPoseToLocalPose(int, const short *, const hkQsTransformf &, const hkQsTransformf *, hkQsTransformf *);
    static void blendPoses(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float, hkQsTransformf *);
    static void blendPoses(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float *, hkQsTransformf *);
    static void blendPosesNoAlias(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float, hkQsTransformf *);
    static void blendPosesNoAlias(unsigned int, const hkQsTransformf *, const hkQsTransformf *, const float *, hkQsTransformf *);
    static void blendPartialPoses(unsigned int, short *, const hkQsTransformf *, const hkQsTransformf *, const float, hkQsTransformf *);
    static void enforceSkeletonConstraintsModelSpace(const hkaSkeleton &, hkQsTransformf *);
    static void enforcePoseConstraintsModelSpace(const hkaSkeleton &, const hkQsTransformf *, hkQsTransformf *);
    static short findBoneWithName(const hkaSkeleton &, const char *, void *);
    static void markDescendants(const hkaSkeleton *, int, bool *, bool);
    static void getModelSpaceScale(const hkaSkeleton &, const hkQsTransformf *, int, hkVector4f &);
    static void normalizeRotations(hkQsTransformf *, int);
    static hkResult bindByName(const hkaSkeleton &, const hkaAnimation &, void *, hkaAnimationBinding &);
    static void calcAabb(unsigned int, const hkQsTransformf *, const short *, const hkQsTransformf &, hkAabb &);
    static hkBool hasValidPartitions(const hkaSkeleton &);
};   // 0x1
