// hknpWorldShiftUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;
class hknpWorld;

class hknpWorldShiftUtil
{
public:
    static void shiftWorld(hknpWorld *, const hkVector4f &);
    static void shiftBroadPhase(hknpWorld *, const hkVector4f &, hkVector4f &, void *);
};   // 0x1
