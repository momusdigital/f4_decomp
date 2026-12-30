// Functions of gamebryo/corelibs/nianimation/NiPosKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include <math.h>
#include "shared/NiAnimationKey.h"

// @f4 0x141c2e680  gamebryo/corelibs/nianimation/NiPosKey.cpp:135
namespace ns_NiPosKey_Equal {

class NiPosKey : public NiAnimationKey
{
protected:
    static bool Equal(const NiAnimationKey& key0, const NiAnimationKey& key1);

    NiPoint3 m_Pos;
};

// src: PC_PDB_2019 0x141c2e680
bool NiPosKey::Equal(const NiAnimationKey& key0, const NiAnimationKey& key1)
{
    if (!NiAnimationKey::Equal(key0, key1))
        return false;
    const NiPosKey& a = (const NiPosKey&)key0;
    const NiPosKey& b = (const NiPosKey&)key1;
    return a.m_Pos.x == b.m_Pos.x && a.m_Pos.y == b.m_Pos.y && a.m_Pos.z == b.m_Pos.z;
}
}   // namespace ns_NiPosKey_Equal

// @f4 0x141c2e6f0  gamebryo/corelibs/nianimation/NiPosKey.cpp:44
namespace ns_NiPosKey_GenInterp {
extern float real_ff7fffff;

class NiPoint3 {
public:
    float x;
    float y;
    float z;
    NiPoint3() {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

class NiAnimationKey {
public:
    enum KeyType : int;
    float m_fTime;
};

class NiPosKey : public NiAnimationKey {
public:
    NiPoint3 m_Pos;
    static NiPoint3 GenInterp(float fTime, NiPosKey* pkKeys,
        NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
};

typedef void (*NiPosKeyInterpFn)(float fTime, NiPosKey* pkKey0,
    NiPosKey* pkKey1, NiPoint3* pkResult);
extern "C" NiPosKeyInterpFn NiAnimationKey_ms_interps_6[];

// src: PC_PDB_2019 0x141c2e6f0
NiPoint3 NiPosKey::GenInterp(float fTime, NiPosKey* pkKeys,
    NiAnimationKey::KeyType eType, unsigned int uiNumKeys,
    unsigned int& uiLastIdx, unsigned char ucSize)
{
    if (uiNumKeys == 1 || fTime == real_ff7fffff)
        return pkKeys->m_Pos;

    unsigned int uiIdx = uiLastIdx;
    float fTime0 = ((NiPosKey*)((char*)pkKeys + ucSize * uiIdx))->m_fTime;
    if (fTime < fTime0)
    {
        uiIdx = 0;
        fTime0 = pkKeys->m_fTime;
    }

    unsigned int uiNext = uiIdx + 1;
    float fTime1 = 0.0f;
    while (uiNext < uiNumKeys)
    {
        fTime1 = ((NiPosKey*)((char*)pkKeys + ucSize * uiNext))->m_fTime;
        if (fTime <= fTime1)
            break;
        fTime0 = fTime1;
        ++uiNext;
        ++uiIdx;
    }
    if (uiNext >= uiNumKeys)
        uiNext = uiNumKeys - 1;

    NiPosKeyInterpFn interpolate = NiAnimationKey_ms_interps_6[eType];
    float fRatio = 1.0f;
    if (fTime1 != fTime0)
        fRatio = (fTime - fTime0) / (fTime1 - fTime0);

    NiPoint3 kResult;
    interpolate(fRatio,
        (NiPosKey*)((char*)pkKeys + ucSize * uiIdx),
        (NiPosKey*)((char*)pkKeys + ucSize * uiNext), &kResult);
    uiLastIdx = uiIdx;
    return NiPoint3(kResult.x, kResult.y, kResult.z);
}
}   // namespace ns_NiPosKey_GenInterp

// @f4 0x141c2e8f0  gamebryo/corelibs/nianimation/NiPosKey.cpp:148
namespace ns_NiPosKey_CoordinateFrame {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float xValue, float yValue, float zValue)
      : x(xValue), y(yValue), z(zValue) {}
  NiPoint3 &operator=(const NiPoint3 &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    return *this;
  }
  NiPoint3 operator*(float scalar) const {
    return NiPoint3(x * scalar, y * scalar, z * scalar);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  float length() const { return sqrtf(dot(*this)); }
  float Unitize();
};

inline NiPoint3 operator*(float s, const NiPoint3 &p) {
  return NiPoint3(s * p.x, s * p.y, s * p.z);
}
struct NiPosKey;
typedef void (*KeyDerivative)(float, const NiPosKey *, const NiPosKey *,
                              NiPoint3 &);
extern KeyDerivative NiAnimationKey_ms_interpd1s_6[], NiAnimationKey_ms_interpd2s_6[];

// src: the path interpolator and path controller evaluate the position key's
// coordinate frame
void NiPosKey_CoordinateFrame(float fTime, NiPosKey* pKey0, NiPosKey* pKey1,
                   int eType, NiPoint3 &tangent, NiPoint3 &normal,
                   NiPoint3 &binormal, float &curvature) {
  NiPoint3 d1, d2;
  KeyDerivative firstDerivative = NiAnimationKey_ms_interpd1s_6[eType];
  KeyDerivative secondDerivative = NiAnimationKey_ms_interpd2s_6[eType];
  firstDerivative(fTime, pKey0, pKey1, d1);
  secondDerivative(fTime, pKey0, pKey1, d2);
  float speedSquared = d1.dot(d1);
  float inverseSpeed = 1.0f / sqrtf(speedSquared);
  tangent = d1 * inverseSpeed;
  curvature =
      d1.cross(d2).length() * inverseSpeed * inverseSpeed;
  if (fabsf(curvature) > 1e-6f) {
    normal =
        speedSquared * d2 - d1.dot(d2) * d1;
  } else {
    curvature = 0.0f;
    if (fabsf(tangent.x) > 1e-6f || fabsf(tangent.y) > 1e-6f) {
      normal.x = tangent.y;
      normal.y = -tangent.x;
      normal.z = 0.0f;
    } else {
      normal.z = tangent.y;
      normal.y = -tangent.z;
      normal.x = 0.0f;
    }
  }
  normal.Unitize();
  binormal = tangent.cross(normal);
}
}   // namespace ns_NiPosKey_CoordinateFrame
