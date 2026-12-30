// Functions of gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <math.h>
#include <cmath>
#include "shared/NiQuaternion.h"
#include "shared/NiColorA.h"
#include "NiObjectNET.h"
#include "NiPoint3.h"

// @f4 0x141c32d50  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:212
namespace ns_NiBlendQuaternionInterpolator_IsEqual {
// src: RTTI (.?AVNiBlendQuaternionInterpolator@@); compared fields from this function
class NiBlendQuaternionInterpolator {
public:
    virtual ~NiBlendQuaternionInterpolator();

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
    float value54;  // 54
};

bool NiBlendInterpolator_IsEqual(NiBlendQuaternionInterpolator* object, NiBlendQuaternionInterpolator* other);  // the base class's IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiBlendQuaternionInterpolator) and RTTI. Equal when the base class part is
// equal and each of the class's own compared fields match.
bool IsEqual(NiBlendQuaternionInterpolator* object, NiBlendQuaternionInterpolator* pkObject)
{
    if (!NiBlendInterpolator_IsEqual(object, pkObject)) {
        return false;
    }
    if (object->value48 != pkObject->value48 ||
        object->value4C != pkObject->value4C ||
        object->value50 != pkObject->value50 ||
        object->value54 != pkObject->value54) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBlendQuaternionInterpolator_IsEqual

// @f4 0x141c32fe0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:48
namespace ns_NiBlendQuaternionInterpolator_StoreSingleValue {

extern NiQuaternion NiInterpolator_INVALID_QUATERNION; // NiQuaternion::IDENTITY
extern float        NiBlendInterpolator_INVALID_TIME; // INVALID_TIME (-FLT_MAX)

// src: modding community (NiInterpolator; Update(float, NiObjectNET*, NiQuaternion&) in slot 43)
class NiInterpolator
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual bool Update(float time, void* target, NiQuaternion* value); // slot 43
};

// src: reasoned (a quaternion evaluator that caches its last value)
struct NiBlendQuaternionInterpolator
{
    bool NiBlendQuaternionInterpolator_StoreSingleValue(float time, NiObjectNET* target, NiQuaternion* value);

    uint8_t                   unk00[0x18];
    uint8_t                   m_uFlags;        // 0x18, bit 0: use the fixed time
    uint8_t                   unk19[0xF];
    NiInterpolator* interpolator; // 0x28
    uint8_t                   unk30[4];
    float                     m_fSingleTime;    // 0x34
    uint8_t                   unk38[0x10];
    NiQuaternion              cached;       // 0x48
};

// Evaluates the rotation at the time; falls back to identity (and returns false) when the time is invalid or the
// interpolator has no value.
bool NiBlendQuaternionInterpolator::NiBlendQuaternionInterpolator_StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion* kValue)
{
    if (m_uFlags & 1)
        fTime = m_fSingleTime;
    if (fTime == NiBlendInterpolator_INVALID_TIME)
    {
        *kValue = NiInterpolator_INVALID_QUATERNION;
        cached = *kValue;
        return false;
    }
    if (!interpolator->Update(fTime, pkInterpTarget, &cached))
    {
        *kValue = NiInterpolator_INVALID_QUATERNION;
        cached = *kValue;
        return false;
    }
    *kValue = cached;
    return true;
}
}   // namespace ns_NiBlendQuaternionInterpolator_StoreSingleValue

// @f4 0x141c330e0  gamebryo/corelibs/nianimation/NiBlendQuaternionInterpolator.cpp:69
namespace ns_NiBlendQuaternionInterpolator_BlendValues {
// src: fnv_decomp (CC0) src/gamebryo2.2/corelibs/nianimation/niblendquaternioninterpolator.cpp:269
// src: CommonLibF4 (names) RE/NetImmerse/NiObject.h

class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiQuatTransform;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;

class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ);

    void SetValues(float fW, float fX, float fY, float fZ)
    {
        m_fW = fW;
        m_fX = fX;
        m_fY = fY;
        m_fZ = fZ;
    }

    static float Dot(const NiQuaternion& p, const NiQuaternion& q)
    {
        return p.m_fX * q.m_fX + p.m_fW * q.m_fW + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
    }

    NiQuaternion operator-() const;
    NiQuaternion operator*(float fScalar) const
    {
        return NiQuaternion(m_fW * fScalar, m_fX * fScalar, m_fY * fScalar, m_fZ * fScalar);
    }

    float GetW() const { return m_fW; }
    float GetX() const { return m_fX; }
    float GetY() const { return m_fY; }
    float GetZ() const { return m_fZ; }

    void Normalize()
    {
        float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / sqrtf(fLength);
        m_fW *= fInvLength;
        m_fX *= fInvLength;
        m_fY *= fInvLength;
        m_fZ *= fInvLength;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern const float NiBlendInterpolator_INVALID_TIME;        // NiInterpolator::INVALID_TIME (-FLT_MAX)
extern const NiQuaternion NiInterpolator_INVALID_QUATERNION; // NiBlendQuaternionInterpolator::INVALID_QUATERNION

class NiInterpolator : public NiObject
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);

    float m_fLastTime;
};

class NiBlendInterpolator : public NiInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        NiInterpolator* m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    bool GetUpdateTimeForItem(float& fTime, unsigned char ucIndex)
    {
        InterpArrayItem& kItem = m_pkInterpArray[ucIndex];
        if (!kItem.m_spInterpolator || kItem.m_fNormalizedWeight == 0.0f)
            return false;
        if (m_uFlags & 1)
            fTime = kItem.m_fUpdateTime;
        if (fTime == NiBlendInterpolator_INVALID_TIME)
            return false;
        return true;
    }

    unsigned char m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

class NiBlendQuaternionInterpolator : public NiBlendInterpolator
{
protected:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);

    NiQuaternion m_kQuaternionValue;
};

bool NiBlendQuaternionInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    m_kQuaternionValue.SetValues(0.0f, 0.0f, 0.0f, 0.0f);
    bool bValidValue = false;
    float fTotalValueWeight = 0.0f;

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
        if (pkInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f)
        {
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, uc))
                continue;

            NiQuaternion kvalue2;
            bool bSuccess = pkInterpolator->Update(fUpdateTime, pkInterpTarget, kvalue2);
            if (bSuccess)
            {
                if (fTotalValueWeight > 0.0f)
                {
                    float fCos = NiQuaternion::Dot(m_kQuaternionValue, kvalue2);
                    if (fCos < 0.0f)
                        kvalue2 = -kvalue2;
                }

                kvalue2 = kvalue2 * m_pkInterpArray[uc].m_fNormalizedWeight;
                m_kQuaternionValue = m_kQuaternionValue * fTotalValueWeight;
                float fW = m_kQuaternionValue.GetW() + kvalue2.GetW();
                float fX = m_kQuaternionValue.GetX() + kvalue2.GetX();
                float fY = m_kQuaternionValue.GetY() + kvalue2.GetY();
                float fZ = m_kQuaternionValue.GetZ() + kvalue2.GetZ();
                m_kQuaternionValue.SetValues(fW, fX, fY, fZ);
                m_kQuaternionValue.Normalize();

                bValidValue = true;
                fTotalValueWeight += m_pkInterpArray[uc].m_fNormalizedWeight;
            }
        }
    }

    if (!bValidValue)
    {
        m_kQuaternionValue = NiInterpolator_INVALID_QUATERNION;
        kValue = m_kQuaternionValue;
        return false;
    }

    kValue = m_kQuaternionValue;
    return true;
}
}   // namespace ns_NiBlendQuaternionInterpolator_BlendValues

// @f4 0x142af1520  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendQuaternionInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendQuaternionInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendQuaternionInterpolator = result;
}

// @f4 0x142af1540  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBlendQuaternionInterpolator;

void init_ISQRT_FACTOR_NiBlendQuaternionInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBlendQuaternionInterpolator = result;
}
