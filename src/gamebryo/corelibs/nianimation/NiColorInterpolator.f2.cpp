// Functions of gamebryo/corelibs/nianimation/NiColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiObjectNET.h"
#include "NiPointer.h"
#include "types/NiColorData.h"
#include "types/NiInterpolator.h"
#include "types/NiKeyBasedInterpolator.h"

// @f4 0x141c1eea0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:280
namespace ns_NiColorInterpolator_IsEqual {

// src: RTTI (.?AVNiColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiColorInterpolator {
public:
    virtual ~NiColorInterpolator();

    void* unk08;
    void* unk10;
    float r;  // 18
    float g;  // 1C
    float b;  // 20
    float a;  // 24

    NiColorData* keyData; // 28
};

bool NiKeyBasedInterpolator_IsEqual(NiColorInterpolator* interpolator, NiColorInterpolator* other);  // NiKeyBasedInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiColorInterpolator) and RTTI. Equal when the
// base is equal, the constant colour matches and both hold equal key data or neither holds any.
bool IsEqual(NiColorInterpolator* interpolator, NiColorInterpolator* pkObject)
{
    if (!NiKeyBasedInterpolator_IsEqual(interpolator, pkObject) || interpolator->r != pkObject->r ||
        interpolator->g != pkObject->g ||
        interpolator->b != pkObject->b ||
        interpolator->a != pkObject->a) {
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
}   // namespace ns_NiColorInterpolator_IsEqual

// @f4 0x141c1f0f0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:193
namespace ns_NiColorInterpolator_Update_NiColorA {
class NiColorA
{
public:
    float r;  // +0x0
    float g;  // +0x4
    float b;  // +0x8
    float a;  // +0xc

    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    bool operator==(const NiColorA& c) const
    {
        return r == c.r && g == c.g && b == c.b && a == c.a;
    }
    bool operator!=(const NiColorA& c) const { return !(*this == c); }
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

class NiColorKey : public NiAnimationKey
{
public:
    static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
                              unsigned int& uiLastIdx, unsigned char ucSize);
};



class NiColorData : public NiObject
{
public:
    NiColorKey* GetAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }

    uint32_t m_uiNumKeys;              // +0x10
    NiColorKey* m_pkKeys;              // +0x18
    NiAnimationKey::KeyType m_eType;   // +0x20
    uint8_t m_ucKeySize;               // +0x24
};

// invalid-color sentinel (NiInterpolator::INVALID_COLORA)
extern const NiColorA NiInterpolator_INVALID_COLORA;

class NiInterpolator : public NiObject
{
public:
    bool TimeHasChanged(float fTime) const { return m_fLastTime != fTime; }

    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

    float m_fLastTime;  // +0x10
};

class NiKeyBasedInterpolator : public NiInterpolator
{
};

class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);

    NiColorA m_kColorValue;                 // +0x18
    NiPointer<NiColorData> m_spColorData;   // +0x28
    uint32_t m_uiLastIdx;                   // +0x30
};

// src: PC_PDB_2019 0x141c1f0f0
bool NiColorInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!TimeHasChanged(fTime))
    {
        kValue = m_kColorValue;
        if (NiInterpolator_INVALID_COLORA == m_kColorValue)
            return false;
        return true;
    }

    if (m_spColorData)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiColorKey* pkKeys = m_spColorData->GetAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            m_kColorValue = NiColorKey::GenInterp(fTime, pkKeys, eType, uiNumKeys, m_uiLastIdx, ucSize);
        }
    }

    if (NiInterpolator_INVALID_COLORA == m_kColorValue)
        return false;

    kValue = m_kColorValue;
    m_fLastTime = fTime;
    return true;
}
}   // namespace ns_NiColorInterpolator_Update_NiColorA

// @f4 0x141c1f360  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:105
namespace ns_NiColorInterpolator_GetChannelPosed {
struct NiColorInterpolator {
    char base[0x18];
    float m_kColorValue_r;
    float m_kColorValue_g;
    float m_kColorValue_b;
    float m_kColorValue_a;
    NiColorData* m_spColorData;
};

extern float NiInterpolator_INVALID_COLORA;
extern float NiInterpolator_INVALID_COLORA_g;
extern float NiInterpolator_INVALID_COLORA_b;
extern float NiInterpolator_INVALID_COLORA_a;

bool NiColorInterpolator_GetChannelPosed(const NiColorInterpolator* interpolator)
{
    if (interpolator->m_spColorData)
        return false;

    if (NiInterpolator_INVALID_COLORA == interpolator->m_kColorValue_r && NiInterpolator_INVALID_COLORA_g == interpolator->m_kColorValue_g &&
        NiInterpolator_INVALID_COLORA_b == interpolator->m_kColorValue_b && NiInterpolator_INVALID_COLORA_a == interpolator->m_kColorValue_a)
        return false;

    return true;
}
}   // namespace ns_NiColorInterpolator_GetChannelPosed

// @f4 0x141c1f3b0  gamebryo/corelibs/nianimation/NiColorInterpolator.cpp:115
namespace ns_NiColorInterpolator_Collapse {
// src: PC_PDB_2019 0x141c1f3b0 (function name)
// src: PDB 1.10.155 (class, member, method and enumerator names, layouts, virtual slots)

// src: PDB 1.10.155 (members, operator==, operator!=)
class NiColorA
{
public:
    bool operator==(const NiColorA& other) const
    {
        return r == other.r && g == other.g && b == other.b && a == other.a;
    }
    bool operator!=(const NiColorA& other) const { return !(*this == other); }

    float r;
    float g;
    float b;
    float a;
};

// NiInterpolator::INVALID_COLORA (src: PDB 1.10.155), a static member the shared map does not name
extern const NiColorA NiInterpolator_INVALID_COLORA;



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

// src: PDB 1.10.155 (base, member, GetColor, GetKeyAt): the keys of an array are keySize bytes
// apart
class NiColorKey : public NiAnimationKey
{
public:
    const NiColorA& GetColor() const { return m_Color; }
    NiColorKey* GetKeyAt(unsigned int index, unsigned char keySize)
    {
        return reinterpret_cast<NiColorKey*>(reinterpret_cast<char*>(this) + index * keySize);
    }

    NiColorA m_Color;
};

// src: PDB 1.10.155 (base, members, GetAnim)
class NiColorData : public NiObject
{
public:
    NiColorKey* GetAnim(unsigned int& keyCount, NiAnimationKey::KeyType& keyType, unsigned char& keySize) const
    {
        keyCount = m_uiNumKeys;
        keyType = m_eType;
        keySize = m_ucKeySize;
        return m_pkKeys;
    }

private:
    unsigned int m_uiNumKeys;
    NiColorKey* m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};



// src: PDB 1.10.155 (base, members, Collapse)
class NiColorInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual void Collapse();

private:
    NiColorA m_kColorValue;
    NiPointer<NiColorData> m_spColorData;
    unsigned int m_uiLastIdx;
};

// Without keys the data goes and the color becomes the invalid one. When every key has the first key's color (always so
// for one key; only linear and step keys are compared, keys of any other type never count as posed) the data goes and
// the color becomes that one; otherwise the data stays.
void NiColorInterpolator::Collapse()
{
    if (m_spColorData)
    {
        unsigned int keyCount;
        NiAnimationKey::KeyType keyType;
        unsigned char keySize;
        NiColorKey* keys = m_spColorData->GetAnim(keyCount, keyType, keySize);
        if (keyCount == 0)
        {
            m_spColorData = 0;
            m_kColorValue = NiInterpolator_INVALID_COLORA;
        }
        else
        {
            NiColorA firstColor = keys->GetKeyAt(0, keySize)->GetColor();
            bool posed;
            if (keyCount == 1)
            {
                posed = true;
            }
            else if (keyType == NiAnimationKey::LINKEY || keyType == NiAnimationKey::STEPKEY)
            {
                posed = true;
                for (unsigned int index = 1; posed && index < keyCount; index++)
                {
                    if (keys->GetKeyAt(index, keySize)->GetColor() != firstColor)
                        posed = false;
                }
            }
            else
            {
                posed = false;
            }

            if (posed)
            {
                m_spColorData = 0;
                m_kColorValue = firstColor;
            }
        }
    }
}
}   // namespace ns_NiColorInterpolator_Collapse
