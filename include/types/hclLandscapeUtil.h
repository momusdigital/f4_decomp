// hclLandscapeUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclSimClothInstance;
class hclStandardLinkConstraintSet;
class hclStandardLinkConstraintSetMx;
class hkSimdFloat32;
class hkVector4f;

class hclLandscapeUtil
{
public:
    static void computeContactPlanesEnd(const hclSimClothInstance *, hkVector4f *);
    static void releaseStuckParticles(const hclSimClothInstance *, const hclStandardLinkConstraintSetMx *, const hkSimdFloat32 &, hkVector4f *);
    static void releaseStuckParticles(const hclSimClothInstance *, const hclStandardLinkConstraintSet *, const hkSimdFloat32 &, hkVector4f *);
};   // 0x1
