// Functions of bspathfinding/BSPathingSpline in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1424d6210  bspathfinding/BSPathingSpline.cpp:32
// src: PC_PDB_2019 0x1424d6210
// BSPathingSpline::FindPointOnSpline(float, float, bool, float&, NiPoint3&, float)

class BSPathingSpline
{
public:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;

    class SqrLengthFromPointFunctor
    {
    public:
        NiPoint3* m_point;
    };

    void Interpolate(float f, NiPoint3& out);

    template <typename F>
    bool FindPointOnSpline(F& f, float start, float dist, bool fwd,
        float& ret, NiPoint3& point, float eps);

    bool FindPointOnSpline(float afStartParameter, float afDistance, bool abForward,
        float& arfReturnParameter, NiPoint3& arReturnPoint, float afEpsilon);
};

bool BSPathingSpline::FindPointOnSpline(float afStartParameter, float afDistance,
    bool abForward, float& arfReturnParameter, NiPoint3& arReturnPoint, float afEpsilon)
{
    NiPoint3 startLocation;
    SqrLengthFromPointFunctor functor;

    Interpolate(afStartParameter, startLocation);

    functor.m_point = &startLocation;

    return FindPointOnSpline<SqrLengthFromPointFunctor>(functor, afStartParameter,
        afDistance, abForward, arfReturnParameter, arReturnPoint, afEpsilon);
}

// @f4 0x142b39370  bscore/bscoremath.h:47
extern float DEG_1_BSPathingSpline;
extern float real_41700000;
extern float DEG_15_BSPathingSpline;

void init_DEG_15_BSPathingSpline()
{
	DEG_15_BSPathingSpline = real_41700000 * DEG_1_BSPathingSpline;
}

// @f4 0x142b39390  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPathingSpline;
extern float DEG_1_BSPathingSpline;

void init_DEG_1_BSPathingSpline()
{
    DEG_1_BSPathingSpline = DEG_TO_RAD_BSPathingSpline;
}

// @f4 0x142b393b0  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSPathingSpline;
extern float fMaxAngleToConsiderForwardC_BSPathingSpline;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingSpline()
{
    fMaxAngleToConsiderForwardC_BSPathingSpline = DEG_15_BSPathingSpline;
}

// @f4 0x142b393d0  bspathfinding/MovementDefines.h:205
extern float DEG_1_BSPathingSpline;
extern float fSmallAngleS_BSPathingSpline;

void init_Movement_Constants_fSmallAngleS_BSPathingSpline()
{
    fSmallAngleS_BSPathingSpline = DEG_1_BSPathingSpline;
}

// @f4 0x142b393f0  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathingSpline;
extern float fSmallAngleSpeedS_BSPathingSpline;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingSpline()
{
    fSmallAngleSpeedS_BSPathingSpline = DEG_1_BSPathingSpline;
}
