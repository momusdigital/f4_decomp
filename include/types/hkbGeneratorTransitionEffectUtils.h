// hkbGeneratorTransitionEffectUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkaSkeleton;
class hkbGeneratorOutput;
class hkbGeneratorTransitionEffect;

class hkbGeneratorTransitionEffectUtils
{
public:
    static void generateInternal(const hkbGeneratorTransitionEffect &, const hkaSkeleton *, const hkbGeneratorOutput **, hkbGeneratorOutput &);
    static void getCappedBlendInAndBlendOutDuration(const hkbGeneratorTransitionEffect &, float &, float &);
};   // 0x1
