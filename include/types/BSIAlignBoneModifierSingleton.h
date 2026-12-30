// BSIAlignBoneModifierSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkQsTransformf;
class hkbContext;

class BSIAlignBoneModifierSingleton
{
public:
    virtual ~BSIAlignBoneModifierSingleton();
    virtual void GetTargetInfoImpl(const hkbContext &, int, const char *, hkBool, const hkQsTransformf &, hkQsTransformf &, const hkQsTransformf &, hkBool &, hkQsTransformf &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void GetTargetInfo(const hkbContext &, int, const char *, hkBool, const hkQsTransformf &, hkQsTransformf &, const hkQsTransformf &, hkBool &, hkQsTransformf &);
};   // 0x8
