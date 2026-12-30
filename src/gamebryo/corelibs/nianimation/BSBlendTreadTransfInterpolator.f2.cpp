// Functions of gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <cmath>
#include "NiObjectNET.h"
#include "shared/NiQuaternion.h"

// @f4 0x141c2b8c0  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:147
namespace ns_BSBlendTreadTransfInterpolator_StoreSingleValue {
extern const float NiBlendInterpolator_INVALID_TIME;
extern const float real_ff7fffff;
class NiQuatTransform {
public:
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
    void MakeInvalid() { m_kTranslate.x = -FLT_MAX; m_kRotate.x = -FLT_MAX; m_fScale = -FLT_MAX; }
};
class TreadInterpolator {
public:
    typedef bool (*UpdateFn)(TreadInterpolator*, float, NiObjectNET*, NiQuatTransform&);
    UpdateFn* vtable;
    float GetLerpDelta() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x28); }
};
class BSBlendTreadTransfInterpolator {
    TreadInterpolator* SingleInterpolator() const {
        return *reinterpret_cast<TreadInterpolator* const*>(reinterpret_cast<const char*>(this) + 0x28);
    }
protected:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// src: PC_PDB_2019 0x141c2b8c0
bool BSBlendTreadTransfInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue) {
    const char* base = reinterpret_cast<const char*>(this);
    if (base[0x18] & 1) fTime = *reinterpret_cast<const float*>(base + 0x34);
    if (fTime == NiBlendInterpolator_INVALID_TIME) {
        kValue.MakeInvalid();
        return false;
    }
    TreadInterpolator* single = SingleInterpolator();
    if (single->vtable[40](single, fTime, pkInterpTarget, kValue)) {
        float& fCurrLerp = *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x48);
        fCurrLerp += SingleInterpolator()->GetLerpDelta();
        if (fCurrLerp > 1.0f) fCurrLerp -= 1.0f;
        else if (fCurrLerp < 0.0f) fCurrLerp += 1.0f;
        if (real_ff7fffff != kValue.m_kRotate.x) {
            NiQuaternion q = kValue.m_kRotate;
            float inv = 1.0f / sqrtf(q.w*q.w + q.x*q.x + q.y*q.y + q.z*q.z);
            q.w *= inv; q.x *= inv; q.y *= inv; q.z *= inv;
            kValue.m_kRotate = q;
        }
        return true;
    }
    kValue.MakeInvalid();
    return false;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_StoreSingleValue

// @f4 0x141c2ba20  gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator.cpp:190
#pragma push_macro("VF")
namespace ns_BSBlendTreadTransfInterpolator_BlendValues {


class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion(const NiQuaternion &q) : m_fW(q.m_fW), m_fX(q.m_fX), m_fY(q.m_fY), m_fZ(q.m_fZ) {}
};

extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;     // NiQuatTransform::INVALID_TRANSLATE
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE; // NiQuatTransform::INVALID_ROTATE
extern const float NiBlendInterpolator_INVALID_TIME;        // NiInterpolator::INVALID_TIME
extern const float NiQuatTransform_INVALID_SCALE;        // NiQuatTransform::INVALID_SCALE

class NiQuatTransform {
public:
  NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(NiQuatTransform_INVALID_SCALE) {}
  void MakeTranslateInvalid() { m_kTranslate.x = -FLT_MAX; }
  void MakeRotateInvalid() { m_kRotate.m_fX = -FLT_MAX; }
  void MakeScaleInvalid() { m_fScale = -FLT_MAX; }
  void MakeInvalid() {
    MakeTranslateInvalid();
    MakeRotateInvalid();
    MakeScaleInvalid();
  }

  NiPoint3 m_kTranslate;
  NiQuaternion m_kRotate;
  float m_fScale;
};

#define VF(n) virtual void Method##n();

class NiInterpolator {
public:
  virtual ~NiInterpolator();
  VF(1) VF(2) VF(3) VF(4) VF(5) VF(6) VF(7) VF(8) VF(9) VF(10) VF(11) VF(12) VF(13) VF(14) VF(15) VF(16)
  VF(17) VF(18) VF(19) VF(20) VF(21) VF(22) VF(23) VF(24) VF(25) VF(26) VF(27) VF(28) VF(29) VF(30) VF(31)
  VF(32) VF(33) VF(34) VF(35) VF(36) VF(37) VF(38) VF(39)
  virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
  unsigned int m_uiRefCount;
  unsigned int pad0c;
  float m_fLastTime;
  unsigned int pad14;
};

class BSTreadTransfInterpolator : public NiInterpolator {
public:
  char pad18[0x28 - 0x18];
  float fCurrLerp;
};

class NiBlendInterpolator : public NiInterpolator {
public:
  struct InterpArrayItem {
    NiInterpolator *m_spInterpolator;
    float m_fWeight;
    float m_fNormalizedWeight;
    char m_cPriority;
    float m_fEaseSpinner;
    float m_fUpdateTime;
  };
  bool GetManagerControlled() const { return (m_uFlags & 1) != 0; }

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
  float pad44;
};

class BSBlendTreadTransfInterpolator : public NiBlendInterpolator {
protected:
  bool BlendValues(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);
  float fCurrLerp;
};

// src: PC_PDB_2019 0x141c2ba20
bool BSBlendTreadTransfInterpolator::BlendValues(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
  float fLerp = 0.0f;
  for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
    InterpArrayItem &kItem = m_pkInterpArray[uc];
    if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight > 0.0f) {
      float fUpdateTime = fTime;
      if (GetManagerControlled())
        fUpdateTime = kItem.m_fUpdateTime;
      if (fUpdateTime != NiBlendInterpolator_INVALID_TIME) {
        NiQuatTransform kTransform;
        if (kItem.m_spInterpolator->Update(fUpdateTime, pkInterpTarget, kTransform))
          fLerp += static_cast<BSTreadTransfInterpolator *>(kItem.m_spInterpolator)->fCurrLerp * kItem.m_fNormalizedWeight;
      }
    }
  }
  fCurrLerp += fLerp;
  if (fCurrLerp > 1.0f)
    fCurrLerp -= 1.0f;
  else if (fCurrLerp < 0.0f)
    fCurrLerp += 1.0f;
  kValue.MakeInvalid();
  return true;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_BlendValues
#pragma pop_macro("VF")

// @f4 0x142af1060  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSBlendTreadTransfInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_BSBlendTreadTransfInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSBlendTreadTransfInterpolator = result;
}

// @f4 0x142af1080  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSBlendTreadTransfInterpolator;

void init_ISQRT_FACTOR_BSBlendTreadTransfInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSBlendTreadTransfInterpolator = result;
}
