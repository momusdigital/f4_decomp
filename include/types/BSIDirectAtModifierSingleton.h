// BSIDirectAtModifierSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkBool;
class hkQsTransformf;
class hkVector4f;
class hkbContext;

class BSIDirectAtModifierSingleton
{
public:
    virtual ~BSIDirectAtModifierSingleton();
    virtual void GetTargetInfoImpl(const hkbContext &, int, hkBool &, hkVector4f &, hkQsTransformf &);
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &, hkVector4f &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void GetTargetInfo(const hkbContext &, int, hkBool &, hkVector4f &, hkQsTransformf &);
};   // 0x8
