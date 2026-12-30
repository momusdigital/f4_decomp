// NiSqrDistance: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiBox;
class NiParallelogram;
class NiPoint3;
class NiSegment;
class NiTrigon;

class NiSqrDistance
{
public:
    static float Compute(const NiTrigon &, const NiParallelogram &, float &, float &, float &, float &);
    static float Compute(const NiTrigon &, const NiTrigon &, float &, float &, float &, float &);
    static float Compute(const NiSegment &, const NiParallelogram &, float &, float &, float &);
    static float Compute(const NiSegment &, const NiBox &, float &, float &, float &, float &);
    static float Compute(const NiSegment &, const NiTrigon &, float &, float &, float &);
    static float Compute(const NiSegment &, const NiSegment &, float &, float &);
    static float Compute(const NiPoint3 &, const NiParallelogram &, float &, float &);
    static float Compute(const NiPoint3 &, const NiBox &, float &, float &, float &);
    static float Compute(const NiPoint3 &, const NiTrigon &, float &, float &);
    static float Compute(const NiPoint3 &, const NiSegment &, float &);
    static float Compute(const NiPoint3 &, const NiPoint3 &);
};   // 0x1
