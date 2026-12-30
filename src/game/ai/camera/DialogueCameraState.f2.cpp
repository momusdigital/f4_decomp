// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <math.h>
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "NiPointer.h"
#include "NiAVObject.h"
#include "BSSimpleList.h"
#include "types/BGSCameraShot.h"
#include "Actor.h"
#include "types/BGSCameraPath.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/NiNode.h"

// @f4 0x14083a850  game/ai/camera/DialogueCameraState.cpp:1200
extern unsigned char atexit_UserEvents_QForward_ForwardStr[];
extern unsigned char atexit_UserEvents_QTogglePOV_TogglePOVStr[];
extern unsigned char fDialogueCameraPlayerControlsTimer_uValue_str[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_PlayerControls[];
extern unsigned char bPlayerInputThisFrame[];
extern unsigned char fPlayerControlsTimer[];
extern unsigned char UserEvents_QForward_ForwardStr[];
extern unsigned char UserEvents_QForward_local_static_guard[];
extern unsigned char UserEvents_QTogglePOV_TogglePOVStr[];
extern unsigned char UserEvents_QTogglePOV_local_static_guard[];
extern void* pPlayer_2;
extern unsigned char appTimer_fRealTimeDelta[];
extern unsigned char NiPoint2_ZERO[];
void DialogueCameraState_UpdatePlayerInput(__int64);
__int64 UserEvents_QBack(__int64);
__int64 UserEvents_QStrafeLeft(__int64);
__int64 UserEvents_QStrafeRight(__int64);
void PlayerCharacter_StopDialogueCamera(void*, bool, bool);
void ThirdPersonState_HandleEvent(__int64, __int64);
void BSFixedString_ctor_char(__int64, const char*);

void DialogueCameraState_HandleEvent_ButtonEvent(__int64 self, __int64 apEvent)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int v1007;
    __int64 v1009;
    __int64 v1023;
    __int64 v1037;
    __int64 v1038;
    __int64 v1043;
    __int64 v1052;
    float v1053;
    __int64 v1054;
    bool v1055;
    bool v1056;
    unsigned int v1072;
    unsigned int v1073;
    __int64 v1075;
    __int64 v1089;
    __int64 v1103;
    __int64 v1104;
    __int64 v1109;
    __int64 v1118;
    __int64 back;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    __int64 v1139;
    __int64 v1148;
    __int64 strafeLeft;
    __int64 v1162;
    __int64 v1163;
    __int64 v1164;
    __int64 v1169;
    __int64 v1178;
    __int64 strafeRight;
    __int64 v1192;
    __int64 v1193;
    __int64 v1194;
    __int64 v1199;
    __int64 v1208;
    float v1209;
    float v1210;
    __int64 v1211;
    __int64 v1212;
    __int64 v1213;
    __int64 v1217;
    bool v1218;
    bool v1219;
    __int64 v1233;
    __int64 v1237;
    __int64 v1238;
    unsigned char t2;
    unsigned char t15;
    v1004 = (__int64)((__int64)(apEvent));
    v1005 = (__int64)((__int64)(self));
    if ((unsigned char)*(unsigned char*)((char*)((__int64)(self)) + 302) != (unsigned char)0) {
        v1006 = (unsigned int)((int)(*(int*)UserEvents_QTogglePOV_local_static_guard));
        t2 = (unsigned char)((unsigned char)(v1006) & (unsigned char)1);
        if (t2 == (unsigned char)0) {
            v1007 = (unsigned int)(v1006 | (unsigned int)1);
            v1009 = (__int64)((__int64)UserEvents_QTogglePOV_TogglePOVStr);
            *(int*)UserEvents_QTogglePOV_local_static_guard = (int)(v1007);
            BSFixedString_ctor_char((__int64)(v1009), "TogglePOV");
            v1023 = (__int64)((__int64)atexit_UserEvents_QTogglePOV_TogglePOVStr);
            atexit((void (*)())v1023);
        }
        v1037 = (__int64)(*(__int64*)((char*)(v1004)));
        v1038 = (__int64)(v1004);
        v1043 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1037) + 16)))((__int64)(v1038));
        v1052 = (__int64)((__int64)(*(__int64*)UserEvents_QTogglePOV_TogglePOVStr));
        if ((__int64)*(__int64*)((char*)(v1043)) == v1052) {
            v1053 = (float)((float)0);
            if (!(v1053 != (float)*(float*)((char*)(v1004) + 56))) {
                if (!(v1053 > (float)*(float*)((char*)(v1004) + 60))) {
                    v1054 = (__int64)((__int64)(pPlayer_2));
                    v1055 = false;
                    v1056 = false;
                    *(unsigned char*)bPlayerInputThisFrame = (unsigned char)((unsigned char)1);
                    PlayerCharacter_StopDialogueCamera((void*)(v1054), (bool)(v1055), (bool)(v1056));
                    *(unsigned char*)((char*)(v1005) + 302) = (unsigned char)((unsigned char)0);
                    return;
                }
            }
        }
    }
    if ((unsigned char)*(unsigned char*)((char*)(v1005) + 536) != (unsigned char)0) {
        v1072 = (unsigned int)((int)(*(int*)UserEvents_QForward_local_static_guard));
        t15 = (unsigned char)((unsigned char)(v1072) & (unsigned char)1);
        if (t15 == (unsigned char)0) {
            v1073 = (unsigned int)(v1072 | (unsigned int)1);
            v1075 = (__int64)((__int64)UserEvents_QForward_ForwardStr);
            *(int*)UserEvents_QForward_local_static_guard = (int)(v1073);
            BSFixedString_ctor_char((__int64)(v1075), "Forward");
            v1089 = (__int64)((__int64)atexit_UserEvents_QForward_ForwardStr);
            atexit((void (*)())v1089);
        }
        v1103 = (__int64)(*(__int64*)((char*)(v1004)));
        v1104 = (__int64)(v1004);
        v1109 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1103) + 16)))((__int64)(v1104));
        v1118 = (__int64)((__int64)(*(__int64*)UserEvents_QForward_ForwardStr));
        if ((__int64)*(__int64*)((char*)(v1109)) != v1118) {
            back = (__int64)UserEvents_QBack((__int64)(v1118));
            v1132 = (__int64)(*(__int64*)((char*)(v1004)));
            v1133 = (__int64)(v1004);
            v1134 = (__int64)(back);
            v1139 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1132) + 16)))((__int64)(v1133));
            v1148 = (__int64)(*(__int64*)((char*)(v1134)));
            if ((__int64)*(__int64*)((char*)(v1139)) != v1148) {
                strafeLeft = (__int64)UserEvents_QStrafeLeft((__int64)(v1148));
                v1162 = (__int64)(*(__int64*)((char*)(v1004)));
                v1163 = (__int64)(v1004);
                v1164 = (__int64)(strafeLeft);
                v1169 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1162) + 16)))((__int64)(v1163));
                v1178 = (__int64)(*(__int64*)((char*)(v1164)));
                if ((__int64)*(__int64*)((char*)(v1169)) != v1178) {
                    strafeRight = (__int64)UserEvents_QStrafeRight((__int64)(v1178));
                    v1192 = (__int64)(*(__int64*)((char*)(v1004)));
                    v1193 = (__int64)(v1004);
                    v1194 = (__int64)(strafeRight);
                    v1199 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1192) + 16)))((__int64)(v1193));
                    v1208 = (__int64)(*(__int64*)((char*)(v1194)));
                    if ((__int64)*(__int64*)((char*)(v1199)) != v1208) goto LocalL;
                }
            }
        }
        v1209 = (float)((float)(*(float*)appTimer_fRealTimeDelta));
        *(unsigned char*)bPlayerInputThisFrame = (unsigned char)((unsigned char)1);
        v1210 = (float)(v1209 + (float)(*(float*)fPlayerControlsTimer));
        *(float*)fPlayerControlsTimer = (float)(v1210);
        if (!(v1210 > (float)(*(float*)fDialogueCameraPlayerControlsTimer_uValue_str))) {
            v1211 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_PlayerControls));
            v1212 = (__int64)((__int64)(*(__int64*)NiPoint2_ZERO));
            *(__int64*)((char*)(v1211) + 68) = (__int64)(v1212);
            v1213 = (__int64)(v1005);
            DialogueCameraState_UpdatePlayerInput((__int64)(v1213));
            return;
        }
        v1217 = (__int64)((__int64)(pPlayer_2));
        v1218 = false;
        v1219 = false;
        PlayerCharacter_StopDialogueCamera((void*)(v1217), (bool)(v1218), (bool)(v1219));
        v1233 = (__int64)(v1005);
        DialogueCameraState_UpdatePlayerInput((__int64)(v1233));
        return;
    }
    LocalL:;
    v1237 = (__int64)(v1004);
    v1238 = (__int64)(v1005);
    ThirdPersonState_HandleEvent((__int64)(v1238), (__int64)(v1237));
    return;
}

// @f4 0x14083aa30  game/ai/camera/DialogueCameraState.cpp:1226
namespace ns_DialogueCameraState_HandleEvent_ThumbstickEvent {
// src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    void StopDialogueCamera(bool abPlayerInput, bool abForce);
};

// src: PC_PDB_2019 (class name)
// A time stamp of the input system: two 32-bit halves.  Reasoned layout.
struct PlayerControlsData {
    uint32_t MoveInputVec_x;
    uint32_t MoveInputVec_y;
};

class PlayerControls {
public:
    uint8_t unk00[0x44];
    PlayerControlsData kLastInputTime;
};

// src: PC_PDB_2019 (class name and the stick fields)
class ThumbstickEvent {
public:
    uint8_t unk00[0x30];
    int iID;
    uint8_t unk34[0x38 - 0x34];
    float fXValue;
    float fYValue;
    int ePrevDir;
    int eCurrDir;
};

// src: PC_PDB_2019 (class name)
class DialogueCameraState {
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t unk008[0xc0 - 0x08];
    float fRotX;
    float fRotY;
    uint8_t unk0C8[0x218 - 0xc8];
    bool bPlayerControlsReenabled;
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;     // PlayerControls::pinstanceS
extern PlayerCharacter* pPlayer_2;
extern bool bPlayerInputThisFrame;                // bPlayerInputThisFrame
extern float fPlayerControlsTimer;               // fPlayerControlsTimer
extern float fBlendOutRotationCurrentTime;               // fBlendOutRotationCurrentTime
extern PlayerControlsData NiPoint2_ZERO;      // current input time
extern float appTimer_fRealTimeDelta;               // frame time
extern const float DEG_TO_RAD_DialogueCameraState;         // DEG_TO_RAD
extern float fDialogueCameraLeftThumbstickExit_uValue_str;               // thumbstick threshold setting
extern float fDialogueCameraPlayerControlsTimer_uValue_str;               // move-stick timer setting
extern float fDialogueCameraPlayerRotBlendOutTime_uValue_str;               // blend-out rotation time setting
extern float fDialogueCameraPlayerRotDeltaExit_uValue_str;               // max rotation setting (degrees)
extern float fDialogueCameraPlayerControlsRightStickTimer_uValue_str;               // look-stick timer setting

// Clamps a value into [fMin, fMax].
inline void ClampValue(float& fValue, float fMin, float fMax)
{
    if (fValue > fMax) {
        fValue = fMax;
    } else if (fValue < fMin) {
        fValue = fMin;
    }
}

// src: PC_PDB_2019 0x14083aa30
void DialogueCameraState::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (!apEvent || !bPlayerControlsReenabled) {
        return;
    }
    if (apEvent->iID == 11) {
        const float fThreshold = fDialogueCameraLeftThumbstickExit_uValue_str;
        bPlayerInputThisFrame = true;
        BSTSingletonSDMBase_pinstanceS_PlayerControls->kLastInputTime = NiPoint2_ZERO;
        if (fabsf(apEvent->fXValue) > fThreshold || fabsf(apEvent->fYValue) > fThreshold) {
            fPlayerControlsTimer += appTimer_fRealTimeDelta;
            if (fPlayerControlsTimer > fDialogueCameraPlayerControlsTimer_uValue_str) {
                pPlayer_2->StopDialogueCamera(false, false);
            }
        }
    } else if (apEvent->iID == 12) {
        bPlayerInputThisFrame = true;
        fBlendOutRotationCurrentTime = fDialogueCameraPlayerRotBlendOutTime_uValue_str;
        const float fMaxRotation = DEG_TO_RAD_DialogueCameraState * fDialogueCameraPlayerRotDeltaExit_uValue_str;
        if (fabsf(fRotY) > fMaxRotation || fabsf(fRotX) > fMaxRotation) {
            ClampValue(fRotX, -fMaxRotation, fMaxRotation);
            ClampValue(fRotY, -fMaxRotation, fMaxRotation);
            fPlayerControlsTimer += appTimer_fRealTimeDelta;
            if (fPlayerControlsTimer > fDialogueCameraPlayerControlsRightStickTimer_uValue_str) {
                pPlayer_2->StopDialogueCamera(!bPlayerInputThisFrame, false);
            }
        }
    }
}
}   // namespace ns_DialogueCameraState_HandleEvent_ThumbstickEvent

// @f4 0x14083ac20  game/ai/camera/DialogueCameraState.cpp:1042
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_DialogueCameraState_GetRotation {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

inline NiPoint3 Cross(const NiPoint3& arA, const NiPoint3& arB)
{
    return NiPoint3(arA.y * arB.z - arA.z * arB.y, arA.z * arB.x - arA.x * arB.z, arA.x * arB.y - arA.y * arB.x);
}

inline NiPoint3 UnitCross(const NiPoint3& arA, const NiPoint3& arB)
{
    NiPoint3 kResult = Cross(arA, arB);
    kResult.UnitizeGetLength();
    return kResult;
}

extern const NiPoint3 NiPoint3_UNIT_Z;   // world up

struct NiPoint4 {
    NiPoint4() {}
    explicit NiPoint4(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z), w(0.0f) {}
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
    NiMatrix3(const NiPoint3& arRight, const NiPoint3& arDirection, const NiPoint3& arUp)
    {
        entry[0] = NiPoint4(arRight);
        entry[1] = NiPoint4(arDirection);
        entry[2] = NiPoint4(arUp);
    }

    void FromEulerAnglesZXY(float afZ, float afX, float afY);

    NiMatrix3 operator*(const NiMatrix3& arMat) const
    {
        NiMatrix3 result;
        __m128 axis0 = entry[0].Packed();
        __m128 axis1 = entry[1].Packed();
        __m128 axis2 = entry[2].Packed();
        __m128 row0 = arMat.entry[0].Packed();
        __m128 row1 = arMat.entry[1].Packed();
        __m128 x0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0);
        __m128 x1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0);
        __m128 y0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1);
        __m128 y1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1);
        __m128 z0 = _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2);
        __m128 z1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2);
        // Q14: row 0 starts as its x term in the product and is read back; adding x0 directly gives the same values,
        // but the game's schedule copies row0 for the x term before the y term only with this form
        _mm_store_ps(&result.entry[0].x, x0);
        __m128 sum0 = _mm_add_ps(y0, _mm_load_ps(&result.entry[0].x));
        __m128 sum1 = _mm_add_ps(y1, x1);
        __m128 out0 = _mm_add_ps(sum0, z0);
        _mm_store_ps(&result.entry[0].x, out0);
        __m128 out1 = _mm_add_ps(sum1, z1);
        _mm_store_ps(&result.entry[1].x, out1);
        __m128 row2 = arMat.entry[2].Packed();
        __m128 x2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0);
        __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1);
        __m128 z2 = _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2);
        __m128 sum2 = _mm_add_ps(y2, x2);
        __m128 out2 = _mm_add_ps(sum2, z2);
        _mm_store_ps(&result.entry[2].x, out2);
        return result;
    }

    NiPoint4 entry[3];   // 0x0
};

class NiQuaternion {
public:
    void FromRotation(const NiMatrix3& arRotation);

    float m_fW;   // 0x0
    float m_fX;   // 0x4
    float m_fY;   // 0x8
    float m_fZ;   // 0xc
};





extern const NiPoint3 NiPoint3_ZERO;


class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint32_t uiId;      // 0x20
    uint32_t uiUnk24;   // 0x24
};

class ThirdPersonState : public TESCameraState {
public:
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
    NiAVObject* p3rdPersonCameraObj;       // 0xd0
    NiNode* p3rdPersonFOVControl;          // 0xd8
    NiPointer<NiAVObject> spAnimatedBone;  // 0xe0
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

class DialogueCameraState : public ThirdPersonState {
public:
    virtual void GetRotation(NiQuaternion& arRotation) const;

    float fCameraTimer;                    // 0x138
    float fCameraMinTimer;                 // 0x13c
    BSSimpleList<BGSCameraShot*>* pCameraList;   // 0x140
    BGSCameraShot* pCamera;                // 0x148
    BGSCameraShot* pLastCameraA[4];        // 0x150
    ImageSpaceModifierInstanceForm* pImagespaceMod;   // 0x170
    NiPointer<Actor> spDialoguePlayer;     // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;   // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;            // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;           // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;            // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;        // 0x1a0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;  // 0x1a8
    NiPointer<NiNode> spDialogueMidLookAt;                 // 0x1b0
    NiPointer<NiNode> spDialogueMidGround;                 // 0x1b8
    float fPlaybackTimer;                  // 0x1c0
    float fNextSceneTimer;                 // 0x1c4
    BGSCameraPath* pCameraPath;            // 0x1c8
    int eDialogueCameraAction;             // 0x1d0
    int eDialogueNewCameraAction;          // 0x1d4
    float fDialoguePathMaxTime;            // 0x1d8
    BGSCameraPath* pForceCameraPath;       // 0x1e0
    int eCameraZoom;                       // 0x1e8
    unsigned int uiShootActionsAvailable;  // 0x1ec
    unsigned int uiShootActionsPlayed;     // 0x1f0
    NiPoint3 CamRotation;                  // 0x1f4
    NiPoint3 CamTranslation;               // 0x200
    NiPoint3 PlayerStartingPos;            // 0x20c
};

// src: PC_PDB_2019 0x14083ac20
void DialogueCameraState::GetRotation(NiQuaternion& arRotation) const
{
    NiPoint3 kTarget = NiPoint3_ZERO;
    NiPoint3 kUp = NiPoint3_UNIT_Z;
    const NiPoint3 kTranslation = CamTranslation;
    if (pCamera) {
        kTarget = pCamera->GetTargetPos();
    } else if (spDialogueTarget) {
        kTarget = spDialogueTarget->data.Location;
    } else if (spDialoguePlayer) {
        kTarget = spDialoguePlayer->GetLocationOnActor();
    }
    NiPoint3 kDirection(kTranslation.x - kTarget.x, kTranslation.y - kTarget.y, kTranslation.z - kTarget.z);
    kDirection.UnitizeGetLength();
    NiPoint3 kRight = UnitCross(kUp, kDirection);
    NiPoint3 kNormal = UnitCross(kDirection, kRight);
    NiMatrix3 resultRot(kRight, -kDirection, kNormal);
    NiMatrix3 dialogueCameraRot;
    dialogueCameraRot.FromEulerAnglesZXY(CamRotation.z + FreeRotation.x, CamRotation.x + FreeRotation.y, CamRotation.y);
    resultRot = resultRot * dialogueCameraRot;
    arRotation.FromRotation(resultRot);
}
}   // namespace ns_DialogueCameraState_GetRotation
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
