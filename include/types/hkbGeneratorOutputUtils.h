// hkbGeneratorOutputUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBitField;
class hkQsTransformf;
class hkaSkeleton;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;

class hkbGeneratorOutputUtils
{
public:
    static void copyTrackData(const hkbGeneratorOutput &, hkbGeneratorOutput &, bool);
    static void zeroTracks(hkbGeneratorOutput &);
    static void blendInTracks(const hkbGeneratorOutput &, float, hkbGeneratorOutput &, float *, float *, unsigned int);
    static void scaleTracks(float, hkbGeneratorOutput &);
    static void scaleTracksOnFraction(float, hkbGeneratorOutput &);
    static void normalizeTracks(float *, float *, hkbGeneratorOutput &);
    static void normalizeTracksOnFraction(float, hkbGeneratorOutput &);
    static void copyGeneratorOutput(const hkbGeneratorOutput &, hkbGeneratorOutput &);
    static void copyDataToRootGeneratorOutput(const hkbGeneratorOutput &, const hkaSkeleton *, hkbGeneratorOutput &);
    static void initTrackInfos(int, int, int, int, int, int, void *, const hkBitField &);
    static int computeTrackBufferSizeBytes(int, void *);
    static int adjustTrackBufferSizeBytes(int, int, int);
    static void initTracks(int, int, void *, void *);
    static void initOffsets(void *);
    static bool isOutputPoseDense(float *, int);
    static void fillInMissingBones(int, hkQsTransformf *, const float *, const hkQsTransformf *);
    static void fillInMissingBone(hkbGeneratorOutput &, short, const hkQsTransformf *);
    static void forceDensePose(hkbGeneratorOutput &, const hkQsTransformf *);
    static void blendPoses(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, const int, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, const int, float, hkQsTransformf *, float *, const hkbGeneratorPartitionInfo &, const int);
    static void blendPose(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, int, float, hkQsTransformf *, float *, const hkbGeneratorPartitionInfo &);
    static void blendAdditivePose(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, int, float, signed char, hkQsTransformf *, const hkbGeneratorPartitionInfo &);
    static void subtractPose(const hkaSkeleton *, const hkQsTransformf *, const float *, const hkbGeneratorPartitionInfo &, int, float, hkQsTransformf *, const hkbGeneratorPartitionInfo &);
    static void blendOutputs(const hkaSkeleton *, const hkbGeneratorOutput &, const hkbGeneratorOutput &, float, hkbGeneratorOutput &);
    static int computeNumSparseTrackWeights(const hkbGeneratorOutput &);
    static int getSizeOfBoneWeightsBuffer(int);
    static int getSizeOfPartitionInfoBuffer();
    static bool isBoneWithinRange(const hkbGeneratorOutput &, const hkaSkeleton &, short, short);
    static bool hasBoneIndex(const hkbGeneratorPartitionInfo &, int, short);
    static void blendOutput(const hkaSkeleton *, const hkbGeneratorOutput &, float, hkbGeneratorOutput &);
};   // 0x1
