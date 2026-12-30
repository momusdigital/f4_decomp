// Functions of game/ai/camera/FirstPersonState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <math.h>
#include "Setting.h"
#include "BSFixedString.h"
#include <float.h>
#include "types/VATS.h"

// @f4 0x141244140  game/ai/camera/FirstPersonState.cpp:558
extern float real_bf800000;
extern float real_3f800000;
extern float NI_HALF_PI_FirstPersonState;

struct Inner {
    uint8_t pad0[0x80];
    float x;
    float y;
    float z;
};

struct Holder {
    uint8_t pad0[0x50];
    Inner* p1stPersonCameraObj;
};

float FirstPersonState_GetCameraPitchFromNode(Holder* self)
{
    Inner* obj = self->p1stPersonCameraObj;
    float x = obj->x;
    float y = obj->y;
    float z = obj->z;
    float len = sqrtf(x * x + y * y + z * z);
    float ratio = z / len;
    if (ratio > real_bf800000) {
        if (ratio < real_3f800000) {
            return -asinf(ratio);
        }
        return -NI_HALF_PI_FirstPersonState;
    }
    return -(-NI_HALF_PI_FirstPersonState);
}

// @f4 0x141244610  game/ai/camera/FirstPersonState.cpp:413
namespace ns_FirstPersonState_UpdateSittingRotation {
extern SettingT<INISettingCollection> fFirstPersonDisablePOVLerpDPS_G;
extern SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedX_G;
extern SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedY_G;
extern SettingT<INISettingCollection> fFirstPersonSittingAngleLimit_G;   // unnamed setting: default yaw limit while sitting
extern SettingT<GameSettingCollection> fSittingMaxLookingDown;
extern SettingT<INISettingCollection> fPlayerMaxLookUp;

extern const float DEG_TO_RAD_FirstPersonState;   // degrees to radians
extern float appTimer_fDelta;         // frame time

// The part of the player at +0x128 with the sit/sleep state query (virtual slot 36).
class ActorState
{
public:
    virtual void Unk00(); virtual void DoGetNumericID(); virtual void DoGetPathingLocation(); virtual void DoGetLocation(); virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed(); virtual void DoGetAnimationSpeed(); virtual void DoGetCurrentSpeed(); virtual void DoGetRotationSpeed(); virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds(); virtual void DoGetMovementRadius(); virtual void DoGetMovementWidth(); virtual void DoGetMovementLength(); virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch(); virtual void DoGetLookingHeight(); virtual void DoGetPathingRadius(); virtual void DoMakeDefaultMovementParameters(); virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain(); virtual void DoGetCharacterState(); virtual void DoGetUseVelocityObstacles(); virtual void DoGetCollisionFilter(); virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest(); virtual void DoGetFaceTargetSource(); virtual void DoGetFaceTargetAllowRoll(); virtual void DoShouldDecelerateToStop(); virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation(); virtual void DoGetSprinting(); virtual void DoIsHovering(); virtual void SetWeaponMagicDrawn(); virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int GetSitSleepState();
};

struct PlayerCharacter
{
    char pad000[0x128];
    ActorState sitState;   // 0x128
};

struct Input
{
    char pad00[0x4c];
    float lookX;                   // 0x4c
    float lookY;                   // 0x50
};

struct Seat
{
    char pad00[0x30];
    float maxYaw;                  // 0x30
};

struct Furniture
{
    char pad00[0x28];
    Seat* seat;          // 0x28
};

extern PlayerCharacter* pPlayer_2;
extern Input* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

bool PlayerCharacter_GetUnderAIControl(PlayerCharacter* player);
bool BSInputEnableManager_UserEventEnabled(void* controls, int context);
Furniture* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct FirstPersonState
{
    char pad00[0x60];
    float fSittingRotation;                     // 0x60
    float fSittingPitch;                   // 0x64
    char pad68[0x18];
    bool bCameraOverride;                 // 0x80

    void FirstPersonState_UpdateSittingRotation();
};

// Updates the free-look yaw and pitch while sitting: follows the look input, or eases yaw back to zero, then clamps
// both to the seat's limits.
void FirstPersonState::FirstPersonState_UpdateSittingRotation()
{
    if (!bCameraOverride && (pPlayer_2->sitState.GetSitSleepState() == 3 || PlayerCharacter_GetUnderAIControl(pPlayer_2)))
    {
        if (!BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 2))
        {
            float current = fSittingRotation;
            if (current != 0.0f)
            {
                if (current > 0.0f)
                {
                    fSittingRotation = current - fFirstPersonDisablePOVLerpDPS_G.uValue.f * appTimer_fDelta;
                    if (fSittingRotation <= 0.0f)
                        fSittingRotation = 0.0f;
                }
                else
                {
                    fSittingRotation = current + fFirstPersonDisablePOVLerpDPS_G.uValue.f * appTimer_fDelta;
                    if (fSittingRotation >= 0.0f)
                        fSittingRotation = 0.0f;
                }
            }
        }
        else
        {
            fSittingRotation += fFirstPersonSittingRotationSpeedX_G.uValue.f * BSTSingletonSDMBase_pinstanceS_PlayerControls->lookX;
            fSittingPitch -= fFirstPersonSittingRotationSpeedY_G.uValue.f * BSTSingletonSDMBase_pinstanceS_PlayerControls->lookY;
        }
        float maxYaw = fFirstPersonSittingAngleLimit_G.uValue.f;
        Seat* seat = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->seat;
        if (seat && seat->maxYaw > 0.0f)
            maxYaw = seat->maxYaw;
        float minYaw = -maxYaw;
        if (fSittingRotation > maxYaw)
            fSittingRotation = maxYaw;
        else if (fSittingRotation < minYaw)
            fSittingRotation = minYaw;
        float maxDown = fSittingMaxLookingDown.uValue.f * DEG_TO_RAD_FirstPersonState;
        float maxUp = -(fPlayerMaxLookUp.uValue.f * DEG_TO_RAD_FirstPersonState);
        if (fSittingPitch > maxDown)
            fSittingPitch = maxDown;
        else if (fSittingPitch < maxUp)
            fSittingPitch = maxUp;
    }
    else
    {
        fSittingRotation = 0.0f;
        fSittingPitch = 0.0f;
    }
}
}   // namespace ns_FirstPersonState_UpdateSittingRotation

// @f4 0x141244860  game/ai/camera/FirstPersonState.cpp:260
namespace ns_FirstPersonState_GetInitialPitchOffsetMult {

class NiAVObject {
public:
    uint8_t pad00[0x70];
    NiMatrix3 rotate;
};

class IAnimationGraphManagerHolder {
public:
    virtual void vfunc00();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual void GetAnimationGraphManagerImpl();
    virtual void SetAnimationGraphManagerImpl();
    virtual void PopulateGraphNodesToTarget();
    virtual void ConstructAnimationGraph();
    virtual void InitializeAnimationGraphVariables();
    virtual void SetupAnimEventSinks();
    virtual void DoFailedToLoadGraph();
    virtual void CreateAnimationChannels();
    virtual void PostCreateAnimationGraphManager();
    virtual void PostChangeAnimationManager();
    virtual void ShouldUpdateAnimation();
    virtual void GetGraphVariableCacheSize();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual bool GetGraphVariableFloat(const BSFixedString& name, float& out) const;
};

class Actor {
public:
    uint8_t pad00[0x48];
    IAnimationGraphManagerHolder animGraphHolder;

    float GetLooking() const;
};

class FirstPersonState {
public:
    uint8_t pad00[0x50];
    NiAVObject* p1stPersonCameraObj;

protected:
    float GetInitialPitchOffsetMult();
};

extern Actor* pPlayer_2;
extern BSFixedString strPitchOffset;
extern const float RAD_TO_DEG_FirstPersonState;
extern float f1stPitchOffsetTarget_G_uValue_str;

// src: PC_PDB_2019 0x141244860
float FirstPersonState::GetInitialPitchOffsetMult() {
    float fpitchOffset = 0.0f;
    pPlayer_2->animGraphHolder.GetGraphVariableFloat(strPitchOffset, fpitchOffset);

    float funused;
    float fpitch;
    p1stPersonCameraObj->rotate.ToEulerAnglesZXY(funused, fpitch, funused);

    fpitch += pPlayer_2->GetLooking();
    float mult;
    if (((fpitch < 0.0f) ? -fpitch : fpitch) > FLT_EPSILON) {
        mult = -(fpitchOffset / (fpitch * RAD_TO_DEG_FirstPersonState));
    } else {
        mult = 1.0f;
    }

    float minMult = f1stPitchOffsetTarget_G_uValue_str * 0.99f;
    if (mult > 1.01f) {
        return 1.01f;
    }
    return (mult < minMult) ? minMult : mult;
}
}   // namespace ns_FirstPersonState_GetInitialPitchOffsetMult

// @f4 0x141244940  game/ai/camera/FirstPersonState.cpp:276
namespace ns_FirstPersonState_CalculatePitchOffsetMult {

extern "C" VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" float appTimer_fDelta;
extern SettingT<INISettingCollection> f1stPitchOffsetTarget_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOnAccel_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOnMaxSpeed_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOffAccel_G;
extern SettingT<INISettingCollection> f1stPitchOffsetMultOffMaxSpeed_G;

namespace MovementUtils {
float QuadraticSmoothing(float current, float velocity, float target, float targetVelocity, float deltaTime,
                         float acceleration, float maxSpeed, float positionTolerance, float speedTolerance);
}

class FirstPersonState {
protected:
    void CalculatePitchOffsetMult(float target);

private:
    unsigned char cameraStateData[0x68];
    float fPitchOffsetMult;
    float fLastPitchOffsetMult;
};

// src: PC_PDB_2019 0x141244940
void FirstPersonState::CalculatePitchOffsetMult(float afTarget) {
    const float frameTime = appTimer_fDelta;
    const float updateMult = BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult();
    const float deltaTime = updateMult * frameTime;
    if (!(deltaTime >= FLT_EPSILON))
        return;

    const float current = fPitchOffsetMult;
    const float velocity = (current - fLastPitchOffsetMult) / deltaTime;
    fLastPitchOffsetMult = current;

    float acceleration;
    float maxSpeed;
    if (afTarget == 1.0f) {
        acceleration = f1stPitchOffsetMultOffAccel_G.uValue.f;
        maxSpeed = f1stPitchOffsetMultOffMaxSpeed_G.uValue.f;
    } else {
        acceleration = f1stPitchOffsetMultOnAccel_G.uValue.f;
        maxSpeed = f1stPitchOffsetMultOnMaxSpeed_G.uValue.f;
    }
    fPitchOffsetMult = MovementUtils::QuadraticSmoothing(current, velocity, afTarget, 0.0f, deltaTime, acceleration,
                                                        maxSpeed, afTarget * 0.01f, maxSpeed * 0.01f);
    const float minimum = f1stPitchOffsetTarget_G.uValue.f * 0.99f;
    if (fPitchOffsetMult > 1.01f)
        fPitchOffsetMult = 1.01f;
    else if (!(fPitchOffsetMult >= minimum))
        fPitchOffsetMult = minimum;
}
}   // namespace ns_FirstPersonState_CalculatePitchOffsetMult

// @f4 0x141244a60  game/ai/camera/FirstPersonState.cpp:324
namespace ns_FirstPersonState_UpdatePitchOffset {
struct NiAVObject {
    char pad00[0x70];
    char localRotate[0x24];
};

struct FirstPersonState {
    char pad00[0x50];
    NiAVObject* p1stPersonCameraObj;
    char pad58[0xc];
    float fSittingPitch;
    float fCurrPitchOffsetMult;
    char pad6c[4];
    float fCurrentPitchOffset;
    float fTargetPitchOffset;
};

struct PlayerCharacter {
    char pad00[0x48];
    char animGraphHolder[8];
};

extern PlayerCharacter* pPlayer_2;
extern float RAD_TO_DEG_FirstPersonState;
extern char strPitchOffset[];
void NiMatrix3_ToEulerAnglesZXY(void* rotate, float* x, float* y, float* z);
float Actor_GetLooking(PlayerCharacter* player);
void FirstPersonState_CalculatePitchOffsetChaseValue(FirstPersonState* tracker);
void IAnimationGraphManagerHolder_SetGraphVariable_float(void* holder, void* variable, float value);

// src: reasoned name (turns the node's heading plus the player's angle into a scaled heading and pushes the value)
void UpdateHeading(FirstPersonState* tracker)
{
    if (tracker->p1stPersonCameraObj && tracker->fSittingPitch == 0.0f) {
        float y = 0.0f;
        float funused = 0.0f;
        float funused2 = 0.0f;
        NiMatrix3_ToEulerAnglesZXY(tracker->p1stPersonCameraObj->localRotate, &funused2, &y, &funused);
        y += Actor_GetLooking(pPlayer_2);
        tracker->fTargetPitchOffset = -(y * tracker->fCurrPitchOffsetMult * RAD_TO_DEG_FirstPersonState);
        FirstPersonState_CalculatePitchOffsetChaseValue(tracker);
        IAnimationGraphManagerHolder_SetGraphVariable_float(pPlayer_2->animGraphHolder, strPitchOffset, tracker->fCurrentPitchOffset);
    }
}
}   // namespace ns_FirstPersonState_UpdatePitchOffset

// @f4 0x141244b20  game/ai/camera/FirstPersonState.cpp:338
namespace ns_FirstPersonState_CalculatePitchOffsetChaseValue {
struct StateOwner;

extern StateOwner* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern float f1stPitchOffsetMouseFollowSpeed_uValue_str;   // approach rate per second
extern float appTimer_fRealTimeDelta;   // frame time
extern float f1stPitchOffsetMouseMaxLag_uValue_str;   // largest allowed lag behind the target

bool BSInputDeviceManager_QUsingGamepad(StateOwner* state);

struct FirstPersonState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t rCamera;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t p1stPersonCameraObj;
    uint64_t p1stPersonFOVControl;
    uint64_t unk60;
    uint64_t unk68;
    float fCurrentPitchOffset;   // +0x70
    float fTargetPitchOffset;    // +0x74

    void FirstPersonState_CalculatePitchOffsetChaseValue();
};

// Moves the current value toward the target by a frame-scaled step, snapping when the step overshoots or when
// BSInputDeviceManager_QUsingGamepad reports true, and keeps it within the allowed lag of the target.
void FirstPersonState::FirstPersonState_CalculatePitchOffsetChaseValue() {
    if (fCurrentPitchOffset != fTargetPitchOffset) {
        if (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
            float step = appTimer_fRealTimeDelta * f1stPitchOffsetMouseFollowSpeed_uValue_str;
            if (fabsf(step) > fabsf(fTargetPitchOffset - fCurrentPitchOffset)) {
                fCurrentPitchOffset = fTargetPitchOffset;
            } else if (fTargetPitchOffset < fCurrentPitchOffset) {
                fCurrentPitchOffset = fCurrentPitchOffset - step;
            } else {
                fCurrentPitchOffset = fCurrentPitchOffset + step;
            }
            float lag = f1stPitchOffsetMouseMaxLag_uValue_str;
            if (fCurrentPitchOffset - fTargetPitchOffset > lag) {
                fCurrentPitchOffset = fTargetPitchOffset + lag;
            } else if (fTargetPitchOffset - fCurrentPitchOffset > lag) {
                fCurrentPitchOffset = fTargetPitchOffset - lag;
            }
        } else {
            fCurrentPitchOffset = fTargetPitchOffset;
        }
    }
}
}   // namespace ns_FirstPersonState_CalculatePitchOffsetChaseValue
