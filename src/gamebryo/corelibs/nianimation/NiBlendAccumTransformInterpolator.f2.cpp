// Functions of gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiObject.h"
#include <stddef.h>
#include <string.h>
#include <cmath>
#include "shared/NiQuaternion.h"
#include "NiObjectNET.h"
#include "NiMatrix3.h"
#include "shared/NiTFlags.h"
#include "types/NiQuatTransform.h"
#include "types/NiInterpolator.h"

// @f4 0x141c27cf0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:341
namespace ns_NiBlendAccumTransformInterpolator_Update_NiQuatTransform {
extern const float NiBlendInterpolator_INVALID_TIME;   // INVALID_TIME (-FLT_MAX)
class NiBlendInterpolator {
public:
    enum { ONLY_USE_HIGHEST_WEIGHT_MASK = 1 };
    struct InterpArrayItem {
        NiInterpolator* m_spInterpolator;   // 00
        float m_fWeight;                    // 08
        float m_fNormalizedWeight;          // 0c
        uint8_t m_cPriority;                // 10
        float m_fEaseSpinner;               // 14
        float m_fUpdateTime;                // 18
    };
    bool GetOnlyUseHighestWeight() const { return (m_uFlags & ONLY_USE_HIGHEST_WEIGHT_MASK) != 0; }
    bool GetUpdateTimeForItem(float& fTime, InterpArrayItem& kItem) {
        if (GetOnlyUseHighestWeight())
            fTime = kItem.m_fUpdateTime;
        return fTime != NiBlendInterpolator_INVALID_TIME;
    }
    void ComputeNormalizedWeights();
    virtual ~NiBlendInterpolator();
    uint64_t unk08;
    float m_fLastTime;                  // 10
    uint32_t unk14;
    uint8_t m_uFlags;                   // 18
    uint8_t m_ucArraySize;              // 19
    uint8_t m_ucInterpCount;            // 1a
    InterpArrayItem* m_pkInterpArray;   // 20
};
class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
protected:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
    void CalculateValue(uint8_t ucIndex, float fTime, NiObjectNET* pkInterpTarget);
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// src: PC_PDB_2019 0x141c27cf0
bool NiBlendAccumTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue) {
    bool bReturnValue = false;
    if (m_ucInterpCount == 1) {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    } else if (m_ucInterpCount > 0) {
        ComputeNormalizedWeights();
        for (uint8_t uc = 0; uc < m_ucArraySize; uc++) {
            float fUpdateTime = fTime;
            InterpArrayItem& kItem = m_pkInterpArray[uc];
            if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight != 0.0f) {
                if (!GetUpdateTimeForItem(fUpdateTime, kItem))
                    continue;
                CalculateValue(uc, fUpdateTime, pkInterpTarget);
            }
        }
        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    m_fLastTime = fTime;
    return bReturnValue;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_Update_NiQuatTransform

// @f4 0x141c27de0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:98
namespace ns_NiBlendAccumTransformInterpolator_GetValue {
extern "C" { extern float real_ff7fffff; }

class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return real_ff7fffff != m_kTranslate[0]; }
    bool IsRotateValid() const { return real_ff7fffff != m_kRotate[1]; }
    bool IsScaleValid() const { return real_ff7fffff != m_fScale; }
    bool IsTransformInvalid() const
    {
        return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid();
    }

    float m_kTranslate[3];
    float m_kRotate[4];
    float m_fScale;
};

class NiBlendInterpolator
{
public:
    virtual ~NiBlendInterpolator() {}

    char m_pad08[0x12];
    unsigned char m_ucArrayCount; // 0x1a
    unsigned char m_ucSingleIdx;  // 0x1b
    char m_pad1c[0x48 - 0x1c];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    struct AccumArrayItem
    {
        float m_fLastTime;
        NiQuatTransform m_kAccumTransform;
        char m_pad24[128 - 4 - 32];
    };

    virtual bool GetValue(NiQuatTransform& kValue) const;

    NiQuatTransform m_kAccumulatedTransformValue; // 0x48
    AccumArrayItem* m_pkAccumArray;               // 0x68
    bool m_bReset;                                // 0x70
};

// src: PC_PDB_2019 0x141c27de0
bool NiBlendAccumTransformInterpolator::GetValue(NiQuatTransform& kValue) const
{
    if (m_kAccumulatedTransformValue.IsTransformInvalid())
    {
        return false;
    }

    if (m_ucArrayCount == 1)
    {
        kValue = m_kAccumulatedTransformValue.HierApply(
            m_pkAccumArray[m_ucSingleIdx].m_kAccumTransform);
    }
    else
    {
        kValue = m_kAccumulatedTransformValue;
    }

    return true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_GetValue

// @f4 0x141c27ec0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:31
namespace ns_NiBlendAccumTransformInterpolator_AddInterpInfo {
extern "C" {
    extern unsigned char NiBlendInterpolator_INVALID_INDEX;
    extern float real_ff7fffff;
}


class NiQuatTransform
{
public:
    NiQuatTransform HierApply(const NiQuatTransform& kAccum) const;

    bool IsTranslateValid() const { return real_ff7fffff != m_kTranslate[0]; }
    bool IsRotateValid() const { return real_ff7fffff != m_kRotate[1]; }
    bool IsScaleValid() const { return real_ff7fffff != m_fScale; }
    bool IsTransformInvalid() const
    {
        return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid();
    }

    float m_kTranslate[3];
    float m_kRotate[4];
    float m_fScale;
};

class NiBlendInterpolator
{
public:
    virtual ~NiBlendInterpolator() {}
    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);

    char m_pad08[0x12];
    unsigned char m_ucArrayCount;
    unsigned char m_ucSingleIdx;
    char m_pad1c[0x48 - 0x1c];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
public:
    struct AccumArrayItem
    {
        void ClearValues();

        float m_fLastTime;
        NiQuatTransform m_kAccumTransform;
        char m_pad24[128 - 4 - 32];
    };

    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner);

    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;
};

// src: PC_PDB_2019 0x141c27ec0
unsigned char NiBlendAccumTransformInterpolator::AddInterpInfo(
    NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner)
{
    unsigned char ucSingleIdx = m_ucSingleIdx;
    unsigned char ucIndex = NiBlendInterpolator::AddInterpInfo(
        pkInterpolator, fWeight, cPriority, fEaseSpinner);
    if (ucIndex != NiBlendInterpolator_INVALID_INDEX)
    {
        m_pkAccumArray[ucIndex].ClearValues();
        if (m_ucArrayCount == 1)
            m_bReset = true;
        else if (m_ucArrayCount == 2)
        {
            if (!m_kAccumulatedTransformValue.IsTransformInvalid() &&
                !m_pkAccumArray[ucSingleIdx].m_kAccumTransform.IsTransformInvalid())
            {
                m_kAccumulatedTransformValue = m_kAccumulatedTransformValue.HierApply(
                    m_pkAccumArray[ucSingleIdx].m_kAccumTransform);
            }
            m_pkAccumArray[ucSingleIdx].ClearValues();
        }
    }
    return ucIndex;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_AddInterpInfo

// @f4 0x141c27ff0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:68
namespace ns_NiBlendAccumTransformInterpolator_RemoveInterpInfo {
extern const float real_ff7fffff;



struct NiQuatTransform {
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;

    bool IsValid() const
    {
        return real_ff7fffff != scale || real_ff7fffff != rotation.x || real_ff7fffff != translation.x;
    }

    NiQuatTransform& operator=(const NiQuatTransform& source)
    {
        translation = source.translation;
        rotation = source.rotation;
        scale = source.scale;
        return *this;
    }

    NiQuatTransform& NiQuatTransform_HierApply(NiQuatTransform& result, const NiQuatTransform& other) const;
};

struct AccumArrayItem {
    float m_fLastTime;
    NiQuatTransform m_kLastValue;
    unsigned char accumulationState[0x5c];

    void NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues();
};

struct Interpolator;

struct InterpArrayItem {
    Interpolator* m_spInterpolator;
    unsigned char blendState[0x18];
};

struct NiBlendAccumTransformInterpolator {
    unsigned char interpolatorState[0x1a];
    uint8_t activeCount;
    uint8_t singleIndex;
    InterpArrayItem* slots;
    unsigned char blendState[0x20];
    NiQuatTransform accumulated;
    AccumArrayItem* blends;
    bool resetAccumulation;

    void NiBlendInterpolator_RemoveInterpInfo(uint8_t index);
    void RemoveInterpInfo(uint8_t index);
};

void NiBlendAccumTransformInterpolator::RemoveInterpInfo(uint8_t ucIndex)
{
    if (activeCount == 1)
    {
        const uint8_t activeIndex = singleIndex;
        if (ucIndex == activeIndex && accumulated.IsValid())
        {
            const NiQuatTransform& transform = blends[activeIndex].m_kLastValue;
            if (transform.IsValid())
            {
                NiQuatTransform combined;
                accumulated = accumulated.NiQuatTransform_HierApply(combined, transform);
            }
        }
    }

    const bool occupied = slots[ucIndex].m_spInterpolator != 0;
    NiBlendInterpolator_RemoveInterpInfo(ucIndex);
    if (activeCount == 1 && occupied)
    {
        resetAccumulation = true;
        blends[singleIndex].NiBlendAccumTransformInterpolator_AccumArrayItem_ClearValues();
    }
}
}   // namespace ns_NiBlendAccumTransformInterpolator_RemoveInterpInfo

// @f4 0x141c28120  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:132
namespace ns_NiBlendAccumTransformInterpolator_StoreSingleValue {
class NiObjectNET;
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE, NiBlendInterpolator_INVALID_TIME;
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  NiQuatTransform() {
    translation = NiQuatTransform_INVALID_TRANSLATE;
    rotation = NiQuatTransform_INVALID_ROTATE;
    scale = NiQuatTransform_INVALID_SCALE;
  }
  bool invalid() const {
    return scale == -FLT_MAX && rotation.x == -FLT_MAX &&
           translation.x == -FLT_MAX;
  }
  void HierInvert(NiQuatTransform &) const;
  NiQuatTransform HierApply(const NiQuatTransform &) const;
};
struct AccumArrayItem {
  float m_fLastTime;
  NiQuatTransform current, previous;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char flags, capacity, activeCount, singleIndex;
  void *items;
  float blendParameters[3];
  float singleTime;
  float blendWeights[4];
  NiQuatTransform accumulated;
  AccumArrayItem *entries;
  bool reset;
  void CalculateSingleValue(float, void *);
  bool StoreSingleValue(float, NiObjectNET*, NiQuatTransform &);
};
bool NiBlendAccumTransformInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget,
                                                      NiQuatTransform &kValue) {
  if (flags & 1)
    fTime = singleTime;
  if (fTime == NiBlendInterpolator_INVALID_TIME)
    return false;
  CalculateSingleValue(fTime, pkInterpTarget);
  if (reset || accumulated.invalid()) {
    NiQuatTransform kLastInv;
    entries[singleIndex].current.HierInvert(kLastInv);
    if (accumulated.invalid())
      accumulated = kLastInv;
    else
      accumulated = accumulated.HierApply(kLastInv);
    reset = false;
  }
  if (accumulated.invalid())
    return false;
  kValue = accumulated.HierApply(entries[singleIndex].current);
  return true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_StoreSingleValue

// @f4 0x141c28360  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:173
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NiBlendAccumTransformInterpolator_BlendValues {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// Both zero initialization and weighting call the four-float constructor out of line.
class NiQuaternion;
extern void NiQuaternion_ctor(NiQuaternion *self, float w, float x, float y, float z);

class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion(float fW, float fX, float fY, float fZ) { NiQuaternion_ctor(this, fW, fX, fY, fZ); }
  NiQuaternion(const NiQuaternion &q) : m_fW(q.m_fW), m_fX(q.m_fX), m_fY(q.m_fY), m_fZ(q.m_fZ) {}
  NiQuaternion operator-() const;
  NiQuaternion operator*(float fScalar) const {
    return NiQuaternion(m_fW * fScalar, m_fX * fScalar, m_fY * fScalar, m_fZ * fScalar);
  }
  float Dot(const NiQuaternion &q) const {
    return m_fX * q.m_fX + m_fW * q.m_fW + m_fY * q.m_fY + m_fZ * q.m_fZ;
  }
  void operator+=(const NiQuaternion &q) {
    m_fW += q.m_fW;
    m_fX += q.m_fX;
    m_fY += q.m_fY;
    m_fZ += q.m_fZ;
  }
};

extern const NiQuaternion NiQuaternion_IDENTITY;   // NiQuaternion::IDENTITY
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;       // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;   // NiQuatTransform::INVALID_ROTATE
extern const float NiQuatTransform_INVALID_SCALE;          // NiQuatTransform::INVALID_SCALE
extern const NiPoint3 NiPoint3_ZERO;       // NiPoint3::ZERO

class NiQuatTransform {
public:
  NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(NiQuatTransform_INVALID_SCALE) {}
  NiQuatTransform operator*(const NiQuatTransform &kTransform) const;
  bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
  bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
  bool IsScaleValid() const { return m_fScale != -FLT_MAX; }
  bool IsTransformInvalid() const { return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid(); }

  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
};

// The selected transform starts at byte 4 or 36 of each 128-byte record.
class AccumArrayItem {
public:
  float m_fLastTime;
  NiQuatTransform m_kLastValue;
  NiQuatTransform m_kDeltaValue;
  char remainingState[0x80 - 0x44];
};


class NiBlendInterpolator : public NiInterpolator {
public:
  struct InterpArrayItem {
    NiPointer<NiInterpolator> m_spInterpolator;
    float m_fWeight;
    float m_fNormalizedWeight;
    char m_cPriority;
    float m_fEaseSpinner;
    float m_fUpdateTime;
  };
  unsigned char m_uFlags;
  unsigned char m_ucArraySize;
  unsigned char m_ucInterpCount;
  unsigned char m_ucSingleIdx;
  char m_cHighPriority;
  char m_cNextHighPriority;
  InterpArrayItem *m_pkInterpArray;
  NiInterpolator *m_pkSingleInterpolator;
  float m_fWeightThreshold;
  float m_fSingleTime;
  float m_fHighSumOfWeights;
  float m_fNextHighSumOfWeights;
  float m_fHighEaseSpinner;
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
protected:
  bool BlendValues(float, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);

  NiQuatTransform m_kAccumulatedTransformValue;
  AccumArrayItem *m_pkAccumArray;
  bool m_bReset;
};

// src: PC_PDB_2019 0x141c28360
bool NiBlendAccumTransformInterpolator::BlendValues(float, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
  float fTotalTransWeight = 1.0f;
  float fTotalScaleWeight = 1.0f;
  NiPoint3 kFinalTranslate = NiPoint3_ZERO;
  NiQuaternion kFinalRotate(0.0f, 0.0f, 0.0f, 0.0f);
  float fFinalScale = 0.0f;
  bool bTransChanged = false;
  bool bRotChanged = false;
  bool bScaleChanged = false;
  NiQuatTransform &kAccum = m_kAccumulatedTransformValue;
  bool bReset = kAccum.IsTransformInvalid();
  if (bReset) {
    kAccum.m_kTranslate = NiPoint3_ZERO;
    kAccum.m_kRotate = NiQuaternion_IDENTITY;
    m_kAccumulatedTransformValue.m_fScale = 1.0f;
  }
  bool bFirstRotation = true;
  for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
    InterpArrayItem &kItem = m_pkInterpArray[uc];
    AccumArrayItem &kAccumItem = m_pkAccumArray[uc];
    if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight > 1e-5f) {
      NiQuatTransform kTransform;
      if (bReset)
        kTransform = kAccumItem.m_kLastValue;
      else
        kTransform = kAccumItem.m_kDeltaValue;
      if (kTransform.IsTranslateValid()) {
        kFinalTranslate += kTransform.m_kTranslate * kItem.m_fNormalizedWeight;
        bTransChanged = true;
      } else {
        fTotalTransWeight -= kItem.m_fNormalizedWeight;
      }
      if (kTransform.IsRotateValid()) {
        NiQuaternion kRotValue = kTransform.m_kRotate;
        if (!bFirstRotation) {
          float fCos = kRotValue.Dot(kFinalRotate);
          if (fCos < 0.0f)
            kRotValue = -kRotValue;
        } else {
          bFirstRotation = false;
        }
        kFinalRotate += kRotValue * kItem.m_fNormalizedWeight;
        bRotChanged = true;
      }
      if (kTransform.IsScaleValid()) {
        kTransform.m_fScale *= kItem.m_fNormalizedWeight;
        fFinalScale += kTransform.m_fScale;
        bScaleChanged = true;
      } else {
        fTotalScaleWeight -= kItem.m_fNormalizedWeight;
      }
    }
  }
  if (bTransChanged || bRotChanged || bScaleChanged) {
    NiQuatTransform kFinalTransform;
    if (bTransChanged) {
      float fRecip = 1.0f / fTotalTransWeight;
      kFinalTranslate *= fRecip;
      kFinalTransform.m_kTranslate = kFinalTranslate;
    }
    if (bRotChanged) {
      float fRecip = 1.0f / sqrtf(kFinalRotate.m_fX * kFinalRotate.m_fX + kFinalRotate.m_fW * kFinalRotate.m_fW +
                                  kFinalRotate.m_fY * kFinalRotate.m_fY + kFinalRotate.m_fZ * kFinalRotate.m_fZ);
      kFinalRotate.m_fW *= fRecip;
      kFinalRotate.m_fX *= fRecip;
      kFinalRotate.m_fY *= fRecip;
      kFinalRotate.m_fZ *= fRecip;
      kFinalTransform.m_kRotate = kFinalRotate;
    }
    if (bScaleChanged && fTotalScaleWeight > 1e-5f)
      kFinalTransform.m_fScale = fFinalScale / fTotalScaleWeight;
    m_kAccumulatedTransformValue = m_kAccumulatedTransformValue * kFinalTransform;
    if (!m_kAccumulatedTransformValue.IsTransformInvalid()) {
      kValue = m_kAccumulatedTransformValue;
      return true;
    }
  }
  return false;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_BlendValues
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141c28b00  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:395
namespace ns_NiBlendAccumTransformInterpolator_CalculateSingleValue {
class NiObjectNET;
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  NiQuatTransform() {
    translation = NiQuatTransform_INVALID_TRANSLATE;
    rotation = NiQuatTransform_INVALID_ROTATE;
    scale = NiQuatTransform_INVALID_SCALE;
  }
  bool invalid() const {
    return scale == -FLT_MAX && rotation.x == -FLT_MAX &&
           translation.x == -FLT_MAX;
  }
  void HierInvert(NiQuatTransform &) const;
  NiQuatTransform HierApply(const NiQuatTransform &) const;
};
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[40];
  bool (*update)(NiInterpolator *, float, void *, NiQuatTransform &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  void GetActiveTimeRange(float &begin, float &end, bool recursive);
  bool Update(float time, void *target, NiQuatTransform &result) {
    return methods->update(this, time, target, result);
  }
};
struct InterpArrayItem {
  NiInterpolator *interpolator;
  float weight, normalizedWeight;
  int priority;
  float easeSpinner, updateTime;
};
struct AccumArrayItem {
  float m_fLastTime;
  NiQuatTransform current, previous;
  float cachedMotion[15];
};
struct NiBlendAccumTransformInterpolator {
  unsigned char interpolatorState[0x18];
  unsigned char flags, capacity, activeCount, singleIndex;
  InterpArrayItem *items;
  float blendParameters[3];
  float singleTime;
  float blendWeights[4];
  NiQuatTransform accumulated;
  AccumArrayItem *entries;
  bool reset;
  void CalculateSingleValue(float, NiObjectNET*);
};

void NiBlendAccumTransformInterpolator::CalculateSingleValue(float time, NiObjectNET* pkInterpTarget) {
  NiInterpolator *child = items[singleIndex].interpolator;
  AccumArrayItem &entry = entries[singleIndex];
  if (entry.m_fLastTime != time) {
    if (time < entry.m_fLastTime) {
      if (entry.previous.invalid()) {
        float begin, fEndTime;
        child->GetActiveTimeRange(begin, fEndTime, true);
        NiQuatTransform kBeginTransform;
        child->Update(begin, pkInterpTarget, kBeginTransform);
        NiQuatTransform kEndTransform;
        child->Update(fEndTime, pkInterpTarget, kEndTransform);
        NiQuatTransform kInvBegin;
        kBeginTransform.HierInvert(kInvBegin);
        entry.previous = kEndTransform.HierApply(kInvBegin);
      }
      if (!accumulated.invalid())
        accumulated = accumulated.HierApply(entry.previous);
    }
    child->Update(time, pkInterpTarget, entry.current);
  }
  entry.m_fLastTime = time;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_CalculateSingleValue

// @f4 0x141c28df0  gamebryo/corelibs/nianimation/NiBlendAccumTransformInterpolator.cpp:466
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBlendAccumTransformInterpolator_CalculateValue {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS



class NiQuaternion
{
public:
    NiQuaternion() {}
    static NiQuaternion UnitInverse(const NiQuaternion& rotation);
    NiQuaternion& operator*=(const NiQuaternion& rotation);
    void ToRotation(NiMatrix3& matrix) const;
    float components[4];
};

// Copy the four quaternion components without changing their bit patterns.
static inline void CopyRotation(NiQuaternion& dst, const NiQuaternion& rhs)
{
    memcpy(&dst.components[0], &rhs.components[0], sizeof(float));
    memcpy(&dst.components[1], &rhs.components[1], sizeof(float));
    float y;
    float z;
    memcpy(&y, &rhs.components[2], sizeof(y));
    memcpy(&z, &rhs.components[3], sizeof(z));
    memcpy(&dst.components[3], &z, sizeof(z));
    memcpy(&dst.components[2], &y, sizeof(y));
}


extern "C" const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern "C" const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern "C" const float NiQuatTransform_INVALID_SCALE;

class NiQuatTransform
{
public:
    NiQuatTransform() : translation(NiQuatTransform_INVALID_TRANSLATE), rotation(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}
    bool IsInvalid(float invalid) const
    {
        return invalid == scale && invalid == rotation.components[1] && invalid == translation.x;
    }
    const NiPoint3& GetTranslate() const { return translation; }
    void SetTranslate(const NiPoint3& value) { translation = value; }
    void Invert(NiQuatTransform& out) const;
    NiQuatTransform operator*(const NiQuatTransform& rhs) const;
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
};


struct AccumArrayItem
{
    float lastTime;
    NiQuatTransform previous;
    NiQuatTransform delta;
    unsigned char remainingFields[0x0c];
    NiMatrix3 referenceFrame;
};

static_assert(sizeof(NiQuatTransform) == 0x20, "transform size");
static_assert(offsetof(AccumArrayItem, previous) == 0x04, "previous transform");
static_assert(offsetof(AccumArrayItem, delta) == 0x24, "delta transform");
static_assert(offsetof(AccumArrayItem, referenceFrame) == 0x50, "reference frame");
static_assert(sizeof(AccumArrayItem) == 0x80, "accumulation stride");

extern "C" const NiPoint3 NiPoint3_ZERO;
extern "C" const NiQuaternion NiQuaternion_IDENTITY;

extern "C" const float real_ff7fffff;

static __forceinline void Sample(NiInterpolator* source, float time, NiObjectNET* target, NiQuatTransform& value)
{
    // NiInterpolator's transform Update overload occupies vtable slot 0x140.
    typedef bool (*Update)(NiInterpolator*, float, NiObjectNET*, NiQuatTransform&);
    (*reinterpret_cast<Update const* const*>(source))[0x140 / 8](source, time, target, value);
}

static __forceinline void SetFrame(const NiQuatTransform& accumulated, const NiQuatTransform& sampled, NiMatrix3& out, float invalid)
{
    NiQuaternion chosen = NiQuaternion_IDENTITY;
    if (invalid != accumulated.rotation.components[1])
        chosen = accumulated.rotation;
    NiQuaternion inverse = NiQuaternion_IDENTITY;
    if (sampled.rotation.components[1] != invalid)
        CopyRotation(inverse, NiQuaternion::UnitInverse(sampled.rotation));
    {
        NiQuaternion product(chosen);
        CopyRotation(inverse, product *= inverse);
    }
    inverse.ToRotation(out);
}



class NiBlendInterpolator : public NiInterpolator
{
protected:
    struct InterpArrayItem
    {
        NiPointer<NiInterpolator> interpolator;
        float weight;
        float normalizedWeight;
        char priority;
        float easeSpinner;
        float updateTime;
    };
    static_assert(sizeof(InterpArrayItem) == 0x20, "interpolator stride");

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};
static_assert(sizeof(NiBlendInterpolator) == 0x48, "blend base layout");

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator
{
protected:
    void CalculateValue(unsigned char index, float time, NiObjectNET* target);
    NiQuatTransform accumulated;
    AccumArrayItem* items;
    bool reset;
};
static_assert(sizeof(NiBlendAccumTransformInterpolator) == 120, "blend layout");

// src: PC_PDB_2019 0x141c28df0
void NiBlendAccumTransformInterpolator::CalculateValue(unsigned char index, float time, NiObjectNET* pkInterpTarget)
{
    NiInterpolator* const source = m_pkInterpArray[index].interpolator;
    AccumArrayItem& item = items[index];
    if (source && time != item.lastTime)
    {
        const float invalid = real_ff7fffff;
        if (reset || item.previous.IsInvalid(invalid))
        {
            Sample(source, time, pkInterpTarget, item.previous);
            NiQuaternion chosen = NiQuaternion_IDENTITY;
            if (invalid != accumulated.rotation.components[1])
                chosen = accumulated.rotation;
            NiQuaternion kInvLast = NiQuaternion_IDENTITY;
            if (item.previous.rotation.components[1] != invalid)
                CopyRotation(kInvLast, NiQuaternion::UnitInverse(item.previous.rotation));
            {
                NiQuaternion product(chosen);
                CopyRotation(kInvLast, product *= kInvLast);
            }
            kInvLast.ToRotation(item.referenceFrame);
        }

        if (!(time >= item.lastTime) && !reset)
        {
            float beginTime, endTime;
            source->GetActiveTimeRange(beginTime, endTime, true);
            NiQuatTransform endPose;
            Sample(source, endTime, pkInterpTarget, endPose);
            NiQuatTransform kBeginTransform;
            Sample(source, beginTime, pkInterpTarget, kBeginTransform);
            NiQuatTransform kNowTransform;
            Sample(source, time, pkInterpTarget, kNowTransform);
            NiQuatTransform kInvLast;
            item.previous.Invert(kInvLast);
            item.delta = kInvLast * endPose;
            if (item.delta.GetTranslate().x != invalid)
                item.delta.SetTranslate(item.referenceFrame * item.delta.GetTranslate());
            SetFrame(accumulated, kBeginTransform, item.referenceFrame, invalid);
            kBeginTransform.Invert(kInvLast);
            item.previous = kInvLast * kNowTransform;
            {
                const NiPoint3& point = item.previous.GetTranslate();
                if (point.x != invalid)
                    item.previous.SetTranslate(item.referenceFrame * point);
            }
            item.delta = item.delta * item.previous;
            item.previous = kNowTransform;
        }
        else
        {
            NiQuatTransform kNowTransform;
            Sample(source, time, pkInterpTarget, kNowTransform);
            NiQuatTransform kInvLast;
            item.previous.Invert(kInvLast);
            item.delta = kInvLast * kNowTransform;
            if (item.delta.GetTranslate().x != invalid)
                item.delta.SetTranslate(item.referenceFrame * item.delta.GetTranslate());
            item.previous = kNowTransform;
        }
        reset = false;
    }
    else
    {
        NiQuatTransform& pose = item.delta;
        pose.translation = NiPoint3_ZERO;
        for (unsigned int i = 0; i < 4; ++i)
            memcpy(&pose.rotation.components[i], &NiQuaternion_IDENTITY.components[i], sizeof(float));
        pose.scale = 1.0f;
    }
    item.lastTime = time;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_CalculateValue
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af0f80  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendAccumTransformInterpolator = result;
}

// @f4 0x142af0fa0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBlendAccumTransformInterpolator;

void init_ISQRT_FACTOR_NiBlendAccumTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBlendAccumTransformInterpolator = result;
}
