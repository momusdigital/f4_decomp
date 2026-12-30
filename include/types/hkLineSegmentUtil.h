// hkLineSegmentUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkContactPoint;
class hkVector4f;

class hkLineSegmentUtil
{
public:
    static int capsuleCapsuleManifold(const hkVector4f *, float, const hkVector4f *, float, hkContactPoint *);
};   // 0x1
