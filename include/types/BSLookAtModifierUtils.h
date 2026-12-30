// BSLookAtModifierUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSLookAtModifier;
struct BSLookAtModifierBoneData;
class hkQsTransformf;
class hkVector4f;
class hkaPose;
class hkbContext;
class hkbGeneratorOutput;

class hkaSkeleton;
class BSLookAtModifierUtils
{
public:
    static void modifyInternal(BSLookAtModifier &, hkaPose &, hkbGeneratorOutput &, const hkbContext *);
    static void GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &, const hkQsTransformf &, const BSLookAtModifierBoneData &, const hkQsTransformf &, float &);
    static void GetBoneAngleOffsetVert(const BSLookAtModifierBoneData &, const hkQsTransformf &, const BSLookAtModifierBoneData &, const hkQsTransformf &, float &);
    static void DrawDebugTargetLocation(const hkVector4f &);
    static void DrawDebugBoneAxis(const hkQsTransformf &, const hkQsTransformf &, const hkVector4f &, int);
    static void DrawDebugBoneLimitCone(const hkQsTransformf &, const hkQsTransformf &, const hkVector4f &, const hkVector4f &, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void ComputeRefPoseBoneModelSpaceTransform(const hkaSkeleton &, const BSLookAtModifierBoneData &, hkQsTransformf &);
};   // 0x1
