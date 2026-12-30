// Functions of bsmain/BSBezierCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include "NiMatrix3.h"
#include "types/NiCamera.h"

// @f4 0x141cf7f90  bsmain/BSBezierCurve.cpp:287
namespace ns_BSBezierCurve_GenerateDebugGeometry {
extern const float BSBezierCurve_stFactorialTableS[];

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 operator*(float t) const {
    NiPoint3 p = {x * t, y * t, z * t};
    return p;
  }
  void operator+=(const NiPoint3 &rhs) {
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
  }
};
class NiColorA {
public:
  NiColorA(float red, float green, float blue, float alpha)
      : r(red), g(green), b(blue), a(alpha) {}
  float r, g, b, a;
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const NiPoint3 NiPoint3_ZERO;
class NiUpdateData {
public:
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  NiCamera* camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};
class NiAVObject {
public:
  void Update(NiUpdateData &);
};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
};
class BSGeometryConstructor {
  char TriShapeConstructor[40], LinesConstructor[40];
  NiPointer<NiNode> spParentNode;

public:
  BSGeometryConstructor(NiNode *);
  ~BSGeometryConstructor();
  void AddSphere(float, const NiPoint3 &, const NiColorA &, const NiMatrix3 &,
                 unsigned);
  void Flush();
};
template <class T>
class CurveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(data)[i];
  }
};
class BSBezierCurve {
  CurveArray<NiPoint3> PointsA;

protected:
  float GetBernsteinValue(unsigned n, unsigned i, float t) const {
    float first = t == 0 && float(i) == 0 ? 1.0f : powf(t, float(i));
    float second = n == i && t == 1 ? 1.0f : powf(1.0f - t, float(n - i));
    float coefficient =
        BSBezierCurve_stFactorialTableS[n] / (BSBezierCurve_stFactorialTableS[n - i] * BSBezierCurve_stFactorialTableS[i]);
    return coefficient * first * second;
  }
  NiPoint3 GetPosition(float time) const {
    NiPoint3 point = NiPoint3_ZERO;
    unsigned count = PointsA.size;

    for (unsigned i = 0; i < count; ++i)
      point += PointsA[i] * GetBernsteinValue(count - 1, i, time);
    return point;
  }

public:
  void GenerateDebugGeometry(NiPointer<NiNode> &, float, unsigned, float) const;
};

// src: PC_PDB_2019 0x141cf7f90
void BSBezierCurve::GenerateDebugGeometry(NiPointer<NiNode> &arspNode,
                                          float afControlPointGeometryRadius,
                                          unsigned auiNumDisplaySamples,
                                          float afSampleGeometryRadius) const {
  BSGeometryConstructor geomConstructor(arspNode.ptr);
  for (unsigned i = 0; i < PointsA.size; ++i)
    geomConstructor.AddSphere(afControlPointGeometryRadius, PointsA[i],
                              NiColorA(1, 0, 1, 1), NiMatrix3_IDENTITY, 0);
  for (unsigned i = 1; i < auiNumDisplaySamples; ++i) {
    NiPoint3 point = GetPosition(float(i) / float(auiNumDisplaySamples));
    geomConstructor.AddSphere(afSampleGeometryRadius, point,
                              NiColorA(0, 0, 1, 1), NiMatrix3_IDENTITY, 0);
  }
  geomConstructor.Flush();
  NiUpdateData updateData;
  arspNode.ptr->Update(updateData);
}
}   // namespace ns_BSBezierCurve_GenerateDebugGeometry
