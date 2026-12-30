// Functions of gamebryo/corelibs/nianimation/NiQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <cmath>
#include <math.h>
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/NiRotData.h"
#include "types/NiInterpolator.h"
#include "types/NiKeyBasedInterpolator.h"

// @f4 0x141c43660  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:287
namespace ns_NiQuaternionInterpolator_IsEqual {

// src: RTTI (.?AVNiQuaternionInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiQuaternionInterpolator {
public:
    virtual ~NiQuaternionInterpolator();

    void* unk08;
    void* unk10;
    float w;  // 18
    float x;  // 1C
    float y;  // 20
    float z;  // 24

    NiRotData* keyData; // 28
};

bool NiKeyBasedInterpolator_IsEqual(NiQuaternionInterpolator* interpolator, NiQuaternionInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiQuaternionInterpolator) and RTTI. Equal when the
// base is equal, the constant rotation matches and both hold equal key data or neither holds any.
bool IsEqual(NiQuaternionInterpolator* interpolator, NiQuaternionInterpolator* pkObject)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, pkObject) || interpolator->w != pkObject->w ||
        interpolator->x != pkObject->x ||
        interpolator->y != pkObject->y ||
        interpolator->z != pkObject->z) {
        return false;
    }
    if ((interpolator->keyData && !pkObject->keyData) || (!interpolator->keyData && pkObject->keyData)) {
        return false;
    }
    if (interpolator->keyData && !interpolator->keyData->IsEqual(pkObject->keyData)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiQuaternionInterpolator_IsEqual

// @f4 0x141c438b0  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:198
namespace ns_NiQuaternionInterpolator_Update_NiQuaternion {
class NiQuaternion
{
public:
    float x;  // +0x0
    float y;  // +0x4
    float z;  // +0x8
    float w;  // +0xc

    NiQuaternion(float fX = 0.0f, float fY = 0.0f, float fZ = 0.0f, float fW = 0.0f) : x(fX), y(fY), z(fZ), w(fW) {}

    bool operator==(const NiQuaternion& c) const
    {
        return x == c.x && y == c.y && z == c.z && w == c.w;
    }
    bool operator!=(const NiQuaternion& c) const { return !(*this == c); }
};

class NiAnimationKey
{
public:
    enum KeyType
    {
        NOINTERP,
        LINKEY,
        BEZKEY,
        TCBKEY,
        EULERKEY,
        STEPKEY,
        NUMKEYTYPES
    };
};

class NiRotKey : public NiAnimationKey
{
public:
    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                              unsigned int& uiLastIdx, unsigned char ucSize);
};



class NiRotData : public NiObject
{
public:
    NiRotKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    uint32_t m_uiNumKeys;              // +0x10
    NiRotKey* m_pkKeys;              // +0x18
    NiAnimationKey::KeyType m_eType;   // +0x20
    uint8_t m_ucKeySize;               // +0x24
};

// invalid-color sentinel (NiInterpolator::INVALID_COLORA)
extern const NiQuaternion NiInterpolator_INVALID_QUATERNION;

class NiInterpolator : public NiObject
{
public:
    bool TimeHasChanged(float fTime) const { return m_fLastTime != fTime; }

    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);

    float m_fLastTime;  // +0x10
};

class NiKeyBasedInterpolator : public NiInterpolator
{
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);

    NiQuaternion m_kQuatValue;                 // +0x18
    NiPointer<NiRotData> m_spRotData;   // +0x28
    uint32_t m_uiLastIdx;                   // +0x30
};

// src: PC_PDB_2019 0x141c438b0
bool NiQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kQuatValue;
        if (NiInterpolator_INVALID_QUATERNION == m_kQuatValue)
            return false;
        return true;
    }

    if (m_spRotData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiRotKey* pkKeys = m_spRotData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            m_kQuatValue = NiRotKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);
        }
    }

    if (NiInterpolator_INVALID_QUATERNION == m_kQuatValue)
        return false;

    kValue = m_kQuatValue;
    m_fLastTime = fTime;
    return true;
}
}   // namespace ns_NiQuaternionInterpolator_Update_NiQuaternion

// @f4 0x141c43b20  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:107
namespace ns_NiQuaternionInterpolator_GetChannelPosed {
struct NiQuaternionInterpolator
{
    uint8_t unknown000[0x18];
    float m_kQuaternionValue_m_fW;
    float m_kQuaternionValue_m_fX;
    float m_kQuaternionValue_m_fY;
    float m_kQuaternionValue_m_fZ;
    NiRotData* m_spQuaternionData;
};

extern float NiInterpolator_INVALID_QUATERNION;
extern float NiInterpolator_INVALID_QUATERNION_m_fX;
extern float NiInterpolator_INVALID_QUATERNION_m_fY;
extern float NiInterpolator_INVALID_QUATERNION_m_fZ;

bool NiQuaternionInterpolator_GetChannelPosed(const NiQuaternionInterpolator* object)
{
    if (object->m_spQuaternionData != nullptr)
        return false;

    if (NiInterpolator_INVALID_QUATERNION != object->m_kQuaternionValue_m_fW ||
        NiInterpolator_INVALID_QUATERNION_m_fX != object->m_kQuaternionValue_m_fX ||
        NiInterpolator_INVALID_QUATERNION_m_fY != object->m_kQuaternionValue_m_fY ||
        NiInterpolator_INVALID_QUATERNION_m_fZ != object->m_kQuaternionValue_m_fZ)
        return true;

    return false;
}
}   // namespace ns_NiQuaternionInterpolator_GetChannelPosed

// @f4 0x141c43b70  gamebryo/corelibs/nianimation/NiQuaternionInterpolator.cpp:117
namespace ns_NiQuaternionInterpolator_Collapse {
// src: PC_PDB_2019 0x141c43b70 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts, virtual slots)

// src: PDB 1.10.155 (members, operator==, operator!=)
class NiQuaternion
{
public:
    bool operator==(const NiQuaternion& other) const
    {
        return m_fW == other.m_fW && m_fX == other.m_fX && m_fY == other.m_fY && m_fZ == other.m_fZ;
    }
    bool operator!=(const NiQuaternion& other) const
    {
        return m_fW != other.m_fW || m_fX != other.m_fX || m_fY != other.m_fY || m_fZ != other.m_fZ;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiInterpolator::INVALID_QUATERNION (src: PDB 1.10.155), a static member the shared map does not name
extern const NiQuaternion NiInterpolator_INVALID_QUATERNION;



// src: PDB 1.10.155 (base)
// src: PDB 1.10.155 (member, KeyType)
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

    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetQuaternion, GetKeyAt): the keys of an array are keySize bytes apart
class NiRotKey : public NiAnimationKey
{
public:
    const NiQuaternion& GetQuaternion() const { return m_quat; }
    NiRotKey* GetKeyAt(unsigned int index, unsigned char keySize)
    {
        return reinterpret_cast<NiRotKey*>(reinterpret_cast<char*>(this) + index * keySize);
    }

    NiQuaternion m_quat;
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiRotData : public NiObject
{
public:
    NiRotKey* GetAnim(unsigned int& keyCount, NiAnimationKey::KeyType& keyType, unsigned char& keySize) const
    {
        keyCount = m_uiNumKeys;
        keyType = m_eType;
        keySize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    unsigned int m_uiNumKeys;
    NiRotKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};



// src: PDB 1.10.155 (base, members, Collapse)
class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual void Collapse();

private:
    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

// Without keys the data goes and the rotation becomes the invalid one. When every key has the first key's rotation
// (always so for one key unless it is an Euler key; only linear and step keys are compared, keys of any other type
// never count as posed) the data goes and the rotation becomes that one; otherwise the data stays.
void NiQuaternionInterpolator::Collapse()
{
    if (m_spQuaternionData)
    {
        unsigned int keyCount;
        NiAnimationKey::KeyType keyType;
        unsigned char keySize;
        NiRotKey* keys = m_spQuaternionData->GetAnim(keyCount, keyType, keySize);
        if (keyCount == 0)
        {
            m_spQuaternionData = 0;
            m_kQuaternionValue = NiInterpolator_INVALID_QUATERNION;
        }
        else
        {
            NiQuaternion firstRotation = keys->GetKeyAt(0, keySize)->GetQuaternion();
            bool posed;
            if (keyCount == 1 && keyType != NiAnimationKey::EULERKEY)
            {
                posed = true;
            }
            else if (keyType == NiAnimationKey::LINKEY || keyType == NiAnimationKey::STEPKEY)
            {
                posed = true;
                for (unsigned int index = 1; posed && index < keyCount; index++)
                {
                    if (keys->GetKeyAt(index, keySize)->GetQuaternion() != firstRotation)
                        posed = false;
                }
            }
            else
            {
                posed = false;
            }

            if (posed)
            {
                m_spQuaternionData = 0;
                m_kQuaternionValue = firstRotation;
            }
        }
    }
}
}   // namespace ns_NiQuaternionInterpolator_Collapse

// @f4 0x142af1b80  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiQuaternionInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiQuaternionInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiQuaternionInterpolator = result;
}

// @f4 0x142af1ba0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiQuaternionInterpolator;

void init_ISQRT_FACTOR_NiQuaternionInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiQuaternionInterpolator = result;
}
