// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "hknpCollisionTypes.h"

// @f4 0x140279510  shared/nvflex/utility.cpp:467
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_NVFlex_getCollisionShapeGeometry {
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_utility

namespace hknpShapeType {
enum Enum : int;
}

// The quaternion setter receives the destination first and the rotation by reference.
// @f4-second-body 0x14169aa80
void hkQuaternionf_set(hkQuaternionf *self, const hkRotationf &r) { self->_set(r); }

class hknpSphereShape : public hknpShape {};
union FlexCollisionGeometry;

static inline void SetPoint(NiPoint4 &out, float x, float y, float z, float w) {
  out.v.x = x;
  out.v.y = y;
  out.v.z = z;
  out.v.w = w;
}
static inline void CopyPoint(NiPoint4 &out, const NiPoint4 &src) {
  SetPoint(out, src.v.x, src.v.y, src.v.z, src.v.w);
}

extern const float fHk2BSScaleSC_utility;

template <class T, class Allocator>
static __forceinline T &At(BSTArray<T, Allocator> &array, uint32_t index) {
  return static_cast<T *>(array.pBuffer)[index];
}
template <class T, class Allocator> static __forceinline void Add(BSTArray<T, Allocator> &array) {
  BSTArrayAllocatorFunctor<Allocator> functor(&array);
  uint32_t index = array.AddUninitialized(functor, array.uiAllocSize, sizeof(T));
  if (index != 0xFFFFFFFF)
    new (&At(array, index)) T;
}

namespace NVFlex {

namespace timer {
class CPU;
}

// Measures the time spent in a scope.
template <class Clock> class Timer {
public:
  Timer(const char *name);
  ~Timer();

  char data[0x18];
};

class PinnedArrayAllocator {
public:
  void *pBuffer;
  uint32_t uiAllocSize;
};

struct Quaternion {
  Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(0.0f) {}
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  float x, y, z, w;
};

// Each collision object owns a range of bodies and a range of geometries.
struct CollisionObjectInfo {
  unsigned ng, ns, g0, s0;
};

void convertConvex(const hknpShape &, float, bool, CollisionObjectInfo &,
                   BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &,
                   BSTArray<int, PinnedArrayAllocator> &);
void convertSphereShape(const hknpSphereShape &, float, bool, CollisionObjectInfo &,
                        BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &,
                        BSTArray<int, PinnedArrayAllocator> &);
// src: PC_PDB_2019 0x140279510
void getCollisionShapeGeometry(const hknpShape &s, const hkTransformf &trans, float scale, bool bodyIsInCache,
                               CollisionObjectInfo &objectInfo,
                               BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
                               BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMins,
                               BSTArray<NiPoint4, PinnedArrayAllocator> &aabbMaxs,
                               BSTArray<NiPoint4, PinnedArrayAllocator> &positions,
                               BSTArray<Quaternion, PinnedArrayAllocator> &rotations,
                               BSTArray<NiPoint4, PinnedArrayAllocator> &prevPositions,
                               BSTArray<Quaternion, PinnedArrayAllocator> &prevRotations,
                               BSTArray<int, PinnedArrayAllocator> &offsets,
                               BSTArray<int, PinnedArrayAllocator> &flags) {
  Timer<timer::CPU> t("NVFlex::getCollisionShapeGeometry");

  unsigned bodyIndex = objectInfo.s0 + objectInfo.ns;
  unsigned geometryIndex = objectInfo.g0 + objectInfo.ng;

  if (!bodyIsInCache) {
    Add(aabbMins);
    Add(aabbMaxs);
    Add(offsets);
    Add(positions);
    Add(rotations);
    Add(prevPositions);
    Add(prevRotations);
    At(offsets, bodyIndex) = geometryIndex;
  }

  hkAabb aabb;
  s.calcAabb(trans, aabb);
  hkSimdFloat32 factor;
  factor.m_real = _mm_set1_ps(scale);
  hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  hkVector4f delta;
  delta.setSub(aabb.m_min, aabb.m_max);
  delta.mul(half - half * factor);
  aabb.m_min.sub(delta);
  aabb.m_max.add(delta);
  const hkQuadReal low = aabb.m_min.m_quad;
  const hkQuadReal high = aabb.m_max.m_quad;
  NiPoint3 lowerPoint, upperPoint;
  lowerPoint.x = hkVector4f(low).getComponent(0).getReal() * fHk2BSScaleSC_utility;
  lowerPoint.y = hkVector4f(low).getComponent(1).getReal() * fHk2BSScaleSC_utility;
  lowerPoint.z = hkVector4f(low).getComponent(2).getReal() * fHk2BSScaleSC_utility;
  upperPoint.x = hkVector4f(high).getComponent(0).getReal() * fHk2BSScaleSC_utility;
  upperPoint.y = hkVector4f(high).getComponent(1).getReal() * fHk2BSScaleSC_utility;
  upperPoint.z = hkVector4f(high).getComponent(2).getReal() * fHk2BSScaleSC_utility;
  SetPoint(At(aabbMins, bodyIndex), lowerPoint.x, lowerPoint.y, lowerPoint.z, 0.0f);
  SetPoint(At(aabbMaxs, bodyIndex), upperPoint.x, upperPoint.y, upperPoint.z, 0.0f);
  {
    hkQuaternionf q;
    hkQuaternionf_set(&q, trans.getRotation());
    const hkVector4f &location = trans.getTranslation();
    const float px = location.getComponent(0).getReal() * fHk2BSScaleSC_utility;
    const float py = location.getComponent(1).getReal() * fHk2BSScaleSC_utility;
    const float pz = location.getComponent(2).getReal() * fHk2BSScaleSC_utility;

    Quaternion rotation;
    Quaternion *rotationBuffer;
    if (bodyIsInCache) {
      CopyPoint(At(prevPositions, bodyIndex), At(positions, bodyIndex));
      At(prevRotations, bodyIndex) = At(rotations, bodyIndex);
      SetPoint(At(positions, bodyIndex), px, py, pz, 1.f);
      rotation.Set(q.m_vec(0), q.m_vec(1), q.m_vec(2), q.m_vec(3));
      rotationBuffer = static_cast<Quaternion *>(rotations.pBuffer);
    } else {
      SetPoint(At(positions, bodyIndex), px, py, pz, 1.f);
      SetPoint(At(prevPositions, bodyIndex), px, py, pz, 1.f);
      rotation.Set(q.m_vec(0), q.m_vec(1), q.m_vec(2), q.m_vec(3));
      At(rotations, bodyIndex) = rotation;
      rotationBuffer = static_cast<Quaternion *>(prevRotations.pBuffer);
    }
    rotationBuffer[bodyIndex] = rotation;
  }
  switch (s.getType()) {
  case 1:
  case 11:
    convertConvex(s, scale, bodyIsInCache, objectInfo, geometries, flags);
    break;
  case 2:
    convertSphereShape(static_cast<const hknpSphereShape &>(s), scale, bodyIsInCache, objectInfo, geometries,
                       flags);
    break;
  }
}

} // namespace NVFlex
}   // namespace ns_NVFlex_getCollisionShapeGeometry
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
