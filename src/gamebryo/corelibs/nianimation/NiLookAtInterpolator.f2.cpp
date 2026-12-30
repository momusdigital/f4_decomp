// Functions of gamebryo/corelibs/nianimation/NiLookAtInterpolator in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <cmath>
#include <math.h>
#include "NiObjectNET.h"
#include "shared/NiQuaternion.h"

// @f4 0x141c3e760  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:96
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;

static inline void SetRow(NiPoint4 &row, const NiPoint3 &axis) {
    row.Set(axis.x, axis.y, axis.z, 0.0f);
}

static inline NiPoint3 TransformPoint(const NiMatrix3 &kRot, const NiTransform &kXform, const NiPoint3 &kPt) {
    // The scale multiply loads all three components together from an aligned point.
    __declspec(align(16)) NiPoint3A kRotated;
    kRotated.x = kRot.m_pEntry[0].v.x * kPt.x + kRot.m_pEntry[1].v.x * kPt.y + kRot.m_pEntry[2].v.x * kPt.z;
    kRotated.y = kRot.m_pEntry[0].v.y * kPt.x + kRot.m_pEntry[1].v.y * kPt.y + kRot.m_pEntry[2].v.y * kPt.z;
    kRotated.z = kRot.m_pEntry[0].v.z * kPt.x + kRot.m_pEntry[1].v.z * kPt.y + kRot.m_pEntry[2].v.z * kPt.z;
    __m128 kScaled = _mm_mul_ps(_mm_set1_ps(kXform.m_fScale), static_cast<__m128>(kRotated));
    NiPoint3 kResult;
    kResult.x = kScaled.m128_f32[0] + kXform.m_Translate.x;
    kResult.y = kScaled.m128_f32[1] + kXform.m_Translate.y;
    kResult.z = kScaled.m128_f32[2] + kXform.m_Translate.z;
    return kResult;
}

static inline __m128 TransformRow(const __m128 &kRow, const __m128 &kA, const __m128 &kB, const __m128 &kC) {
    __m128 kX = _mm_shuffle_ps(kRow, kRow, 0);
    __m128 kY = _mm_shuffle_ps(kRow, kRow, 0x55);
    __m128 kZ = _mm_shuffle_ps(kRow, kRow, 0xaa);
    kX = _mm_mul_ps(kX, kA);
    kY = _mm_mul_ps(kY, kB);
    kZ = _mm_mul_ps(kZ, kC);
    return _mm_add_ps(_mm_add_ps(kX, kY), kZ);
}


class NiQuatTransform {
public:
    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;

    void MakeInvalid() {
        translation.x = -3.402823466e+38F;
        rotation.x = -3.402823466e+38F;
        scale = -3.402823466e+38F;
    }
    bool IsInvalid() const {
        return scale == -3.402823466e+38F && rotation.x == -3.402823466e+38F &&
               translation.x == -3.402823466e+38F;
    }
    NiQuatTransform &operator=(const NiQuatTransform &kRhs) {
        translation.x = kRhs.translation.x;
        translation.y = kRhs.translation.y;
        translation.z = kRhs.translation.z;
        rotation.w = kRhs.rotation.w;
        rotation.x = kRhs.rotation.x;
        rotation.y = kRhs.rotation.y;
        rotation.z = kRhs.rotation.z;
        scale = kRhs.scale;
        return *this;
    }
};

namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DirectX_g_XMNegateX; // (-1, 1, 1, 1)
extern const __m128 DirectX_g_XMIdentityR2; // (0, 0, 1, 0)

class NiInterpolator : public NiRefObject {
public:
    // The translation and scalar calls use slots 42 and 44.
    virtual void GetRTTI();
    virtual void vfunc3();
    virtual void vfunc4();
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
    virtual void vfunc40();
    virtual void vfunc41();
    virtual bool UpdateTranslation(float fTime, NiObjectNET *pkInterpTarget, NiPoint3 &kValue);
    virtual bool UpdateRotation(float fTime, NiObjectNET *pkInterpTarget, NiQuaternion &kValue);
    virtual bool UpdateFloat(float fTime, NiObjectNET *pkInterpTarget, float &fValue);
    float m_fLastTime;
};


class NiAVObject : public NiObjectNET {
public:
    NiAVObject *m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

extern const NiMatrix3 NiMatrix3_IDENTITY; // NiMatrix3::IDENTITY
extern const NiPoint3 NiPoint3_UNIT_Y;  // NiPoint3::UNIT_Y

template <class T, class Owner> struct NiTFlags {
    T m_uiFlags;
    bool GetBit(T uiMask) const { return (m_uiFlags & uiMask) != 0; }
    T GetField(T uiMask, T uiPos) const { return (m_uiFlags & uiMask) >> uiPos; }
};

class NiLookAtInterpolator : public NiInterpolator {
public:
    enum Axis { X, Y, Z };
    virtual bool Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue);

    NiTFlags<unsigned short, NiLookAtInterpolator> m_uFlags;
    NiAVObject *m_pkLookAt;
    BSFixedString m_kLookAtName;
    NiQuatTransform m_kTransformValue;
    NiPointer<NiInterpolator> m_aspInterpolators[3];
};

// src: PC_PDB_2019 0x141c3e760
bool NiLookAtInterpolator::Update(float fTime, NiObjectNET *pkInterpTarget, NiQuatTransform &kValue) {
    if (!m_pkLookAt) {
        kValue.MakeInvalid();
        m_kTransformValue.MakeInvalid();
        return false;
    }
    NiAVObject *pkTarget = static_cast<NiAVObject *>(pkInterpTarget);

    NiAVObject *pkParent = pkTarget->m_pkParent;
    NiPoint3 kLookAtTranslate = m_pkLookAt->m_kWorld.m_Translate;
    NiPoint3 kLocalTranslate;
    if (m_aspInterpolators[0]) {
        if (!m_aspInterpolators[0]->UpdateTranslation(fTime, pkInterpTarget, kLocalTranslate)) {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        m_kTransformValue.translation = kLocalTranslate;
    } else {
        kLocalTranslate = pkTarget->m_kLocal.m_Translate;
    }

    NiMatrix3 kParentWorldRot;
    NiPoint3 kWorldTranslate;
    if (pkParent) {
        kParentWorldRot = pkParent->m_kWorld.m_Rotate;
        kWorldTranslate = TransformPoint(kParentWorldRot, pkParent->m_kWorld, kLocalTranslate);
    } else {
        kParentWorldRot = NiMatrix3_IDENTITY;
        kWorldTranslate = kLocalTranslate;
    }

    NiMatrix3 kRot;
    NiPoint3 kForward = kLookAtTranslate - kWorldTranslate;
    if (kForward.Dot(kForward) < 0.001f) {
        kRot.m_pEntry[0].Set(1.0f, 0.0f, 0.0f, 0.0f);
        kRot.m_pEntry[1].Set(0.0f, 1.0f, 0.0f, 0.0f);
        kRot.m_pEntry[2].Set(0.0f, 0.0f, 1.0f, 0.0f);
    } else {
        kForward.Unitize();

        float fDot;
        NiPoint3 kUp;
        if ((kForward.z < 1.001f && kForward.z > 0.999f) || (kForward.z > -1.001f && kForward.z < -0.999f)) {
            kUp = NiPoint3_UNIT_Y;
            fDot = kForward.y;
        } else {
            kUp = NiPoint3::UNIT_Z;
            fDot = kForward.z;
        }
        kUp -= kForward * fDot;
        kUp.Unitize();
        if (!m_uFlags.GetBit(1)) {
            kForward = -kForward;
        }
        NiPoint3 kSide = kUp.Cross(kForward);
        switch (m_uFlags.GetField(6, 1)) {
        case X:
            SetRow(kRot.m_pEntry[0], kForward);
            SetRow(kRot.m_pEntry[1], kUp);
            SetRow(kRot.m_pEntry[2], -kSide);
            break;
        case Y:
            SetRow(kRot.m_pEntry[0], kSide);
            SetRow(kRot.m_pEntry[1], kForward);
            SetRow(kRot.m_pEntry[2], -kUp);
            break;
        case Z:
            SetRow(kRot.m_pEntry[0], kSide);
            SetRow(kRot.m_pEntry[1], kUp);
            SetRow(kRot.m_pEntry[2], kForward);
            break;
        }
        kRot = kParentWorldRot.TransposeTimes(kRot);
        if (m_aspInterpolators[1]) {
            float fRoll;
            if (!m_aspInterpolators[1]->UpdateFloat(fTime, pkInterpTarget, fRoll)) {
                m_kTransformValue.MakeInvalid();
                return false;
            }

            // The roll is negated twice. The cosine reuses its storage.
            float fAngle = -fRoll;
            float fSin;
            DirectX::XMScalarSinCos(&fSin, &fRoll, -fAngle);
            __m128 kRow0 = _mm_unpacklo_ps(_mm_set_ss(fRoll), _mm_set_ss(fSin));
            __m128 kRow1 = _mm_mul_ps(_mm_shuffle_ps(kRow0, kRow0, 0xe1), DirectX_g_XMNegateX);
            __m128 kRow2 = DirectX_g_XMIdentityR2;
            __m128 kA = _mm_load_ps(kRot.m_pEntry[0].m_pt);
            __m128 kB = _mm_load_ps(kRot.m_pEntry[1].m_pt);
            __m128 kC = _mm_load_ps(kRot.m_pEntry[2].m_pt);

            // Q14: The first row keeps its X product in an aligned point before adding Y.
            __declspec(align(16)) NiPoint3A kXTerm;
            kXTerm = _mm_shuffle_ps(kRow0, kRow0, 0);
            kXTerm = _mm_mul_ps(kXTerm, kA);
            __m128 kY = _mm_shuffle_ps(kRow0, kRow0, 0x55);
            kY = _mm_mul_ps(kY, kB);
            __m128 kZ = _mm_shuffle_ps(kRow0, kRow0, 0xaa);
            kZ = _mm_mul_ps(kZ, kC);
            __m128 kOut0 = _mm_add_ps(_mm_add_ps(kXTerm, kY), kZ);

            __m128 kOut1 = TransformRow(kRow1, kA, kB, kC);
            __m128 kOut2 = TransformRow(kRow2, kA, kB, kC);
            kRot.m_pEntry[0].Set(kOut0.m128_f32[0], kOut0.m128_f32[1], kOut0.m128_f32[2], kOut0.m128_f32[3]);
            kRot.m_pEntry[1].Set(kOut1.m128_f32[0], kOut1.m128_f32[1], kOut1.m128_f32[2], kOut1.m128_f32[3]);
            kRot.m_pEntry[2].Set(kOut2.m128_f32[0], kOut2.m128_f32[1], kOut2.m128_f32[2], kOut2.m128_f32[3]);
        }
    }

    NiQuaternion kQuatValue;
    kQuatValue.FromRotation(kRot);
    m_kTransformValue.rotation = kQuatValue;
    if (m_aspInterpolators[2]) {
        float fScale;
        if (!m_aspInterpolators[2]->UpdateFloat(fTime, pkInterpTarget, fScale)) {
            m_kTransformValue.MakeInvalid();
            return false;
        }
        m_kTransformValue.scale = fScale;
    }
    if (m_kTransformValue.IsInvalid()) {
        kValue.MakeInvalid();
        return false;
    }
    kValue = m_kTransformValue;
    m_fLastTime = fTime;
    return true;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x141c3f3a0  gamebryo/corelibs/nianimation/NiLookAtInterpolator.cpp:484
namespace ns_NiLookAtInterpolator_GetActiveTimeRangeImpl {
struct NiInterpolator {
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct NiLookAtInterpolator {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t m_pkLookAt;
    uint64_t m_kLookAtName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    NiInterpolator* bounds[3];
};

static inline float MinValue(float first, float second)
{
    return second < first ? second : first;
}

void NiInterpolator_GetActiveTimeRange(NiInterpolator* bound, float* minimum, float* maximum, uint32_t flags);

void NiLookAtInterpolator_GetActiveTimeRangeImpl(NiLookAtInterpolator* owner, float* minimum, float* maximum)
{
    *minimum = 3.402823466e38f;
    *maximum = -3.402823466e38f;

    NiInterpolator** current = owner->bounds;
    NiInterpolator** end = current + 3;

    while (current != end) {
        NiInterpolator* bound = *current;
        if (bound) {
            _InterlockedIncrement(&bound->m_uiRefCount);

            float localMin = 0.0f;
            float localMax = 0.0f;
            NiInterpolator_GetActiveTimeRange(bound, &localMin, &localMax, 0);

            *minimum = MinValue(*minimum, localMin);
            *maximum = localMax > *maximum ? localMax : *maximum;

            long count0 = _InterlockedDecrement(&bound->m_uiRefCount);
            if (count0 == 0)
                bound->DeleteThis();
        }
        ++current;
    }
}
}   // namespace ns_NiLookAtInterpolator_GetActiveTimeRangeImpl

// @f4 0x142af1a60  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator = result;
}

// @f4 0x142af1a80  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiLookAtInterpolator;

void init_ISQRT_FACTOR_NiLookAtInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiLookAtInterpolator = result;
}
