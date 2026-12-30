// hkbPosePredictionUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
class hkbCharacter;

class hkbPosePredictionUtils
{
public:
    static void predictWorldFromModelWithBone(const hkbCharacter &, float, hkQsTransformf &, int, hkQsTransformf *);
    static void predictWorldFromModel(const hkbCharacter &, float, hkQsTransformf &);
    static void predictWorldFromModelError(const hkbCharacter &, float, const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &, hkQsTransformf *);
    static void predictWorldFromModelIncrementalError(const hkbCharacter &, float, float, const hkQsTransformf &, const hkQsTransformf &, hkQsTransformf &, hkQsTransformf *);
};   // 0x1
