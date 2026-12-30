// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"

// @f4 0x1408c9000  game/ai/combat/CombatMathUtilities.cpp:1423
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};

extern unsigned CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
extern const __m128 DirectX_g_XMIdentityR2;
namespace DirectX { void XMScalarSinCos(float *pSin, float *pCos, float Value); }
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;

struct RotationMatrix {
  __m128 x, y, z;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    matrix.x = _mm_unpacklo_ps(c, s);
    matrix.y =
        _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    return matrix;
  }
  static RotationMatrix aroundX(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_load_ss(&cosAngle), s = _mm_set_ss(sinAngle);
    matrix.y = _mm_shuffle_ps(c, s, 0xc3);
    matrix.z = _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DirectX_g_XMNegateY);
    matrix.x = DirectX_g_XMIdentityR0;
    return matrix;
  }
};

struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  PackedRow &operator+=(PackedRow v) {
    lanes = _mm_add_ps(lanes, v.lanes);
    return *this;
  }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct BasisMatrix {
  PackedRow x, y, z;
  void set(const RotationMatrix &basis) {
    x = basis.x;
    y = basis.y;
    z = basis.z;
  }
  BasisMatrix operator*(const BasisMatrix &other) const {
    BasisMatrix result;
    result.x = other.transform(x);
    result.y = other.transform(y);
    result.z = other.transform(z);
    return result;
  }
  PackedRow transform(PackedRow v) const {
    PackedRow a = x * v.splat<0>();
    PackedRow b = y * v.splat<1>();
    PackedRow c = z * v.splat<2>();
    PackedRow sum = a;
    sum += b;
    sum += c;
    return sum;
  }
};

namespace CombatMathUtilities {
template<class Derived> class ShapeT {
public:
  unsigned short flags;
  unsigned char group, options;
};

class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};

// The constructor returns its destination for the subsequent box assignment.
// @f4-second-body 0x1408c46b0
Box *CombatMathUtilities_Box_ctor(Box *self, const NiPoint3 &arPoint1, const NiPoint3 &arPoint2, float afWidth, float afHeight) {
  unsigned layer = CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
  self->flags = 0;
  self->group = static_cast<unsigned char>(layer);
  self->options = 0;
  self->HalfExtents = NiPoint3(afWidth * 0.5f, 0, afHeight * 0.5f);
  NiPoint3 vec = arPoint2 - arPoint1;
  self->HalfExtents.y = 0.5f * vec.UnitizeGetLength();
  self->Center = arPoint1 + vec * self->HalfExtents.y;
  const float halfPi = 1.5707963268f;
  float angle = vec.z > -1 ? (vec.z < 1 ? asinf(vec.z) : halfPi) : -halfPi;

  BasisMatrix pitch, heading;
  pitch.set(RotationMatrix::aroundX(-angle));
  heading.set(RotationMatrix::aroundZ(-vec.GetZAngleFromVector()));
  BasisMatrix rotation = heading * pitch;

  NiPoint4 &axisX = self->Orientation.m_pEntry[0];
  NiPoint4 &axisY = self->Orientation.m_pEntry[1];
  NiPoint4 &axisZ = self->Orientation.m_pEntry[2];
  axisX.v.x = rotation.x.lanes.m128_f32[0];
  axisY.v.x = rotation.y.lanes.m128_f32[0];
  axisX.v.y = rotation.x.lanes.m128_f32[1];
  axisX.v.z = rotation.x.lanes.m128_f32[2];
  axisX.v.w = rotation.x.lanes.m128_f32[3];
  axisY.v.y = rotation.y.lanes.m128_f32[1];
  axisY.v.z = rotation.y.lanes.m128_f32[2];
  axisY.v.w = rotation.y.lanes.m128_f32[3];

  _mm_store_ss(&axisZ.v.x, rotation.z.lanes);
  _mm_store_ss(&axisZ.v.y, _mm_shuffle_ps(rotation.z.lanes, rotation.z.lanes, _MM_SHUFFLE(1, 1, 1, 1)));
  _mm_store_ss(&axisZ.v.z, _mm_shuffle_ps(rotation.z.lanes, rotation.z.lanes, _MM_SHUFFLE(2, 2, 2, 2)));
  _mm_store_ss(&axisZ.v.w, _mm_shuffle_ps(rotation.z.lanes, rotation.z.lanes, _MM_SHUFFLE(3, 3, 3, 3)));
  return self;
}

static __forceinline float Min(float limit, float value) {
  return limit >= value ? value : limit;
}

static __forceinline float Max(float limit, float value) {
  return limit <= value ? value : limit;
}

// src: PC_PDB_2019 0x1408c9000
void CreateBoundingBox(const BSScrapArray<NiPoint3> &arLocationArray, Box &arBox) {
  const unsigned &count = arLocationArray.size;
  unsigned first = 0, second = 0;
  float best = 0.0f;
  for (unsigned i = 0; i < count; ++i) {
    for (unsigned j = i + 1; j < count; ++j) {
      const NiPoint3 &d = arLocationArray[i] - arLocationArray[j];
      const float distance = d.Dot(d);
      if (distance > best) {
        first = i;
        second = j;
        best = distance;
      }
    }
  }

  const NiPoint3 diff = arLocationArray[second] - arLocationArray[first];
  NiPoint3 axis = diff.Cross(NiPoint3::UNIT_Z);
  axis.Unitize();

  float lo = 0.0f, hi = 0.0f, zlo = 0.0f, zhi = 0.0f;
  for (unsigned i = 0; i < count; ++i) {
    const NiPoint3 &p = arLocationArray[i];
    const float d = (p - arLocationArray[first]).Dot(axis);
    lo = Min(lo, d);
    hi = Max(hi, d);
    zlo = Min(zlo, arLocationArray[i].z);
    zhi = Max(zhi, arLocationArray[i].z);
  }

  const NiPoint3 &p1 = arLocationArray[first];
  const NiPoint3 &p2 = arLocationArray[second];
  const float mid = (hi + lo) * 0.5f;
  NiPoint3 point1, point2;
  point1.z = zlo;
  point2.z = zlo;
  point1.x = axis.x * mid + p1.x;
  point2.x = axis.x * mid + p2.x;
  point1.y = axis.y * mid + p1.y;
  point2.y = axis.y * mid + p2.y;
  Box box;
  arBox = *CombatMathUtilities_Box_ctor(&box, point1, point2, hi - lo, zhi - zlo);
}
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
