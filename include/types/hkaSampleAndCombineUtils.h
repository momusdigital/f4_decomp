// hkaSampleAndCombineUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkQsTransformf;
class hkaSkeleton;

class hkaSampleAndCombineUtils
{
public:
    static int getMaxTrackIndex(const short *, const unsigned char *, unsigned int, unsigned int, hkBool);
    static void scaleTranslations(float, hkQsTransformf *, int);
    static void copyReferencePose(hkQsTransformf *, float *, const hkQsTransformf *, unsigned int, const float *, unsigned int);
    static void copyReferencePose(hkQsTransformf *, float *, const hkaSkeleton *);
};   // 0x1
