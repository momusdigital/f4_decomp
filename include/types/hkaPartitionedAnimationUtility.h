// hkaPartitionedAnimationUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
class hkStringPtr;
class hkaAnimationBinding;
class hkaSkeleton;

class hkaPartitionedAnimationUtility
{
public:
    static void getPartitionIndices(hkStringPtr *, int, const hkaSkeleton *, short *);
    static void setPartitionPoseToReference(const hkaSkeleton *, const short *, int, hkQsTransformf *);
    static short getNumMappedPartitionBones(const short *, const short *, int, const hkaSkeleton *);
    static void getMappedPartitionIndices(const short *, const short *, int, const hkaSkeleton *, short *);
    static void mapPartitionPoseToFullPose(void *, const short *, int, const hkQsTransformf *, int, hkQsTransformf *);
    static void mapPartitionPoseToFullPoseWithWeights(void *, const short *, int, const hkQsTransformf *, const float *, int, hkQsTransformf *, float *);
    static void mapPartitionPoseToFullPoseWithWeights(void *, const short *, int, const hkQsTransformf *, const unsigned char *, int, hkQsTransformf *, unsigned char *);
    static bool hasValidPartitions(const hkaAnimationBinding &, const hkaSkeleton &);
    static void sortPartitionNames(hkStringPtr *, int, const hkaSkeleton *, hkStringPtr *);
};   // 0x1
