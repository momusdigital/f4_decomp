// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1408ca4b0  game/ai/combat/CombatMathUtilities.cpp:2391
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_UnitTest {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, CombatMathUtilities_ShapeT_uiShapeType_Sphere, CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType, CombatMathUtilities_ShapeT_uiShapeType_Capsule;

namespace BSRandom {
float Float(float afMin, float afMax);
}

namespace CombatMathUtilities {

class Shape {
public:
  Shape() {}
  Shape(uint32_t aeType, uint8_t aucFlags) : usUnk00(0), ucType(static_cast<uint8_t>(aeType)), ucFlags(aucFlags) {}
  uint16_t usUnk00;
  uint8_t ucType;
  uint8_t ucFlags;
};

class LineSegment {
public:
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : Start(arStart), Vector(arEnd - arStart), fSquaredLength(Vector.x * Vector.x + Vector.y * Vector.y + Vector.z * Vector.z) {}
  NiPoint3 Start;
  NiPoint3 Vector;
  float fSquaredLength;
};

class Sphere : public Shape {
public:
  Sphere(const NiPoint3 &arCenter, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, 0), Center(arCenter), fRadius(afRadius) {}
  NiPoint3 Center;
  float fRadius;
};

class Capsule : public Shape {
public:
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, 0), Segment(arStart, arEnd), fRadius(afRadius) {}
  LineSegment Segment;
  float fRadius;
};

class Cone : public Shape {
public:
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius1, float afRadius2)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType, 0), Segment(arStart, arEnd), fRadius1(afRadius1), fRadius2(afRadius2) {}
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

template <class T> class SweptShape : public Shape {
public:
  SweptShape(const T &arShape, const NiPoint3 &arTranslation);
  T kShape;
  NiPoint3 Translation;
};

template <> inline SweptShape<Sphere>::SweptShape(const Sphere &arShape, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType_Sphere, 2), kShape(arShape), Translation(arTranslation) {}

template <> inline SweptShape<Capsule>::SweptShape(const Capsule &arShape, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType_Capsule, 2), kShape(arShape), Translation(arTranslation) {}

class Parallelogram {
public:
  Parallelogram(const LineSegment &arSegment, const NiPoint3 &arVector) : Segment(arSegment), Vector(arVector) {}
  LineSegment Segment;
  NiPoint3 Vector;
};

class GenericShape : public Shape {
public:
  GenericShape() { ucType = 0xff; }
  unsigned char pBuffer[156];  // Q14: raw storage for any concrete shape; the object is 160 bytes in the listing
};

typedef bool (*IntersectionFunction)(const Shape &, const Shape &);
typedef float (*DistanceFunction)(const Shape &, const Shape &);
extern IntersectionFunction **CombatMathUtilities_pCheckIntersectionFunctionArray;
extern DistanceFunction **CombatMathUtilities_pCalculateDistanceFunctionArray;

template <class T, class U> bool CheckIntersection(const T &arShapeA, const U &arShapeB);
float CalculateDistanceSquared(const Parallelogram &arParallelogram, const LineSegment &arSegment);
float CalculateDistanceSquared(const Cone &arCone, const NiPoint3 &arPoint);
void CreateRandomShape(GenericShape &arShape);

// Q14: the dispatch through the function tables, written as the <Shape, Shape> specialisation (name is a guess)
template <> inline bool CheckIntersection<Shape, Shape>(const Shape &arShapeA, const Shape &arShapeB) {
  return CombatMathUtilities_pCheckIntersectionFunctionArray[arShapeA.ucType][arShapeB.ucType](arShapeA, arShapeB);
}
inline float CalculateDistanceSquared(const Shape &arShapeA, const Shape &arShapeB) {
  return CombatMathUtilities_pCalculateDistanceFunctionArray[arShapeA.ucType][arShapeB.ucType](arShapeA, arShapeB);
}

// Q14: own helper; the copied start followed by an in-place addition gives the listing's operand order
inline NiPoint3 PointAlong(const NiPoint3 &arStart, const NiPoint3 &arOffset) {
  NiPoint3 kPoint(arStart);
  kPoint += arOffset;
  return kPoint;
}

// Q14: stand-in body of the unit's segment-to-point distance 0x1408c5e00, not verified at its own address (same instruction count;
// the operand order of two products differs). The caller keeps values across the calls only when it sees this body.
float CalculateDistanceSquared(const LineSegment &arSegment, const NiPoint3 &arPoint) {
  NiPoint3 kToPoint = arPoint - arSegment.Start;
  float fProjection = arSegment.Vector.Dot(kToPoint);
  if (fProjection <= 0.0f) {
    NiPoint3 kDelta = arSegment.Start - arPoint;
    return kDelta.Dot(kDelta);
  }
  if (fProjection >= arSegment.fSquaredLength) {
    NiPoint3 kDelta = (arSegment.Vector + arSegment.Start) - arPoint;
    return kDelta.Dot(kDelta);
  }
  float fDistance = kToPoint.Dot(kToPoint) - fProjection * fProjection / arSegment.fSquaredLength;
  if (fDistance > 0.0f)
    return fDistance;
  return 0.0f;
}

// Q14: own helper of the stand-in body below
inline float Clamp01(float afValue) {
  if (afValue > 1.0f)
    return 1.0f;
  if (afValue < 0.0f)
    return 0.0f;
  return afValue;
}

// Q14: stand-in body of the unit's segment-to-segment distance 0x1408c5f50, not verified at its own address; visible
// for the same reason as the point version
float CalculateDistanceSquared(const LineSegment &arSegment1, const LineSegment &arSegment2) {
  NiPoint3 kOffset = arSegment1.Start - arSegment2.Start;
  float fDirectionsDot = arSegment2.Vector.Dot(arSegment1.Vector);
  float fDenominator = arSegment1.fSquaredLength * arSegment2.fSquaredLength - fDirectionsDot * fDirectionsDot;
  float fOffset1 = kOffset.Dot(arSegment1.Vector);
  float fOffset2 = arSegment2.Vector.Dot(kOffset);
  float fS = 0.0f;
  if (fDenominator > 0.0001f)
    fS = Clamp01((fDirectionsDot * fOffset2 - fOffset1 * arSegment2.fSquaredLength) / fDenominator);
  float fT = fDirectionsDot * fS + fOffset2;
  if (fT < 0.0f) {
    fT = 0.0f;
    fS = Clamp01(-fOffset1 / arSegment1.fSquaredLength);
  } else if (fT > arSegment2.fSquaredLength) {
    fT = 1.0f;
    fS = Clamp01((fDirectionsDot - fOffset1) / arSegment1.fSquaredLength);
  } else
    fT = fT / arSegment2.fSquaredLength;
  NiPoint3 kPoint1 = arSegment1.Start + arSegment1.Vector * fS;
  NiPoint3 kPoint2 = arSegment2.Start + arSegment2.Vector * fT;
  NiPoint3 kDifference = kPoint1 - kPoint2;
  return kDifference.Dot(kDifference);
}

void UnitTest();

}

// src: PC_PDB_2019 0x1408ca4b0
void CombatMathUtilities::UnitTest() {
  for (unsigned int uiTest = 0; uiTest < 1000000; ++uiTest) {
    NiPoint3 kStart1(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kStart2(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kVector1(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kVector2(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kSweepStart(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kSweep(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kConeStart(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    NiPoint3 kConeVector(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
    kVector1 -= kStart1;
    kVector2 -= kStart2;
    kSweep -= kSweepStart;
    kConeVector -= kConeStart;
    float fRadius1 = BSRandom::Float(1.0f, 50.0f);
    float fRadius2 = BSRandom::Float(1.0f, 50.0f);
    float fConeRadius1 = BSRandom::Float(0.0f, 50.0f);
    float fConeRadius2 = BSRandom::Float(1.0f, 50.0f);

    Sphere sphere1(kStart1, fRadius1);
    Sphere sphere2(kStart2, fRadius2);
    // Q14: the end points are built component by component from the sphere centres; the point operators give another
    // operand order in these additions
    Capsule capsule1(sphere1.Center, NiPoint3(sphere1.Center.x + kVector1.x, sphere1.Center.y + kVector1.y, sphere1.Center.z + kVector1.z), fRadius1);
    Capsule capsule2(sphere2.Center, NiPoint3(sphere2.Center.x + kVector2.x, sphere2.Center.y + kVector2.y, sphere2.Center.z + kVector2.z), fRadius2);
    Cone cone(kConeStart, NiPoint3(kConeStart.x + kConeVector.x, kConeStart.y + kConeVector.y, kConeStart.z + kConeVector.z), fConeRadius1, fConeRadius2);
    SweptShape<Capsule> sweptCapsule1(capsule1, kSweep);

    CheckIntersection<Shape, Shape>(sphere1, sphere2);
    CheckIntersection(sphere1, sphere2);
    CheckIntersection<Shape, Shape>(capsule1, sphere2);
    CheckIntersection(capsule1, sphere2);
    CheckIntersection<Shape, Shape>(SweptShape<Sphere>(sphere1, kVector1), sphere2);
    CheckIntersection(SweptShape<Sphere>(sphere1, kVector1), sphere2);

    for (unsigned int i = 0; i < 1001; ++i) {
      // Q14: division here and 0.001f in the later loops; the two spellings order the products differently
      NiPoint3 kDelta(PointAlong(kStart1, kVector1 / 1000.0f * static_cast<float>(i)));
      kDelta -= sphere2.Center;
      float fRadii = fRadius1 + sphere2.fRadius;
      if (kDelta.Dot(kDelta) <= fRadii * fRadii)
        break;
    }

    CheckIntersection<Shape, Shape>(capsule1, capsule2);
    CheckIntersection(capsule1, capsule2);
    CheckIntersection<Shape, Shape>(capsule1, SweptShape<Sphere>(sphere2, kVector2));
    CheckIntersection(capsule1, SweptShape<Sphere>(sphere2, kVector2));

    for (unsigned int i = 0; i < 1001; ++i) {
      Sphere testSphere(kStart2 + kVector2 * 0.001f * static_cast<float>(i), fRadius2);
      float fRadii = capsule1.fRadius + testSphere.fRadius;
      if (CalculateDistanceSquared(capsule1.Segment, testSphere.Center) <= fRadii * fRadii)
        break;
    }

    CalculateDistanceSquared(Parallelogram(sweptCapsule1.kShape.Segment, sweptCapsule1.Translation), capsule2.Segment);
    CheckIntersection<Shape, Shape>(sweptCapsule1, capsule2);
    CheckIntersection(sweptCapsule1, capsule2);

    for (unsigned int i = 0; i < 1001; ++i) {
      // Q14: counter-first product and named points
      NiPoint3 kOffset = static_cast<float>(i) * (kSweep * 0.001f);
      NiPoint3 kTestStart(kStart1 + kOffset);
      NiPoint3 kTestEnd = kTestStart + kVector1;
      Capsule testCapsule(kTestStart, kTestEnd, fRadius1);
      float fRadii = capsule2.fRadius + testCapsule.fRadius;
      if (CalculateDistanceSquared(testCapsule.Segment, capsule2.Segment) <= fRadii * fRadii)
        break;
    }

    CalculateDistanceSquared(cone, sphere1.Center);
    CheckIntersection<Shape, Shape>(cone, sphere1);
    CheckIntersection(cone, sphere1);
    CheckIntersection(cone, capsule2);
    CheckIntersection<Shape, Shape>(cone, capsule2);

    for (unsigned int i = 0; i < 1001; ++i) {
      // Q14: copy of the start, then the addition
      NiPoint3 kPoint(kStart2);
      kPoint += kVector2 * 0.001f * static_cast<float>(i);
      Sphere testSphere(kPoint, fRadius2);
      if (CheckIntersection(cone, testSphere))
        break;
    }

    CheckIntersection(sweptCapsule1, cone);
    CheckIntersection<Shape, Shape>(sweptCapsule1, cone);

    for (unsigned int i = 0; i < 1001; ++i) {
      NiPoint3 kTestStart = PointAlong(kStart1, kSweep * 0.001f * static_cast<float>(i));
      Capsule testCapsule(kTestStart, kTestStart + kVector1, fRadius1);
      if (CheckIntersection(testCapsule, cone))
        break;
    }

    GenericShape shape1;
    GenericShape shape2;
    CreateRandomShape(shape1);
    CreateRandomShape(shape2);
    CheckIntersection<Shape, Shape>(shape1, shape2);
    CalculateDistanceSquared(shape1, shape2);
  }
}
}   // namespace ns_CombatMathUtilities_UnitTest
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408cc960  game/ai/combat/CombatMathUtilities.cpp:1877
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_UpdateClosestPoint {
// CombatMathUtilities::UpdateClosestPoint: closest point of a 2-, 3- or 4-point simplex to the origin.
// For a tetrahedron it builds the four face planes, keeps the face closest to the origin, writes that
// closest point out and removes the opposite vertex from the simplex; it reports true when the origin
// lies inside (no face found). The triangle and segment cases write the closest point and report false.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return ExtendedBuffer.allocator.uiUsingInternalBuffer ? reinterpret_cast<T *>(ExtendedBuffer.allocator.Buffer.local) : reinterpret_cast<T *>(ExtendedBuffer.allocator.Buffer.heap); }
  T &operator[](const unsigned int &i) { return data()[i]; } // Q14: stand-in accessor, index by const reference
  // Q14: stand-in remove of one element (the engine's inline body is not in the shared headers)
  void RemoveAt(unsigned int auiIndex) {
    if (size == 1) {
      if (data())
        size = 0;
    } else {
      unsigned int uiCount = size - auiIndex - 1;
      MoveItems(data(), auiIndex, auiIndex + 1, uiCount, sizeof(T));
      --size;
    }
  }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
// Plane, Triangle and LineSegment member names are this stand-in's, inferred from use (offsets only
// are the game's); the types, the constructor signatures and the function names are the PDB's.
class Plane {
public:
  // Q14: body written to the behaviour of the kept copy of this constructor (copy, Unitize, then the plane constant)
  Plane(const NiPoint3 &arPoint, const NiPoint3 &arNormal) : Normal(arNormal) {
    Normal.Unitize();
    fConstant = arPoint.Dot(Normal);
  }
  NiPoint3 Normal;
  float fConstant;
};
class Triangle {
public:
  // Q14: stand-in constructor (no kept copy in the map), copies the three corners
  Triangle(const NiPoint3 &arA, const NiPoint3 &arB, const NiPoint3 &arC) {
    Points[0] = arA;
    Points[1] = arB;
    Points[2] = arC;
  }
  NiPoint3 Points[3];
};
class LineSegment {
public:
  // Q14: stand-in constructor (no kept copy in the map): start, direction and squared length
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd) : Start(arStart), Direction(arEnd - arStart) {
    fLengthSquared = Direction.Dot(Direction);
  }
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLengthSquared;
};

// Q14: sibling body from the same TU (CombatMathUtilities.cpp); gives MSVC the intra-TU mod/ref summary used when compiling UpdateClosestPoint
// @f4-second-body 0x1408c85f0
void CalculateClosestPoint(const Triangle &arTriangle, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint) {
  NiPoint3 ab = arTriangle.Points[1] - arTriangle.Points[0];
  NiPoint3 ac = arTriangle.Points[2] - arTriangle.Points[0];
  NiPoint3 ap = arPoint - arTriangle.Points[0];
  float d1 = ab.Dot(ap);
  float d2 = ac.Dot(ap);
  if (d1 <= 0.0f && d2 <= 0.0f) { arClosestPoint = arTriangle.Points[0]; return; }
  NiPoint3 bp = arPoint - arTriangle.Points[1];
  float d3 = ab.Dot(bp);
  float d4 = ac.Dot(bp);
  if (d3 >= 0.0f && d4 <= d3) { arClosestPoint = arTriangle.Points[1]; return; }
  float vc = d1 * d4 - d3 * d2;
  if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) { float v = d1 / (d1 - d3); arClosestPoint = arTriangle.Points[0] + ab * v; return; }
  NiPoint3 cp = arPoint - arTriangle.Points[2];
  float d5 = ab.Dot(cp);
  float d6 = ac.Dot(cp);
  if (d6 >= 0.0f && d5 <= d6) { arClosestPoint = arTriangle.Points[2]; return; }
  float vb = d5 * d2 - d1 * d6;
  if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) { float w = d2 / (d2 - d6); arClosestPoint = arTriangle.Points[0] + ac * w; return; }
  float va = d3 * d6 - d5 * d4;
  if (va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) { float w = (d4 - d3) / ((d4 - d3) + (d5 - d6)); arClosestPoint = arTriangle.Points[1] + (arTriangle.Points[2] - arTriangle.Points[1]) * w; return; }
  float denom = 1.0f / (va + vb + vc);
  float v = vb * denom;
  float w = vc * denom;
  arClosestPoint = arTriangle.Points[0] + ab * v + ac * w;
}
// Q14: sibling body from the same TU (CombatMathUtilities.cpp); gives MSVC the intra-TU mod/ref summary used when compiling UpdateClosestPoint
// @f4-second-body 0x1408c84e0
void CalculateClosestPoint(const LineSegment &arSegment, const NiPoint3 &arPoint, NiPoint3 &arClosestPoint) {
  float fT = arSegment.Direction.Dot(arPoint - arSegment.Start);
  if (fT <= 0.0f) {
    arClosestPoint = arSegment.Start;
  } else if (fT < arSegment.fLengthSquared) {
    arClosestPoint = arSegment.Start + arSegment.Direction * (fT / arSegment.fLengthSquared);
  } else {
    arClosestPoint = arSegment.Start + arSegment.Direction;
  }
}

// src: PC_PDB_2019 0x1408cc960
bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arClosestPoint) {
  if (arSimplex.size == 4) {
    // Q14: the five tetrahedron edges and the orientation sign, kept for the bytes (the PDB lists no such locals)
    NiPoint3 kEdge01 = arSimplex[1] - arSimplex[0];
    NiPoint3 kEdge02 = arSimplex[2] - arSimplex[0];
    NiPoint3 kEdge03 = arSimplex[3] - arSimplex[0];
    NiPoint3 kEdge12 = arSimplex[2] - arSimplex[1];
    NiPoint3 kEdge13 = arSimplex[3] - arSimplex[1];
    float fSign = kEdge01.Dot(kEdge12.Cross(kEdge13)) >= 0.0f ? 1.0f : (-1.0f);

    Plane planeArray[4] = {
        Plane(arSimplex[0], kEdge02.Cross(kEdge01 * fSign)),
        Plane(arSimplex[1], kEdge01.Cross(kEdge03 * fSign)),
        Plane(arSimplex[2], kEdge03.Cross(kEdge02 * fSign)),
        Plane(arSimplex[3], kEdge12.Cross(kEdge13 * fSign)),
    };
    NiPoint3 closestPoint;
    unsigned int uivertexArray[4][4] = {{0, 2, 1, 3}, {0, 1, 3, 2}, {0, 3, 2, 1}, {1, 2, 3, 0}};

    // Q14: squared distance of the best face found so far, its index, and static const FLT_MAX (matches the reload after MoveItems)
    unsigned int uiBestFace = 0;
    static const float fMax = 3.402823466e+38f;
    float fBestDistance = fMax;
    for (unsigned int i = 0; i < 4; ++i) {
      if (NiPoint3::ZERO.Dot(planeArray[i].Normal) >= planeArray[i].fConstant) {
        CalculateClosestPoint(Triangle(arSimplex[uivertexArray[i][0]], arSimplex[uivertexArray[i][1]], arSimplex[uivertexArray[i][2]]), NiPoint3::ZERO, closestPoint);
        float fDistance = closestPoint.Dot(closestPoint); // Q14: squared distance of this face's closest point
        if (fDistance < fBestDistance) {
          arClosestPoint = closestPoint;
          uiBestFace = i;
          fBestDistance = fDistance;
        }
      }
    }

    arSimplex.RemoveAt(uivertexArray[uiBestFace][3]);
    if (fBestDistance >= fMax)
      return true;
    return false;
  } else if (arSimplex.size == 3) {
    CalculateClosestPoint(Triangle(arSimplex[0], arSimplex[1], arSimplex[2]), NiPoint3::ZERO, arClosestPoint);
    return false;
  } else {
    CalculateClosestPoint(LineSegment(arSimplex[0], arSimplex[1]), NiPoint3::ZERO, arClosestPoint);
    return false;
  }
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_UpdateClosestPoint
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
