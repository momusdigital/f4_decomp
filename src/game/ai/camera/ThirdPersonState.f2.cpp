// Functions of game/ai/camera/ThirdPersonState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <float.h>
#include <stdlib.h>
#include "BSPointerHandle.h"
#include <math.h>
#include <xmmintrin.h>
#include "shared/TESCamera.h"
#include "shared/NiQuaternion.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "types/NiNode.h"
#include "types/NiCamera.h"
#include "types/PlayerControls.h"
#include "types/bhkWorld.h"

// @f4 0x1412523e0  game/ai/camera/ThirdPersonState.cpp:1161
namespace ns_ThirdPersonState_HandleEvent {


class InputEvent
{
public:
    virtual ~InputEvent();                            // 0x00
    virtual bool HasIDCode() const;                   // 0x08
    virtual const BSFixedString* QUserEvent() const;  // 0x10
    int eDevice;             // 0x08
    int iDeviceID;           // 0x0c
    int eEventType;          // 0x10
    char pad_014[4];         // 0x14
    InputEvent* pNext;       // 0x18
    unsigned int uiTimeCode; // 0x20
    int eHandled;            // 0x24
};

class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent; // 0x28
    int iIDCode;                // 0x30
    bool bDisabled;             // 0x34
    char pad_035[3];            // 0x35
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;        // 0x38
    float fHeldDownSecs; // 0x3c
};


class TESCameraState
{
public:
    virtual ~TESCameraState();  // 0x00
    char pad_008[0x10];         // 0x08
    TESCamera* rCamera;         // 0x18
    unsigned int uiID;          // 0x20
    char pad_024[4];            // 0x24
};

class NiAVObject;
class NiNode;
class ThirdPersonState : public TESCameraState
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);  // src: PC_PDB_2019 0x1412523e0
    NiQuaternion Rotation;                 // 0x28
    NiQuaternion AnimationRotation;        // 0x38
    NiPoint3 Translation;                  // 0x48
    NiPoint3 PreCollisionTranslation;      // 0x54
    NiPoint3 TargetShoulderOffset;         // 0x60
    NiPoint3 CurrentShoulderOffset;        // 0x6c
    NiPoint3 AnimationTranslation;         // 0x78
    NiPoint3 LastTranslation;              // 0x84
    NiPoint3 RootOffset;                   // 0x90
    NiPoint3 SideOffsetCollisionBlend;     // 0x9c
    NiPoint3 NearestHit;                   // 0xa8
    NiPoint3 NearestHitDir;                // 0xb4
    NiPoint2 FreeRotation;                 // 0xc0
    BSFixedString AnimatedBoneName;        // 0xc8
    NiAVObject* p3rdPersonCameraObj;             // 0xd0
    NiNode* p3rdPersonFOVControl;            // 0xd8
    NiAVObject* spAnimatedBone;                  // 0xe0
    float fTargetZoomOffset;               // 0xe8
    float fCurrentZoomOffset;              // 0xec
    float fTargetYaw;                      // 0xf0
    float fCurrentYaw;                     // 0xf4
    float fCameraHeightAdjust;             // 0xf8
    float fSavedZoomOffset;                // 0xfc
    float fPitchZoomOffset;                // 0x100
    float fZoomChange;                     // 0x104
    NiPoint2 _StartTogglePOVFreeRot;       // 0x108
    float fCollisionRecoveryFactor;        // 0x110
    float fSavedCollisionPercent;          // 0x114
    float fAnimationBlend;                 // 0x118
    float fAnimationBlendDirection;        // 0x11c
    float fSearchDistanceBlend;            // 0x120
    float fSearchLastCameraYaw;            // 0x124
    bool bFreeRotationEnabled;             // 0x128
    bool bZoomingInto1st;                  // 0x129
    bool bShow3rdPersonModel;              // 0x12a
    bool bPreserveRotation;                // 0x12b
    bool bAnimatorMode;                    // 0x12c
    bool bApplyOffsets;                    // 0x12d
    bool bTogglePOVPressRegistered;        // 0x12e
    bool bWasUsingScreenSpaceLastFrame;    // 0x12f
    bool bIronSights;                      // 0x130
};

// PlayerControls::Data for the two flags this function reads.
struct PlayerControlsData
{
    char pad_000[0x8a];        // 0x00
    bool bTogglePOV;           // 0x8a
    bool bVanityModeEnabled;   // 0x8b
};

// The actor's state block at +0x130 (bits 21..24 are its knock state).
struct PlayerObject
{
    char pad_000[0x130];
    unsigned int uiKnockStateFlags;
};

extern BSFixedString UserEvents_QTogglePOV_TogglePOVStr;   // UserEvents::TogglePOVStr
extern unsigned int UserEvents_QTogglePOV_local_static_guard;    // its local static guard
extern PlayerControlsData* BSTSingletonSDMBase_pinstanceS_PlayerControls;  // PlayerControls::pinstanceS
extern PlayerObject* pPlayer_2;        // pPlayer.m_pObject
extern const NiPoint2 NiPoint2_ZERO;       // NiPoint2::ZERO
extern float fTogglePOVDelay_uValue_str;                // fTogglePOVDelay
extern float f1st3rdSwitchDelay_G_uValue_str;                // f1st3rdSwitchDelay_G
extern float fMinCurrentZoom_G_uValue_str;                // fMinCurrentZoom_G
extern float fMouseWheelZoomIncrement_G_uValue_str;                // fMouseWheelZoomIncrement_G
extern unsigned char bReturnTo1stPersonFromVanity_uValue_str;        // bReturnTo1stPersonFromVanity

void atexit_UserEvents_QTogglePOV_TogglePOVStr();                      // dynamic atexit destructor for TogglePOVStr
void* BSFixedString_ctor_char(void* apThis, const char* apString);  // BSFixedString::BSFixedString
BSFixedString* UserEvents_QZoomIn();             // UserEvents::QZoomIn
BSFixedString* UserEvents_QZoomOut();             // UserEvents::QZoomOut
bool PlayerControls_QAllowChangePOV(PlayerControlsData* pControls);  // PlayerControls::QAllowChangePOV
void PlayerCamera_Force1stPerson(void* pCamera);         // PlayerCamera::Force1stPerson
void ThirdPersonState_Set1stPersonSittingValues(ThirdPersonState* apState);  // ThirdPersonState::Set1stPersonSittingValues

void ThirdPersonState::HandleEvent(const ButtonEvent* apEvent)
{
    if ((UserEvents_QTogglePOV_local_static_guard & 1) == 0)
    {
        UserEvents_QTogglePOV_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QTogglePOV_TogglePOVStr, "TogglePOV");
        atexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }

    if (apEvent->QUserEvent()->pData == UserEvents_QTogglePOV_TogglePOVStr.pData)
    {
        if (apEvent->fValue == 0.0f || apEvent->fHeldDownSecs != 0.0f)
        {
            if (this->bTogglePOVPressRegistered && apEvent->fValue == 0.0f)
            {
                if (apEvent->fHeldDownSecs >= fTogglePOVDelay_uValue_str && BSTSingletonSDMBase_pinstanceS_PlayerControls->bVanityModeEnabled)
                {
                    if ((this->fZoomChange == 0.0f
                            && this->_StartTogglePOVFreeRot.x == this->FreeRotation.x
                            && this->_StartTogglePOVFreeRot.y == this->FreeRotation.y)
                        || (bReturnTo1stPersonFromVanity_uValue_str && apEvent->fHeldDownSecs > f1st3rdSwitchDelay_G_uValue_str))
                    {
                        if ((pPlayer_2->uiKnockStateFlags & 0x1E00000) == 0
                            && PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls))
                        {
                            const NiPoint2 kMaxRotation = { FLT_MAX, FLT_MAX };
                            this->fSavedZoomOffset = this->fCurrentZoomOffset;
                            this->fTargetZoomOffset = fMinCurrentZoom_G_uValue_str;
                            this->_StartTogglePOVFreeRot = kMaxRotation;
                            this->bZoomingInto1st = true;
                            this->fZoomChange = FLT_MAX;
                        }
                    }
                    if (!this->bFreeRotationEnabled)
                        this->FreeRotation = NiPoint2_ZERO;
                }
            }
        }
        else
        {
            const NiPoint2 freeRotation = this->FreeRotation;
            this->fZoomChange = 0.0f;
            this->bTogglePOVPressRegistered = true;
            this->_StartTogglePOVFreeRot = freeRotation;
        }

        if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
            this->bTogglePOVPressRegistered = false;
    }
    else if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f)
    {
        const BSFixedString* pZoomIn = UserEvents_QZoomIn();
        const BSFixedString* pZoomOut;
        if (apEvent->QUserEvent()->pData == pZoomIn->pData
            || (pZoomOut = UserEvents_QZoomOut(), apEvent->QUserEvent()->pData == pZoomOut->pData))
        {
            if (!BSTSingletonSDMBase_pinstanceS_PlayerControls->bTogglePOV
                && !this->bAnimatorMode
                && !this->bZoomingInto1st
                && PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls))
            {
                const BSFixedString* pZoomInEvent = UserEvents_QZoomIn();
                if (apEvent->QUserEvent()->pData != pZoomInEvent->pData
                    || fMinCurrentZoom_G_uValue_str < this->fCurrentZoomOffset
                    || (pPlayer_2->uiKnockStateFlags & 0x1E00000) != 0)
                {
                    const BSFixedString* pZoomInCheck = UserEvents_QZoomIn();
                    this->fTargetZoomOffset += (apEvent->QUserEvent()->pData == pZoomInCheck->pData ? -1.0f : 1.0f)
                        * fMouseWheelZoomIncrement_G_uValue_str;
                    if (this->fTargetZoomOffset > 1.0f)
                        this->fTargetZoomOffset = 1.0f;
                    else if (this->fTargetZoomOffset < fMinCurrentZoom_G_uValue_str)
                        this->fTargetZoomOffset = fMinCurrentZoom_G_uValue_str;
                }
                else
                {
                    TESCamera* rCamera = this->rCamera;
                    this->fSavedZoomOffset = fMinCurrentZoom_G_uValue_str;
                    PlayerCamera_Force1stPerson(rCamera);
                    ThirdPersonState_Set1stPersonSittingValues(this);
                }
            }
        }
    }
}
}   // namespace ns_ThirdPersonState_HandleEvent

// @f4 0x1412531f0  game/ai/camera/ThirdPersonState.cpp:811
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ThirdPersonState_UpdateOffsets {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSCameraFOVControl;


class PlayerCamera : public TESCamera {
public:
    void Force1stPerson();
};

class TESCameraState {
public:
    virtual ~TESCameraState();

    bool inputEventHandlingEnabled;   // 0x8
    uint32_t refCount;                // 0xc
    uint64_t uiUnk10;                 // 0x10
    TESCamera* camera;                // 0x18
    uint32_t stateID;                 // 0x20
    uint32_t uiUnk24;                 // 0x24
};

class ThirdPersonState : public TESCameraState {
protected:
    void UpdateOffsets();
    void Set1stPersonSittingValues();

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
    BSFixedString AnimatedBoneName;         // 0xc8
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

class VATS {
public:
    float GetPlayerUpdateMult() const;
};


class TESObjectREFR;

class AIProcess {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentFurniture() const;   // AIProcess::GetOccupiedFurniture
};

class TESObjectREFR {
public:
    void SetAngleOnReferenceZ(float afAngle);
};

class PlayerCharacter : public TESObjectREFR {
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

extern float appTimer_fDelta;              // frame time
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern PlayerCharacter* pPlayer_2;
extern float f3rdPersonAimDollySpeed_uValue_str;              // iron sights speed
extern float fMouseWheelZoomSpeed_G_uValue_str;              // zoom speed
extern float fShoulderDollySpeed_G_uValue_str;              // shoulder offset speed
extern float fMinCurrentZoom_G_uValue_str;              // zoom into 1st threshold
extern float real_3fc90fdb;              // PI
extern float fChaseCameraSpeed_G_uValue_str;              // yaw speed
extern float TWOPI_ThirdPersonState;              // 2PI
extern float fChaseCameraMaxAngle_G_uValue_str;
extern float DEG_TO_RAD_ThirdPersonState;

// src: PC_PDB_2019 0x1412531f0
void ThirdPersonState::UpdateOffsets()
{
    if (fCurrentZoomOffset != fTargetZoomOffset) {
        const float fSpeed = bIronSights ? f3rdPersonAimDollySpeed_uValue_str : fMouseWheelZoomSpeed_G_uValue_str;
        const float fFrameTime = appTimer_fDelta;
        const float fStep = fFrameTime * fSpeed * BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult();
        if (fabsf(fStep) > fabsf(fTargetZoomOffset - fCurrentZoomOffset))
            fCurrentZoomOffset = fTargetZoomOffset;
        else if (fTargetZoomOffset < fCurrentZoomOffset)
            fCurrentZoomOffset -= fStep;
        else
            fCurrentZoomOffset += fStep;
    }

    if (fCurrentYaw != fTargetYaw) {
        const float fPI = real_3fc90fdb;
        const float fStep = fChaseCameraSpeed_G_uValue_str * appTimer_fDelta;
        const float f2PI = TWOPI_ThirdPersonState;
        if (fCurrentYaw - fTargetYaw > fPI)
            fTargetYaw += f2PI;
        else if (fTargetYaw - fCurrentYaw > fPI)
            fTargetYaw -= f2PI;

        if (fabsf(fStep) > fabsf(fTargetYaw - fCurrentYaw))
            fCurrentYaw = fTargetYaw;
        else if (fTargetYaw < fCurrentYaw)
            fCurrentYaw -= fStep;
        else
            fCurrentYaw += fStep;

        const float fMax = DEG_TO_RAD_ThirdPersonState * fChaseCameraMaxAngle_G_uValue_str;
        if (fabsf(fTargetYaw - fCurrentYaw) > fMax) {
            if (fTargetYaw < fCurrentYaw)
                fCurrentYaw = fTargetYaw + fMax;
            else if (fTargetYaw > fCurrentYaw)
                fCurrentYaw = fTargetYaw - fMax;
        }

        if (f2PI >= 0.0f) {
            if (fCurrentYaw > f2PI)
                fCurrentYaw = fmodf(fCurrentYaw, f2PI);
            else if (fCurrentYaw < 0.0f)
                fCurrentYaw = fmodf(fCurrentYaw, f2PI) + f2PI;
        }
    }

    if (CurrentShoulderOffset != TargetShoulderOffset) {
        float fSpeed = bIronSights ? f3rdPersonAimDollySpeed_uValue_str : fShoulderDollySpeed_G_uValue_str;
        NiPoint3 kStep = (TargetShoulderOffset - CurrentShoulderOffset) * fSpeed * appTimer_fDelta;
        NiPoint3 kDiff = TargetShoulderOffset - CurrentShoulderOffset;
        if (kStep.x * kStep.x + kStep.y * kStep.y + kStep.z * kStep.z > kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z)
            CurrentShoulderOffset = TargetShoulderOffset;
        else
            CurrentShoulderOffset += kStep;
    }

    if (bZoomingInto1st && fCurrentZoomOffset <= fMinCurrentZoom_G_uValue_str) {
        if (BSTSingletonSDMBase_pinstanceS_PlayerControls->QAllowChangePOV()) {
            AIProcess* pProcess = pPlayer_2->pCurrentProcess;
            if (pProcess && !pProcess->GetCurrentFurniture().iBits) {
                if (bFreeRotationEnabled)
                    pPlayer_2->SetAngleOnReferenceZ(FreeRotation.x);
                else
                    pPlayer_2->SetAngleOnReferenceZ(fCurrentYaw);
            }
            static_cast<PlayerCamera*>(camera)->Force1stPerson();
            Set1stPersonSittingValues();
        } else {
            bZoomingInto1st = false;
        }
    }
}
}   // namespace ns_ThirdPersonState_UpdateOffsets
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1412548d0  game/ai/camera/ThirdPersonState.cpp:583
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ThirdPersonState_SearchForClosestCollisionPoint {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS




class TESCameraState {
public:
    virtual ~TESCameraState();

    bool inputEventHandlingEnabled;   // 0x8
    uint32_t refCount;                // 0xc
    uint64_t uiUnk10;                 // 0x10
    TESCamera* camera;                // 0x18
    uint32_t stateID;                 // 0x20
    uint32_t uiUnk24;                 // 0x24
};

class ThirdPersonState : public TESCameraState {
protected:
    void SearchForClosestCollisionPoint(NiPoint3& arCasterOrigin, const NiPoint3& arTargetAngles, bhkWorld* apWorld, float& arClosestDistance, NiPoint3& arClosestPosition);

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
    BSFixedString AnimatedBoneName;         // 0xc8
    NiAVObject* p3rdPersonCameraObj;        // 0xd0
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

namespace CameraCaster {
    bool CastRay(bhkWorld* apWorld, const NiPoint3& arStart, NiPoint3& arEnd);
}

namespace BSRandom {
    float Float(float afMin, float afMax);
}

class BSNavmeshMath {
public:
    static float DistanceFromSegment(const NiPoint3& arPoint, const NiPoint3& arStart, const NiPoint3& arEnd, bool* apOnSegment, NiPoint3* apClosestPoint);
};

extern NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

// CalcCameraDistanceFromSearchHitPoint (same file, defined before its caller)
float CalcCameraDistanceFromSearchHitPoint_NiPoint3_float(const NiPoint3& arCasterOrigin, const NiPoint3& arCameraPos, const NiPoint3& arCameraDir, float afCameraDist, const NiPoint3& arHitPoint)
{
    NiPoint3 closestPoint = NiPoint3_ZERO;
    const float fDistFromSegment = BSNavmeshMath::DistanceFromSegment(arHitPoint, arCasterOrigin, arCameraPos, 0, &closestPoint);
    NiPoint3 hitDir = arHitPoint - arCasterOrigin;
    hitDir.Unitize();
    float fDot = hitDir.x * arCameraDir.x + hitDir.y * arCameraDir.y + hitDir.z * arCameraDir.z;
    const float fClosestDist = (closestPoint - arCasterOrigin).Length();
    if (fDot < 0.0f)
        fDot = 0.0f;
    float fExtra = 0.0f;
    if (fDistFromSegment >= 15.0f)
        fExtra = fDistFromSegment - 15.0f;
    return (fClosestDist - 15.0f) * fDot + (1.0f - fDot) * afCameraDist + fExtra * 1.7f;
}

inline float CalcCameraDistanceFromSearchHitPoint(const NiPoint3& arCasterOrigin, const NiPoint3& arCameraPos, const NiPoint3& arCameraDir, float afCameraDist, const NiPoint3& arHitPoint)
{
    return CalcCameraDistanceFromSearchHitPoint_NiPoint3_float(arCasterOrigin, arCameraPos, arCameraDir, afCameraDist, arHitPoint);
}

extern float appTimer_fDelta;   // frame time

// keeps an angle inside [afMin, afMax]
inline float WrapAngle(float afAngle, float afMin, float afMax)
{
    if (afAngle > afMax)
        return fmodf(afAngle - afMin, afMax - afMin) + afMin;
    if (afAngle < afMin)
        return fmodf(afAngle - afMin, afMax - afMin) + afMax;
    return afAngle;
}

// src: PC_PDB_2019 0x1412548d0
void ThirdPersonState::SearchForClosestCollisionPoint(NiPoint3& arCasterOrigin, const NiPoint3& arTargetAngles, bhkWorld* apWorld, float& arClosestDistance, NiPoint3& arClosestPosition)
{
    NiPoint3 playerToCameraDir = Translation - arCasterOrigin;
    const float fCameraDist = playerToCameraDir.UnitizeGetLength();
    uint32_t uiNumHits = 0;
    float hitDistances[3];
    NiPoint3 hits[3];
    NiPoint3 dirs[3];
    if ((LastTranslation - playerToCameraDir).Length() > 0.01f) {
        LastTranslation = playerToCameraDir;
        const float fMinYaw = arTargetAngles.z - 0.3f;
        const float fMaxYaw = arTargetAngles.z + 3.7f;
        const float fMinPitch = arTargetAngles.x - 0.2f;
        const float fMaxPitch = arTargetAngles.x + 0.2f;
        const float fCastDist = fCameraDist + 8.0f;
        dirs[0] = NearestHitDir;
        for (uint32_t i = 1; i < 3; ++i) {
            const float fYaw = BSRandom::Float(fMinYaw, fMaxYaw);
            const float fPitch = BSRandom::Float(fMinPitch, fMaxPitch);
            const float fCosPitch = cosf(fPitch);
            dirs[i] = NiPoint3(sinf(fYaw) * fCosPitch, cosf(fYaw) * fCosPitch, sinf(fPitch));
        }
        for (uint32_t i = 0; i < 3; ++i) {
            NiPoint3 castPos = arCasterOrigin + dirs[i] * fCastDist;
            if (CameraCaster::CastRay(apWorld, arCasterOrigin, castPos))
                hits[uiNumHits++] = castPos;
        }
        for (uint32_t i = 0; i < uiNumHits; ++i)
            hitDistances[i] = CalcCameraDistanceFromSearchHitPoint(arCasterOrigin, Translation, playerToCameraDir, fCameraDist, hits[i]);
    }
    arClosestDistance = CalcCameraDistanceFromSearchHitPoint(arCasterOrigin, Translation, playerToCameraDir, fCameraDist, NearestHit);
    for (uint32_t i = 0; i < uiNumHits; ++i) {
        const float fHitDistance = hitDistances[i];
        if (fHitDistance < arClosestDistance) {
            arClosestDistance = fHitDistance;
            NearestHit = hits[i];
            NearestHitDir = dirs[i];
        }
    }

    float fYawDelta = fCurrentYaw - fSearchLastCameraYaw;
    fYawDelta = WrapAngle(fYawDelta, -3.1415927f, 3.1415927f);
    float fYawBlend = fabsf(fYawDelta) * 30.0f;
    if (fYawBlend > 1.0f)
        fYawBlend = 1.0f;
    else if (fYawBlend < 0.0f)
        fYawBlend = 0.0f;
    const float fBlendSpeed = ((1.0f - fYawBlend) * 120.0f + fYawBlend * 400.0f) * appTimer_fDelta;
    if (arClosestDistance < fSearchDistanceBlend) {
        const float fMin = fSearchDistanceBlend - fBlendSpeed;
        arClosestDistance = arClosestDistance < fMin ? fMin : arClosestDistance;
    } else {
        const float fMax = fSearchDistanceBlend + fBlendSpeed;
        arClosestDistance = arClosestDistance > fMax ? fMax : arClosestDistance;
    }
    if (arClosestDistance < fCameraDist)
        arClosestPosition = arCasterOrigin + playerToCameraDir * arClosestDistance;
    else
        arClosestDistance = FLT_MAX;
    fSearchLastCameraYaw = fCurrentYaw;
}
}   // namespace ns_ThirdPersonState_SearchForClosestCollisionPoint
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1412556a0  game/ai/camera/ThirdPersonState.cpp:536
namespace ns_CalcCameraDistanceFromSearchHitPoint {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }


    float Length() const { return sqrtf(x * x + y * y + z * z); }
    float Dot(const NiPoint3& rhs) const { return x * rhs.x + y * rhs.y + z * rhs.z; }
    float Unitize();
};

extern const NiPoint3 NiPoint3_ZERO;
extern const float real_3f800000;
extern const float real_358637bd;
extern const float real_41700000;

inline float NiPoint3::Unitize()
{
    float fLength = Length();

    if (fLength > real_358637bd) {
        float fRecip = real_3f800000 / fLength;
        x *= fRecip;
        y *= fRecip;
        z *= fRecip;
    } else {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
        fLength = 0.0f;
    }
    return fLength;
}

class BSNavmeshMath {
public:
    static float DistanceFromSegment(const NiPoint3& aPoint, const NiPoint3& aSegmentStart, const NiPoint3& aSegmentEnd, bool* apRetInSegment, NiPoint3* apPointOnSegment);
};

// src: PC_PDB_2019 0x1412556a0
float CalcCameraDistanceFromSearchHitPoint(const NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, const NiPoint3& arPlayerToCameraDir, float aCameraDist, const NiPoint3& arHitPoint)
{
    NiPoint3 pointOnLine = NiPoint3_ZERO;
    float fDistFromLine = BSNavmeshMath::DistanceFromSegment(arHitPoint, arCasterOrigin, arCasterEnd, 0, &pointOnLine);
    NiPoint3 hitDir = arHitPoint - arCasterOrigin;
    hitDir.Unitize();

    float fDot = hitDir.Dot(arPlayerToCameraDir);
    float fLineDist = (pointOnLine - arCasterOrigin).Length();
    if (fDot < 0.0f)
        fDot = 0.0f;
    float fOffLine = 0.0f;
    if (fDistFromLine >= real_41700000)
        fOffLine = fDistFromLine - real_41700000;
    return (fLineDist - real_41700000) * fDot + (real_3f800000 - fDot) * aCameraDist + fOffLine * 1.7f;
}
}   // namespace ns_CalcCameraDistanceFromSearchHitPoint
