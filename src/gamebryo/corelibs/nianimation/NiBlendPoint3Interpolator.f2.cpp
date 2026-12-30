// Functions of gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObjectNET.h"
#include "types/NiInterpolator.h"

// @f4 0x141c32440  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:160
namespace ns_NiBlendPoint3Interpolator_LoadBinary {
// src: modding community (NiPoint3 with its inline equality)
struct NiPoint3 {
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }
};

extern NiPoint3 NiInterpolator_INVALID_POINT3;  // NiPoint3 INVALID_POINT3 (modding-community name)

// src: RTTI (.?AVNiBlendPoint3Interpolator@@); fields from this function, names from the modding community (Gamebryo)
struct NiBlendPoint3Interpolator {
    uint8_t unk00[0x48];
    NiPoint3 point3Value;  // 48
    bool validValue;               // 54
};

class NiStream;
void NiBlendInterpolator_LoadBinary(NiBlendPoint3Interpolator* interpolator, NiStream& stream);  // NiBlendInterpolator::LoadBinary
void NiPoint3_LoadBinary(NiPoint3* point, NiStream& stream);                     // NiPoint3::LoadBinary

// src: modding community (NiObject::LoadBinary, slot 27, overridden by NiBlendPoint3Interpolator) and RTTI. Loads the
// base part and the stored value, which counts as valid unless it is the invalid point.
void LoadBinary(NiBlendPoint3Interpolator* interpolator, NiStream& kStream)
{
    NiBlendInterpolator_LoadBinary(interpolator, kStream);
    NiPoint3_LoadBinary(&interpolator->point3Value, kStream);
    if (!(interpolator->point3Value == NiInterpolator_INVALID_POINT3)) {
        interpolator->validValue = true;
    }
}
}   // namespace ns_NiBlendPoint3Interpolator_LoadBinary

// @f4 0x141c32510  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:188
namespace ns_NiBlendPoint3Interpolator_IsEqual {
// src: RTTI (.?AVNiBlendPoint3Interpolator@@); compared fields from this function
class NiBlendPoint3Interpolator {
public:
    virtual ~NiBlendPoint3Interpolator();

    uint32_t m_uiRefCount;
    uint32_t unkC;
    uint32_t m_fLastTime;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t m_fWeightThreshold;
    uint32_t m_fSingleTime;
    uint32_t m_fHighSumOfWeights;
    uint32_t m_fNextHighSumOfWeights;
    uint32_t m_fHighEaseSpinner;
    uint32_t unk44;
    float value48;  // 48
    float value4C;  // 4C
    float value50;  // 50
};

bool NiBlendInterpolator_IsEqual(NiBlendPoint3Interpolator* object, NiBlendPoint3Interpolator* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBlendPoint3Interpolator) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBlendPoint3Interpolator* object, NiBlendPoint3Interpolator* pkObject)
{
    if (!NiBlendInterpolator_IsEqual(object, pkObject)) {
        return false;
    }
    if (object->value48 != pkObject->value48 ||
        object->value4C != pkObject->value4C ||
        object->value50 != pkObject->value50) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBlendPoint3Interpolator_IsEqual

// @f4 0x141c327b0  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:49
// src: PC_PDB_2019 0x141c327b0
class NiPoint3
{
public:
    float x;
    float y;
    float z;
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
};



extern float NiBlendInterpolator_INVALID_TIME;
extern NiPoint3 NiInterpolator_INVALID_POINT3;

class NiBlendInterpolator
{
public:
    char pad00[0x18];
    unsigned char m_uFlags;
    char pad19[0x0f];
    NiInterpolator* m_pkSingleInterpolator;
    char pad30[0x04];
    float m_fSingleTime;
    char pad38[0x10];
};

class NiBlendPoint3Interpolator : public NiBlendInterpolator
{
protected:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);

    NiPoint3 m_kPoint3Value;
    bool m_bValidValue;
};

bool NiBlendPoint3Interpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    if (m_uFlags & 1)
        fTime = m_fSingleTime;
    if (fTime != NiBlendInterpolator_INVALID_TIME)
    {
        if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_kPoint3Value))
        {
            kValue = m_kPoint3Value;
            return true;
        }
        m_kPoint3Value = NiInterpolator_INVALID_POINT3;
        kValue = m_kPoint3Value;
    }
    return false;
}

// @f4 0x141c32860  gamebryo/corelibs/nianimation/NiBlendPoint3Interpolator.cpp:68
namespace ns_NiBlendPoint3Interpolator_BlendValues {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 p;
    p.x = x * scale;
    p.y = y * scale;
    p.z = z * scale;
    return p;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct NiInterpolator;
struct InterpolatorMethods {
  void *objectMethods[42];
  bool (*update)(NiInterpolator *, float, NiObjectNET *, NiPoint3 &);
};
struct NiInterpolator {
  InterpolatorMethods *methods;
  unsigned refCount;
  unsigned refObjectState;

  float lastTime;
};
struct InterpArrayItem {
  NiInterpolator *interpolator;
  float weight, normalizedWeight;
  int priority;
  float easeSpinner, updateTime;
};
extern const float NiBlendInterpolator_INVALID_TIME;
extern const NiPoint3 NiInterpolator_INVALID_POINT3;
struct NiBlendPoint3Interpolator {
  NiInterpolator interpolator;
  unsigned char flags, arraySize, activeCount, singleIndex;
  float weightThreshold;
  InterpArrayItem *items;
  NiInterpolator *singleInterpolator;
  unsigned priorityState;
  float singleTime, highSum, nextHighSum, highEase;
  unsigned blendState;
  NiPoint3 value;
  bool valid;
  bool updateTime(unsigned char i, float &t) const {
    const InterpArrayItem &entry = items[i];
    if (!entry.interpolator || 0.0f == entry.normalizedWeight)
      return false;
    if (flags & 1)
      t = items[i].updateTime;
    return t != NiBlendInterpolator_INVALID_TIME;
  }
  bool BlendValues(float time, NiObjectNET *target, NiPoint3 &result);
};
// src: RTTI identifies the point interpolator and its update dispatches here
// for multiple inputs.
bool NiBlendPoint3Interpolator::BlendValues(float fTime, NiObjectNET *pkInterpTarget,
                                            NiPoint3 &kValue) {
  valid = false;
  value = NiPoint3_ZERO;
  float totalWeight = 1.0f;
  for (unsigned char i = 0; i < arraySize; ++i) {
    NiInterpolator *child = items[i].interpolator;
    if (child && items[i].normalizedWeight > 0.0f) {
      NiPoint3 kvalue2;
      float sampleTime = fTime;
      if (!updateTime(i, sampleTime)) {
        totalWeight -= items[i].normalizedWeight;
        continue;
      }
      if (child->methods->update(child, sampleTime, pkInterpTarget, kvalue2)) {
        value += kvalue2 * items[i].normalizedWeight;
        valid = true;
      } else {
        totalWeight -= items[i].normalizedWeight;
      }
    }
  }
  if (!valid) {
    value = NiInterpolator_INVALID_POINT3;
    kValue = value;
    return false;
  }
  value *= 1.0f / totalWeight;
  kValue = value;
  return true;
}
}   // namespace ns_NiBlendPoint3Interpolator_BlendValues
