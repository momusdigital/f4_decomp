// BSILimbIKModifierSingleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSLimbIKModifierCastInfo;
class hkBool;
class hkVector4f;
class hkbContext;

class BSILimbIKModifierSingleton
{
public:
    virtual ~BSILimbIKModifierSingleton();
    virtual float GetConversionScaleImpl();
    virtual hkBool ConstructPickCacheImpl(BSLimbIKModifierCastInfo *&, const hkbContext &, const hkVector4f &, const hkVector4f &);
    virtual hkBool CastRayImpl(BSLimbIKModifierCastInfo *, const hkVector4f &, const hkVector4f &, float &, hkVector4f &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static hkBool ConstructPickCache(BSLimbIKModifierCastInfo *&, const hkbContext &, const hkVector4f &, const hkVector4f &);
    static hkBool CastRay(BSLimbIKModifierCastInfo *, const hkVector4f &, const hkVector4f &, float &, hkVector4f &);
};   // 0x8
