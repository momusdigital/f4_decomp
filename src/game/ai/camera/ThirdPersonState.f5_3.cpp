// Functions of game/ai/camera/ThirdPersonState in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "Actor.h"

// @f4 0x141254ff0  game/ai/camera/ThirdPersonState.cpp:1322
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ThirdPersonState_UpdateAnimationDelta {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct NiPoint4 {
    NiPoint4() {}
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& arRow0, const __m128& arRow1, const __m128& arRow2)
    {
        _mm_store_ps(&m_pEntry[0].x, arRow0);
        _mm_store_ps(&m_pEntry[1].x, arRow1);
        _mm_store_ps(&m_pEntry[2].x, arRow2);
    }

    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        __m128 axis0 = m_pEntry[0].Packed();
        __m128 axis1 = m_pEntry[1].Packed();
        __m128 axis2 = m_pEntry[2].Packed();
        __m128 vW = mat.m_pEntry[0].Packed();
        __m128 vX = _mm_shuffle_ps(vW, vW, 0x00);
        __m128 vY = _mm_shuffle_ps(vW, vW, 0x55);
        __m128 vZ = _mm_shuffle_ps(vW, vW, 0xaa);
        vW = mat.m_pEntry[1].Packed();
        __m128 out0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vY, axis1), _mm_mul_ps(vX, axis0)), _mm_mul_ps(vZ, axis2));
        vX = _mm_shuffle_ps(vW, vW, 0x00);
        vY = _mm_shuffle_ps(vW, vW, 0x55);
        vZ = _mm_shuffle_ps(vW, vW, 0xaa);
        vW = mat.m_pEntry[2].Packed();
        __m128 out1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vY, axis1), _mm_mul_ps(vX, axis0)), _mm_mul_ps(vZ, axis2));
        vX = _mm_shuffle_ps(vW, vW, 0x00);
        vY = _mm_shuffle_ps(vW, vW, 0x55);
        vZ = _mm_shuffle_ps(vW, vW, 0xaa);
        __m128 out2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(vY, axis1), _mm_mul_ps(vX, axis0)), _mm_mul_ps(vZ, axis2));
        return NiMatrix3(out0, out1, out2);
    }
    NiPoint3 operator*(const NiPoint3& arPoint) const
    {
        return NiPoint3(m_pEntry[0].x * arPoint.x + m_pEntry[1].x * arPoint.y + m_pEntry[2].x * arPoint.z,
                        m_pEntry[0].y * arPoint.x + m_pEntry[1].y * arPoint.y + m_pEntry[2].y * arPoint.z,
                        m_pEntry[0].z * arPoint.x + m_pEntry[1].z * arPoint.y + m_pEntry[2].z * arPoint.z);
    }

    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    bool ToEulerAnglesXYZ(float& arfXAngle, float& arfYAngle, float& arfZAngle) const;

    NiPoint4 m_pEntry[3];   // 0x0
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);
    void ToRotation(NiMatrix3& arRotation) const;
    void Slerp(float fT, const NiQuaternion& arP, const NiQuaternion& arQ);

    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};

extern const NiQuaternion NiQuaternion_IDENTITY;   // NiQuaternion::IDENTITY

struct NiTransform {
    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

class NiNode;

class NiAVObject {
public:
    virtual ~NiAVObject();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    NiNode* m_pkParent;      // 0x28
    NiTransform m_kLocal;    // 0x30
    NiTransform m_kWorld;    // 0x70
};

class NiNode : public NiAVObject {};

class TESForm {
public:
    virtual ~TESForm();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};


template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class PlayerCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    PlayerCamera* pCamera;   // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};


class ThirdPersonState : public TESCameraState {
protected:
    void UpdateAnimationDelta(NiPoint3& arTranslation, NiMatrix3& arRotation);

public:
    NiQuaternion Rotation;                  // 0x28
    NiQuaternion AnimationRotation;         // 0x38
    NiPoint3 Translation;                   // 0x48
    NiPoint3 PreCollisionTranslation;       // 0x54
    NiPoint3 TargetShoulderOffset;          // 0x60
    NiPoint3 CurrentShoulderOffset;         // 0x6c
    NiPoint3 AnimationTranslation;          // 0x78
    NiPoint3 LastTranslation;               // 0x84
    NiPoint3 RootOffset;                    // 0x90
    NiPoint3 SideOffsetCollisionBlend;      // 0x9c
    NiPoint3 NearestHit;                    // 0xa8
    NiPoint3 NearestHitDir;                 // 0xb4
    NiPoint2 FreeRotation;                  // 0xc0
    uint64_t AnimatedBoneName;              // 0xc8 (BSFixedString)
    NiNode* p3rdPersonCameraObj;            // 0xd0
    NiNode* p3rdPersonFOVControl;           // 0xd8
    NiPointer<NiAVObject> spAnimatedBone;   // 0xe0
    float fTargetZoomOffset;                // 0xe8
    float fCurrentZoomOffset;               // 0xec
    float fTargetYaw;                       // 0xf0
    float fCurrentYaw;                      // 0xf4
    float fCameraHeightAdjust;              // 0xf8
    float fSavedZoomOffset;                 // 0xfc
    float fPitchZoomOffset;                 // 0x100
    float fZoomChange;                      // 0x104
    NiPoint2 _StartTogglePOVFreeRot;        // 0x108
    float fCollisionRecoveryFactor;         // 0x110
    float fSavedCollisionPercent;           // 0x114
    float fAnimationBlend;                  // 0x118
    float fAnimationBlendDirection;         // 0x11c
    float fSearchDistanceBlend;             // 0x120
    float fSearchLastCameraYaw;             // 0x124
    bool bFreeRotationEnabled;              // 0x128
    bool bZoomingInto1st;                   // 0x129
    bool bShow3rdPersonModel;               // 0x12a
    bool bPreserveRotation;                 // 0x12b
    bool bAnimatorMode;                     // 0x12c
    bool bApplyOffsets;                     // 0x12d
    bool bTogglePOVPressRegistered;         // 0x12e
    bool bWasUsingScreenSpaceLastFrame;     // 0x12f
    bool bIronSights;                       // 0x130
};

extern float appTimer_fDelta;   // frame time
extern Actor* TESObjectREFR_pPlayerRefr;
extern const float DEG_90_ThirdPersonState;   // DEG_90
extern SettingT<INISettingCollection> bApplyCameraNodeAnimations_G;

template <class T>
inline T NiClamp(T aValue, T aLow, T aHigh)
{
    if (aValue > aHigh)
        return aHigh;
    if (aValue < aLow)
        return aLow;
    return aValue;
}

// src: PC_PDB_2019 0x141254ff0
void ThirdPersonState::UpdateAnimationDelta(NiPoint3& arTranslation, NiMatrix3& arRotation)
{
    fAnimationBlend = NiClamp(fAnimationBlend + fAnimationBlendDirection * appTimer_fDelta * 2.0f, 0.0f, 1.0f);
    if (spAnimatedBone && fAnimationBlend > 0.0f) {
        AnimationRotation.FromRotation(spAnimatedBone->m_kLocal.m_Rotate);
        AnimationTranslation = spAnimatedBone->m_kLocal.m_Translate;
    }

    if (fAnimationBlend > 0.0f) {
        arTranslation += arRotation * (AnimationTranslation * fAnimationBlend);
        NiQuaternion slerpedRot;
        slerpedRot.Slerp(fAnimationBlend, NiQuaternion_IDENTITY, AnimationRotation);
        NiMatrix3 animationRot;
        slerpedRot.ToRotation(animationRot);
        arRotation = arRotation * animationRot;
    }

    if (p3rdPersonCameraObj && bApplyCameraNodeAnimations_G.uValue.b && !spAnimatedBone) {
        NiPoint3 kOffset(p3rdPersonCameraObj->m_kLocal.m_Translate.x, p3rdPersonCameraObj->m_kLocal.m_Translate.y, 0.0f);
        NiMatrix3 rotMult;
        NiPointer<Actor> sptarget;
        if (pCamera->GetCameraTarget(sptarget)) {
            float fPitch = sptarget->GetLooking();
            if (sptarget != TESObjectREFR_pPlayerRefr)
                fPitch = FreeRotation.y;
            rotMult.FromEulerAnglesXYZ(fPitch, 0.0f, 0.0f);
            kOffset = rotMult * kOffset;
        }
        rotMult.FromEulerAnglesXYZ(0.0f, 0.0f, fCurrentYaw);
        arTranslation += rotMult * kOffset;
        float fx, fz, fy;
        p3rdPersonCameraObj->m_kLocal.m_Rotate.ToEulerAnglesXYZ(fx, fz, fy);
        fx += DEG_90_ThirdPersonState;
        rotMult.FromEulerAnglesXYZ(fx, -fy, fz);
        arRotation = arRotation * rotMult;
    }
}
}   // namespace ns_ThirdPersonState_UpdateAnimationDelta
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
