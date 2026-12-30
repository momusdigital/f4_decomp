// Functions of bsmain/BSUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <math.h>
#include "shared/BSTPointDefaultOps.h"
#include "shared/NiFrustum.h"
#include "types/NiPlane.h"
#include "types/NiCamera.h"
#include "types/ScrapHeap.h"

// @f4 0x141c94140  bsmain/BSUtilities.cpp:344
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS




class NiUpdateData {
public:
  float time;
  NiCamera *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

extern void NiCamera_SetViewFrustum(NiCamera *self, const NiFrustum &kFrustum);
extern void NiAVObject_Update(NiAVObject *self, NiUpdateData &arData);
extern const __m128 DirectX_g_XMInfinity;

static inline NiPoint3 axis(const NiPoint4 &row) {
  return NiPoint3(row.v.x, row.v.y, row.v.z);
}

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static inline __m128 swizzle(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

static inline __m128 dot3(__m128 left, __m128 right) {
  PackedFloat4 product = _mm_mul_ps(left, right);
  __m128 yz = _mm_shuffle_ps(product, product, 0x99);
  __m128 sum = _mm_add_ss(_mm_add_ss(product, yz), _mm_shuffle_ps(yz, yz, 0x55));
  return _mm_shuffle_ps(sum, sum, 0);
}

static inline PackedFloat4 normalize(__m128 v) {
  __m128 squared = dot3(v, v);
  __m128 length = _mm_sqrt_ps(squared);
  __m128 unit = _mm_div_ps(v, length);
  return _mm_and_ps(_mm_and_ps(unit, _mm_cmpneq_ps(length, _mm_setzero_ps())),
                    _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}

static inline PackedFloat4 reflectAxis(__m128 v, __m128 normal, __m128 two) {
  PackedFloat4 unit = normalize(v);
  __m128 projection = _mm_mul_ss(dot3(unit, normal), two);
  return _mm_sub_ps(_mm_mul_ps(swizzle<0>(_mm_load_ss(projection.m128_f32)), normal), unit);
}

template <class T> static inline void putXYZ(T &point, __m128 v) {
  point.x = _mm_cvtss_f32(v);
  point.y = _mm_cvtss_f32(swizzle<0x55>(v));
  point.z = _mm_cvtss_f32(swizzle<0xaa>(v));
}

static inline void setRow(NiPoint4::NiPoint4Struct &point, __m128 v) {
  float x = _mm_cvtss_f32(v);
  float y = _mm_cvtss_f32(swizzle<0x55>(v));
  point.x = x;
  point.y = y;
  point.z = _mm_cvtss_f32(swizzle<0xaa>(v));
  point.w = 0.0f;
}

void BSUtilities_ReflectCameraAboutArbitraryPlane(const NiCamera &source, const NiPlane &plane,
                   NiCamera &mirror) {
  __declspec(align(16)) NiPoint3A normal(plane.m_kNormal);
  __declspec(align(16)) NiPoint3A position(source.m_kWorld.m_Translate);
  __declspec(align(16)) NiPoint3A forward(axis(source.m_kWorld.m_Rotate.m_pEntry[0]));
  __declspec(align(16)) NiPoint3A up(axis(source.m_kWorld.m_Rotate.m_pEntry[2]));
  __declspec(align(16)) NiPoint3A right(axis(source.m_kWorld.m_Rotate.m_pEntry[1]));

  const __m128 two = _mm_set_ss(2.0f);
  __m128 planeNormal = _mm_load_ps(&normal.x);
  float distance = plane.m_kNormal.x * position.x + plane.m_kNormal.y * position.y +
                   plane.m_kNormal.z * position.z - plane.m_fConstant;
  PackedFloat4 reflectedPosition = _mm_add_ps(
      _mm_load_ps(&position.x),
      _mm_mul_ps(_mm_set1_ps(distance * two.m128_f32[0]),
                 _mm_sub_ps(_mm_setzero_ps(), planeNormal)));

  // Reverse the lateral axis to preserve the handedness of the reflected frame.
  __m128 reflectedForward = reflectAxis(
      _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&forward.x)), planeNormal, two);
  __m128 reflectedUp = reflectAxis(
      _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&up.x)), planeNormal, two);
  __m128 reflectedRight = reflectAxis(_mm_load_ps(&right.x), planeNormal, two);

  putXYZ(mirror.m_kLocal.m_Translate, reflectedPosition);
  // The first row stages X and Y before writing either component.
  setRow(mirror.m_kLocal.m_Rotate.m_pEntry[0].v, reflectedForward);
  putXYZ(mirror.m_kLocal.m_Rotate.m_pEntry[1].v, reflectedRight);
  mirror.m_kLocal.m_Rotate.m_pEntry[1].v.w = 0;
  putXYZ(mirror.m_kLocal.m_Rotate.m_pEntry[2].v, reflectedUp);
  mirror.m_kLocal.m_Rotate.m_pEntry[2].v.w = 0;
  mirror.m_kLocal.m_fScale = fabsf(source.m_kWorld.m_fScale);

  NiCamera_SetViewFrustum(&mirror, source.m_kViewFrustum);
  NiUpdateData update;
  NiAVObject_Update(&mirror, update);
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141c946d0  bsmain/BSUtilities.cpp:829
namespace ns_BSUtilities_GenerateConvexHull2D {

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint2 {
public:
  T x;
  T y;
};

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint3 {
public:
  T x;
  T y;
  T z;
};

namespace {
struct QuickHullList {
  unsigned int uiPoint;
  unsigned int uiNext;
};

static inline float SignedDistance(const BSTPoint3<float> &line,
                                   const BSTPoint2<int> &point) {
  return line.x * float(point.x) + line.y * float(point.y) - line.z;
}

// @f4-second-body 0x141c953e0
void QuickHull2D(ScrapHeap *apScrapHeap, unsigned auiInCount,
                 const BSTPoint2<int> *apIn, unsigned &auiFreeHull,
                 QuickHullList *apHull, unsigned auiPt0, unsigned auiPt1,
                 const BSTPoint3<float> &aLine, unsigned &auiSetCount,
                 unsigned *apuiSet) {
  unsigned farthest = 0;
  if (auiSetCount) {
    float maxDistance = fabsf(SignedDistance(aLine, apIn[apuiSet[0]]));
    for (unsigned i = 1; i < auiSetCount; ++i) {
      float distance = fabsf(SignedDistance(aLine, apIn[apuiSet[i]]));
      if (distance > maxDistance) {
        farthest = i;
        maxDistance = distance;
      }
    }
  }
  const QuickHullList &lastHull = apHull[auiPt1];
  const unsigned newHull = auiFreeHull++;
  apHull[newHull].uiPoint = apuiSet[farthest];
  apHull[newHull].uiNext = auiPt1;
  QuickHullList &firstHull = apHull[auiPt0];
  firstHull.uiNext = newHull;
  if (auiSetCount > 1) {
    const unsigned lastIndex = lastHull.uiPoint;
    const BSTPoint2<int> &first = apIn[firstHull.uiPoint];
    const BSTPoint2<int> &point = apIn[apuiSet[farthest]];
    BSTPoint3<float> klineA, klineB;

    {
      const int firstY = first.y;
      const float normalX = float(firstY) - float(point.y);
      const float firstX = float(first.x);
      klineA.x = normalX;
      const float normalY = float(point.x) - firstX;
      klineA.y = normalY;
      klineA.z = firstX * normalX + float(firstY) * normalY;
    }

    {
      const int lastY = apIn[lastIndex].y;
      const float normalX = float(point.y) - float(lastY);
      const float lastX = float(apIn[lastIndex].x);
      klineB.x = normalX;
      const float normalY = lastX - float(point.x);
      klineB.y = normalY;
      klineB.z = lastX * normalX + float(lastY) * normalY;
    }

    unsigned *setA = static_cast<unsigned *>(
        apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
    unsigned *setB = static_cast<unsigned *>(
        apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
    unsigned uisetCountA = 0, uisetCountB = 0;
    for (unsigned i = 0; i < auiSetCount; ++i) {
      if (i != farthest) {
        const unsigned index = apuiSet[i];
        if (SignedDistance(klineA, apIn[index]) > 0.f)
          setA[uisetCountA++] = index;
        else if (SignedDistance(klineB, apIn[index]) > 0.f)
          setB[uisetCountB++] = index;
      }
    }
    if (uisetCountA)
      QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, auiPt0,
                  newHull, klineA, uisetCountA, setA);
    if (uisetCountB)
      QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, newHull,
                  auiPt1, klineB, uisetCountB, setB);
    apScrapHeap->Deallocate(setA);
    apScrapHeap->Deallocate(setB);
  }
}
} // namespace

class BSUtilities {
public:
  static void GenerateConvexHull2D(ScrapHeap *apScrapHeap,
                                   unsigned int auiInCount,
                                   const BSTPoint2<int> *apIn,
                                   unsigned int &auiOutCount,
                                   unsigned int *apOut);
};

// src: PC_PDB_2019 0x141c946d0
void BSUtilities::GenerateConvexHull2D(ScrapHeap *apScrapHeap,
                                       unsigned int auiInCount,
                                       const BSTPoint2<int> *apIn,
                                       unsigned int &auiOutCount,
                                       unsigned int *apOut) {
  auiOutCount = 0;
  if (auiInCount <= 3) {
    for (unsigned int i = 0; i < auiInCount; ++i)
      apOut[i] = i;
    return;
  }
  QuickHullList *freehull = static_cast<QuickHullList *>(
      apScrapHeap->Allocate(auiInCount * sizeof(QuickHullList), 8));
  freehull[0].uiPoint = 0;
  freehull[1].uiPoint = 0;
  for (unsigned int i = 1; i < auiInCount; ++i) {
    if (apIn[i].x < apIn[freehull[0].uiPoint].x)
      freehull[0].uiPoint = i;
    if (apIn[i].x > apIn[freehull[1].uiPoint].x)
      freehull[1].uiPoint = i;
    if (i > 1)
      freehull[i].uiPoint = 0xffff;
  }
  freehull[0].uiNext = 1;
  freehull[1].uiNext = 0;
  const BSTPoint2<int> &p0 = apIn[freehull[0].uiPoint];
  const BSTPoint2<int> &p1 = apIn[freehull[1].uiPoint];
  BSTPoint3<float> kline;
  kline.x = float(p0.y) - float(p1.y);
  kline.y = float(p1.x) - float(p0.x);
  kline.z = float(p0.x) * kline.x + float(p0.y) * kline.y;
  unsigned int *set0 = static_cast<unsigned int *>(
      apScrapHeap->Allocate(auiInCount * sizeof(unsigned int), 8));
  unsigned int *set1 = static_cast<unsigned int *>(
      apScrapHeap->Allocate(auiInCount * sizeof(unsigned int), 8));
  unsigned int uisetCount0 = 0;
  unsigned int uisetCount1 = 0;
  for (unsigned int i = 0; i < auiInCount; ++i) {
    if (i == freehull[0].uiPoint || i == freehull[1].uiPoint)
      continue;
    float d = float(apIn[i].y) * kline.y + float(apIn[i].x) * kline.x - kline.z;
    if (d > 0.0f)
      set0[uisetCount0++] = i;
    else if (d < 0.0f)
      set1[uisetCount1++] = i;
  }
  unsigned int uifreehull = 2;
  if (uisetCount0)
    QuickHull2D(apScrapHeap, auiInCount, apIn, uifreehull, freehull, 0, 1,
                kline, uisetCount0, set0);
  if (uisetCount1)
    QuickHull2D(apScrapHeap, auiInCount, apIn, uifreehull, freehull, 1, 0,
                kline, uisetCount1, set1);
  apOut[auiOutCount] = freehull[0].uiPoint;
  ++auiOutCount;
  for (unsigned int idx = freehull[0].uiNext; idx; idx = freehull[idx].uiNext) {
    apOut[auiOutCount] = freehull[idx].uiPoint;
    ++auiOutCount;
  }
  apScrapHeap->Deallocate(set0);
  apScrapHeap->Deallocate(set1);
  apScrapHeap->Deallocate(freehull);
}
}   // namespace ns_BSUtilities_GenerateConvexHull2D

// @f4 0x141c953e0  bsmain/BSUtilities.cpp:731
namespace ns_QuickHull2D {

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint2 {
public:
  T x;
  T y;
};

template <class T, class Ops = BSTPointDefaultOps<T>> class BSTPoint3 {
public:
  T x;
  T y;
  T z;
};

namespace {
struct QuickHullList {
  unsigned int uiPoint;
  unsigned int uiNext;
};

static inline float SignedDistance(const BSTPoint3<float>& line, const BSTPoint2<int>& point) {
    return line.x * float(point.x) + line.y * float(point.y) - line.z;
}

// src: PC_PDB_2019 0x141c953e0
void QuickHull2D(ScrapHeap* apScrapHeap, unsigned auiInCount, const BSTPoint2<int>* apIn,
                 unsigned& auiFreeHull, QuickHullList* apHull, unsigned auiPt0, unsigned auiPt1,
                 const BSTPoint3<float>& aLine, unsigned& auiSetCount, unsigned* apuiSet) {
    unsigned farthest = 0;
    if (auiSetCount) {
        float maxDistance = fabsf(SignedDistance(aLine, apIn[apuiSet[0]]));
        for (unsigned i = 1; i < auiSetCount; ++i) {
            float distance = fabsf(SignedDistance(aLine, apIn[apuiSet[i]]));
            if (distance > maxDistance) {
                farthest = i;
                maxDistance = distance;
            }
        }
    }
    const QuickHullList& lastHull = apHull[auiPt1];
    const unsigned newHull = auiFreeHull++;
    apHull[newHull].uiPoint = apuiSet[farthest];
    apHull[newHull].uiNext = auiPt1;
    QuickHullList& firstHull = apHull[auiPt0];
    firstHull.uiNext = newHull;
    if (auiSetCount > 1) {
        const unsigned lastIndex = lastHull.uiPoint;
        const BSTPoint2<int>& first = apIn[firstHull.uiPoint];
        const BSTPoint2<int>& point = apIn[apuiSet[farthest]];
        BSTPoint3<float> klineA, klineB;

        {
            const int firstY = first.y;
            const float normalX = float(firstY) - float(point.y);
            const float firstX = float(first.x);
            klineA.x = normalX;
            const float normalY = float(point.x) - firstX;
            klineA.y = normalY;
            klineA.z = firstX * normalX + float(firstY) * normalY;
        }

        {
            const int lastY = apIn[lastIndex].y;
            const float normalX = float(point.y) - float(lastY);
            const float lastX = float(apIn[lastIndex].x);
            klineB.x = normalX;
            const float normalY = lastX - float(point.x);
            klineB.y = normalY;
            klineB.z = lastX * normalX + float(lastY) * normalY;
        }

        unsigned* setA = static_cast<unsigned*>(apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
        unsigned* setB = static_cast<unsigned*>(apScrapHeap->Allocate(sizeof(unsigned) * auiSetCount, 8));
        unsigned uisetCountA = 0, uisetCountB = 0;
        for (unsigned i = 0; i < auiSetCount; ++i) {
            if (i != farthest) {
                const unsigned index = apuiSet[i];
                if (SignedDistance(klineA, apIn[index]) > 0.f)
                    setA[uisetCountA++] = index;
                else if (SignedDistance(klineB, apIn[index]) > 0.f)
                    setB[uisetCountB++] = index;
            }
        }
        if (uisetCountA)
            QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, auiPt0, newHull, klineA, uisetCountA, setA);
        if (uisetCountB)
            QuickHull2D(apScrapHeap, auiInCount, apIn, auiFreeHull, apHull, newHull, auiPt1, klineB, uisetCountB, setB);
        apScrapHeap->Deallocate(setA);
        apScrapHeap->Deallocate(setB);
    }
}
}
}   // namespace ns_QuickHull2D
