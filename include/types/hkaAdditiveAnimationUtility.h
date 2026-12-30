// hkaAdditiveAnimationUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;

class hkaAdditiveAnimationUtility
{
public:
    static void computeDefaultAdditiveTransform(const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &);
    static void applyAdditiveTransform(const hkQsTransformf &, const hkQsTransformf &, int, hkQsTransformf &);
};   // 0x1
