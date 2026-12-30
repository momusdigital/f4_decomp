// Functions of gamebryo/corelibs/nianimation/NiRotKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>
#include <cmath>
#include "shared/NiAnimationKey.h"

// @f4 0x141c2de10  gamebryo/corelibs/nianimation/NiRotKey.cpp:153

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    bool operator==(const NiQuaternion& q) const
    {
        return m_fW == q.m_fW &&
               m_fX == q.m_fX &&
               m_fY == q.m_fY &&
               m_fZ == q.m_fZ;
    }
};

class NiRotKey : public NiAnimationKey
{
public:
    NiQuaternion m_quat;

protected:
    // src: PC_PDB_2019 0x141c2de10
    static bool Equal(NiAnimationKey const& key0, NiAnimationKey const& key1);
};

bool NiRotKey::Equal(NiAnimationKey const& key0, NiAnimationKey const& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;

    const NiRotKey& rotKey0 = (const NiRotKey&)key0;
    const NiRotKey& rotKey1 = (const NiRotKey&)key1;

    return rotKey0.m_quat == rotKey1.m_quat;
}

// @f4 0x141c2de90  gamebryo/corelibs/nianimation/NiRotKey.cpp:165
struct KeyQuaternion {
  float w, x, y, z;

  KeyQuaternion NiQuaternion_operator_sub() const;
  KeyQuaternion &operator=(const KeyQuaternion &rhs) {
    w = rhs.w;
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
  float dot(const KeyQuaternion &rhs) const {
    return w * rhs.w + x * rhs.x + y * rhs.y + z * rhs.z;
  }
};

struct RotationKey {
  float time;
  KeyQuaternion rotation;
  RotationKey *at(unsigned i, unsigned char stride) {
    return reinterpret_cast<RotationKey *>(reinterpret_cast<char *>(this) +
                                           i * stride);
  }
};

void NiRotKey_FillDerivedVals(RotationKey *keys, unsigned count, unsigned char stride) {
  for (unsigned i = 0; i < count - 1; ++i) {
    RotationKey *current = keys->at(i, stride);
    RotationKey *next = keys->at(i + 1, stride);
    if (current->rotation.dot(next->rotation) < 0.0f) {
      KeyQuaternion &rotation = next->rotation;
      rotation = rotation.NiQuaternion_operator_sub();
    }
  }
  for (unsigned i = 0; i < count; ++i) {
    RotationKey *key = keys->at(i, stride);

    if (key->rotation.w < -1.0f)
      key->rotation.w = -1.0f;
    else if (key->rotation.w > 1.0f)
      key->rotation.w = 1.0f;
  }
}

// @f4 0x141c2e0c0  gamebryo/corelibs/nianimation/NiRotKey.cpp:40
namespace ns_NiRotKey_GenInterp {
struct NiQuaternion {
    float w, x, y, z;
    NiQuaternion() {}
};

struct NiRotKey {
    float m_fTime;
    NiQuaternion m_quat;

    const NiRotKey& at(unsigned index, unsigned char stride) const {
        return *reinterpret_cast<const NiRotKey*>(
            reinterpret_cast<const unsigned char*>(this) + index * stride);
    }
};

typedef void (*Interpolate)(float, const NiRotKey*, const NiRotKey*, NiQuaternion&);
enum { RotationContent = 2, KeyTypeCount = 6, EulerKey = 4 };
extern Interpolate NiAnimationKey_ms_interps[][KeyTypeCount];

NiQuaternion NiRotKey_GenInterp(float fTime, const NiRotKey* pkKeys, int eType, unsigned uiNumKeys,
                       unsigned& uiLastIdx, unsigned char ucSize) {
    if ((uiNumKeys == 1 || fTime == -FLT_MAX) && eType != EulerKey)
        return pkKeys->m_quat;

    if (eType == EulerKey) {
        NiQuaternion kQuat;
        NiAnimationKey_ms_interps[RotationContent][eType](fTime, pkKeys, 0, kQuat);
        return kQuat;
    }

    unsigned left = uiLastIdx;
    float leftTime = pkKeys->at(left, ucSize).m_fTime;
    if (fTime < leftTime) {
        left = 0;
        leftTime = pkKeys->m_fTime;
    }
    float rightTime = 0.0f;
    unsigned right;
    for (right = left + 1; right < uiNumKeys; ++right) {
        rightTime = pkKeys->at(right, ucSize).m_fTime;
        if (fTime <= rightTime)
            break;
        leftTime = rightTime;
        ++left;
    }
    if (right >= uiNumKeys)
        right = uiNumKeys - 1;
    Interpolate interpolate = NiAnimationKey_ms_interps[RotationContent][eType];
    float fraction = 1.0f;
    if (rightTime != leftTime)
        fraction = (fTime - leftTime) / (rightTime - leftTime);
    NiQuaternion kQuat;
    interpolate(fraction, &pkKeys->at(left, ucSize), &pkKeys->at(right, ucSize), kQuat);
    uiLastIdx = left;
    return kQuat;
}
}   // namespace ns_NiRotKey_GenInterp

// @f4 0x142af12d0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiRotKey;

void init_ISQRT_ADDITIVE_CONSTANT_NiRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiRotKey = result;
}

// @f4 0x142af12f0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiRotKey;

void init_ISQRT_FACTOR_NiRotKey()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiRotKey = result;
}
