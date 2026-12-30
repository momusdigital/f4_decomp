#include "f4_common.h"
#include <math.h>

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) { x = p.x; y = p.y; z = p.z; return *this; }
  NiPoint3 &operator+=(const NiPoint3 &p) { x += p.x; y += p.y; z += p.z; return *this; }
  NiPoint3 &operator-=(const NiPoint3 &p) { x -= p.x; y -= p.y; z -= p.z; return *this; }
  float dot(const NiPoint3 &rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
  float SqrLength() const { return x * x + y * y + z * z; }
  NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
  NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};

extern int CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;  // ShapeT<Capsule> type id

struct LineSegment {
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Direction(arEnd - arStart), fLengthSquared(Direction.SqrLength()) {}
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};
float SegmentDistanceSquared(const LineSegment &arSegment1, const LineSegment &arSegment2);

namespace CombatMathUtilities {
class Shape {
public:
  Shape(unsigned char aucType) : usID(0), ucType(aucType), Flags(0) {}
  unsigned short usID;
  unsigned char ucType, Flags;
};
class LineSegment : public ::LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd) : ::LineSegment(arStart, arEnd) {}
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
};
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
};
class Capsule : public Shape {
public:
  Capsule(const Sphere &arSphere, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arSphere.Center, arSphere.Center + arTranslation), fRadius(arSphere.fRadius) {}
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
};
template <class A, class B> bool CheckIntersection(const A &, const B &);
template <class A, class B> struct CheckIntersectionDispatcher2 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

inline bool CheckIntersection(const Capsule &arCapsule1, const Capsule &arCapsule2) {
  float fRadius = arCapsule1.fRadius + arCapsule2.fRadius;
  return SegmentDistanceSquared(arCapsule1.Segment, arCapsule2.Segment) <= fRadius * fRadius;
}
inline bool CheckIntersection(const SweptShape<Sphere> &arShape1, const Capsule &arShape2) {
  return CheckIntersection(Capsule(arShape1.mShape, arShape1.Translation), arShape2);
}
inline bool CheckIntersection(const Capsule &arShape1, const SweptShape<Sphere> &arShape2) {
  return CheckIntersection(arShape1, Capsule(arShape2.mShape, arShape2.Translation));
}
// Aligned to 8: the game places its temporaries of this type on 8-byte boundaries.
class __declspec(align(8)) Parallelogram {
public:
  Parallelogram(const LineSegment &arSegment, const NiPoint3 &arTranslation)
      : Segment(arSegment), Translation(arTranslation) {}
  LineSegment Segment;
  NiPoint3 Translation;
};
float CalculateDistanceSquared(const Parallelogram &arParallelogram, const LineSegment &arSegment);
inline bool CheckIntersection(const SweptShape<Capsule> &arShape1, const Capsule &arShape2) {
  float fDistanceSquared = CalculateDistanceSquared(Parallelogram(arShape1.mShape.Segment, arShape1.Translation), arShape2.Segment);
  float fRadius = arShape2.fRadius + arShape1.mShape.fRadius;
  return fDistanceSquared <= fRadius * fRadius;
}
inline bool CheckIntersection(const Capsule &arShape1, const SweptShape<Capsule> &arShape2) {
  float fDistanceSquared = CalculateDistanceSquared(Parallelogram(arShape2.mShape.Segment, arShape2.Translation), arShape1.Segment);
  float fRadius = arShape1.fRadius + arShape2.mShape.fRadius;
  return fDistanceSquared <= fRadius * fRadius;
}
template <class A, class B> struct CheckIntersectionDispatcher3 {
  static bool CheckIntersection(const A &arShape1, const B &arShape2);
};

template <>
// src: PC_PDB_2019 0x1409a0b50
bool CheckIntersectionDispatcher2<Sphere, SweptShape<SweptShape<Capsule> > >::CheckIntersection(
    const Sphere &arShape1, const SweptShape<SweptShape<Capsule> > &arShape2) {
  return CombatMathUtilities::CheckIntersection(Capsule(arShape1, -arShape2.Translation), arShape2.mShape);
}
} // namespace CombatMathUtilities
