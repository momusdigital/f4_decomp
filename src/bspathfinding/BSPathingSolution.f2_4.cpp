// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424a1f60  bspathfinding/BSPathingSpline.h:256
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class SqrLengthFromVerticalSegmentFunctor {
public:
    NiPoint3 top;
    NiPoint3 bottom;

    float operator()(NiPoint3 point) const {
        float sqrDistance;
        if (point.z < bottom.z) {
            NiPoint3 delta = point - bottom;
            sqrDistance = delta.Dot(delta);
        } else if (point.z > top.z) {
            NiPoint3 delta = point - top;
            sqrDistance = delta.Dot(delta);
        } else {
            NiPoint3 delta = point - top;
            sqrDistance = delta.SqrXYLength();
        }
        return sqrDistance;
    }
};

extern const float BSPathingSpline_fPickFirstParameterDistanceMultiplierSC, BSPathingSpline_fCoarseParameterEpsilonMultiplierSC, BSPathingSpline_fFineParameterEpsilonMultiplierSC, BSPathingSpline_fMinParameterEpsilonSC, BSPathingSpline_fMaxParameterEpsilonSC;

class BSPathingSpline {
public:
    NiPoint3 c3, c2, c1, c0, SplineDelta;
    float fOneOverDeltaSqrXYLength;

    void Interpolate(float afParameter, NiPoint3 &arOutPoint);

    template <class Functor>
    bool FindPointOnSpline(Functor &arFunctor, float afStartParameter, float afDistance,
                           bool abForward, float &arfReturnParameter, NiPoint3 &arReturnPoint,
                           float afEpsilon);
};

template <>
// src: PC_PDB_2019 0x1424a1f60
bool BSPathingSpline::FindPointOnSpline<SqrLengthFromVerticalSegmentFunctor>(
    SqrLengthFromVerticalSegmentFunctor &arFunctor, float afStartParameter, float afDistance,
    bool abForward, float &arfReturnParameter, NiPoint3 &arReturnPoint, float afEpsilon) {
    float start = afStartParameter;
    if (start > 1.0f)
        start = 1.0f;
    else if (start < 0.0f)
        start = 0.0f;

    bool result = afEpsilon >= afDistance;
    if (result) {
        Interpolate(start, arReturnPoint);
        arfReturnParameter = start;
    } else {
        float sqrDistance = afDistance * afDistance;
        float sqrMax = (afDistance + afEpsilon) * (afDistance + afEpsilon);
        float sqrMin = (afDistance - afEpsilon) * (afDistance - afEpsilon);
        float invLength = 1.0f / sqrtf(SplineDelta.Dot(SplineDelta));

        float lo, hi, t;
        if (abForward) {
            lo = start;
            hi = 1.0f;
            t = invLength * afDistance * BSPathingSpline_fPickFirstParameterDistanceMultiplierSC + start;
        } else {
            lo = 0.0f;
            hi = start;
            t = start - invLength * afDistance * BSPathingSpline_fPickFirstParameterDistanceMultiplierSC;
        }
        if (t > hi)
            t = hi;
        else if (t < lo)
            t = lo;

        NiPoint3 minParamLocation, maxParamLocation, sampled;
        NiPoint3 currentLocation;
        Interpolate(t, sampled);
        float sqr = arFunctor(sampled);
        currentLocation.x = sampled.x;
        currentLocation.y = sampled.y;
        currentLocation.z = sampled.z;

        Interpolate(lo, minParamLocation);
        Interpolate(hi, maxParamLocation);
        float minSqr = arFunctor(minParamLocation);
        float maxSqr = arFunctor(maxParamLocation);
        float scale = (minSqr - sqrDistance) * (maxSqr - sqrDistance) < 0.0f
                          ? BSPathingSpline_fCoarseParameterEpsilonMultiplierSC : BSPathingSpline_fFineParameterEpsilonMultiplierSC;
        float step = invLength * afEpsilon * scale;
        if (step > BSPathingSpline_fMaxParameterEpsilonSC)
            step = BSPathingSpline_fMaxParameterEpsilonSC;
        else if (step < BSPathingSpline_fMinParameterEpsilonSC)
            step = BSPathingSpline_fMinParameterEpsilonSC;

        bool found = false;
        for (;;) {
            if ((sqr < sqrMin && abForward) || (sqr > sqrMax && !abForward)) {
                if (t >= 1.0f - step)
                    break;
                lo = t;
            } else if ((sqr > sqrMax && abForward) || (sqr < sqrMin && !abForward)) {
                if (t <= step)
                    break;
                hi = t;
            } else {
                found = true;
                break;
            }
            float mid = (hi + lo) * 0.5f;
            if (mid == t) {
                found = true;
                break;
            }
            t = mid;
            Interpolate(t, sampled);
            sqr = arFunctor(sampled);
            currentLocation.x = sampled.x;
            currentLocation.y = sampled.y;
            currentLocation.z = sampled.z;
        }

        if (!found) {
            result = false;
            if (abForward) {
                arfReturnParameter = 1.0f;
                arReturnPoint = c0 + SplineDelta;
            } else {
                arfReturnParameter = 0.0f;
                arReturnPoint = c0;
            }
        } else {
            result = true;
            arfReturnParameter = t;
            arReturnPoint = currentLocation;
        }
    }
    return result;
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
