// Functions of gamebryo/corelibs/nianimation/NiPathInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <cmath>
#include "shared/Vector3.h"
#include "NiPointer.h"
#include "shared/NiQuaternion.h"
#include "types/NiFloatData.h"
#include "types/NiKeyBasedInterpolator.h"

// @f4 0x141c216e0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:903
namespace ns_NiPathInterpolator_IsEqual {
// src: PC_PDB_2019 0x141c216e0
// NiPathInterpolator::IsEqual: after the key-based interpolator comparison, the
// path and percentage data objects, the cached partial-length table, the length
// and curve parameters and the state flags must all agree.



class NiPosData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    unsigned int m_uiUnk10;         // 0x10
};


template <class T>
class NiTFlags
{
public:
    unsigned short m_usFlags;       // 0x00

    bool GetBit(unsigned int uiBit) const
    {
        return ((m_usFlags >> uiBit) & 1) != 0;
    }
};



// NiKeyBasedInterpolator::IsEqual, the base-class comparison this one extends.
extern "C" bool NiKeyBasedInterpolator_IsEqual(NiKeyBasedInterpolator* pkInterpolator, NiObject* pkObject);

class NiPathInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    enum BankDir
    {
        BANK_NONE = 0,
        BANK_FIXED = 1,
        BANK_FIXED_UP = 2,
        BANK_FIXED_LEFT = 3
    };

    NiTFlags<unsigned short> m_uFlags;      // 0x18
    unsigned short m_usUnk1A;               // 0x1a
    unsigned int m_uiLastPathIdx;           // 0x1c
    unsigned int m_uiLastPctIdx;            // 0x20
    unsigned int m_uiUnk24;                 // 0x24
    NiPointer<NiPosData> m_spPathData;      // 0x28
    NiPointer<NiFloatData> m_spPctData;     // 0x30
    float* m_pfPartialLength;               // 0x38
    float m_fTotalLength;                   // 0x40
    float m_fMaxBankAngle;                  // 0x44
    float m_fSmoothing;                     // 0x48
    short m_sFollowAxis;                    // 0x4c
    unsigned short m_usUnk4E;               // 0x4e
    float m_fMaxCurvature;                  // 0x50
    BankDir m_eBankDir;                     // 0x54
    NiQuaternion m_kRotation;               // 0x58
    NiPoint3 m_kPosition;                   // 0x68
    float m_fLastTime;                      // 0x74
};

bool NiPathInterpolator::IsEqual(NiObject* pkObject)
{
    NiPathInterpolator* pkPath = (NiPathInterpolator*) pkObject;

    if (NiKeyBasedInterpolator_IsEqual(this, pkObject) &&
        (!m_spPathData || pkPath->m_spPathData) &&
        (m_spPathData || !pkPath->m_spPathData) &&
        (!m_spPathData || m_spPathData->IsEqual(pkPath->m_spPathData)) &&
        (!m_spPctData || pkPath->m_spPctData) &&
        (m_spPctData || !pkPath->m_spPctData) &&
        (!m_spPctData || m_spPctData->IsEqual(pkPath->m_spPctData)) &&
        (!m_pfPartialLength || pkPath->m_pfPartialLength) &&
        (m_pfPartialLength || !pkPath->m_pfPartialLength) &&
        (!m_pfPartialLength ||
            memcmp(m_pfPartialLength, pkPath->m_pfPartialLength,
                (m_spPathData ? m_spPathData->m_uiUnk10 : 0) * 4) == 0) &&
        (m_fTotalLength == pkPath->m_fTotalLength) &&
        (m_uFlags.GetBit(0) == pkPath->m_uFlags.GetBit(0)) &&
        (m_uFlags.GetBit(1) == pkPath->m_uFlags.GetBit(1)) &&
        (m_eBankDir == pkPath->m_eBankDir) &&
        (m_uFlags.GetBit(2) == pkPath->m_uFlags.GetBit(2)) &&
        (m_uFlags.GetBit(3) == pkPath->m_uFlags.GetBit(3)) &&
        (m_uFlags.GetBit(4) == pkPath->m_uFlags.GetBit(4)) &&
        (m_uFlags.GetBit(5) == pkPath->m_uFlags.GetBit(5)) &&
        (m_fMaxBankAngle == pkPath->m_fMaxBankAngle) &&
        (m_fSmoothing == pkPath->m_fSmoothing) &&
        (m_sFollowAxis == pkPath->m_sFollowAxis) &&
        (m_uFlags.GetBit(6) == pkPath->m_uFlags.GetBit(6)))
    {
        return true;
    }

    return false;
}
}   // namespace ns_NiPathInterpolator_IsEqual

// @f4 0x141c21ba0  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:276
namespace ns_NiPathInterpolator_Update_NiQuatTransform {
class NiObjectNET;
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  bool operator==(const NiPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
};
struct NiQuatTransform {
  NiPoint3 translation;
  NiQuaternion rotation;
  float scale;
  void invalidate() {
    translation.x = -FLT_MAX;
    rotation.x = -FLT_MAX;
    scale = -FLT_MAX;
  }
};
extern const NiPoint3 NiInterpolator_INVALID_POINT3;
struct NiFloatData {
  char object[0x10];
  unsigned m_uiNumKeys;
  const char *m_pkKeys;
  int m_eType;
  unsigned char m_ucKeySize;
};
typedef void (*PositionInterpolation)(float, const char *, const char *,
                                      NiPoint3 &);
extern PositionInterpolation NiAnimationKey_ms_interps_6[];
extern float NiFloatKey_GenInterp(float, const char *, int, unsigned, unsigned &,
                           unsigned char);
struct NiPathInterpolator {
  char objectState[0x10];
  float time;
  unsigned state;
  unsigned short flags;
  char pathSettings[6];
  unsigned lastIndex;
  NiFloatData *path, *percent;
  char curveSettings[0x20];
  NiQuaternion rotation;
  NiPoint3 position;
  float lastUpdate;
  unsigned char follow() const {
    return static_cast<unsigned char>(flags >> 5) & 1;
  }
  void GetLoc(float, unsigned &, unsigned &, float &);
  void CalcRefFrame(unsigned, unsigned, float, NiMatrix3 &);
  bool Update(float time, NiObjectNET* target, NiQuatTransform &out);
};
// src: NiPathInterpolator RTTI, transform update virtual.
bool NiPathInterpolator::Update(float sampleTime, NiObjectNET* pkInterpTarget,
                                NiQuatTransform &kValue) {
  if (sampleTime == time) {
    if (position == NiInterpolator_INVALID_POINT3) {
      kValue.invalidate();
      return false;
    }
    kValue.translation = position;
    if (follow())
      kValue.rotation = rotation;
    return true;
  }
  if (!percent)
    return false;
  const char *keys = percent->m_pkKeys;
  unsigned count = percent->m_uiNumKeys;
  int type = percent->m_eType;
  unsigned char stride = percent->m_ucKeySize;
  if (!keys || !path || !path->m_pkKeys)
    return false;
  float value = NiFloatKey_GenInterp(sampleTime, keys, type, count, lastIndex, stride);
  unsigned ui1, second;
  struct Sample {
    float fraction;
    NiPoint3 point;
  };
  Sample fNormTime;
  GetLoc(value, ui1, second, fNormTime.fraction);
  if (follow()) {
    NiMatrix3 kRefFrame;
    CalcRefFrame(ui1, second, fNormTime.fraction, kRefFrame);
    rotation.FromRotation(kRefFrame);
  }
  keys = 0;
  if (path) {
    type = path->m_eType;
    stride = path->m_ucKeySize;
    keys = path->m_pkKeys;
  } else {
    type = 0;
    stride = 0;
  }
  NiAnimationKey_ms_interps_6[type](fNormTime.fraction, keys + ui1 * stride,
                      keys + second * stride, fNormTime.point);
  position = fNormTime.point;
  kValue.translation = position;
  if (follow())
    kValue.rotation = rotation;
  lastUpdate = sampleTime;
  return true;
}
}   // namespace ns_NiPathInterpolator_Update_NiQuatTransform

// @f4 0x141c22f10  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:337
struct PathVector {
  float x, y, z;
};
struct NiPosData {
  void *objectState[2];
  unsigned m_uiNumKeys;
  unsigned char *m_pkKeys;
  int m_eType;
  unsigned char m_ucKeySize;
};
struct NiPathInterpolator {
  void *interpolatorState[5];
  NiPosData *m_spPathData;
  NiFloatData* m_spPctData;
  float *m_pfPartialLength;
  float m_fTotalLength;
    void GetPercentLoc(float fraction, unsigned &first, unsigned &second, float &position);
};
extern float NiPathInterpolator_PathLength(NiPathInterpolator *, unsigned, unsigned, float);
typedef void (*PathDerivative)(float, const void *, const void *, PathVector &);
extern PathDerivative NiAnimationKey_ms_interpd1s_6[];
void NiPathInterpolator::GetPercentLoc(float fraction, unsigned &first,
                   unsigned &second, float &position) {
  unsigned count = m_spPathData ? m_spPathData->m_uiNumKeys : 0;
  if (fraction == 0.0f) {
    first = 0;
    second = 1;
    position = 0.0f;
    return;
  }
  if (fraction < 0.0f)
    fraction = fmodf(fraction, 1.0f) + 1.0f;
  if (fraction == 1.0f) {
    first = count - 2;
    second = count - 1;
    position = 1.0f;
    return;
  }
  if (fraction > 1.0f)
    fraction = fmodf(fraction, 1.0f);
  float distance = fraction * m_fTotalLength;
  float localDistance = 0.0f, t = 0.0f;
  unsigned start = 0, end = 1;
  for (; start < count - 1; ++start, ++end) {
    if (distance <= m_pfPartialLength[end]) {
      localDistance = distance - m_pfPartialLength[start];
      t = localDistance / (m_pfPartialLength[end] - m_pfPartialLength[start]);
      break;
    }
  }
  for (int i = 0; i < 32; ++i) {
    float error = NiPathInterpolator_PathLength(this, start, end, t) - localDistance;
    if (fabsf(error) <= 0.0001f)
      break;
    unsigned char *keys = 0;
    int type;
    unsigned char stride;
    if (m_spPathData) {
      type = m_spPathData->m_eType;
      stride = m_spPathData->m_ucKeySize;
      keys = m_spPathData->m_pkKeys;
    } else {
      type = 0;
      stride = 0;
    }
    PathVector derivative;
    NiAnimationKey_ms_interpd1s_6[type](t, keys + start * stride, keys + end * stride,
                        derivative);
    t -= error /
         sqrtf(derivative.x * derivative.x + derivative.y * derivative.y +
               derivative.z * derivative.z);
  }
  first = start;
  second = end;
  position = t;
}

// @f4 0x141c23160  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:407
namespace ns_NiPathInterpolator_GetLoc {
// src: PC_PDB_2019 0x141c23160 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (members, GetTime, GetKeyAt and the key types with their literal values)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP = 0,
        LINKEY = 1,
        BEZKEY = 2,
        TCBKEY = 3,
        EULERKEY = 4,
        STEPKEY = 5,
        NUMKEYTYPES = 6
    };

    float GetTime() const { return m_fTime; }

    // the key uiIndex keys of ucKeySize bytes after this one
    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

protected:
    float m_fTime;
};

// src: PDB 1.10.155 (base)
class NiPosKey : public NiAnimationKey
{
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiPosData
{
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    uint8_t unknown000[0x10];
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};


// src: PDB 1.10.155 (member, GetBit)
template <class T, class Owner>
class NiTFlags
{
public:
    bool GetBit(T uMask) const { return (Flags & uMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, GetConstVelocity, GetPathKeys, GetPercentLoc, GetLoc and their parameters)
class NiPathInterpolator
{
public:
    // 0x0010: the flag for a path walked at constant speed
    bool GetConstVelocity() const { return m_uFlags.GetBit(0x0010); }

    NiPosKey* GetPathKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        NiPosKey* keys = 0;
        if (m_spPathData)
        {
            keys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        }
        else
        {
            uiNumKeys = 0;
            eType = NiAnimationKey::NOINTERP;
            ucSize = 0;
        }
        return keys;
    }

    void GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);

private:
    void GetPercentLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime);

    uint8_t unknown000[0x18];
    NiTFlags<unsigned short, NiPathInterpolator> m_uFlags;
    unsigned int m_uiLastPathIdx;
    uint8_t unknown020[0x8];
    NiPointer<NiPosData> m_spPathData;
};

// The pair of path keys around fTime and fTime's place between them (0 at the first, 1 at the second). The search
// starts at the last pair found and wraps round once; times before the first key or after the last clamp to the first
// or the last pair. A path at constant speed is looked up by its percentage keys instead.
void NiPathInterpolator::GetLoc(float fTime, unsigned int& uiI1, unsigned int& uiI2, float& fNormTime)
{
    if (GetConstVelocity())
    {
        GetPercentLoc(fTime, uiI1, uiI2, fNormTime);
        m_uiLastPathIdx = uiI1;
        return;
    }

    unsigned int keyCount;
    NiAnimationKey::KeyType keyType;
    unsigned char keySize;
    NiPosKey* keys = GetPathKeys(keyCount, keyType, keySize);

    if (fTime <= keys->GetKeyAt(0, keySize)->GetTime())
    {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }

    if (fTime >= keys->GetKeyAt(keyCount - 1, keySize)->GetTime())
    {
        uiI1 = keyCount - 2;
        uiI2 = keyCount - 1;
        fNormTime = 1.0f;
        return;
    }

    bool firstPass = true;
    unsigned int first;
    unsigned int second = 0;
    for (first = m_uiLastPathIdx; first < keyCount - 1;)
    {
        if (fTime == keys->GetKeyAt(first, keySize)->GetTime())
        {
            m_uiLastPathIdx = first;
            second = first + 1;
            break;
        }
        else if (fTime > keys->GetKeyAt(first, keySize)->GetTime() &&
                 fTime < keys->GetKeyAt(first + 1, keySize)->GetTime())
        {
            m_uiLastPathIdx = first;
            second = first + 1;
            break;
        }

        if (first == keyCount - 2 && firstPass)
        {
            first = 0;
            firstPass = false;
            continue;
        }

        first++;
    }

    fNormTime = (fTime - keys->GetKeyAt(first, keySize)->GetTime()) /
                (keys->GetKeyAt(second, keySize)->GetTime() - keys->GetKeyAt(first, keySize)->GetTime());
    uiI1 = first;
    uiI2 = second;
}
}   // namespace ns_NiPathInterpolator_GetLoc

// @f4 0x141c23300  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:670
namespace ns_NiPathInterpolator_PathSpeed {
struct NiPosData
{
    void* owner;
    void* format;
    void* allocator;
    const uint8_t* m_pkKeys;
    int32_t m_eType;
    uint8_t m_ucKeySize;
};

struct NiPathInterpolator
{
    uint8_t trackState[0x28];
    const NiPosData* m_spPathData;
    float PathSpeed(uint32_t first, uint32_t second, float weight) const;
};

typedef void (*Interpolator)(float weight, const uint8_t* first, const uint8_t* second, Vector3* result);
extern Interpolator NiAnimationKey_ms_interpd1s_6[];

float NiPathInterpolator::PathSpeed(uint32_t iI0, uint32_t iI1, float fTime) const
{
    const uint8_t* samples = 0;
    uint8_t stride;
    int32_t interpolation;
    if (m_spPathData)
    {
        interpolation = m_spPathData->m_eType;
        stride = m_spPathData->m_ucKeySize;
        samples = m_spPathData->m_pkKeys;
    }
    else
    {
        interpolation = 0;
        stride = 0;
    }

    Vector3 deriv;
    NiAnimationKey_ms_interpd1s_6[interpolation](fTime, samples + iI0 * stride, samples + iI1 * stride, &deriv);
    return sqrtf(deriv.y * deriv.y + deriv.x * deriv.x + deriv.z * deriv.z);
}
}   // namespace ns_NiPathInterpolator_PathSpeed

// @f4 0x141c23380  gamebryo/corelibs/nianimation/NiPathInterpolator.cpp:687
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPathInterpolator_PathLength {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 NiAnimationKey (key types index the interpolation function tables)
class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP
    };
    typedef void (*InterpFunction)(float fTime, const NiAnimationKey* pKey0, const NiAnimationKey* pKey1,
                                   void* pResult);

    NiAnimationKey* GetKeyAt(unsigned int uiIndex, unsigned char ucKeySize) const
    {
        return (NiAnimationKey*)((char*)this + uiIndex * ucKeySize);
    }

    float m_fTime;
};

class NiPosKey : public NiAnimationKey
{
public:
    static InterpFunction GetInterpFunction(KeyType eType);
};

// src: PC_PDB_2019 NiPosData (keys at 0x18, type at 0x20, key size at 0x24)
class NiPosData
{
public:
    NiPosKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    char pad_0000[0x10];
    unsigned int m_uiNumKeys;   // 0x10
    NiPosKey* m_pkKeys;         // 0x18
    NiAnimationKey::KeyType m_eType;   // 0x20
    unsigned char m_ucKeySize;  // 0x24
};

// src: PC_PDB_2019 NiPathInterpolator (path data at 0x28)
class NiPathInterpolator
{
public:
    float PathLength(int iI0, int iI1, float fTime) const;

    NiPosKey* GetPathKeys(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        NiPosKey* pkKeys = 0;
        if (m_spPathData) {
            pkKeys = m_spPathData->GetAnim(uiNumKeys, eType, ucSize);
        } else {
            uiNumKeys = 0;
            eType = NiAnimationKey::NOINTERP;
            ucSize = 0;
        }
        return pkKeys;
    }

    // src: reasoned (Gamebryo's PathSpeed: length of the path tangent at fTime; inlined here, no kept copy)
    float PathSpeed(int iI0, int iI1, float fTime) const
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey* pkKeys = GetPathKeys(uiNumKeys, eType, ucSize);
        NiPoint3 kTangent;
        NiPosKey::GetInterpFunction(eType)(fTime, pkKeys->GetKeyAt(iI0, ucSize), pkKeys->GetKeyAt(iI1, ucSize), &kTangent);
        return sqrtf(kTangent.y * kTangent.y + kTangent.x * kTangent.x + kTangent.z * kTangent.z);
    }

    char pad_0000[0x28];
    NiPosData* m_spPathData;   // 0x28
};

// PathLength's function statics: the 5-point Gauss-Legendre roots and weights on [0, 1] (names not in the map),
// and NiPosKey's interpolation function table (filled at startup; name not in the map)
extern float s_afModRoot_NiPathInterpolator[5];
extern float s_afModCoeff[5];
extern NiAnimationKey::InterpFunction NiAnimationKey_ms_interpd1s_6[];

inline NiAnimationKey::InterpFunction NiPosKey::GetInterpFunction(KeyType eType)
{
    return NiAnimationKey_ms_interpd1s_6[eType];
}

// src: PC_PDB_2019 0x141c23380
float NiPathInterpolator::PathLength(int iI0, int iI1, float fTime) const
{
    // Gaussian quadrature of the speed on [0, fTime]
    float fResult = 0.0f;
    for (int i = 0; i < 5; i++)
        fResult += s_afModCoeff[i] * PathSpeed(iI0, iI1, fTime * s_afModRoot_NiPathInterpolator[i]);
    return fResult * fTime;
}
}   // namespace ns_NiPathInterpolator_PathLength
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af0b50  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPathInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiPathInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPathInterpolator = result;
}

// @f4 0x142af0b70  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPathInterpolator;

void init_ISQRT_FACTOR_NiPathInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPathInterpolator = result;
}
