// BSPathingSpline: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct BSPathingSplineKey;
class NiPoint3;

class BSPathingSpline
{
public:
    void SetKeys(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, bool);
    void SetKeys(const BSPathingSplineKey &, const BSPathingSplineKey &, bool);
    void Interpolate(float, NiPoint3 &);
    bool FindPointOnSpline(float, float, bool, float &, NiPoint3 &, float);
    void FindTangentOnSpline(float, NiPoint3 &) const;
    void FindTangentAndAccelerationOnSpline(float, NiPoint3 &, NiPoint3 &) const;
    float FindCurvatureOnSpline(float) const;
    float ApproxLength(float, float, unsigned int);
    float ApproxXYLength(float, float, unsigned int);

    NiPoint3 c3;   // 0x0
    NiPoint3 c2;   // 0xc
    NiPoint3 c1;   // 0x18
    NiPoint3 c0;   // 0x24
    NiPoint3 SplineDelta;   // 0x30
    float fOneOverDeltaSqrXYLength;   // 0x3c
};   // 0x40
