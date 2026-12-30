// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include <emmintrin.h>
#include <float.h>
#include "types/BSVirtualPathingNode.h"

// @f4 0x1424a1af0  bspathfinding/BSPathingSpline.h:256
namespace ns_BSPathingSpline_FindPointOnSpline_SqrLengthFromPointFunctor {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3 operator+(const NiPoint3& point) const
    {
        return NiPoint3(x + point.x, y + point.y, z + point.z);
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float SqrLength() const { return x * x + y * y + z * z; }
    float Length() const { return sqrtf(SqrLength()); }
};

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        float operator()(const NiPoint3& point) const { return (point - referencePoint).SqrLength(); }

    private:
        const NiPoint3& referencePoint;
    };

    void Interpolate(float parameter, NiPoint3& point);

    template <class DistanceFunctor>
    bool FindPointOnSpline(DistanceFunctor& distanceTo, float start, float distance, bool forward,
                           float& resultParameter, NiPoint3& resultPoint, float tolerance);

private:
    NiPoint3 cubic;
    NiPoint3 quadratic;
    NiPoint3 linear;
    NiPoint3 origin;
    NiPoint3 displacement;
    float gradeScale;
};

extern const float BSPathingSpline_fCoarseParameterEpsilonMultiplierSC; // Tolerance scale when the endpoints bracket the distance.

static inline float Clamp(float value, float minimum, float maximum)
{
    if (value > maximum) {
        value = maximum;
    } else if (value < minimum) {
        value = minimum;
    }
    return value;
}

// src: PC_PDB_2019 0x1424a1af0
template <>
bool BSPathingSpline::FindPointOnSpline<BSPathingSpline::SqrLengthFromPointFunctor>(
    SqrLengthFromPointFunctor& distanceTo, float start, float distance, bool forward,
    float& resultParameter, NiPoint3& resultPoint, float tolerance)
{
    start = Clamp(start, 0.0f, 1.0f);
    bool found = tolerance >= distance;
    if (found) {
        Interpolate(start, resultPoint);
        resultParameter = start;
    } else {
        const float distanceSquared = distance * distance;
        const float maxDistance = distance + tolerance;
        const float minDistance = distance - tolerance;
        const float maxDistanceSquared = maxDistance * maxDistance;
        const float minDistanceSquared = minDistance * minDistance;
        const float inverseLength = 1.0f / displacement.Length();

        float lower;
        float upper;
        float parameter;
        if (forward) {
            lower = start;
            upper = 1.0f;
            parameter = start + inverseLength * distance * 1.5f;
        } else {
            lower = 0.0f;
            upper = start;
            parameter = start - inverseLength * distance * 1.5f;
        }
        parameter = Clamp(parameter, lower, upper);

        NiPoint3 point;
        float pointDistanceSquared;
        {
            NiPoint3 sample;
            Interpolate(parameter, sample);
            point = sample;
            pointDistanceSquared = distanceTo(point);
        }

        NiPoint3 lowerPoint;
        NiPoint3 upperPoint;
        Interpolate(lower, lowerPoint);
        Interpolate(upper, upperPoint);
        const float lowerDifference = distanceTo(lowerPoint) - distanceSquared;
        const float upperDifference = distanceTo(upperPoint) - distanceSquared;
        const float toleranceScale = lowerDifference * upperDifference < 0.0f ? BSPathingSpline_fCoarseParameterEpsilonMultiplierSC : 0.01f;
        float parameterTolerance = inverseLength * tolerance * toleranceScale;
        if (parameterTolerance > 0.1f) {
            parameterTolerance = 0.1f;
        } else if (parameterTolerance < 0.0001f) {
            parameterTolerance = 0.0001f;
        }

        for (;;) {
            if ((pointDistanceSquared < minDistanceSquared && forward) ||
                (pointDistanceSquared > maxDistanceSquared && !forward)) {
                if (parameter >= 1.0f - parameterTolerance) {
                    found = false;
                    break;
                }
                lower = parameter;
            } else if ((pointDistanceSquared > maxDistanceSquared && forward) ||
                       (pointDistanceSquared < minDistanceSquared && !forward)) {
                if (parameter <= parameterTolerance) {
                    found = false;
                    break;
                }
                upper = parameter;
            } else {
                found = true;
                break;
            }

            const float midpoint = (upper + lower) * 0.5f;
            if (midpoint == parameter) {
                found = true;
                break;
            }
            parameter = midpoint;
            NiPoint3 sample;
            Interpolate(parameter, sample);
            point = sample;
            pointDistanceSquared = distanceTo(point);
        }

        if (found) {
            resultParameter = parameter;
            resultPoint = point;
        } else if (forward) {
            resultParameter = 1.0f;
            resultPoint = origin + displacement;
        } else {
            resultParameter = 0.0f;
            resultPoint = origin;
        }
    }
    return found;
}
}   // namespace ns_BSPathingSpline_FindPointOnSpline_SqrLengthFromPointFunctor

// @f4 0x1424a2490  bspathfinding/BSPathingSolution.cpp:1357
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_IterateOverPathTangentAndAcceleration {
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct __declspec(align(16)) PathVector : NiPoint3 {
  float w;
  PathVector() {}
  PathVector(const NiPoint3 &point) : NiPoint3(point) {}

  operator __m128() const { return _mm_load_ps(&x); }
  PathVector &operator=(__m128 v) {
    _mm_store_ps(&x, v);
    return *this;
  }
};
// Data members of the PDB's BSPathingSolution and BSPathingNode (BSPathingNode's
// members after its BSPathingLocation base are not named in the facts).
class BSPathingNode : public BSPathingLocation {
public:
  uint64_t uiUnknown30;  // meaning unknown
  NiPoint3 kUnknown38;   // meaning unknown
};
template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<BSVirtualPathingNode, 2>
    : public BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > {};

extern const __m128 DirectX_g_XMInfinity;
extern unsigned iFindMaxSpeedMinIterationCountSC_uValue_str; // iFindMaxSpeedMinIterationCount
extern float fFindMaxSpeedMinParamIncrementPercentSC_uValue_str;    // fFindMaxSpeedMinParamIncrementPercent

extern const float real_3dcccccd;
namespace {
struct FindMinimumTurnRadiusFunctor {
  float fMinimumRadius;
};
}

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  template <class T>
  void IterateOverPathTangentAndAcceleration(T &arFunctor, float afParameter,
                                             float afMaxLookAheadDistance);
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;

  unsigned length() const { return CurrentPathingNodes.size; }
  NiPoint3 positionAt(unsigned index) const {
    const BSPathingNode *p = &static_cast<const BSPathingNode *>(CurrentPathingNodes.data)[index];
    return p->Location;
  }
  bool ComputeLocationFromParameter(float parameter, PathVector &point) const;
  bool FindTangentAndAccelerationOnPath(float parameter, PathVector &first,
                     PathVector &second) const;
  bool FindPointOnPathImpl(const PathVector *const &origin, float start,
                     float distance, bool forward, float &end,
                     PathVector &point, float scale) const;
};
static inline float distanceBetween(const PathVector &a, const PathVector &b) {
  __m128 v = _mm_sub_ps(a, b);
  __m128 square = _mm_mul_ps(v, v);
  __m128 other = _mm_shuffle_ps(square, square, 0x66);
  square = _mm_add_ss(square, other);
  other = _mm_shuffle_ps(other, other, 0x55);
  square = _mm_add_ss(square, other);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
  return _mm_cvtss_f32(
      _mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
}
static inline float curvatureRadius(const PathVector &first, const PathVector &second) {
  float speed = sqrtf(first.x * first.x + first.y * first.y);
  float radius = FLT_MAX;
  float cross = fabsf(first.y * second.x - first.x * second.y);
  if (cross > real_3dcccccd)
    radius = speed * speed * speed / cross;
  return radius;
}
// src: PC_PDB_2019 0x1424a2490
template <>
void BSPathingSolution::IterateOverPathTangentAndAcceleration<FindMinimumTurnRadiusFunctor>(
    FindMinimumTurnRadiusFunctor &arFunctor, float parameter, float distance) {
  const BSPathingSolution &path = *this;
  float &minimumRadius = arFunctor.fMinimumRadius;
  float maxStep = 1.0f / iFindMaxSpeedMinIterationCountSC_uValue_str;
  float minStep = fFindMaxSpeedMinParamIncrementPercentSC_uValue_str * maxStep;
  float step = 1.0f / iFindMaxSpeedMinIterationCountSC_uValue_str;
  float sampled = step;
  PathVector end;
  const bool hasPoints = path.length() > 0;
  bool found = hasPoints;
  if (hasPoints) {
    PathVector origin;
    path.ComputeLocationFromParameter(parameter, origin);
    found = path.FindPointOnPathImpl(&origin, parameter, distance, true, sampled, end,
                               1.0f);
  }
  if (found) {
    float value = (sampled - parameter) * maxStep;
    step = value < maxStep ? value : maxStep;
  } else if (hasPoints) {
    step = sampled;
  }
  if (hasPoints && step > maxStep)
    step = maxStep;
  else if (step < minStep)
    step = minStep;
  float current = parameter;
  PathVector position;
  path.ComputeLocationFromParameter(current, position);
  bool finished = false;
  float travelled = 0;
  while (travelled <= distance && !finished) {
    PathVector first(NiPoint3::ZERO), second(NiPoint3::ZERO);
    path.FindTangentAndAccelerationOnPath(current, first, second);
    float radius = curvatureRadius(first, second);
    if (radius < minimumRadius)
      minimumRadius = radius;

    float next = current + step;
    unsigned index = static_cast<unsigned>(next);
    unsigned oldIndex = static_cast<unsigned>(current);
    if (oldIndex + 1 == index) {
      NiPoint3 point = path.positionAt(index);
      PathVector knot(point);
      travelled += distanceBetween(position, knot);
      position.x = point.x;
      position.y = point.y;
      position.z = point.z;
      current = static_cast<float>(index);
      path.FindTangentAndAccelerationOnPath(current, first, second);
      radius = curvatureRadius(first, second);
      if (radius < minimumRadius)
        minimumRadius = radius;
    }
    finished = next > static_cast<float>(path.length() - 1);
    if (!finished) {
      path.ComputeLocationFromParameter(next, end);
      travelled += distanceBetween(position, end);
      position = static_cast<__m128>(end);
      current = next;
    }
  }
}
}   // namespace ns_BSPathingSolution_IterateOverPathTangentAndAcceleration
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
