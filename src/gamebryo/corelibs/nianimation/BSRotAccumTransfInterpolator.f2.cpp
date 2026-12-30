// Functions of gamebryo/corelibs/nianimation/BSRotAccumTransfInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <math.h>
#include <string.h>
#include <cmath>
#include "NiTransform.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiInterpolator.h"
#include "types/NiKeyBasedInterpolator.h"

// @f4 0x141c49640  gamebryo/corelibs/nianimation/BSRotAccumTransfInterpolator.cpp:136
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSRotAccumTransfInterpolator_Update_NiQuatTransform {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141c49640

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};



class NiQuaternion
{
public:
    NiQuaternion() {}
    static NiQuaternion UnitInverse(const NiQuaternion& q);
    void FromRotation(const NiMatrix3& rot);
    NiQuaternion& operator*=(const NiQuaternion& q);

    // @f4-second-body 0x1408058b0
    NiQuaternion operator*(const NiQuaternion& q) const
    {
        NiQuaternion kResult = *this;
        return kResult *= q;
    }

    void Normalize()
    {
        float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / sqrtf(fLength);
        m_fW *= fInvLength;
        m_fX *= fInvLength;
        m_fY *= fInvLength;
        m_fZ *= fInvLength;
    }

    float m_fW, m_fX, m_fY, m_fZ;
};

// Preserve the four component bit patterns when copying the product.
static inline void CopyRotation(NiQuaternion& dst, const NiQuaternion& rhs)
{
    memcpy(&dst.m_fW, &rhs.m_fW, sizeof(float));
    memcpy(&dst.m_fX, &rhs.m_fX, sizeof(float));
    float y, z;
    memcpy(&y, &rhs.m_fY, sizeof(y));
    memcpy(&z, &rhs.m_fZ, sizeof(z));
    memcpy(&dst.m_fZ, &z, sizeof(z));
    memcpy(&dst.m_fY, &y, sizeof(y));
}

static inline NiQuaternion MultiplyRotations(const NiQuaternion& lhs, const NiQuaternion& rhs)
{
    NiQuaternion result;
    NiQuaternion product(lhs);
    CopyRotation(result, product *= rhs);
    return result;
}

class NiQuatTransform
{
public:
    void SetTranslate(const NiPoint3& kTranslate) { m_kTranslate = kTranslate; }
    void SetRotate(const NiQuaternion& kRotate) { m_kRotate = kRotate; }
    void SetScale(float fScale) { m_fScale = fScale; }
    bool IsTranslateValid() const { return m_kTranslate.x != -3.402823466e+38F; }
    bool IsRotateValid() const { return m_kRotate.m_fX != -3.402823466e+38F; }
    bool IsScaleValid() const { return m_fScale != -3.402823466e+38F; }
    bool IsTransformInvalid() const { return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid(); }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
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

class NiPosKey : public NiAnimationKey
{
public:
    static NiPoint3 GenInterp(float fTime, NiPosKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
};

class NiRotKey : public NiAnimationKey
{
public:
    static NiQuaternion GenInterp(float fTime, NiRotKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
};

class NiFloatKey : public NiAnimationKey
{
public:
    static float GenInterp(float fTime, NiFloatKey* pkKeys, KeyType eType, unsigned int uiNumKeys,
        unsigned int& uiLastIdx, unsigned char ucSize);
};




class NiTransformData : public NiObject
{
public:
    unsigned short m_usNumRotKeys;
    unsigned short m_usNumPosKeys;
    unsigned short m_usNumScaleKeys;
    NiAnimationKey::KeyType m_eRotType;
    NiAnimationKey::KeyType m_ePosType;
    NiAnimationKey::KeyType m_eScaleType;
    unsigned char m_ucRotSize;
    unsigned char m_ucPosSize;
    unsigned char m_ucScaleSize;
    NiRotKey* m_pkRotKeys;
    NiPosKey* m_pkPosKeys;
    NiFloatKey* m_pkScaleKeys;

    NiPosKey* GetPosAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumPosKeys;
        eType = m_ePosType;
        ucSize = m_ucPosSize;
        return m_pkPosKeys;
    }

    NiRotKey* GetRotAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumRotKeys;
        eType = m_eRotType;
        ucSize = m_ucRotSize;
        return m_pkRotKeys;
    }

    NiFloatKey* GetScaleAnim(unsigned int& uiNumKeys, NiAnimationKey::KeyType& eType, unsigned char& ucSize) const
    {
        uiNumKeys = m_usNumScaleKeys;
        eType = m_eScaleType;
        ucSize = m_ucScaleSize;
        return m_pkScaleKeys;
    }
};



class NiTransformInterpolator : public NiKeyBasedInterpolator
{
public:
    NiQuatTransform m_kTransformValue;
    NiPointer<NiTransformData> m_spData;
    unsigned short m_usLastTransIdx;
    unsigned short m_usLastRotIdx;
    unsigned short m_usLastScaleIdx;
    bool m_bPose;
};

class BSRotAccumTransfInterpolator : public NiTransformInterpolator
{
public:
    virtual bool Update(float afTime, NiObjectNET* apInterpTarget, NiQuatTransform& arValue);

    NiQuaternion PrevKeyRot;
};

bool BSRotAccumTransfInterpolator::Update(float afTime, NiObjectNET* apInterpTarget, NiQuatTransform& arValue)
{
    if (m_bPose)
    {
        m_fLastTime = afTime;
        arValue = m_kTransformValue;
        return true;
    }

    if (afTime == m_fLastTime)
    {
        arValue = m_kTransformValue;
        if (m_kTransformValue.IsTransformInvalid())
            return false;
        return true;
    }

    unsigned int uiTempLast;
    if (m_spData.m_pObject)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiPosKey* pkKeys = m_spData.m_pObject->GetPosAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            uiTempLast = m_usLastTransIdx;
            m_kTransformValue.SetTranslate(NiPosKey::GenInterp(afTime, pkKeys, eType, uiNumKeys, uiTempLast, ucSize));
            m_usLastTransIdx = (unsigned short)uiTempLast;
        }
    }

    if (m_spData.m_pObject)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiRotKey* pkKeys = m_spData.m_pObject->GetRotAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            uiTempLast = m_usLastRotIdx;
            NiQuaternion newRot;
            newRot = NiRotKey::GenInterp(afTime, pkKeys, eType, uiNumKeys, uiTempLast, ucSize);
            if (apInterpTarget)
            {
                NiQuaternion diffRot = MultiplyRotations(newRot, NiQuaternion::UnitInverse(PrevKeyRot));
                NiQuaternion currRot;
                currRot.FromRotation(static_cast<NiAVObject*>(apInterpTarget)->m_kLocal.m_Rotate);
                currRot = currRot * diffRot;
                currRot.Normalize();
                m_kTransformValue.SetRotate(currRot);
            }
            else
            {
                m_kTransformValue.SetRotate(newRot);
            }
            PrevKeyRot = newRot;
            m_usLastRotIdx = (unsigned short)uiTempLast;
        }
    }

    if (m_spData.m_pObject)
    {
        unsigned int uiNumKeys;
        NiAnimationKey::KeyType eType;
        unsigned char ucSize;
        NiFloatKey* pkKeys = m_spData.m_pObject->GetScaleAnim(uiNumKeys, eType, ucSize);
        if (uiNumKeys > 0)
        {
            uiTempLast = m_usLastScaleIdx;
            NiQuatTransform& pose = m_kTransformValue;
            const float scale = NiFloatKey::GenInterp(afTime, pkKeys, eType, uiNumKeys, uiTempLast, ucSize);
            pose.SetScale(scale);
            m_usLastScaleIdx = (unsigned short)uiTempLast;
        }
    }

    arValue = m_kTransformValue;
    if (m_kTransformValue.IsTransformInvalid())
        return false;

    m_fLastTime = afTime;
    return true;
}
}   // namespace ns_BSRotAccumTransfInterpolator_Update_NiQuatTransform
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x142af1df0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSRotAccumTransfInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_BSRotAccumTransfInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSRotAccumTransfInterpolator = result;
}

// @f4 0x142af1e10  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSRotAccumTransfInterpolator;

void init_ISQRT_FACTOR_BSRotAccumTransfInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSRotAccumTransfInterpolator = result;
}
