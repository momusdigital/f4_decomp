// Functions of game/ai/camera/FurnitureCameraState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <new>
#include "NiPointer.h"
#include "types/NiCamera.h"

// @f4 0x1412461e0  game/ai/camera/FurnitureCameraState.cpp:101
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FurnitureCameraState_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;   // 0x0 (BSStringPool::Entry*)
};


class NiPoint4 {
public:
    NiPoint4() {}
    explicit NiPoint4(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z), w(0.0f) {}
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3 operator*(const NiMatrix3& mat) const
    {
        __m128 vW = mat.m_pEntry[0].Packed();
        __m128 axis0 = m_pEntry[0].Packed();
        __m128 axis1 = m_pEntry[1].Packed();
        __m128 axis2 = m_pEntry[2].Packed();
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
    NiMatrix3() {}
    NiMatrix3(const NiPoint3& arRight, const NiPoint3& arDirection, const NiPoint3& arUp)
    {
        m_pEntry[0] = NiPoint4(arRight);
        m_pEntry[1] = NiPoint4(arDirection);
        m_pEntry[2] = NiPoint4(arUp);
    }
    NiMatrix3(const __m128& arRow0, const __m128& arRow1, const __m128& arRow2)
    {
        _mm_store_ps(&m_pEntry[0].x, arRow0);
        _mm_store_ps(&m_pEntry[1].x, arRow1);
        _mm_store_ps(&m_pEntry[2].x, arRow2);
    }

    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);

    NiPoint4 m_pEntry[3];   // 0x0
};

class NiQuaternion;
// NiQuaternion::ToRotation
void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix);

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);
    void ToRotation(NiMatrix3& arRotation) const { NiQuaternion_ToRotation(this, arRotation); }

    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};

void NiQuaternion_ToRotation(const NiQuaternion* apQuat, NiMatrix3& arMatrix)
{
    const float fX2 = apQuat->m_fX + apQuat->m_fX;
    const float fY2 = apQuat->m_fY + apQuat->m_fY;
    const float fZ2 = apQuat->m_fZ + apQuat->m_fZ;
    const float fWX = apQuat->m_fW * fX2;
    const float fWY = apQuat->m_fW * fY2;
    const float fWZ = apQuat->m_fW * fZ2;
    const float fXX = apQuat->m_fX * fX2;
    const float fXY = apQuat->m_fX * fY2;
    const float fXZ = apQuat->m_fX * fZ2;
    const float fYY = apQuat->m_fY * fY2;
    const float fYZ = apQuat->m_fY * fZ2;
    const float fZZ = apQuat->m_fZ * fZ2;
    arMatrix.m_pEntry[0].x = 1.0f - (fYY + fZZ);
    arMatrix.m_pEntry[0].y = fXY - fWZ;
    arMatrix.m_pEntry[0].z = fXZ + fWY;
    arMatrix.m_pEntry[1].x = fXY + fWZ;
    arMatrix.m_pEntry[1].y = 1.0f - (fXX + fZZ);
    arMatrix.m_pEntry[1].z = fYZ - fWX;
    arMatrix.m_pEntry[2].x = fXZ - fWY;
    arMatrix.m_pEntry[2].y = fYZ + fWX;
    arMatrix.m_pEntry[2].z = 1.0f - (fXX + fYY);
}

inline NiPoint3 UnitCross(const NiPoint3& arLeft, const NiPoint3& arRight)
{
    NiPoint3 kCross(arLeft.y * arRight.z - arLeft.z * arRight.y,
                    arLeft.z * arRight.x - arLeft.x * arRight.z,
                    arLeft.x * arRight.y - arLeft.y * arRight.x);
    const float fLength = kCross.Length();
    if (fLength > 1e-06f)
        return kCross * (1.0f / fLength);
    else
        return NiPoint3(0.0f, 0.0f, 0.0f);
}

struct NiTransform {
    NiMatrix3 m_Rotate;      // 0x0
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

class NiNode;

class NiUpdateData {
public:
    NiUpdateData(float afTime = 0.0f, uint64_t auiFlags = 0) : fTime(afTime), pCamera(0), uiFlags(auiFlags), uiRenderObjects(0) {}

    float fTime;                 // 0x0
    NiCamera* pCamera;           // 0x8
    uint64_t uiFlags;            // 0x10
    uint32_t uiRenderObjects;    // 0x18
};

class NiAVObject : public NiRefObject {
public:
    void Update(NiUpdateData& arData);

    uint64_t uiUnk10;        // 0x10
    uint64_t uiUnk18;        // 0x18
    uint64_t uiUnk20;        // 0x20
    NiNode* m_pkParent;      // 0x28
    NiTransform m_kLocal;    // 0x30
    NiTransform m_kWorld;    // 0x70
};

class NiNode : public NiAVObject {};

class BSUtilities {
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryCore, bool abDontAttach);
};

float ClampAngle(float afAngle);

class Actor {
public:
    virtual ~Actor();
    virtual void UnresolvedSlot001(); virtual void UnresolvedSlot002(); virtual void UnresolvedSlot003(); virtual void UnresolvedSlot004();
    virtual void UnresolvedSlot005(); virtual void UnresolvedSlot006(); virtual void UnresolvedSlot007(); virtual void UnresolvedSlot008(); virtual void UnresolvedSlot009();
    virtual void UnresolvedSlot010(); virtual void UnresolvedSlot011(); virtual void UnresolvedSlot012(); virtual void UnresolvedSlot013(); virtual void UnresolvedSlot014();
    virtual void UnresolvedSlot015(); virtual void UnresolvedSlot016(); virtual void UnresolvedSlot017(); virtual void UnresolvedSlot018(); virtual void UnresolvedSlot019();
    virtual void UnresolvedSlot020(); virtual void UnresolvedSlot021(); virtual void UnresolvedSlot022(); virtual void UnresolvedSlot023(); virtual void UnresolvedSlot024();
    virtual void UnresolvedSlot025(); virtual void UnresolvedSlot026(); virtual void UnresolvedSlot027(); virtual void UnresolvedSlot028(); virtual void UnresolvedSlot029();
    virtual void UnresolvedSlot030(); virtual void UnresolvedSlot031(); virtual void UnresolvedSlot032(); virtual void UnresolvedSlot033(); virtual void UnresolvedSlot034();
    virtual void UnresolvedSlot035(); virtual void UnresolvedSlot036(); virtual void UnresolvedSlot037(); virtual void UnresolvedSlot038(); virtual void UnresolvedSlot039();
    virtual void UnresolvedSlot040(); virtual void UnresolvedSlot041(); virtual void UnresolvedSlot042(); virtual void UnresolvedSlot043(); virtual void UnresolvedSlot044();
    virtual void UnresolvedSlot045(); virtual void UnresolvedSlot046(); virtual void UnresolvedSlot047(); virtual void UnresolvedSlot048(); virtual void UnresolvedSlot049();
    virtual void UnresolvedSlot050(); virtual void UnresolvedSlot051(); virtual void UnresolvedSlot052(); virtual void UnresolvedSlot053(); virtual void UnresolvedSlot054();
    virtual void UnresolvedSlot055(); virtual void UnresolvedSlot056(); virtual void UnresolvedSlot057(); virtual void UnresolvedSlot058(); virtual void UnresolvedSlot059();
    virtual void UnresolvedSlot060(); virtual void UnresolvedSlot061(); virtual void UnresolvedSlot062(); virtual void UnresolvedSlot063(); virtual void UnresolvedSlot064();
    virtual void UnresolvedSlot065(); virtual void UnresolvedSlot066(); virtual void UnresolvedSlot067(); virtual void UnresolvedSlot068(); virtual void UnresolvedSlot069();
    virtual void UnresolvedSlot070(); virtual void UnresolvedSlot071(); virtual void UnresolvedSlot072(); virtual void UnresolvedSlot073(); virtual void UnresolvedSlot074();
    virtual void UnresolvedSlot075(); virtual void UnresolvedSlot076(); virtual void UnresolvedSlot077(); virtual void UnresolvedSlot078(); virtual void UnresolvedSlot079();
    virtual void UnresolvedSlot080(); virtual void UnresolvedSlot081(); virtual void UnresolvedSlot082(); virtual void UnresolvedSlot083(); virtual void UnresolvedSlot084();
    virtual void UnresolvedSlot085(); virtual void UnresolvedSlot086(); virtual void UnresolvedSlot087(); virtual void UnresolvedSlot088(); virtual void UnresolvedSlot089();
    virtual void UnresolvedSlot090(); virtual void UnresolvedSlot091(); virtual void UnresolvedSlot092(); virtual void UnresolvedSlot093(); virtual void UnresolvedSlot094();
    virtual void UnresolvedSlot095(); virtual void UnresolvedSlot096(); virtual void UnresolvedSlot097(); virtual void UnresolvedSlot098(); virtual void UnresolvedSlot099();
    virtual void UnresolvedSlot100(); virtual void UnresolvedSlot101(); virtual void UnresolvedSlot102(); virtual void UnresolvedSlot103(); virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105(); virtual void UnresolvedSlot106(); virtual void UnresolvedSlot107(); virtual void UnresolvedSlot108(); virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110(); virtual void UnresolvedSlot111(); virtual void UnresolvedSlot112(); virtual void UnresolvedSlot113(); virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115(); virtual void UnresolvedSlot116(); virtual void UnresolvedSlot117(); virtual void UnresolvedSlot118(); virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120(); virtual void UnresolvedSlot121(); virtual void UnresolvedSlot122(); virtual void UnresolvedSlot123(); virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125(); virtual void UnresolvedSlot126(); virtual void UnresolvedSlot127(); virtual void UnresolvedSlot128(); virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130(); virtual void UnresolvedSlot131(); virtual void UnresolvedSlot132(); virtual void UnresolvedSlot133(); virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135(); virtual void UnresolvedSlot136(); virtual void UnresolvedSlot137(); virtual void UnresolvedSlot138(); virtual void UnresolvedSlot139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460, TESObjectREFR::Get3D)
    virtual void UnresolvedSlot141(); virtual void UnresolvedSlot142(); virtual void UnresolvedSlot143(); virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145(); virtual void UnresolvedSlot146(); virtual void UnresolvedSlot147(); virtual void UnresolvedSlot148(); virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150(); virtual void UnresolvedSlot151(); virtual void UnresolvedSlot152(); virtual void UnresolvedSlot153(); virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155(); virtual void UnresolvedSlot156(); virtual void UnresolvedSlot157(); virtual void UnresolvedSlot158(); virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160(); virtual void UnresolvedSlot161(); virtual void UnresolvedSlot162(); virtual void UnresolvedSlot163(); virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165(); virtual void UnresolvedSlot166(); virtual void UnresolvedSlot167(); virtual void UnresolvedSlot168(); virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170(); virtual void UnresolvedSlot171(); virtual void UnresolvedSlot172(); virtual void UnresolvedSlot173(); virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175(); virtual void UnresolvedSlot176(); virtual void UnresolvedSlot177(); virtual void UnresolvedSlot178(); virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180(); virtual void UnresolvedSlot181(); virtual void UnresolvedSlot182(); virtual void UnresolvedSlot183(); virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185(); virtual void UnresolvedSlot186(); virtual void UnresolvedSlot187(); virtual void UnresolvedSlot188(); virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190(); virtual void UnresolvedSlot191(); virtual void UnresolvedSlot192(); virtual void UnresolvedSlot193(); virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195(); virtual void UnresolvedSlot196(); virtual void UnresolvedSlot197(); virtual void UnresolvedSlot198();
    virtual float GetHeading() const;   // slot 199 (+0x638, Actor override)

    bool UseScreenSpaceMovement() const;
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    BSHandleRefObject kHandleRefObject;   // 0x20 (the BSHandleRefObject base)
};

class PlayerCharacter {
public:
    void UpdateISM(unsigned short ausIndex, float afStrength);
};

extern PlayerCharacter* pPlayer_2;   // the player

class TESCameraState;

class TESCamera {
public:
    virtual ~TESCamera();
    bool GetCameraRoot(NiPointer<NiNode>& arRoot);

    float fRotationX;           // 0x8
    float fRotationY;           // 0xc
    NiPoint3 kTranslation;      // 0x10
    float fZoom;                // 0x1c
    NiNode* pCameraRoot;        // 0x20
    TESCameraState* pCurrentState;   // 0x28
    bool bEnabled;              // 0x30
};

class PlayerCamera : public TESCamera {
public:
    static PlayerCamera* GetSingleton();
    void UpdateTargetLooking();
    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
    NiQuaternion ApplyCameraShake(const NiQuaternion& arRotation);

    uint64_t uiUnk38[38];          // 0x38
    float fWorldFOV;               // 0x168
    float fFirstPersonFOV;         // 0x16c
    float fUnk170;                 // 0x170
    float fUnk174;                 // 0x174
    float fUnk178;                 // 0x178
    float fFOVAnimatorAdjust;      // 0x17c
    float fCollisionDistPercent;   // 0x180
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // PlayerCamera::pinstanceS
inline PlayerCamera* PlayerCamera::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_PlayerCamera; }

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void UnresolvedSlot01();
    virtual void UnresolvedSlot02();
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void Begin();
    virtual void End();
    virtual void Update(BSTSmartPointer<TESCameraState>& arNextState);
    virtual void GetRotation(NiQuaternion& arRotation);
    virtual void GetTranslation(NiPoint3& arTranslation);
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    TESCamera* camera;   // 0x18
    uint32_t stateID;    // 0x20
    uint32_t uiUnk24;    // 0x24
};


class ThirdPersonState : public TESCameraState {
public:
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UpdateRotation();   // slot 20

protected:
    void UpdateAnimationDelta(NiPoint3& arTranslation, NiMatrix3& arRotation);
    void UpdateTranslation(const NiMatrix3& arRotation, NiAVObject* apTargetBone);
    bool CameraParentUpdate(NiAVObject* apCameraParent);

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
    void* AnimatedBoneName;                 // 0xc8 (BSFixedString)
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

class FurnitureCameraState : public ThirdPersonState {
public:
    virtual void Update(BSTSmartPointer<TESCameraState>& arNextState);

protected:
    void GetTranslation(NiPoint3& arTranslation, const NiMatrix3& arRotation) const;

public:
    float fOrigSittingHeading;          // 0x138
    NiPoint3 FocusTranslate;            // 0x13c
    float fZoom;                        // 0x148
    float fPitch;                       // 0x14c
    float fYaw;                         // 0x150
    bool bIgnoreFurnitureEnterStop;     // 0x154
    bool bUseCurrentHeading;            // 0x155
    bool bPrevAllowAutoVanity;          // 0x156
};

extern SettingT<INISettingCollection> bApplyCameraNodeAnimations_G;
extern const float BSSceneGraph_fDefault1stPersonFOV_uValue_str;          // furniture camera world FOV
extern const NiPoint3 NiPoint3_ZERO;       // NiPoint3::ZERO
extern const NiPoint3 NiPoint3_UNIT_Z;       // NiPoint3::UNIT_Z
extern const NiMatrix3 NiMatrix3_IDENTITY;      // NiMatrix3::IDENTITY
extern const NiQuaternion NiQuaternion_IDENTITY;   // NiQuaternion::IDENTITY

// src: PC_PDB_2019 0x1412461e0
// Update's function-local static camTarget: the object, its guard and its atexit thunk
extern BSFixedString camTarget_FurnitureCameraState;
extern unsigned int S2_FurnitureCameraState;
void __cdecl atexit_FurnitureCameraState_Update_camTarget();

void FurnitureCameraState::Update(BSTSmartPointer<TESCameraState>&)
{
    PlayerCamera::GetSingleton()->fWorldFOV = BSSceneGraph_fDefault1stPersonFOV_uValue_str;
    static_cast<PlayerCamera*>(camera)->UpdateTargetLooking();
    UpdateRotation();

    NiQuaternion newRotation;
    GetRotation(newRotation);
    NiMatrix3 newRotMatrix;
    newRotation.ToRotation(newRotMatrix);
    NiPoint3 newPosition;

    NiPointer<Actor> sptarget;
    if (bApplyCameraNodeAnimations_G.uValue.b && static_cast<PlayerCamera*>(camera)->GetCameraTarget(sptarget)) {
        Translation = NiPoint3_ZERO;
        UpdateAnimationDelta(Translation, newRotMatrix);
        Rotation.FromRotation(newRotMatrix);
        UpdateTranslation(newRotMatrix, 0);

        if (!(S2_FurnitureCameraState & 1)) {

            S2_FurnitureCameraState |= 1;

            ::new (&camTarget_FurnitureCameraState) BSFixedString("CamTarget");

            atexit(atexit_FurnitureCameraState_Update_camTarget);

        }

        BSFixedString& camTarget = camTarget_FurnitureCameraState;
        NiAVObject* pcamTarget = BSUtilities::GetObjectByName(sptarget->Get3D(), camTarget, true, true);
        if (pcamTarget) {
            NiNode* pparent = pcamTarget->m_pkParent;
            if (pparent) {
                if (bFreeRotationEnabled) {
                    NiMatrix3 rotParent;
                    rotParent.FromEulerAnglesXYZ(0.0f, 0.0f, ClampAngle(FreeRotation.x - sptarget->GetHeading()));
                    pparent->m_kLocal.m_Rotate = rotParent;
                } else {
                    pparent->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
                }

                if (PlayerCamera::GetSingleton()->fCollisionDistPercent == 1.0f) {
                    pparent->m_kLocal.m_Translate = NiPoint3_ZERO;
                } else {
                    float fPercent = PlayerCamera::GetSingleton()->fCollisionDistPercent;
                    if (fPercent > 1.0f)
                        fPercent = 1.0f;
                    else if (fPercent < 0.5f)
                        fPercent = 0.5f;
                    fPercent -= 1.0f;
                    NiPoint3 offset(pcamTarget->m_kLocal.m_Translate.x, pcamTarget->m_kLocal.m_Translate.y, 0.0f);
                    offset.x *= fPercent;
                    offset.y *= fPercent;
                    if (sptarget->UseScreenSpaceMovement()) {
                        NiMatrix3 rot;
                        rot.FromEulerAnglesXYZ(0.0f, 0.0f, FreeRotation.x - sptarget->GetHeading());
                        offset = rot * offset;
                    }
                    pparent->m_kLocal.m_Translate = offset;
                    NiUpdateData updateData(0.0f, 0x200);
                    pparent->Update(updateData);
                }

                if (p3rdPersonCameraObj)
                    fCameraHeightAdjust = p3rdPersonCameraObj->m_kLocal.m_Translate.z - pcamTarget->m_kLocal.m_Translate.z;
            }

            CameraParentUpdate(pcamTarget);

            const NiPoint3 kUp = NiPoint3_UNIT_Z;
            NiPoint3 dir = Translation;
            dir -= pcamTarget->m_kWorld.m_Translate;
            dir.Unitize();
            NiPoint3 right;
            right = UnitCross(kUp, dir);
            NiPoint3 up;
            up = UnitCross(dir, right);
            NiMatrix3 rot(right, -dir, up);

            newRotation = NiQuaternion_IDENTITY;
            newRotation = static_cast<PlayerCamera*>(camera)->ApplyCameraShake(newRotation);
            newRotation.ToRotation(newRotMatrix);
            NiPoint3 unused;
            UpdateAnimationDelta(unused, newRotMatrix);
            NiMatrix3 resultRot = newRotMatrix * rot;
            newRotMatrix = resultRot;
        }
        newPosition = Translation;
    } else {
        GetTranslation(newPosition, newRotMatrix);
    }

    if (p3rdPersonFOVControl) {
        const float fISMIndex = p3rdPersonFOVControl->m_kLocal.m_Translate.x;
        const float fISMStrength = p3rdPersonFOVControl->m_kLocal.m_Translate.y;
        static_cast<PlayerCamera*>(camera)->fFOVAnimatorAdjust = p3rdPersonFOVControl->m_kLocal.m_Translate.z;
        pPlayer_2->UpdateISM(static_cast<unsigned short>(fISMIndex), fISMStrength);
    }

    NiPointer<NiNode> spcameraRoot;
    if (camera->GetCameraRoot(spcameraRoot)) {
        spcameraRoot->m_kLocal.m_Rotate = newRotMatrix;
        spcameraRoot->m_kLocal.m_Translate = newPosition;
        NiUpdateData update;
        spcameraRoot->Update(update);
    }
}
}   // namespace ns_FurnitureCameraState_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
