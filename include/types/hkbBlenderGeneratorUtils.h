// hkbBlenderGeneratorUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
class hkaSkeleton;
class hkbBlenderGenerator;
class hkbGeneratorOutput;

class hkbBlenderGeneratorUtils
{
public:
    static void generateInternal(const hkbBlenderGenerator &, const hkbGeneratorOutput **, hkbGeneratorOutput &, const hkQsTransformf &, const hkaSkeleton *, const hkQsTransformf *);
    static float getGeneratorWeight(const hkbBlenderGenerator &, int);
};   // 0x1
