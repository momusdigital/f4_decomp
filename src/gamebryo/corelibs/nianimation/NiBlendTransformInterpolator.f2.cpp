// Functions of gamebryo/corelibs/nianimation/NiBlendTransformInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <cmath>
#include "NiObjectNET.h"
#include "shared/NiColorA.h"
#include "NiObject.h"
#include "NiPointer.h"

// @f4 0x141c24930  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:51
namespace ns_NiBlendTransformInterpolator_StoreSingleValue {

// src: Gamebryo (NiSqrt, SSE form)
inline float NiSqrt(float fValue)
{
    return sqrtf(fValue);
}

// src: Gamebryo (NiQuaternion)
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}

    friend NiQuaternion operator*(float fScalar, const NiQuaternion& q)
    {
        return NiQuaternion(fScalar * q.m_fW, fScalar * q.m_fX, fScalar * q.m_fY, fScalar * q.m_fZ);
    }

    __forceinline void Normalize()
    {
        float fLength = m_fX * m_fX + m_fW * m_fW + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / NiSqrt(fLength);
        m_fW = m_fW * fInvLength;
        m_fX = m_fX * fInvLength;
        m_fY = m_fY * fInvLength;
        m_fZ = m_fZ * fInvLength;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: Gamebryo (NiQuatTransform)
class NiQuatTransform
{
public:
    const NiQuaternion& GetRotate() const { return m_kRotate; }
    void SetRotate(const NiQuaternion& kRotate) { m_kRotate = kRotate; }

    bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }

    void MakeInvalid()
    {
        m_kTranslate.x = -FLT_MAX;
        m_kRotate.m_fX = -FLT_MAX;
        m_fScale = -FLT_MAX;
    }

    NiPoint3 m_kTranslate;      // 00
    NiQuaternion m_kRotate;     // 0c
    float m_fScale;             // 1c
};

// NiInterpolator::INVALID_TIME
extern const float NiBlendInterpolator_INVALID_TIME;

// src: Gamebryo (NiRefObject + NiObject virtuals; slots unnamed where the game's layout is not known)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    virtual void GetRTTI() const;
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void CreateClone(void* arCloning);
    virtual void LoadBinary(void* arStream);
    virtual void LinkObject(void* arStream);
    virtual void RegisterStreamables(void* arStream);
    virtual void SaveBinary(void* arStream);
    virtual void IsEqual(void* apObject);
    virtual void ProcessClone(void* arCloning);
    virtual void PostLinkObject(void* arStream);
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI() const;
    virtual void GetBlockAllocationSize() const;
    virtual void GetGroup() const;
    virtual void SetGroup(void* apGroup);
    virtual void IsNiControllerManager() const;

    unsigned int m_uiRefCount;  // 08
};

// src: Gamebryo (NiInterpolator, reduced)
class NiInterpolator : public NiRefObject
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);   // slot 40

    float m_fLastTime;          // 10
};

// src: Gamebryo (NiBlendInterpolator, reduced to the fields used here)
class NiBlendInterpolator : public NiInterpolator
{
public:
    enum { MANAGER_CONTROLLED_MASK = 0x01 };

    bool GetManagerControlled() const { return (m_uFlags & MANAGER_CONTROLLED_MASK) != 0; }

    bool GetSingleUpdateTime(float& fTime)
    {
        if (GetManagerControlled())
            fTime = m_fSingleTime;
        return fTime != NiBlendInterpolator_INVALID_TIME;
    }

    unsigned char m_uFlags;                     // 18
    unsigned char m_ucArraySize;                // 19
    void* m_pkInterpArray;                      // 20
    NiInterpolator* m_pkSingleInterpolator;     // 28
    float m_fWeightThreshold;                   // 30
    float m_fSingleTime;                        // 34
};

// src: PC_PDB_2019 0x141c24930
class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// src: PC_PDB_2019 0x141c24930
bool NiBlendTransformInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    if (!GetSingleUpdateTime(fTime))
    {
        kValue.MakeInvalid();
        return false;
    }

    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, kValue))
    {
        if (kValue.IsRotateValid())
        {
            NiQuaternion kRotate = kValue.GetRotate();
            kRotate.Normalize();
            kValue.SetRotate(kRotate);
        }
        return true;
    }

    kValue.MakeInvalid();
    return false;
}
}   // namespace ns_NiBlendTransformInterpolator_StoreSingleValue

// @f4 0x141c24a40  gamebryo/corelibs/nianimation/NiBlendTransformInterpolator.cpp:82
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NiBlendTransformInterpolator_BlendValues {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141c24a40 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, virtual slots)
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
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

// src: PDB 1.10.155 (members, accessors, SetValues, Dot, operators, Normalize and their parameters)
class NiQuaternion
{
public:
    float GetW() const { return m_fW; }
    float GetX() const { return m_fX; }
    float GetY() const { return m_fY; }
    float GetZ() const { return m_fZ; }

    void SetValues(float w, float x, float y, float z)
    {
        m_fW = w;
        m_fX = x;
        m_fY = y;
        m_fZ = z;
    }

    static float Dot(const NiQuaternion& p, const NiQuaternion& q)
    {
        return p.m_fW * q.m_fW + p.m_fX * q.m_fX + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
    }

    NiQuaternion operator-() const;

    NiQuaternion operator*(float c) const
    {
        NiQuaternion product;
        product.SetValues(c * m_fW, c * m_fX, c * m_fY, c * m_fZ);
        return product;
    }

    NiQuaternion& operator*=(float c)
    {
        m_fW *= c;
        m_fX *= c;
        m_fY *= c;
        m_fZ *= c;
        return *this;
    }

    // scales the quaternion to length 1
    void Normalize()
    {
        float length = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
        float inverse = 1.0f / sqrtf(length);
        m_fW *= inverse;
        m_fX *= inverse;
        m_fY *= inverse;
        m_fZ *= inverse;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// NiQuaternion::ZERO (src: PDB 1.10.155), a static member the shared map does not name
extern const NiQuaternion NiQuaternion_ZERO;

class NiQuatTransform;
// NiQuatTransform::INVALID_TRANSLATE, INVALID_ROTATE, INVALID_SCALE (src: PDB 1.10.155), static members the shared
// map does not name
extern const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern const float NiQuatTransform_INVALID_SCALE;

// src: PDB 1.10.155 (members, constructor, accessors, validity members and their parameters): a part is invalid
// while its marker component holds -FLT_MAX
class NiQuatTransform
{
public:
    NiQuatTransform() : m_kTranslate(NiQuatTransform_INVALID_TRANSLATE), m_kRotate(NiQuatTransform_INVALID_ROTATE), m_fScale(NiQuatTransform_INVALID_SCALE) {}

    const NiPoint3& GetTranslate() const { return m_kTranslate; }
    void SetTranslate(const NiPoint3& kTranslate) { m_kTranslate = kTranslate; }
    const NiQuaternion& GetRotate() const { return m_kRotate; }
    void SetRotate(const NiQuaternion& kRotate) { m_kRotate = kRotate; }
    float GetScale() const { return m_fScale; }
    void SetScale(float fScale) { m_fScale = fScale; }

    bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
    bool IsRotateValid() const { return m_kRotate.GetX() != -FLT_MAX; }
    bool IsScaleValid() const { return m_fScale != -FLT_MAX; }
    bool IsTransformInvalid() const { return !(IsScaleValid() || IsRotateValid() || IsTranslateValid()); }

    void SetTranslateValid(bool bValid)
    {
        if (!bValid)
            m_kTranslate.x = -FLT_MAX;
    }
    void SetRotateValid(bool bValid)
    {
        if (!bValid)
            m_kRotate.m_fX = -FLT_MAX;
    }
    void SetScaleValid(bool bValid)
    {
        if (!bValid)
            m_fScale = -FLT_MAX;
    }
    void MakeInvalid()
    {
        SetTranslateValid(false);
        SetRotateValid(false);
        SetScaleValid(false);
    }

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};


// src: PDB 1.10.155 (virtual slots 0 to 45; the Update overloads listed so that MSVC gives the PDB's order); the
// reference count and the last time are not touched here
class NiInterpolator
{
public:
    virtual ~NiInterpolator();
    virtual void DeleteThis();  // slot 1
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
    virtual bool Update(float, NiObjectNET*, bool&);  // slot 45
    virtual bool Update(float, NiObjectNET*, float&);  // slot 44
    virtual bool Update(float, NiObjectNET*, NiQuaternion&);  // slot 43
    virtual bool Update(float, NiObjectNET*, NiPoint3&);  // slot 42
    virtual bool Update(float, NiObjectNET*, NiColorA&);  // slot 41
    virtual bool Update(float, NiObjectNET*, NiQuatTransform&);  // slot 40

private:
    uint8_t unknown008[0x10];
};

// NiBlendInterpolator::INVALID_TIME (src: PDB 1.10.155), a static member the shared map does not name
extern const float NiBlendInterpolator_INVALID_TIME;

// src: PDB 1.10.155 (member, GetBit and its parameter)
template <class Bits, class Owner>
class NiTFlags
{
public:
    bool GetBit(Bits aMask) const { return (Flags & aMask) != 0; }

    Bits Flags;
};

// src: PDB 1.10.155 (base, members, GetManagerControlled, GetUpdateTimeForItem and its parameters, InterpArrayItem)
class NiBlendInterpolator : public NiInterpolator
{
public:
    struct InterpArrayItem
    {
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

protected:
    enum
    {
        ManagerControlledBit = 1
    };

    bool GetManagerControlled() const { return m_uFlags.GetBit(ManagerControlledBit); }

    // the time to update an item with; false when the item is not to be updated
    bool GetUpdateTimeForItem(float& fTime, InterpArrayItem& kItem)
    {
        if (kItem.m_spInterpolator && kItem.m_fNormalizedWeight != 0.0f)
        {
            if (GetManagerControlled())
                fTime = kItem.m_fUpdateTime;
            if (fTime == NiBlendInterpolator_INVALID_TIME)
                return false;
            return true;
        }
        return false;
    }

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
};

// src: PDB 1.10.155 (base, BlendValues)
class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// Blends the transforms of the weighted interpolators: translations and scales as weighted sums divided by the
// weight of the valid ones, rotations as a weighted sum of quaternions turned to the same hemisphere, then
// normalized. A part no interpolator supplied stays invalid.
bool NiBlendTransformInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    float translateWeight = 1.0f;
    float scaleWeight = 1.0f;

    NiPoint3 finalTranslate = NiPoint3::ZERO;
    NiQuaternion finalRotate = NiQuaternion_ZERO;
    float finalScale = 0.0f;

    bool translateChanged = false;
    bool rotateChanged = false;
    bool scaleChanged = false;

    bool firstRotation = true;
    for (unsigned char index = 0; index < m_ucArraySize; index++)
    {
        InterpArrayItem& item = m_pkInterpArray[index];
        if (item.m_spInterpolator && item.m_fNormalizedWeight > 0.0f)
        {
            float updateTime = fTime;
            if (!GetUpdateTimeForItem(updateTime, item))
            {
                translateWeight -= item.m_fNormalizedWeight;
                scaleWeight -= item.m_fNormalizedWeight;
                continue;
            }

            NiQuatTransform kTransform;
            if (item.m_spInterpolator->Update(updateTime, pkInterpTarget, kTransform))
            {
                if (kTransform.IsTranslateValid())
                {
                    finalTranslate += kTransform.GetTranslate() * item.m_fNormalizedWeight;
                    translateChanged = true;
                }
                else
                {
                    translateWeight -= item.m_fNormalizedWeight;
                }

                if (kTransform.IsRotateValid())
                {
                    NiQuaternion kRotValue = kTransform.GetRotate();

                    // the shorter way round: a quaternion in the other hemisphere is negated
                    if (!firstRotation)
                    {
                        if (NiQuaternion::Dot(finalRotate, kRotValue) < 0.0f)
                            kRotValue = -kRotValue;
                    }
                    else
                    {
                        firstRotation = false;
                    }

                    kRotValue *= item.m_fNormalizedWeight;

                    finalRotate.SetValues(kRotValue.GetW() + finalRotate.GetW(), kRotValue.GetX() + finalRotate.GetX(),
                                          kRotValue.GetY() + finalRotate.GetY(), kRotValue.GetZ() + finalRotate.GetZ());
                    rotateChanged = true;
                }

                if (kTransform.IsScaleValid())
                {
                    finalScale += kTransform.GetScale() * item.m_fNormalizedWeight;
                    scaleChanged = true;
                }
                else
                {
                    scaleWeight -= item.m_fNormalizedWeight;
                }
            }
            else
            {
                translateWeight -= item.m_fNormalizedWeight;
                scaleWeight -= item.m_fNormalizedWeight;
            }
        }
    }

    kValue.MakeInvalid();
    if (translateChanged || rotateChanged || scaleChanged)
    {
        if (translateWeight == 0.0f)
            translateChanged = false;
        if (scaleWeight < 0.0001)
            scaleChanged = false;

        if (translateChanged)
        {
            finalTranslate *= 1.0f / translateWeight;
            kValue.SetTranslate(finalTranslate);
        }
        if (rotateChanged)
        {
            finalRotate.Normalize();
            kValue.SetRotate(finalRotate);
        }
        if (scaleChanged)
        {
            finalScale /= scaleWeight;
            kValue.SetScale(finalScale);
        }
    }

    if (kValue.IsTransformInvalid())
        return false;

    return true;
}
}   // namespace ns_NiBlendTransformInterpolator_BlendValues
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141c25010  gamebryo/corelibs/nianimation/NiBlendInterpolator.inl:225
extern float NiBlendInterpolator_INVALID_TIME;

uint8_t NiBlendInterpolator_GetSingleUpdateTime(uint64_t self, uint64_t fTime)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x18);
    if (!((value1 & 1) == 0)) {
        const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x34);
        *reinterpret_cast<uint32_t*>(fTime) = value61;
    }
    const float value111 = NiBlendInterpolator_INVALID_TIME;
    const float value191 = *reinterpret_cast<const float*>(fTime);
    if (!(value111 != value191)) {
        return 0;
    } else {
        return 1;
    }
}

// @f4 0x141c25030  gamebryo/corelibs/nianimation/NiBlendInterpolator.inl:246
extern float NiBlendInterpolator_INVALID_TIME;

uint8_t NiBlendInterpolator_GetUpdateTimeForItem(uint64_t self, uint64_t fTime, uint64_t kItem)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(kItem);
    if (!(value1 == 0)) {
        const float value91 = *reinterpret_cast<const float*>(kItem + 0xc);
        if (!(_mm_cvtss_f32(_mm_setzero_ps()) == value91)) {
            const uint8_t value161 = *reinterpret_cast<const uint8_t*>(self + 0x18);
            if (!((value161 & 1) == 0)) {
                const uint32_t value221 = *reinterpret_cast<const uint32_t*>(kItem + 0x18);
                *reinterpret_cast<uint32_t*>(fTime) = value221;
            }
            const float value281 = NiBlendInterpolator_INVALID_TIME;
            const float value361 = *reinterpret_cast<const float*>(fTime);
            if (!(value281 == value361)) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

// @f4 0x142af0bc0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator = result;
}

// @f4 0x142af0be0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern float real_3f758559;
extern float real_bf000000;
extern float real_3f800a31;
extern float ISQRT_FACTOR_NiBlendTransformInterpolator;

void init_ISQRT_FACTOR_NiBlendTransformInterpolator()
{
    float value = real_3f758559;
    float numerator = real_bf000000;
    float denominator = sqrtf(value) * value;
    ISQRT_FACTOR_NiBlendTransformInterpolator = (numerator / denominator) * real_3f800a31;
}
