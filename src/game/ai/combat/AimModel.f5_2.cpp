// Functions of game/ai/combat/AimModel in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint2.h"
#include "NiMatrix3.h"
#include <math.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1408424e0  game/ai/combat/AimModel.cpp:144
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS

static inline NiMatrix3 Multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
  NiMatrix3 result;
  __m128 x = _mm_load_ps(lhs.m_pEntry[0].m_pt);
  __m128 y = _mm_load_ps(lhs.m_pEntry[1].m_pt);
  __m128 a = _mm_load_ps(rhs.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(rhs.m_pEntry[1].m_pt);
  __m128 z = _mm_load_ps(lhs.m_pEntry[2].m_pt);
  __m128 columns[3];
  __m128 xWeights[3];
  xWeights[0] = _mm_shuffle_ps(a, a, 0);
  columns[0] = _mm_mul_ps(_mm_shuffle_ps(a, a, 85), y);
  columns[0] = _mm_add_ps(_mm_mul_ps(xWeights[0], x), columns[0]);
  columns[0] = _mm_add_ps(columns[0], _mm_mul_ps(_mm_shuffle_ps(a, a, 170), z));
  __m128 c = _mm_load_ps(rhs.m_pEntry[2].m_pt);
  xWeights[1] = _mm_shuffle_ps(b, b, 0);
  columns[1] = _mm_mul_ps(_mm_shuffle_ps(b, b, 85), y);
  columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(xWeights[1], x));
  columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(_mm_shuffle_ps(b, b, 170), z));
  xWeights[2] = _mm_shuffle_ps(c, c, 0);
  columns[2] = _mm_mul_ps(_mm_shuffle_ps(c, c, 85), y);
  columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(xWeights[2], x));
  columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(_mm_shuffle_ps(c, c, 170), z));
  _mm_store_ps(result.m_pEntry[0].m_pt, columns[0]);
  _mm_store_ps(result.m_pEntry[1].m_pt, columns[1]);
  _mm_store_ps(result.m_pEntry[2].m_pt, columns[2]);
  return result;
}

class CombatUtilities {
public:
  static void GetAimAnglesFromVector(const NiPoint3 &, float &, float &);
};
namespace BSRandom {
float Float(float, float);
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
  explicit BSScrapArray(unsigned count) {
    InitialReserve(Functor(this), count, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void Push(const T &v) {
    unsigned cap = capacity;
    unsigned i = AddUninitialized(Functor(this), cap, sizeof(T));
    if (i != ~0u)
      new (&(*this)[i]) T(v.x, v.y);
  }
};

class AimModel {
public:
  char AimModelData[64], RecoilSpring[20], RecoilDiminishSpring[20];
  NiPoint2 TargetRecoilRad, CurrentRecoilRad, PrevRecoilRad, PreShotAimRad;
  class Actor &rActor;
  float fFireConeSize;
  void GetFireConeRadiusExtents(float &, float &) const;
  void CalculateFireVecs(float, float, float, BSScrapArray<NiPoint2> &) const;
};
extern float TWOPI_AimModel;
extern const float real_40490fdb;
static inline float AngleDifference(float a, float b) {
  const float pi = real_40490fdb;
  float d = a - b;
  if (d > pi)
    d = fmodf(d - (-3.14159274f), 6.28318548f) - pi;
  else if (d < -3.14159274f)
    d = fmodf(d - (-3.14159274f), 6.28318548f) + pi;
  return fabsf(d);
}
// src: PC_PDB_2019 0x1408424e0
void AimModel::CalculateFireVecs(
    float afYawRad, float afPitchRad, float afConeRadiusMult,
    BSScrapArray<NiPoint2> &arCalculatedVectors) const {
  if (!arCalculatedVectors.size)
    return;
  float maxRadius = 0, minRadius = 0;
  GetFireConeRadiusExtents(maxRadius, minRadius);
  float radius =
      ((maxRadius - minRadius) * fFireConeSize + minRadius) * afConeRadiusMult;
  unsigned count = arCalculatedVectors.size;
  float minDistSq = radius * 3.14159274f * radius * 0.25f / count;
  BSScrapArray<NiPoint2> generatedSamples(count);
  for (unsigned attempt = 0;
       attempt < 10 && generatedSamples.size < arCalculatedVectors.size;
       ++attempt) {
    NiPoint2 sample;
    sample.x = BSRandom::Float(0, TWOPI_AimModel);
    sample.y = BSRandom::Float(0, radius);
    bool fits = true;
    unsigned i = 0;
    if (i < generatedSamples.size) {
      const NiPoint2 *cursor = &generatedSamples[0];
      do {
        if (!fits)
          break;
        const NiPoint2 &prev = *cursor;
        float r = prev.y;
        float angle = AngleDifference(sample.x, prev.x);
        fits = r * r + sample.y * sample.y -
                   sample.y * 2.0f * r * cosf(angle) >=
               minDistSq;
        ++cursor;
      } while (++i < generatedSamples.size);
    }
    if (fits)
      generatedSamples.Push(sample);
  }
  for (unsigned i = 0; i < arCalculatedVectors.size; ++i) {
    NiPoint2 sample;
    if (i < generatedSamples.size) {
      sample.x = generatedSamples[i].x;
      sample.y = generatedSamples[i].y;
    } else {
      sample.x = BSRandom::Float(0, TWOPI_AimModel);
      sample.y = BSRandom::Float(0, radius);
    }
    NiMatrix3 fireVecRot, baseVecRot;
    fireVecRot.FromEulerAnglesZYX(0, sample.x, sample.y);
    baseVecRot.FromEulerAnglesZXY(afYawRad, afPitchRad, 0);
    NiMatrix3 rot = Multiply(baseVecRot, fireVecRot);
    NiPoint3 fireVec = {rot.m_pEntry[1].m_pt[0], rot.m_pEntry[1].m_pt[1],
                        rot.m_pEntry[1].m_pt[2]};
    CombatUtilities::GetAimAnglesFromVector(fireVec, arCalculatedVectors[i].x,
                                            arCalculatedVectors[i].y);
  }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
