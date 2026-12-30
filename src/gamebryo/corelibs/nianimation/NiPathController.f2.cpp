// Functions of gamebryo/corelibs/nianimation/NiPathController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>
#include <cmath>
#include "shared/NiTFlags.h"
#include "types/NiFloatData.h"
#include "types/NiTimeController.h"

// @f4 0x141c408d0  gamebryo/corelibs/nianimation/NiPathController.cpp:726
namespace ns_NiPathController_IsEqual {
// src: PC_PDB_2019 0x141c408d0
// NiPathController equality: the controller base state has to agree, the path and the
// percentage curve have to be equal objects, the cached partial lengths the same
// numbers, and every path option (flags, bank direction, follow axis) plus the
// distances derived from the path have to be identical.


// Base class of every game object: a vtable pointer and a reference count. The engine's
// object base declares thirty virtual functions ahead of IsEqual, so IsEqual sits in
// slot 31 (vtable offset 0xf8).
// Base class of the animation controllers: object identity plus the controller state
// (target, blend state, phase and frequency).
class NiTimeController : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    char m_kControllerState[0x38];   // 0x10
};

// A path: the vertices of the path curve.
class NiPosData : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    uint32_t GetNumVertices() const { return m_uiNumVertices; }

    uint32_t m_uiNumVertices;   // 0x10
};


// A set of boolean options stored in one word, read one bit at a time.
template <class T, class OWNER>
class NiTFlags
{
public:
    bool GetBit(unsigned int uiIndex) const { return ((m_uiFlags >> uiIndex) & 1) != 0; }

    T m_uiFlags;        // 0x00
};

// A controller that moves its target along a path.
class NiPathController : public NiTimeController
{
public:
    virtual bool IsEqual(NiObject* pkObject);

    NiTFlags<unsigned short, NiPathController> m_uFlags;    // 0x48: path options, one bit each
    uint32_t m_uiLastPathIdx;       // 0x4c
    uint32_t m_uiLastPctIdx;        // 0x50
    NiPosData* m_spPathData;        // 0x58
    NiFloatData* m_spPctData;       // 0x60
    float* m_pfPartialLength;       // 0x68: length of every path segment
    float m_fTotalLength;           // 0x70
    float m_fMaxBankAngle;          // 0x74
    float m_fSmoothing;             // 0x78
    short m_sFollowAxis;            // 0x7c
    float m_fMaxCurvature;          // 0x80
    int m_eBankDir;                 // 0x84
};

bool NiPathController::IsEqual(NiObject* pkObject)
{
    NiPathController* pkDest = (NiPathController*)pkObject;

    // The partial lengths are compared element by element, four bytes per path vertex.
    return NiTimeController::IsEqual(pkObject)
        && m_spPathData->IsEqual(pkDest->m_spPathData)
        && m_spPctData->IsEqual(pkDest->m_spPctData)
        && !((m_pfPartialLength && !pkDest->m_pfPartialLength) ||
             (!m_pfPartialLength && pkDest->m_pfPartialLength))
        && (!m_pfPartialLength ||
            memcmp(m_pfPartialLength, pkDest->m_pfPartialLength,
                   (m_spPathData ? m_spPathData->GetNumVertices() : 0) * 4) == 0)
        && m_fTotalLength == pkDest->m_fTotalLength
        && pkDest->m_uFlags.GetBit(0) == m_uFlags.GetBit(0)
        && m_uFlags.GetBit(1) == pkDest->m_uFlags.GetBit(1)
        && m_eBankDir == pkDest->m_eBankDir
        && m_uFlags.GetBit(2) == pkDest->m_uFlags.GetBit(2)
        && m_uFlags.GetBit(3) == pkDest->m_uFlags.GetBit(3)
        && m_uFlags.GetBit(4) == pkDest->m_uFlags.GetBit(4)
        && m_uFlags.GetBit(5) == pkDest->m_uFlags.GetBit(5)
        && m_fMaxBankAngle == pkDest->m_fMaxBankAngle
        && m_fSmoothing == pkDest->m_fSmoothing
        && m_sFollowAxis == pkDest->m_sFollowAxis
        && m_uFlags.GetBit(6) == pkDest->m_uFlags.GetBit(6);
}
}   // namespace ns_NiPathController_IsEqual

// @f4 0x141c41e90  gamebryo/corelibs/nianimation/NiPathController.cpp:181
namespace ns_NiPathController_GetPercentLoc {
struct NiPoint3 {
  float x, y, z;
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct NiPosData {
  char object[0x10];
  unsigned count;
  unsigned char *keys;
  int type;
  unsigned char stride;
};
typedef void (*Derivative)(float, const void *, const void *, NiPoint3 &);
extern Derivative NiAnimationKey_ms_interpd1s_6[];
struct NiPathController {
  char controller[0x58];
  NiPosData *path;
  NiFloatData* percentageData;
  float *lengths;
  float totalLength;
  unsigned count() const { return path ? path->count : 0; }
  float PathLength(unsigned first, unsigned next, float t);
};
void NiPathController_GetPercentLoc(NiPathController *controller, float fPercent,
                   unsigned &uiI1, unsigned &uiI2, float &fNormTime) {
  unsigned count = controller->count();
  if (fPercent == 0.0f) {
    uiI1 = 0;
    uiI2 = 1;
    fNormTime = 0.0f;
    return;
  }
  if (fPercent < 0.0f)
    fPercent = fmodf(fPercent, 1.0f) + 1.0f;
  if (fPercent == 1.0f) {
    uiI1 = count - 2;
    uiI2 = count - 1;
    fNormTime = 1.0f;
    return;
  }
  if (fPercent > 1.0f)
    fPercent = fmodf(fPercent, 1.0f);
  float distance = fPercent * controller->totalLength;
  float localDistance = 0.0f, t = 0.0f;
  unsigned lower = 0, upper = 1;
  for (; lower < count - 1; ++lower, ++upper) {
    if (distance <= controller->lengths[upper]) {
      localDistance = distance - controller->lengths[lower];
      t = localDistance /
          (controller->lengths[upper] - controller->lengths[lower]);
      break;
    }
  }
  for (int iteration = 0; iteration < 32; ++iteration) {
    float error = controller->PathLength(lower, upper, t) - localDistance;
    if (fabsf(error) <= 0.0001f)
      break;
    NiPosData *path = controller->path;
    unsigned char *keys;
    int type;
    unsigned char stride;
    if (path) {
      type = path->type;
      stride = path->stride;
      keys = path->keys;
    } else {
      type = 0;
      keys = 0;
      stride = 0;
    }
    NiPoint3 velocity;
    NiAnimationKey_ms_interpd1s_6[type](t, keys + lower * stride, keys + upper * stride,
                        velocity);
    t -= error / velocity.length();
  }
  uiI1 = lower;
  uiI2 = upper;
  fNormTime = t;
}
}   // namespace ns_NiPathController_GetPercentLoc

// @f4 0x141c420e0  gamebryo/corelibs/nianimation/NiPathController.cpp:253
namespace ns_NiPathController_GetLoc {
class NiPosKey {
public:
    float m_fTime;
    const NiPosKey *GetKeyAt(unsigned index, unsigned char stride) const {
        return reinterpret_cast<const NiPosKey *>(reinterpret_cast<const char *>(this) + index * stride);
    }
};
class NiPosData {
public:
    char objectData[16];
    unsigned m_uiNumKeys;
    NiPosKey *m_pkKeys;
    unsigned m_eType;
    unsigned char m_ucKeySize;
    const NiPosKey *GetAnim(unsigned &count, unsigned char &stride) const {
        count = m_uiNumKeys;
        stride = m_ucKeySize;
        return m_pkKeys;
    }
};
class NiPathController {
    char controllerData[0x48];
    unsigned short m_uFlags;
    unsigned m_uiLastPathIdx, m_uiLastPctIdx;
    NiPosData *m_spPathData;
    bool GetConstantVelocity() const { return ((m_uFlags >> 4) & 1) != 0; }
protected:
    void GetLoc(float, unsigned &, unsigned &, float &);
};
extern void NiPathController_GetPercentLoc(NiPathController *, float, unsigned &, unsigned &, float &);

// src: PC_PDB_2019 0x141c420e0
void NiPathController::GetLoc(float fTime, unsigned &uiI1, unsigned &uiI2, float &fNormTime) {
    if (GetConstantVelocity()) {
        NiPathController_GetPercentLoc(this, fTime, uiI1, uiI2, fNormTime);
        m_uiLastPathIdx = uiI1;
        return;
    }
    unsigned count;
    unsigned char stride;
    const NiPosKey *keys;
    if (m_spPathData) {
        keys = m_spPathData->GetAnim(count, stride);
    } else {
        count = 0;
        keys = 0;
        stride = 0;
    }
    if (fTime <= keys->m_fTime) {
        uiI1 = 0;
        uiI2 = 1;
        fNormTime = 0.0f;
        return;
    }
    if (fTime >= keys->GetKeyAt(count - 1, stride)->m_fTime) {
        uiI1 = count - 2;
        uiI2 = count - 1;
        fNormTime = 1.0f;
        return;
    }
    unsigned next = 0;
    bool first = true;
    unsigned idx = m_uiLastPathIdx;
    while (idx < count - 1) {
        float start = keys->GetKeyAt(idx, stride)->m_fTime;
        if (fTime == start) {
            m_uiLastPathIdx = idx;
            next = idx + 1;
            break;
        } else if (fTime > start && fTime < keys->GetKeyAt(idx + 1, stride)->m_fTime) {
            m_uiLastPathIdx = idx;
            next = idx + 1;
            break;
        }
        if (idx == count - 2 && first) {
            idx = 0;
            first = false;
        } else {
            ++idx;
        }
    }
    fNormTime = (fTime - keys->GetKeyAt(idx, stride)->m_fTime) /
        (keys->GetKeyAt(next, stride)->m_fTime - keys->GetKeyAt(idx, stride)->m_fTime);
    uiI1 = idx;
    uiI2 = next;
}
}   // namespace ns_NiPathController_GetLoc

// @f4 0x141c42280  gamebryo/corelibs/nianimation/NiPathController.cpp:524
namespace ns_NiPathController_PathSpeed {
// src: PC_PDB_2019 0x141c42280

class NiPosKey
{
public:
    float time;

    const NiPosKey& At(unsigned int index, unsigned char stride) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(this);
        return *reinterpret_cast<const NiPosKey*>(data + index * stride);
    }
};

typedef void (*PositionDerivative)(float, const NiPosKey*, const NiPosKey*, NiPoint3*);
extern "C" PositionDerivative NiAnimationKey_ms_interpd1s_6[];

class NiPosData
{
public:
    unsigned char objectState[16];
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    int m_eType;
    unsigned char m_ucKeySize;
};

template<class T> class NiPointer
{
public:
    T* ptr;
};


class NiPathController : public NiTimeController
{
protected:
    float PathSpeed(int iI0, int iI1, float fTime) const;
private:
    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx, m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength, m_fMaxBankAngle, m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
};

float NiPathController::PathSpeed(int iI0, int iI1, float fTime) const
{
    int type;
    unsigned char stride;
    const NiPosKey* keys;
    if (m_spPathData.ptr)
    {
        type = m_spPathData.ptr->m_eType;
        stride = m_spPathData.ptr->m_ucKeySize;
        keys = m_spPathData.ptr->m_pkKeys;
    }
    else
    {
        type = 0;
        stride = 0;
        keys = 0;
    }
    NiPoint3 deriv;
    NiAnimationKey_ms_interpd1s_6[type](fTime, &keys->At(iI0, stride), &keys->At(iI1, stride), &deriv);
    return sqrtf(deriv.y * deriv.y + deriv.x * deriv.x + deriv.z * deriv.z);
}
}   // namespace ns_NiPathController_PathSpeed

// @f4 0x141c42300  gamebryo/corelibs/nianimation/NiPathController.cpp:543
namespace ns_NiPathController_PathLength {
// src: PC_PDB_2019 0x141c42300

class NiPosKey
{
public:
    float time;

    const NiPosKey& At(unsigned int index, unsigned char stride) const
    {
        const unsigned char* data = reinterpret_cast<const unsigned char*>(this);
        return *reinterpret_cast<const NiPosKey*>(data + index * stride);
    }
};

typedef void (*PositionDerivative)(float, const NiPosKey*, const NiPosKey*, NiPoint3*);
extern "C" PositionDerivative NiAnimationKey_ms_interpd1s_6[];

class NiPosData
{
public:
    unsigned char objectState[16];
    unsigned int m_uiNumKeys;
    NiPosKey* m_pkKeys;
    int m_eType;
    unsigned char m_ucKeySize;
};

template<class T> class NiPointer
{
public:
    T* ptr;
};


class NiPathController : public NiTimeController
{
protected:
    float PathLength(int iI0, int iI1, float fTime) const;
    float PathSpeed(int iI0, int iI1, float fTime) const;
private:
    NiTFlags<unsigned short, NiPathController> m_uFlags;
    unsigned int m_uiLastPathIdx, m_uiLastPctIdx;
    NiPointer<NiPosData> m_spPathData;
    NiPointer<NiFloatData> m_spPctData;
    float* m_pfPartialLength;
    float m_fTotalLength, m_fMaxBankAngle, m_fSmoothing;
    short m_sFollowAxis;
    float m_fMaxCurvature;
    int m_eBankDir;
};

inline float NiPathController::PathSpeed(int iI0, int iI1, float fTime) const
{
    int type;
    unsigned char stride;
    const NiPosKey* keys;
    if (m_spPathData.ptr)
    {
        type = m_spPathData.ptr->m_eType;
        stride = m_spPathData.ptr->m_ucKeySize;
        keys = m_spPathData.ptr->m_pkKeys;
    }
    else
    {
        type = 0;
        keys = 0;
        stride = 0;
    }
    NiPoint3 deriv;
    NiAnimationKey_ms_interpd1s_6[type](fTime, &keys->At(iI0, stride), &keys->At(iI1, stride), &deriv);
    return sqrtf(deriv.y * deriv.y + deriv.x * deriv.x + deriv.z * deriv.z);
}
extern "C" const float s_afModRoot_NiPathController[5];
extern "C" const float s_afCoeff_minus_1[6];   // Gauss weights, read as [1..5] (addressed from the float before the table)

float NiPathController::PathLength(int iI0, int iI1, float fTime) const
{
    float length = 0.0f;
    for (int i = 0; i < 5; ++i)
        length += s_afCoeff_minus_1[i + 1] * PathSpeed(iI0, iI1, fTime * s_afModRoot_NiPathController[i]);
    return fTime * length;
}
}   // namespace ns_NiPathController_PathLength

// @f4 0x142af1af0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPathController;

void init_ISQRT_ADDITIVE_CONSTANT_NiPathController()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPathController = result;
}

// @f4 0x142af1b10  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPathController;

void init_ISQRT_FACTOR_NiPathController()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPathController = result;
}
