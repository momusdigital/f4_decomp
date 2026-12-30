// TESRegionNoiseFunction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiPoint2;
class NiPoint3;
class TESRegionPoint;

class TESRegionNoiseFunction
{
public:
    virtual ~TESRegionNoiseFunction();
    static float CosineInterpolate(float, float, float);
    static float SmoothedNoise(int, int, void *);
    static float InterpolatedNoise(float, float, void *);
    float GetValue(float, float, bool, bool);
    float GetValue(TESRegionPoint *, bool, bool);
    float GetValue(const NiPoint2 &, bool, bool);
    float GetValue(const NiPoint3 &, bool, bool);

    unsigned short sPersistence;   // 0x8
    unsigned short sOctaves;   // 0xa
};   // 0x10
