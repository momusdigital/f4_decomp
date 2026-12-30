// hkaSkeletonMapperUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
struct hkResult;
class hkVector4f;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;

class hkaSkeletonMapperUtils
{
public:
    static hkResult lockTranslationsAutomatically(const hkaSkeletonMapperData &);
    static void scaleMapping(hkaSkeletonMapper &, float);
    static void computeMappingTransform(int, const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &, float, float);
    static void computeMappingTransform(int, const hkQsTransformf *, short, const hkQsTransformf *, short, hkQsTransformf &, float, float);
    static void computeChainLengthAndPosition(const hkaSkeleton *, const hkQsTransformf *, short, short, float &, hkVector4f &);
};   // 0x1
