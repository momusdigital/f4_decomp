// hkbLodUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;

class hkbLodUtils
{
public:
    static void computeFullPoseModelFromPartialPoseLocal(const hkbGeneratorOutput &, const hkaSkeleton *, hkQsTransformf *);
    static void computeFullPoseModelFromPartialPoseLocal(const hkQsTransformf *, const int, const hkaSkeleton *, const hkbGeneratorPartitionInfo &, const float *, hkQsTransformf *);
    static void initPoseFromPartialPoseLocal(const hkQsTransformf *, int, const float *, const hkaSkeleton *, const hkbGeneratorPartitionInfo &, hkQsTransformf *, int, float *, bool);
    static void initPoseFromPartialPoseLocal(const hkQsTransformf *, int, const float *, const hkaSkeleton *, const hkbGeneratorPartitionInfo &, hkQsTransformf *, int);
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput &, const hkaSkeleton *, const hkbGeneratorPartitionInfo &, hkQsTransformf *, int);
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput &, const hkaSkeleton *, hkbGeneratorOutput &);
    static void mapRagdollPoseUsingPartialLocalPose(const hkQsTransformf *, const hkbGeneratorOutput &, const hkaSkeletonMapper *, hkQsTransformf *);
    static void transformLocalBoneToModelBone(int, const hkbGeneratorOutput &, const hkaSkeleton *, hkQsTransformf &);
    static void fillWeights(int, float *);
    static const hkQsTransformf &getLocalOrReferenceTransform(short, const hkQsTransformf *, const int, const float *, const hkaSkeleton *, const hkbGeneratorPartitionInfo &);
    static void clearWeights(int, float *);
};   // 0x1
