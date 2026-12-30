// Functions of gamebryo/corelibs/nimain/NiLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "NiObject.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "NiPoint4.h"

// @f4 0x141bb59d0  gamebryo/corelibs/nimain/NiLight.cpp:118
namespace ns_NiLight_IsEqual {
// src: PC_PDB_2019 0x141bb59d0




class NiColor
{
public:
    float r;
    float g;
    float b;

    bool operator==(const NiColor& kColor) const
    {
        return r == kColor.r && g == kColor.g && b == kColor.b;
    }
};

bool NiBound_operator_ne(const NiColorA& kColorA, const NiColorA& kOther);

class NiLight : public NiAVObject
{
public:
    virtual bool IsEqual(NiObject* pObject);

    NiColor m_kAmb;                // 0x120
    NiColor m_kDiff;               // 0x12c
    NiColor m_kSpec;               // 0x138
    float m_fDimmer;               // 0x144
    unsigned char m_kUnused[8];    // 0x148
    NiColorA m_kSpecularColor;     // 0x150
};

bool NiLight::IsEqual(NiObject* pObject)
{
    NiLight* pLight = (NiLight*)pObject;

    return NiAVObject::IsEqual(pObject)
        && m_fDimmer == pLight->m_fDimmer
        && m_kAmb == pLight->m_kAmb
        && m_kDiff == pLight->m_kDiff
        && m_kSpec == pLight->m_kSpec
        && !NiBound_operator_ne(m_kSpecularColor, pLight->m_kSpecularColor);
}
}   // namespace ns_NiLight_IsEqual

// @f4 0x141bb5c30  gamebryo/corelibs/nimain/NiLight.cpp:171
namespace ns_NiLight_UpdateWorldBound {
// NiLight::UpdateWorldBound  // src: PC_PDB_2019 0x141bb5c30

// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
// src: PDB 1.10.155 (members, the constructors and assignment it declares, operator==)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    bool operator==(const NiPoint3& pt) const { return x == pt.x && y == pt.y && z == pt.z; }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (constructors, assignment, the conversion to __m128, operator+, operator*)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs) : NiPoint3(arRhs) {}
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }
    NiPoint3A(const NiPoint3A& arRhs) { _mm_store_ps(&x, arRhs); }
    NiPoint3A(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }

    const NiPoint3A& operator=(const NiPoint3A& arRhs)
    {
        _mm_store_ps(&x, arRhs);
        return *this;
    }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator+(const NiPoint3A& pt) const { return NiPoint3A(_mm_add_ps(*this, pt)); }
    NiPoint3A operator*(const float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
};


// src: PDB 1.10.155 (member, operator*)
class NiMatrix3
{
public:
    NiPoint3A operator*(const NiPoint3& pt) const
    {
        return NiPoint3A(m_pEntry[0].m_pt[0] * pt.x + m_pEntry[1].m_pt[0] * pt.y + m_pEntry[2].m_pt[0] * pt.z,
                         m_pEntry[0].m_pt[1] * pt.x + m_pEntry[1].m_pt[1] * pt.y + m_pEntry[2].m_pt[1] * pt.z,
                         m_pEntry[0].m_pt[2] * pt.x + m_pEntry[1].m_pt[2] * pt.y + m_pEntry[2].m_pt[2] * pt.z);
    }

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (members, operator*)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& arPoint) const { return (m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (members, SetCenter, SetCenterAndRadius, operator== and their parameters)
class NiBound
{
public:
    void SetCenter(const NiPoint3& kCenter) { m_kCenter = kCenter; }
    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }
    bool operator==(const NiBound& bound) { return m_kCenter == bound.m_kCenter && m_fRadius == bound.m_fRadius; }

    NiPoint3 m_kCenter;
    union   // the PDB's union of m_fRadius and m_iRadiusAsInt; the unused member as a gap
    {
        float m_fRadius;
        uint8_t unknown00c[0x4];
    };
};

// src: PDB 1.10.155 (member, SetBit, GetBit and their parameters)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (members, WORLD_BOUND_CHANGE, GetWorldBoundChange, SetWorldBoundChange and its parameter); the flag's
// value is read from the bit the game's code tests (the PDB gives only the declaration)
class NiAVObject
{
public:
    static const unsigned __int64 WORLD_BOUND_CHANGE = 0x40000000;

    virtual ~NiAVObject();
    virtual void UpdateWorldBound();

    bool GetWorldBoundChange() { return m_uFlags.GetBit(WORLD_BOUND_CHANGE); }
    void SetWorldBoundChange(bool abBit) { m_uFlags.SetBit(abBit, WORLD_BOUND_CHANGE); }

    uint8_t unknown008[0x68];
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    uint8_t unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (base, members)
class NiLight : public NiAVObject
{
public:
    virtual void UpdateWorldBound();

    uint8_t unknown120[0x18];
    NiColor m_kSpec;
    uint8_t unknown144[0xC];
    NiBound ModelBound;
};

void NiLight::UpdateWorldBound()
{
    NiBound oldBound = m_kWorldBound;
    const float fRadius = m_kSpec.r;
    if (ModelBound.m_fRadius > 0.0f)
        m_kWorldBound.SetCenter(m_kWorld * ModelBound.m_kCenter);
    else
        m_kWorldBound.SetCenterAndRadius(m_kWorld.m_Translate, fRadius);
    if (GetWorldBoundChange())
        SetWorldBoundChange(oldBound == m_kWorldBound);
}
}   // namespace ns_NiLight_UpdateWorldBound

// @f4 0x142aef270  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLight;

void init_ISQRT_ADDITIVE_CONSTANT_NiLight()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLight = result;
}

// @f4 0x142aef290  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float real_3f758559;
extern float real_bf000000;
extern float real_3f800a31;
extern float ISQRT_FACTOR_NiLight;

void init_ISQRT_FACTOR_NiLight()
{
    ISQRT_FACTOR_NiLight = real_bf000000 / (sqrtf(real_3f758559) * real_3f758559) * real_3f800a31;
}
