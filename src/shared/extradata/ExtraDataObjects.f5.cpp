// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiMatrix3.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x1400c2d90  shared/extradata/ExtraDataObjects.cpp:4996
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

extern const float DEG_90_ExtraDataObjects, DEG_180_ExtraDataObjects;
extern __declspec(align(16)) const float MatHermite_ExtraDataObjects[16];
// A control point couples a position with its outgoing tangent.
struct Knot {
    NiPoint3 position, tangent;
    Knot(const NiPoint3 &p, const NiPoint3 &t) : position(p), tangent(t) {}
};
class BSPathingSpline {
public:
    void FindTangentOnSpline(float, NiPoint3 &) const;
    bool FindPointOnSpline(float, float, bool, float &, NiPoint3 &, float);
    void SetKeys(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, bool);
    NiPoint3 c3, c2, c1, c0, SplineDelta;
    float fOneOverDeltaSqrXYLength;
    BSPathingSpline()
        : c3(NiPoint3::ZERO), c2(NiPoint3::ZERO), c1(NiPoint3::ZERO), c0(NiPoint3::ZERO),
          SplineDelta(NiPoint3::ZERO), fOneOverDeltaSqrXYLength(FLT_MAX) {}
};

static inline void SetAxis(NiPoint4 &axis, const NiPoint3 &v) {
    axis.v.x = v.x;
    axis.v.y = v.y;
    axis.v.z = v.z;
    axis.v.w = 0;
}

class BSSpline {
public:
    template <class T> void Interpolate(const T &, const T &, const T &, const T &, float, T &, T &) const;

    struct PointArray : BSTArrayHeapAllocator, BSTArrayBase {
        ~PointArray() {
            if (data) {
                Deallocate();
                size = 0;
            }
        }
    } ControlPoints;
    unsigned eSplineType;
    float fBasisMatrix[4][4];

    BSSpline() : eSplineType(1) { memcpy(fBasisMatrix, MatHermite_ExtraDataObjects, sizeof(fBasisMatrix)); }
};

struct EulerSpline {
    const BSSpline &spline;
    float fraction;

    EulerSpline(const BSSpline &curve, float t) : spline(curve), fraction(t) {}
    void Sample(const NiPoint3 &start, const NiPoint3 &goal, NiPoint3 &euler) const {
        NiPoint3 ignorePoint3;
        spline.Interpolate(start, goal, NiPoint3::ZERO, NiPoint3::ZERO, fraction, euler, ignorePoint3);
    }
};

class ExtraRefrPath : public BSExtraData {
public:
    NiPoint3 StartPos, StartTangent, StartEuler, GoalPos, GoalTangent, GoalEuler;
    float fSpeed, fMaxRotSpeed, fCurrentParameter;
    enum PATH_TYPE { InterpolateRotation, FollowTangent };
    PATH_TYPE eType;
    bool ComputeNextPosition(const NiPoint3 &arCurEuler, float afTime, NiPoint3 &arOutPosition,
                             NiPoint3 &arOutEuler, bool &arbOutSendAlmostDoneEvent);
};
static inline void WrapAngle(float &angle) {
    const float pi = 3.14159265358979323846f;
    const float lowerBound = -pi;
    if (angle > pi)
        angle = fmodf(angle - lowerBound, 2 * pi) - pi;
    else if (angle < lowerBound)
        angle = fmodf(angle - lowerBound, 2 * pi) + pi;
}
// src: PC_PDB_2019 0x1400c2d90
bool ExtraRefrPath::ComputeNextPosition(const NiPoint3 &arCurEuler, float afTime, NiPoint3 &arOutPosition,
                                        NiPoint3 &arOutEuler, bool &arbOutSendAlmostDoneEvent) {
    BSPathingSpline spline;
    {
        Knot key1(StartPos, StartTangent);
        Knot key2(GoalPos, GoalTangent);
        spline.SetKeys(key1.position, key1.tangent, key2.position, key2.tangent, true);
    }
    float distance = fSpeed * afTime;
    if (distance < 0.05f)
        distance = 0.05f;
    float fnewParameter = fCurrentParameter;
    bool atEnd = !spline.FindPointOnSpline(fCurrentParameter, distance, true, fnewParameter, arOutPosition,
                                           distance * 0.1f);
    arbOutSendAlmostDoneEvent = fCurrentParameter < 0.9f && fnewParameter >= 0.9f;
    fCurrentParameter = fnewParameter;
    NiPoint3 thisFrameEuler;
    if (atEnd) {
        arOutPosition = GoalPos;
        thisFrameEuler = GoalEuler;
    } else {
        switch (eType) {
        case FollowTangent: {
            NiPoint3 tangent = NiPoint3::ZERO;
            spline.FindTangentOnSpline(fCurrentParameter, tangent);
            tangent.Unitize();
            NiMatrix3 rot;
            SetAxis(rot.m_pEntry[1], tangent);
            NiPoint3 right;
            if ((fabsf(StartEuler.y) > DEG_90_ExtraDataObjects && fabsf(GoalEuler.y) > DEG_90_ExtraDataObjects) ||
                (fabsf(StartEuler.x) > DEG_90_ExtraDataObjects && fabsf(GoalEuler.x) > DEG_90_ExtraDataObjects))
                right = tangent.UnitCross(-NiPoint3::UNIT_Z);
            else
                right = tangent.UnitCross(NiPoint3::UNIT_Z);
            SetAxis(rot.m_pEntry[0], right);
            SetAxis(rot.m_pEntry[2], right.UnitCross(tangent));
            rot.ToEulerAnglesXYZ(thisFrameEuler.x, thisFrameEuler.y, thisFrameEuler.z);
            BSSpline curve;
            EulerSpline eulerSpline(curve, fCurrentParameter);
            NiPoint3 goalYFrameEuler;
            eulerSpline.Sample(StartEuler, GoalEuler, goalYFrameEuler);
            thisFrameEuler.y =
                goalYFrameEuler.y * eulerSpline.fraction + (1.f - eulerSpline.fraction) * StartEuler.y;
            break;
        }
        case InterpolateRotation: {
            BSSpline curve;
            EulerSpline eulerSpline(curve, fCurrentParameter);
            eulerSpline.Sample(StartEuler, GoalEuler, thisFrameEuler);
            break;
        }
        }
    }
    float step = afTime * fMaxRotSpeed;
    WrapAngle(thisFrameEuler.x);
    WrapAngle(thisFrameEuler.y);
    WrapAngle(thisFrameEuler.z);
    NiPoint3 delta = thisFrameEuler - arCurEuler;
    WrapAngle(delta.x);
    WrapAngle(delta.y);
    WrapAngle(delta.z);
    bool aligned = fabsf(delta.x) < step && fabsf(delta.y) < step && fabsf(delta.z) < step;
    if (fabsf(delta.x) >= DEG_180_ExtraDataObjects || fabsf(delta.z) >= DEG_180_ExtraDataObjects)
        aligned = true;
    if (aligned) {
        arOutEuler = thisFrameEuler;
    } else {
        const float low = -step;
        if (delta.x > step)
            delta.x = step;
        else if (delta.x < low)
            delta.x = low;
        if (delta.y > step)
            delta.y = step;
        else if (delta.y < low)
            delta.y = low;
        if (delta.z > step)
            delta.z = step;
        else if (delta.z < low)
            delta.z = low;
        arOutEuler = arCurEuler;
        arOutEuler += delta;
    }
    if (!atEnd || !aligned)
        return false;
    return true;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
