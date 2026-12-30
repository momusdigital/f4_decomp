// hkbClipGeneratorUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
class hkaAnimationBinding;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkbClipGenerator;
class hkbGeneratorOutput;

class hkbClipGeneratorUtils
{
public:
    static void generateWeightedFloatSlots(int, float *, int, const hkaAnimationBinding &, float, float *);
    static void blendInFloatSlots(int, float *, int, const hkaAnimationBinding &, float, float *);
    static void initializeFloatSlots(hkbGeneratorOutput &, int, const float *, int &, float *&);
    static void generateInternal(const hkbClipGenerator &, const hkaAnimationBinding &, float, const hkQsTransformf &, const hkaMirroredSkeleton *, float, const hkaSkeleton *, int, int, int, hkbGeneratorOutput &);
    static void decompressAnimation(const hkbClipGenerator &, int, float, const hkQsTransformf *, const float *, int, int, hkQsTransformf *, float *);
    static void applyUserPartitions(const hkbClipGenerator &, const hkaSkeleton *, hkbGeneratorOutput &);
};   // 0x1
