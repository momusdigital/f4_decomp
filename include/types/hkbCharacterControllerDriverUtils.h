// hkbCharacterControllerDriverUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkQsTransformf;
class hkVector4f;
struct hkbCharacterControllerControlData;

class hkbCharacterControllerDriverUtils
{
public:
    static void updateWorldFromModelPosition(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkbCharacterControllerControlData &, const float, hkVector4f &, hkVector4f &);
    static void calculateDesiredVelocity(const hkbCharacterControllerControlData &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkQsTransformf &, hkVector4f &, float);
};   // 0x1
