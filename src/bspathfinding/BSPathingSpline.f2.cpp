// Functions of bspathfinding/BSPathingSpline in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <cfloat>
#include <float.h>
#include <math.h>
#include "types/BSPathingSpline.h"

// @f4 0x1424d62b0  bspathfinding/BSPathingSpline.cpp:99
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS


// src: PC_PDB_2019 0x1424d62b0
void BSPathingSpline::FindTangentOnSpline(float afParameter, NiPoint3& arReturnTangent) const
{
    arReturnTangent = (c3 * (afParameter * 3.0f) + c2 * 2.0f) * afParameter + c1;
    if (fOneOverDeltaSqrXYLength != FLT_MAX) {
        NiPoint3 tangent = arReturnTangent;
        arReturnTangent.z = (tangent.y * SplineDelta.y + tangent.x * SplineDelta.x) * SplineDelta.z * fOneOverDeltaSqrXYLength;
    }
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1424d6370  bspathfinding/BSPathingSpline.cpp:110
namespace ns_BSPathingSpline_FindTangentAndAccelerationOnSpline {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }
};

class BSPathingSpline {
public:
    NiPoint3 c3;
    NiPoint3 c2;
    NiPoint3 c1;
    NiPoint3 c0;
    NiPoint3 SplineDelta;
    float fOneOverDeltaSqrXYLength;

    void FindTangentAndAccelerationOnSpline(float afParameter, NiPoint3& arReturnTangent, NiPoint3& arReturnAcc) const;
};

// src: PC_PDB_2019 0x1424d6370
void BSPathingSpline::FindTangentAndAccelerationOnSpline(float afParameter, NiPoint3& arReturnTangent, NiPoint3& arReturnAcc) const
{
    arReturnTangent = (c3 * (3.0f * afParameter) + c2 * 2.0f) * afParameter + c1;
    arReturnAcc = c3 * (6.0f * afParameter) + c2 * 2.0f;

    if (fOneOverDeltaSqrXYLength != FLT_MAX) {
        arReturnTangent.z = (arReturnTangent.x * SplineDelta.x + arReturnTangent.y * SplineDelta.y) * SplineDelta.z * fOneOverDeltaSqrXYLength;
        arReturnAcc.z = (arReturnAcc.x * SplineDelta.x + arReturnAcc.y * SplineDelta.y) * SplineDelta.z * fOneOverDeltaSqrXYLength;
    }
}
}   // namespace ns_BSPathingSpline_FindTangentAndAccelerationOnSpline

// @f4 0x1424d64d0  bspathfinding/BSPathingSpline.cpp:124
namespace ns_BSPathingSpline_FindCurvatureOnSpline {
extern const float real_3dcccccd;
extern const float real_3f800000;

class NiPoint3 { public: float x, y, z; float Length() const { return sqrtf(x * x + y * y + z * z); } };

class BSPathingSpline {
public:
    void FindTangentAndAccelerationOnSpline(float parameter, NiPoint3& tangent, NiPoint3& acceleration) const;
    float FindCurvatureOnSpline(float parameter) const;
};

// src: PC_PDB_2019 0x1424d64d0
float BSPathingSpline::FindCurvatureOnSpline(float afParameter) const
{
    NiPoint3 tangent;
    NiPoint3 acceleration;
    FindTangentAndAccelerationOnSpline(afParameter, tangent, acceleration);
    float second = tangent.y * acceleration.x;
    float first = acceleration.y * tangent.x;
    float det = first - second;
    if (fabsf(det) > real_3dcccccd)
    {
        float s = tangent.Length();
        float t = s * s * s / det;
        return real_3f800000 / fabsf(t);
    }
    return 0.0f;
}
}   // namespace ns_BSPathingSpline_FindCurvatureOnSpline

// @f4 0x1424d6570  bspathfinding/BSPathingSpline.cpp:44
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator+(const CurvePoint &p) const { return CurvePoint(x + p.x, y + p.y, z + p.z); }
    CurvePoint operator*(float f) const { return CurvePoint(x * f, y * f, z * f); }

    CurvePoint(const CurvePoint &p) : x(p.x), y(p.y), z(p.z) {}
    CurvePoint &operator=(const CurvePoint &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct CubicPath {
    CurvePoint cubic, quadratic, linear, origin;
    CurvePoint plane;
    float inverseNormal;

    void evaluate(float t, CurvePoint &point) const {
        point = ((cubic * t + quadratic) * t + linear) * t;
        if (inverseNormal != FLT_MAX)
            point.z = (point.x * plane.x + point.y * plane.y) * plane.z * inverseNormal;
        point.x += origin.x;
        point.y += origin.y;
        point.z += origin.z;
    }
};
extern void BSPathingSpline_Interpolate(const CubicPath *, float, CurvePoint &);

float BSPathingSpline_ApproxLength(const CubicPath *path, float start, float end, unsigned segments) {
    CurvePoint previous;
    BSPathingSpline_Interpolate(path, start, previous);
    float length = 0.0f;
    for (unsigned i = 0; i < segments; ++i) {
        float step = 1.0f / segments;
        float t = start + (end - start) * (i + 1) * step;
        if (t > 1.0f) t = 1.0f;
        else if (t < 0.0f) t = 0.0f;
        CurvePoint next;
        path->evaluate(t, next);
        float x = next.x - previous.x;
        float y = next.y - previous.y;
        float z = next.z - previous.z;
        length += sqrtf(x*x + y*y + z*z);
        previous = next;
    }
    return length;
}

// @f4 0x1424d67b0  bspathfinding/BSPathingSpline.cpp:71
namespace ns_BSPathingSpline_ApproxXYLength {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};

class BSPathingSpline {
public:
  NiPoint3 c3, c2, c1, c0;
  NiPoint3 SplineDelta;
  float fOneOverDeltaSqrXYLength;
  void Interpolate(float afParameter, NiPoint3 &arOutPoint);
  void Evaluate(float afParameter, NiPoint3 &arOutPoint) const {
    arOutPoint = ((c3 * afParameter + c2) * afParameter + c1) * afParameter;
    if (fOneOverDeltaSqrXYLength != FLT_MAX)
      arOutPoint.z = (arOutPoint.x * SplineDelta.x +
                      arOutPoint.y * SplineDelta.y) *
                     SplineDelta.z * fOneOverDeltaSqrXYLength;
    arOutPoint.x += c0.x;
    arOutPoint.y += c0.y;
    arOutPoint.z += c0.z;
  }
  float ApproxXYLength(float afStartParam, float afEndParam,
                       unsigned int aiSubdivisions);
};

// src: PC_PDB_2019 0x1424d67b0
float BSPathingSpline::ApproxXYLength(float afStartParam, float afEndParam,
                                      unsigned int aiSubdivisions) {
  NiPoint3 lastPoint;
  Interpolate(afStartParam, lastPoint);
  float fLength = 0.0f;
  unsigned int i = 0;
  while (i < aiSubdivisions) {
    ++i;
    float t = afStartParam + (afEndParam - afStartParam) * i / aiSubdivisions;
    if (t > 1.0f)
      t = 1.0f;
    else if (t < 0.0f)
      t = 0.0f;
    NiPoint3 point;
    Evaluate(t, point);
    float dx = point.x - lastPoint.x;
    float dy = point.y - lastPoint.y;
    fLength += sqrtf(dx * dx + dy * dy);
    lastPoint = point;
  }
  return fLength;
}
}   // namespace ns_BSPathingSpline_ApproxXYLength
