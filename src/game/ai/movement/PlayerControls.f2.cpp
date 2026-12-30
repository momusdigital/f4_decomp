// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "Actor.h"
#include "NiPoint3A.h"
#include "BSFixedString.h"
#include <stdlib.h>
#include <windows.h>
#include "Setting.h"
#include <intrin.h>
#include <float.h>
#include <new>
#include "TESForm.h"
#include "NiRefObject.h"
#include <cstdint>
#include <emmintrin.h>
#include <stdint.h>
#include <type_traits>
#include "shared/TESObjectWEAP.h"
#include "shared/ProcessLists.h"
#include "TESObjectREFR.h"
#include "BSTEventSource.h"
#include "shared/Sound.h"
#include "shared/Factory.h"
#include "shared/BGSEquipIndex.h"
#include "IAnimationGraphManagerHolder.h"
#include "fields/ButtonEvent.h"
#include "types/BSInputDeviceManager.h"
#include "types/TBO_InstanceData.h"
#include "types/PlayerControls.h"
#include "types/MagicCaster.h"
#include "types/ActorMagicCaster.h"
#include "ActorValue.h"
#include "AIProcess.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/ButtonEvent.h"
#include "types/IDEvent.h"
#include "types/VATS.h"
#include "types/ThumbstickEvent.h"
#include "types/BSInputEnableLayer.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/GUN_STATE.h"
#include "enums/PLAYER_ACTION.h"
#include "enums/Workshop.h"
#include "types/ActionInput.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140f42340  game/ai/movement/PlayerControls.cpp:876
// Source record inspected by the predicate; the two floats sit at +0x38/+0x3c.
// src: reasoned (field offsets from the function's loads)
struct Record {
    uint8_t unk00[0x38]; // +0x00
    float   value38;     // +0x38, compared against zero
    float   value3c;     // +0x3c, compared against zero
};

// Destination object: a single boolean result byte at +0x20.
// src: reasoned (field offset from the function's store)
struct Result {
    uint8_t unk00[0x20]; // +0x00
    bool    flag;        // +0x20
};

void HeldStateHandler_UpdateHeldStateActive(Result* out, Record* record)
{
    int valid = (record->value38 == 0.0f) && (record->value3c >= 0.0f);
    out->flag = static_cast<char>(valid) == 0;
}

// @f4 0x140f437f0  game/ai/movement/PlayerControls.cpp:2934
namespace ns_PlayerControls_ProcessLookInput {
struct NiPoint2 {
  float x, y;
  void scale(float f) {
    x *= f;
    y *= f;
  }
};
struct LookHandler {
  char handlerState[0x20];
  float thumbstickMaxedSec;
};
struct PlayerControls {
  char controlState[0x5c];
  NiPoint2 previousMotion;
  char handlers[0x184];
  LookHandler *lookHandler;
    void ProcessLookInput(NiPoint2 &look, NiPoint2 *raw);
};
struct InputDeviceManager;
struct CameraState;
extern InputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern CameraState *pPlayer_2;
extern bool BSInputDeviceManager_QUsingGamepad(InputDeviceManager *);
extern bool Actor_IsOnMount(CameraState *);
extern void PlayerControlsUtils_SnapToAxis(NiPoint2 *, float);
extern bool bInvertYValues_G_uValue_str;
extern float fGamepadHeadingSensitivityDefault_uValue_str, fGamepadHeadingSensitivity_G_uValue_str, fMouseHeadingSensitivity_G_uValue_str, fMouseHeadingXScale_uValue_str,
    fMouseHeadingYScale_uValue_str;
extern float fLookGraphCoefficient1_uValue_str, fLookGraphCoefficient2_uValue_str, fLookGraphCoefficient3_uValue_str, fLookGraphCoefficient4_uValue_str,
    fGamepadLookAccelSec_uValue_str;
extern float fGamepadLookAccelYawMult_uValue_str, fGamepadLookAccelPitchMult_uValue_str, fGamepadLookMultExponent_uValue_str, fMouseHeadingNormalizeMax_uValue_str,
    fHorseHeadingMovementMult_G_uValue_str;
extern float fLookCurveSensitivityThreshold_G_uValue_str, fLookSnapToAxisStrength_G_uValue_str, appTimer_fRealTimeDelta;
extern NiPoint2 NiPoint2_ZERO;
static inline float clamp(float v, float low, float high) {
  return v > high ? high : v < low ? low : v;
}
void PlayerControls::ProcessLookInput(NiPoint2 &arInput, NiPoint2 *apLookNormalized) {
  if (bInvertYValues_G_uValue_str)
    arInput.y *= -1.0f;
  if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
    PlayerControlsUtils_SnapToAxis(&arInput, fLookSnapToAxisStrength_G_uValue_str);
    if (apLookNormalized) {
      apLookNormalized->x = clamp(arInput.x, -1, 1);
      apLookNormalized->y = clamp(arInput.y, -1, 1);
    }
    float length = sqrtf(arInput.x * arInput.x + arInput.y * arInput.y);
    if (length > 1.e-6f) {
      float inv = 1.f / length;
      arInput.x *= inv;
      arInput.y *= inv;
    } else {
      arInput.x = arInput.y = 0.0f;
      length = 0.0f;
    }
    float square = length * length;
    float response = fLookGraphCoefficient1_uValue_str * length;
    response += fLookGraphCoefficient2_uValue_str * square;
    response += fLookGraphCoefficient3_uValue_str * length * square;
    response += fLookGraphCoefficient4_uValue_str * square * square;
    arInput.scale(response);
    if (length > 0)
      arInput.scale(powf(length, fGamepadLookMultExponent_uValue_str));
    if (lookHandler &&
        lookHandler->thumbstickMaxedSec > 0.0f) {
      float ratio = fGamepadHeadingSensitivityDefault_uValue_str / fGamepadHeadingSensitivity_G_uValue_str;
      float duration = fGamepadLookAccelSec_uValue_str * ratio;

      {
        float held = lookHandler->thumbstickMaxedSec;
        float elapsed = duration < held ? duration : held;
        float maximum = fGamepadLookAccelYawMult_uValue_str * ratio;
        float factor = maximum >= 1.0f ? maximum : 1.0f;
        arInput.x *= 1.0f + ((1.0f / duration) * elapsed) * (factor - 1.0f);
      }
      {
        float held = lookHandler->thumbstickMaxedSec;
        float elapsed = duration < held ? duration : held;
        float maximum = fGamepadLookAccelPitchMult_uValue_str * ratio;
        float factor = maximum >= 1.0f ? maximum : 1.0f;
        arInput.y *= 1.0f + ((1.0f / duration) * elapsed) * (factor - 1.0f);
      }
    }
    if (fLookCurveSensitivityThreshold_G_uValue_str > 0.0f) {
      float t = clamp(
          (1.0f / (1.0f - fLookCurveSensitivityThreshold_G_uValue_str)) * (length - fLookCurveSensitivityThreshold_G_uValue_str), 0, 1);
      arInput.scale(1.0f + (fGamepadHeadingSensitivity_G_uValue_str - 1.0f) * t);
    }
  } else {
    if (apLookNormalized) {
      float inverse = 1.0f / (fMouseHeadingNormalizeMax_uValue_str > 0.0f ? fMouseHeadingNormalizeMax_uValue_str : 1.0f);
      apLookNormalized->x = clamp(inverse * arInput.x, -1, 1);
      apLookNormalized->y = clamp(inverse * arInput.y, -1, 1);
    }
    if (appTimer_fRealTimeDelta == 0.0f)
      arInput = NiPoint2_ZERO;
    else {
      arInput.x *= fMouseHeadingSensitivity_G_uValue_str * fMouseHeadingXScale_uValue_str / appTimer_fRealTimeDelta;
      arInput.y *= fMouseHeadingYScale_uValue_str * fMouseHeadingSensitivity_G_uValue_str / appTimer_fRealTimeDelta;
    }
    if (Actor_IsOnMount(pPlayer_2) &&
        (previousMotion.x != NiPoint2_ZERO.x ||
         previousMotion.y != NiPoint2_ZERO.y))
      arInput.scale(fHorseHeadingMovementMult_G_uValue_str);
  }
}
}   // namespace ns_PlayerControls_ProcessLookInput

// @f4 0x140f44870  game/ai/movement/PlayerControls.cpp:641
namespace ns_PlayerControls_HandleMovementInput {
extern const float real_40490fdb;          //  3.1415927f
extern const float real_c0490fdb;          // -3.1415927f
extern const float real_40c90fdb;          //  6.2831855f
extern const float real_43340000;          // 180.0f
extern const float real_3fc90fdb;          //  1.5707964f
extern const float real_bfc90fdb;          // -1.5707964f
extern const char str_reverseDirection[];         // "reverseDirection"
extern float DEG_TO_RAD_PlayerControls;                // DEG_TO_RAD
extern float fReverseDirThreshold_G_uValue_str;                // fReverseDirThreshold_G.uValue.f
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;     // BSInputDeviceManager instance
extern unsigned __int64 pPlayer_2;     // pPlayer
extern unsigned char strReverseDirAnim[];      // strReverseDirAnim
extern unsigned S13_PlayerControls;             // one-time init guard
extern void atexit_PlayerControls_HandleMovementInput_strReverseDirAnim();               // atexit destructor for strReverseDirAnim

bool Actor_CanRun(void* actor);                       // Actor::CanRun
bool Actor_GetMoving(void* actor);                       // Actor::GetMoving
float Actor_GetDesiredSpeed(void* actor);                      // Actor::GetDesiredSpeed
float Actor_GetDirection(void* actor);                      // Actor::GetDirection
bool ActorState_DoSetMoveMode(void* state, unsigned short mode);  // ActorState::DoSetMoveMode
unsigned short ActorState_DoGetMoveMode(void* state);             // ActorState::DoGetMoveMode
bool ActorState_DoGetMoveModeBits(void* state, unsigned short bits);  // ActorState::DoGetMoveModeBits
bool BSInputDeviceManager_IsGamepadConnected(void* mgr);                         // BSInputDeviceManager::IsGamepadConnected
void BSFixedString_ctor_char(void* self, const char* text);      // BSFixedString::BSFixedString

struct ActorStateVtable
{
    char pad0[0x40];
    void (*GetRotationSpeed)(void* self, NiPoint3* out);
    char pad1[0xb0];
    bool (*IsSprinting)(void* self);
};

struct ActorState
{
    ActorStateVtable* vtable;
};

struct AnimationHolderVtable
{
    void* pad0;
    void (*NotifyAnimationGraphImpl)(void* self, void* animation);
};

struct AnimationHolder
{
    AnimationHolderVtable* vtable;
};

struct PlayerControls
{
    char pad0[0x44];
    struct
    {
        NiPoint3 MoveInputVec;
        char pad1[0x38];
        bool bAutoMove;
    } Data;

protected:
    void HandleMovementInput();
};

// src: PC_PDB_2019 0x140f44870
void PlayerControls::HandleMovementInput()
{
    int moveMode = 0;
    if (Data.bAutoMove)
        Data.MoveInputVec.y = 1.0f;

    if (((ActorState*)((char*)(void*)pPlayer_2 + 0x128))->vtable->IsSprinting(
            (ActorState*)((char*)(void*)pPlayer_2 + 0x128))
        && Actor_CanRun((void*)pPlayer_2))
        moveMode = 0x100;
    if (ActorState_DoGetMoveModeBits((ActorState*)((char*)(void*)pPlayer_2 + 0x128), 0x400))
        moveMode |= 0x400;

    float negPi = -3.1415927f;
    float direction = Actor_GetDirection((void*)pPlayer_2);
    float facing = direction;
    if (direction > real_40490fdb)
        facing = fmodf(direction - negPi, 6.2831855f) - real_40490fdb;
    else if (direction >= negPi)
        facing = direction;
    else
        facing = fmodf(direction - negPi, 6.2831855f) + real_40490fdb;

    if (Actor_GetDesiredSpeed((void*)pPlayer_2) > 0.0f)
    {
        float heading = Actor_GetDirection((void*)pPlayer_2);
        float facing2 = heading;
        if (heading > real_40490fdb)
            facing2 = fmodf(heading - negPi, 6.2831855f) - real_40490fdb;
        else if (heading >= negPi)
            facing2 = heading;
        else
            facing2 = fmodf(heading - negPi, 6.2831855f) + real_40490fdb;

        if (facing2 >= 0)
            moveMode |= 4;
        else
            moveMode |= 8;
        if (facing2 <= real_bfc90fdb || facing2 >= real_3fc90fdb)
            moveMode |= 1;
        else
            moveMode |= 2;

        NiPoint3 currentRotationSpeed;
        ((ActorState*)((char*)(void*)pPlayer_2 + 0x128))->vtable->GetRotationSpeed(
            (ActorState*)((char*)(void*)pPlayer_2 + 0x128), &currentRotationSpeed);
        float speedZ = currentRotationSpeed.z;
        if (speedZ < 0)
            moveMode |= 0x10;
        else
            moveMode |= 0x20;

        if (BSInputDeviceManager_IsGamepadConnected((void*)BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) || *(bool*)((char*)this + 0x89))
            moveMode |= 0x80;
        else
            moveMode |= 0x40;

        if (Actor_GetMoving((void*)pPlayer_2)
            && ((ActorState_DoGetMoveMode((ActorState*)((char*)(void*)pPlayer_2 + 0x128)) | moveMode) & 0xC) == 0xC
            && fabsf(facing2 - facing) > fReverseDirThreshold_G_uValue_str * 180.0f * DEG_TO_RAD_PlayerControls)
        {
            if ((S13_PlayerControls & 1) == 0)
            {
                S13_PlayerControls |= 1;
                BSFixedString_ctor_char(&strReverseDirAnim, str_reverseDirection);
                atexit(atexit_PlayerControls_HandleMovementInput_strReverseDirAnim);
            }
            ((AnimationHolder*)((char*)(void*)pPlayer_2 + 0x48))->vtable->NotifyAnimationGraphImpl(
                (AnimationHolder*)((char*)(void*)pPlayer_2 + 0x48), &strReverseDirAnim);
        }
    }
    else
    {
        Actor_GetMoving((void*)pPlayer_2);
    }
    ActorState_DoSetMoveMode((ActorState*)((char*)(void*)pPlayer_2 + 0x128), (unsigned short)moveMode);
}
}   // namespace ns_PlayerControls_HandleMovementInput

// @f4 0x140f458c0  game/ai/movement/PlayerControls.cpp:2852
namespace ns_PlayerControls_CalculateCameraLockedMovement {


class IMovementState {
public:
    virtual void V00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void GetTargetAngle(NiPoint3A& aOut) const;

    bool CanStrafe() const;
};

struct ActorPadding {
    uint64_t q00; uint64_t q08; uint64_t q10; uint64_t q18;
    uint64_t q20; uint64_t q28; uint64_t q30; uint64_t q38;
    uint64_t q40; uint64_t q48; uint64_t q50; uint64_t q58;
    uint64_t q60; uint64_t q68; uint64_t q70; uint64_t q78;
    uint64_t q80; uint64_t q88; uint64_t q90; uint64_t q98;
    uint64_t qa0; uint64_t qa8; uint64_t qb0; uint64_t qb8;
    uint64_t qc0; uint64_t qc8; uint64_t qd0; uint64_t qd8;
    uint64_t qe0; uint64_t qe8; uint64_t qf0; uint64_t qf8;
    uint64_t q100; uint64_t q108; uint64_t q110; uint64_t q118;
    uint64_t q120;
};

class Actor {
public:
    ActorPadding baseData;
    IMovementState movementState;
};

class PlayerCamera {
public:
    virtual void V00(); virtual void SetCameraRoot(); virtual void SetEnabled(); virtual void Update();
    virtual void InitComponent(); virtual void V05(); virtual void V06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void V32(); virtual void V33();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void V4c(); virtual void V4d(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void V70(); virtual void V71(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void V8b();
    virtual void V8c(); virtual void GetFullyLoaded3D();
    virtual bool IsMovementBlocked();
};

struct MovementData {
    uint64_t header;
    float heading;
    float unk0c;
    float speed;
    float strafe;
    float rotationSpeed;
    float unk1c;
    float scale;
    float unk24;
    uint64_t unk28;
};

struct PlayerControlsMovementData : public MovementData {
    NiPoint3A TargetAngle_WS;
};

struct PlayerControlsData {
    NiPoint2 moveInputVec;
    float lookInputX;
    float lookInputY;
    uint32_t d10; uint32_t d14; uint32_t d18; uint32_t d1c;
    uint32_t d20; uint32_t d24; uint32_t d28; uint32_t d2c;
    uint32_t d30; uint32_t d34; uint32_t d38; uint32_t d3c;
    uint32_t d40;
    uint8_t b44;
    bool bAutoMove;
    bool bForceWalk;
};

struct PlayerControlsBases {
    uint64_t q00; uint64_t q08; uint64_t q10; uint64_t q18;
    uint64_t q20; uint64_t q28; uint64_t q30; uint64_t q38;
};

class PlayerControls {
public:
    enum LERP_GRAPH {
        LERP_GRAPH_0 = 0,
        LERP_GRAPH_1 = 1
    };

    PlayerControlsBases bases;
    uint32_t singletonPad;
    PlayerControlsData Data;

    float GetLerpGraphValue(LERP_GRAPH aeGraph, float afValue) const;

private:
    void CalculateCameraLockedMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData);
};

extern const float DEG_180_PlayerControls;
extern const float DEG_90_PlayerControls;
extern const NiPoint2 NiPoint2_ZERO;
extern const float real_358637bd;
extern const float real_3f800000;
extern const float real_40000000;
extern bool bForceFirstPersonLerpGraph_G_uValue_str;
extern const Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCamera* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

extern bool BSInputDeviceManager_IsGamepadConnected(void* pDeviceManager);

// src: PC_PDB_2019 0x140f458c0
void PlayerControls::CalculateCameraLockedMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData) {
    arNormalizedOutputData.rotationSpeed = Data.lookInputX;
    arNormalizedOutputData.speed = !Data.bForceWalk ? Data.lookInputY : 0.0f;
    arNormalizedOutputData.strafe = 0.0f;

    arActor.movementState.GetTargetAngle(arNormalizedOutputData.TargetAngle_WS);
    const float yawScale = DEG_180_PlayerControls;
    const float pitchScale = DEG_90_PlayerControls;
    arNormalizedOutputData.TargetAngle_WS.z += yawScale * Data.lookInputX;
    arNormalizedOutputData.TargetAngle_WS.x += pitchScale * Data.lookInputY;

    NiPoint2 moveInputVec = Data.moveInputVec;
    if (!arActor.movementState.CanStrafe()) {
        moveInputVec.x = 0.0f;
    }

    if (moveInputVec.x != NiPoint2_ZERO.x || moveInputVec.y != NiPoint2_ZERO.y) {
        arNormalizedOutputData.heading = atan2f(moveInputVec.x, moveInputVec.y);
        float len = sqrtf(moveInputVec.y * moveInputVec.y + moveInputVec.x * moveInputVec.x);
        if (!(len > real_358637bd)) {
            len = 0.0f;
        }
        if (len > real_3f800000) {
            len = real_3f800000;
        } else if (len < 0.0f) {
            len = 0.0f;
        }

        bool useGraph = bForceFirstPersonLerpGraph_G_uValue_str || (&arActor == TESObjectREFR_pPlayerRefr && !pPlayer_2->IsMovementBlocked());
        LERP_GRAPH eGraph = useGraph ? LERP_GRAPH_1 : LERP_GRAPH_0;
        float v = GetLerpGraphValue(eGraph, len);
        float scale = (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) || Data.bAutoMove) ? real_40000000 : real_3f800000;
        arNormalizedOutputData.scale = scale * v;
    }
}
}   // namespace ns_PlayerControls_CalculateCameraLockedMovement

// @f4 0x140f45a90  game/ai/movement/PlayerControls.cpp:2885
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_PlayerControls_CalculateScreenSpaceMovement {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140ec1700 (the MovementData prefix)
struct __declspec(align(16)) MovementData
{
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
};

struct PlayerControlsMovementData : public MovementData
{
    __declspec(align(16)) NiPoint3A TargetAngle_WS;
};

class PlayerCamera
{
public:
    float Yaw() const
    {
        return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x194);
    }
};

class BSInputDeviceManager;
extern bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager*);


class PlayerCharacter : public Actor
{
public:
    bool UseWalkGraph() const
    {
        typedef bool (*WalkTest)(const PlayerCharacter*);
        WalkTest const* methods = *reinterpret_cast<WalkTest const* const*>(this);
        return methods[142](this);
    }
};

namespace MovementUtils
{
    void WrapEulerAngleVector(NiPoint3A& arAngles);
}

class PlayerControls
{
public:
    enum LERP_GRAPH
    {
        LG_WALK = 0,
        LG_RUN = 1
    };
    float GetLerpGraphValue(LERP_GRAPH aeGraph, float afValue) const;
    void CalculateScreenSpaceMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData);


private:
    const NiPoint2& MoveInput() const
    {
        return *reinterpret_cast<const NiPoint2*>(reinterpret_cast<const char*>(this) + 0x44);
    }
    bool UsingGamepadSpeed() const
    {
        return reinterpret_cast<const unsigned char*>(this)[0x89] != 0;
    }
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // PlayerCamera::pinstanceS
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;   // BSInputDeviceManager::pinstanceS
extern PlayerCharacter* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;   // the player
extern bool bForceFirstPersonLerpGraph_G_uValue_str;
extern const float DEG_TO_RAD_PlayerControls;   // DEG_TO_RAD
extern const float fSmallAngleS_PlayerControls;   // fSmallAngleS
extern float MaxAngleToConsiderFullInputSC_uValue_str;
extern float FirstToThirdPersonAngularScalarSC_uValue_str;
extern float real_358637bd;
extern float real_3c23d70a;
extern float real_40000000;
extern const float real_3f800000;


// src: PC_PDB_2019 0x140f45a90
void PlayerControls::CalculateScreenSpaceMovement(const Actor& arActor, PlayerControlsMovementData& arNormalizedOutputData)
{
    __declspec(align(16)) NiPoint3A currentOrientation_WS;
    // IMovementState slot 4 has no signature in the shared declaration.
    const ActorState& state = *reinterpret_cast<const ActorState*>(reinterpret_cast<const char*>(&arActor) + 0x128);
    typedef void (*GetOrientation)(const ActorState&, NiPoint3A&);
    GetOrientation const* methods = *reinterpret_cast<GetOrientation const* const*>(&state);
    methods[4](state, currentOrientation_WS);
    NiPoint2 moveInputVec = MoveInput();
    float inputLimit = real_3f800000; // Q14: retain the input limit across the heading branch
    arNormalizedOutputData.TargetAngle_WS = currentOrientation_WS;

    float fLength = sqrtf(moveInputVec.y * moveInputVec.y + moveInputVec.x * moveInputVec.x);
    if (fLength > real_358637bd)
    {
        float fInv = inputLimit / fLength;
        moveInputVec.x *= fInv;
        moveInputVec.y *= fInv;
    }
    else
    {
        moveInputVec.x = 0.0f;
        moveInputVec.y = 0.0f;
        fLength = 0.0f;
    }

    if (fLength >= real_3c23d70a)
    {
        arNormalizedOutputData.TargetAngle_WS.z = BSTSingletonSDMBase_pinstanceS_PlayerCamera->Yaw();
        NiPoint3 moveInputVec3;
        moveInputVec3.x = moveInputVec.x;
        moveInputVec3.y = moveInputVec.y;
        moveInputVec3.z = 0.0f;
        if (moveInputVec3.x != 0.0f || moveInputVec3.y != 0.0f)
        {
            const float heading = moveInputVec3.GetZAngleFromVector();
            inputLimit = real_3f800000; // Q14: refresh after computing the heading
            arNormalizedOutputData.TargetAngle_WS.z += heading;
        }
        MovementUtils::WrapEulerAngleVector(arNormalizedOutputData.TargetAngle_WS);
    }

    if (fLength > inputLimit)
        fLength = inputLimit;
    else if (fLength < 0.0f)
        fLength = 0.0f;

    bool bRun = bForceFirstPersonLerpGraph_G_uValue_str || (&arActor == TESObjectREFR_pPlayerRefr && !pPlayer_2->UseWalkGraph());
    float fSpeed = GetLerpGraphValue(bRun ? LG_RUN : LG_WALK, fLength);
    const float speedScale = (!BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && !UsingGamepadSpeed())
        ? real_3f800000 : real_40000000;
    arNormalizedOutputData.fMovementSpeed = speedScale * fSpeed;
    arNormalizedOutputData.MovementRotation.x = NiPoint3::ZERO.x;
    arNormalizedOutputData.MovementRotation.y = NiPoint3::ZERO.y;
    // Q14: retain the third scalar store before the vector subtraction.
    (&arNormalizedOutputData.MovementRotation.z)[0] = NiPoint3::ZERO.z;

    {
    __declspec(align(16)) NiPoint3A desiredOrientation_BS = arNormalizedOutputData.TargetAngle_WS - currentOrientation_WS;
    MovementUtils::WrapEulerAngleVector(desiredOrientation_BS);
    float fTurn = desiredOrientation_BS.z;
    if (fabsf(fTurn) < fSmallAngleS_PlayerControls)
        fTurn = 0.0f;
    const float fMaxTurn = DEG_TO_RAD_PlayerControls * MaxAngleToConsiderFullInputSC_uValue_str;
    const float fMinTurn = -fMaxTurn;
    if (fTurn > fMaxTurn)
        fTurn = fMaxTurn;
    else if (fTurn < fMinTurn)
        fTurn = fMinTurn;
    fTurn /= fMaxTurn;
    desiredOrientation_BS.z = fabsf(fTurn) * fTurn * FirstToThirdPersonAngularScalarSC_uValue_str;
    desiredOrientation_BS.x *= fLength;
    arNormalizedOutputData.RotationSpeed = desiredOrientation_BS;
    }
}

}   // namespace ns_PlayerControls_CalculateScreenSpaceMovement
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140f45de0  game/ai/movement/PlayerControls.cpp:466
namespace ns_PlayerControlsUtils_RemoveDeadzone {

namespace PlayerControlsUtils // src: PDB 1.10.155
{

// Squashes a look or move input vector into the deadzone-free range: axis values inside the deadzone snap to
// zero and the rest are rescaled so the full stick range maps to 0..1 per axis.
void RemoveDeadzone(NiPoint2* arInput, float afDeadzone) // src: PDB 1.10.155
{
    float absX = fabsf(arInput->x);
    float signX = arInput->x < 0.0f ? -1.0f : 1.0f;
    if (absX < afDeadzone)
        arInput->x = 0.0f;
    else
        arInput->x = (absX - afDeadzone) * signX / (1.0f - afDeadzone);

    float absY = fabsf(arInput->y);
    float signY = arInput->y < 0.0f ? -1.0f : 1.0f;
    if (absY < afDeadzone)
        arInput->y = 0.0f;
    else
        arInput->y = (absY - afDeadzone) * signY / (1.0f - afDeadzone);
}

} // namespace PlayerControlsUtils
}   // namespace ns_PlayerControlsUtils_RemoveDeadzone

// @f4 0x140f45e90  game/ai/movement/PlayerControls.cpp:484
namespace ns_PlayerControlsUtils_SnapToAxis {
extern const NiPoint2 NiPoint2_ZERO;

static inline float SnapAxisSign(float value)
{
    return value < 0.0f ? -1.0f : 1.0f;
}

static inline float SnapAxisPositive(float value)
{
    return value > 0.0f ? value : 0.0f;
}

static inline float SnapAxisCut(float other, float threshold)
{
    // Q14: Keep the positive branch explicit when scaling the other axis.
    const float scale = ((threshold - fabsf(other)) * (1.0f / threshold)) > 0.0f
        ? ((threshold - fabsf(other)) * (1.0f / threshold)) : 0.0f;
    float cut = (1.0f - scale) * threshold;
    return cut;
}

namespace PlayerControlsUtils
{
// src: PC_PDB_2019 0x140f45e90
void SnapToAxis(NiPoint2& arInput, float afThreshold)
{
    if (afThreshold > 0.0f)
    {
        if (afThreshold >= 1.0f)
            return;

        NiPoint2 newInput(NiPoint2_ZERO);
        {
            const float sign = SnapAxisSign(arInput.x);
            float cut = SnapAxisCut(arInput.y, afThreshold);
            const float amount = SnapAxisPositive(fabsf(arInput.x) - cut);
            newInput.x = fabsf(amount) * sign / (1.0f - cut);
        }
        {
            const float sign = SnapAxisSign(arInput.y);
            float cut = SnapAxisCut(arInput.x, afThreshold);
            const float amount = SnapAxisPositive(fabsf(arInput.y) - cut);
            newInput.y = fabsf(amount) * sign / (1.0f - cut);
        }
        arInput = newInput;
    }
}
}
}   // namespace ns_PlayerControlsUtils_SnapToAxis

// @f4 0x140f46000  game/ai/movement/PlayerControls.cpp:510
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerControlsUtils_ProcessLookControls {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class NiPoint2 {
public:
    float x, y;
    NiPoint2() {}
    NiPoint2(float ax, float ay) : x(ax), y(ay) {}
    NiPoint2 operator*(const NiPoint2 &p) const { return NiPoint2(x * p.x, y * p.y); }
};
namespace Movement {
struct MaxSpeeds {
    MaxSpeeds() {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                speeds[i][j] = 0.0f;
    }
    float speeds[7][4];
};
}
class IMovementState {
public:
    virtual void Unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual bool GetMaxSpeeds(Movement::MaxSpeeds &) const;
    void GetMaxRotationSpeed(const Movement::MaxSpeeds &, NiPoint3 &) const;
};
class PlayerCharacter {
public:
    char pad[0x128];
    IMovementState movementState;
};
class PlayerControls {
public:
    char pad[0x254];
    NiPoint2 lookInputOffset;
    void ProcessLookInput(NiPoint2 &arInput, NiPoint2 *apLookNormalized);
};
extern bool BSInputDeviceManager_QUsingGamepad(const BSInputDeviceManager *self);
namespace BSSpring {
template <class T> class SpringState {
public:
    T Position, Velocity;
    float fSpringConstant;
    void Simulate(float afTimeDeltaSec, const T &arTarget);
};
}
struct PlayerControlsData {
    void *unk00;
    NiPoint2 lookInput;
    NiPoint2 lookNormalized;
    char pad18[0x10];
    BSSpring::SpringState<NiPoint3> lookSpring;
};
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern PlayerCharacter *pPlayer_2;
extern NiPoint3 NiPoint3_INFINITY_POINT3;
extern float fGamepadLookMaxRotationSpring_uValue_str;
extern float appTimer_fRealTimeDelta;

static inline void CopyPoint(NiPoint3 &arTo, const NiPoint3 &arFrom) {
  arTo.x = arFrom.x;
  arTo.y = arFrom.y;
  arTo.z = arFrom.z;
}
namespace PlayerControlsUtils {
// src: PC_PDB_2019 0x140f46000
void ProcessLookControls(PlayerControlsData &arData)
{
    float offsetX = BSTSingletonSDMBase_pinstanceS_PlayerControls->lookInputOffset.x;
    float offsetY = BSTSingletonSDMBase_pinstanceS_PlayerControls->lookInputOffset.y;
    arData.lookInput.x += offsetX;
    arData.lookInput.y += offsetY;
    BSTSingletonSDMBase_pinstanceS_PlayerControls->ProcessLookInput(arData.lookInput, &arData.lookNormalized);
    if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
        Movement::MaxSpeeds maxSpeeds;
        pPlayer_2->movementState.GetMaxSpeeds(maxSpeeds);
        NiPoint3 rotationSpeeds;
        pPlayer_2->movementState.GetMaxRotationSpeed(maxSpeeds, rotationSpeeds);
        if (rotationSpeeds.x > 0.0f && rotationSpeeds.z > 0.0f) {
            if (NiPoint3_INFINITY_POINT3 == arData.lookSpring.Position)
                CopyPoint(arData.lookSpring.Position, rotationSpeeds);
            arData.lookSpring.fSpringConstant = fGamepadLookMaxRotationSpring_uValue_str;
            arData.lookSpring.Simulate(appTimer_fRealTimeDelta, rotationSpeeds);
            float pitch = arData.lookSpring.Position.z / rotationSpeeds.z;
            float yaw = arData.lookSpring.Position.x / rotationSpeeds.x;
            if (pitch > 1.0f)
                pitch = 1.0f;
            if (yaw > 1.0f)
                yaw = 1.0f;
            arData.lookInput = arData.lookInput * NiPoint2(pitch, yaw);
        }
    }
}
}
}   // namespace ns_PlayerControlsUtils_ProcessLookControls
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140f48930  game/ai/movement/PlayerControls.cpp:1257
namespace ns_AttackBlockHandler_CheckForDualAttackInput {
// src: PC_PDB_2019 0x140f48930
// AttackBlockHandler::CheckForDualAttackInput: turns the second button of a dual-attack chord into a DualAttack
// event, and remembers when the chord started so the event carries the held-down time.

// The input event hierarchy this function reads (0x28 / 0x38 / 0x40 bytes; src: PDB 1.10.155).
class InputEvent
{
public:
    virtual void dtr_InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString* QUserEvent() const;

    int eDevice;
    int _DeviceID;
    int eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    int eHandled;
};

class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;
};

// The handler's own state, which sits on top of HeldStateHandler (src: PDB 1.10.155).
class AttackBlockHandler
{
protected:
    unsigned char baseHeldStateHandler[0x28];
    unsigned __int64 uiDualAttackStartTime;

    void CheckForDualAttackInput(const ButtonEvent* apInputEvent, ButtonEvent& arOutInputEvent);
};

// File-scope statics of this function and of the string accessors it uses.
extern unsigned __int64 AttackBlockHandler_CheckForDualAttackInput_uifirstButtonPressTime_S;   // uifirstButtonPressTime_S
extern BSFixedString AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent;      // strFirstButtonEvent
extern unsigned int AttackBlockHandler_CheckForDualAttackInput_local_static_guard;       // init guard of strFirstButtonEvent
extern BSFixedString BSFixedString_QEmptyString_empty;      // BSFixedString::QEmptyString's empty string
extern unsigned int BSFixedString_QEmptyString_local_static_guard;       // init guard of that empty string
extern BSFixedString UserEvents_QDualAttack_DualAttackStr;      // UserEvents::QDualAttack's "DualAttack" string
extern unsigned int UserEvents_QDualAttack_local_static_guard;       // init guard of that string
extern const char str_empty[];       // ""
extern const char str_DualAttack[];       // "DualAttack"
extern float fDualCastChordTime_uValue_str;              // fDualCastChordTime

void BSFixedString_ctor_char(BSFixedString* apThis, const char* apString);
void BSFixedString_ctor_2(BSFixedString* apThis, const BSFixedString* apRHS);
BSFixedString* BSFixedString_operator_assign(BSFixedString* apThis, const BSFixedString* apRHS);
const BSFixedString* BSFixedString_QEmptyString();
void ButtonEvent_Init(ButtonEvent* apThis, int aeDevice, int aiDeviceID, int aiIDCode, float afValue, float afHeldDownSecs);
void atexit_BSFixedString_QEmptyString_empty();
void atexit_AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent();
void atexit_UserEvents_QDualAttack_DualAttackStr();

void AttackBlockHandler::CheckForDualAttackInput(const ButtonEvent* apInputEvent, ButtonEvent& arOutInputEvent)
{
    if ((AttackBlockHandler_CheckForDualAttackInput_local_static_guard & 1) == 0)
    {
        AttackBlockHandler_CheckForDualAttackInput_local_static_guard |= 1;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        BSFixedString_ctor_2(&AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent, &BSFixedString_QEmptyString_empty);
        atexit(atexit_AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent);
    }

    float fValue = apInputEvent->fValue;
    if (fValue != 0.0f && apInputEvent->fHeldDownSecs == 0.0f)
    {
        if (AttackBlockHandler_CheckForDualAttackInput_uifirstButtonPressTime_S == 0)
        {
            AttackBlockHandler_CheckForDualAttackInput_uifirstButtonPressTime_S = GetTickCount64();
            BSFixedString_operator_assign(&AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent, apInputEvent->QUserEvent());
            BSFixedString_operator_assign(&arOutInputEvent.strUserEvent, BSFixedString_QEmptyString());
        }
        else if (apInputEvent->QUserEvent()->pData != AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent.pData)
        {
            uiDualAttackStartTime = GetTickCount64();
            AttackBlockHandler_CheckForDualAttackInput_uifirstButtonPressTime_S = 0;
            BSFixedString_operator_assign(&AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent, BSFixedString_QEmptyString());
        }
    }
    else if (AttackBlockHandler_CheckForDualAttackInput_uifirstButtonPressTime_S != 0
             && (fValue != 0.0f && fDualCastChordTime_uValue_str <= apInputEvent->fHeldDownSecs
                 && apInputEvent->QUserEvent()->pData == AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent.pData
                 || apInputEvent->fValue == 0.0f && apInputEvent->fHeldDownSecs >= 0.0f))
    {
        float afValue = apInputEvent->fValue;
        if (afValue != 0.0f && apInputEvent->fHeldDownSecs >= 0.0f)
        {
            ButtonEvent_Init(&arOutInputEvent, apInputEvent->eDevice, apInputEvent->_DeviceID, apInputEvent->iIDCode,
                          afValue, 0.0f);
            BSFixedString_operator_assign(&arOutInputEvent.strUserEvent, apInputEvent->QUserEvent());
        }
        AttackBlockHandler_CheckForDualAttackInput_uifirstButtonPressTime_S = 0;
        BSFixedString_operator_assign(&AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent, BSFixedString_QEmptyString());
    }

    if (uiDualAttackStartTime != 0)
    {
        float afHeldDownSecs;
        if (apInputEvent->fValue == 0.0f || apInputEvent->fHeldDownSecs != 0.0f)
            afHeldDownSecs = (float)(GetTickCount64() - uiDualAttackStartTime) * 0.001f;
        else
            afHeldDownSecs = 0.0f;
        ButtonEvent_Init(&arOutInputEvent, apInputEvent->eDevice, apInputEvent->_DeviceID, apInputEvent->iIDCode,
                      apInputEvent->fValue, afHeldDownSecs);
        if ((UserEvents_QDualAttack_local_static_guard & 1) == 0)
        {
            UserEvents_QDualAttack_local_static_guard |= 1;
            BSFixedString_ctor_char(&UserEvents_QDualAttack_DualAttackStr, str_DualAttack);
            atexit(atexit_UserEvents_QDualAttack_DualAttackStr);
        }
        BSFixedString_operator_assign(&arOutInputEvent.strUserEvent, &UserEvents_QDualAttack_DualAttackStr);
        if (apInputEvent->fValue == 0.0f && apInputEvent->fHeldDownSecs >= 0.0f)
            uiDualAttackStartTime = 0;
    }
}
}   // namespace ns_AttackBlockHandler_CheckForDualAttackInput

// @f4 0x140f48d00  game/ai/movement/PlayerControls.cpp:1583
namespace ns_AttackBlockHandler_DoRightAttack {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class TESBoundObject
{
};



// src: PC_PDB_2019 (BGSObjectInstanceT: the object and its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    TBO_InstanceData* spInstanceData;
};



// src: PC_PDB_2019 (PlayerCharacter; IsInCombat is vftable slot 254, +0x7f0)
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown_5();
    virtual void unknown_6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown_50();
    virtual void unknown_51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown_76();
    virtual void unknown_77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown_112();
    virtual void unknown_113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown_139();
    virtual void unknown_140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown_161();
    virtual void unknown_162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown_179();
    virtual void unknown_180();
    virtual void unknown_181();
    virtual void unknown_182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual bool IsInCombat();

    unsigned char pad_008[0x130 - 0x08];
    unsigned int uiMoveState;       // 0x130
    unsigned int uiWeaponState;     // 0x134 (bit 4: want blocking)
    unsigned char pad_138[0xce0 - 0x138];
    float fFireWeaponEventTimer;    // 0xce0
};

int ActorUtils_GetAttackAction_Actor(PlayerCharacter* player);
bool PlayerControls_DoAction(PlayerControls* controls, int action, int tryAction);
bool ProcessLists_AreHostileActorsNear(ProcessLists* processLists, void* target);
void TESObjectREFR_Events_SendOnPlayerFireWeapon(TESBoundObject* object);
void Actor_GetCurrentWeapon(PlayerCharacter* player, BGSObjectInstanceT<TESObjectWEAP>* result, unsigned int equipIndex);

// src: PDB 1.10.155 (NiPointer: the player pointer object)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
    T* operator->() { return m_pObject; }
};

extern NiPointer<PlayerCharacter> pPlayer_2;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned int BGSEquipIndex_DEFAULT;
extern float fPlayerFireWeaponEvent_uValue_str;
extern SettingT<INISettingCollection> fInitialPowerAttackDelay_G;
extern SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G;
extern SettingT<INISettingCollection> fInitialPowerBashDelay_G_2;
extern SettingT<INISettingCollection> fSubsequentPowerBashDelay_G_2;


// src: PDB 1.10.155 (AttackBlockHandler layout)
class AttackBlockHandler
{
    unsigned char pad_000[0x38];

public:
    enum POWER_ATTACK_STATE
    {
        PAS_NONE = 0,
        PAS_LEFT = 1,
        PAS_RIGHT = 2,
        PAS_DUAL = 3
    };

    POWER_ATTACK_STATE eCheckForPowerAttack;   // 0x38
    unsigned char pad_03c[0x40 - 0x3c];
    SettingT<INISettingCollection>* pInitialDelay;      // 0x40
    SettingT<INISettingCollection>* pSubsequentDelay;   // 0x48
    float fAttackTimer;                                 // 0x50
    unsigned char pad_054[0x58 - 0x54];
    unsigned __int64 uiRightAttackTimestamp;            // 0x58
    float fRightAttackHeldSeconds;                      // 0x60
    float fRightAttackLastHeldSeconds;                  // 0x64
    float fRightAttackLatchEngage;                      // 0x68
    float fRightAttackLatchRelease;                     // 0x6c
    unsigned char pad_070[0x74 - 0x70];
    bool bRightAttackQueued;                            // 0x74
    bool bRightAttackPrevFrame;                         // 0x75
    bool bSetAttackTimer;                               // 0x76

protected:
    void DoRightAttack();
};

// src: PC_PDB_2019 0x140f48d00
void AttackBlockHandler::DoRightAttack()
{
    if (!(0.0f < fAttackTimer) && !bRightAttackPrevFrame)
    {
        bRightAttackQueued = false;

        int attackAction = ActorUtils_GetAttackAction_Actor(pPlayer_2.m_pObject);

        if (PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, attackAction, ActionInput::AP_TRY))
        {
            unsigned __int64 tickCount = GetTickCount64();
            fRightAttackLastHeldSeconds = -1.0f;
            bRightAttackPrevFrame = true;
            bSetAttackTimer = true;
            uiRightAttackTimestamp = tickCount;

            if (!(0.0f < pPlayer_2->fFireWeaponEventTimer) && !pPlayer_2->IsInCombat() && !ProcessLists_AreHostileActorsNear(BSTSingletonSDMBase_pinstanceS_ProcessLists, nullptr))
            {
                BGSObjectInstanceT<TESObjectWEAP> currentWeapon;
                Actor_GetCurrentWeapon(pPlayer_2.m_pObject, &currentWeapon, BGSEquipIndex_DEFAULT);
                TESObjectREFR_Events_SendOnPlayerFireWeapon((TESBoundObject*)currentWeapon.pObject);
                TBO_InstanceData* instanceData = currentWeapon.spInstanceData;
                if (instanceData != nullptr && _InterlockedDecrement(&instanceData->uiRefCount) == 0)
                    delete instanceData;
                pPlayer_2->fFireWeaponEventTimer = fPlayerFireWeaponEvent_uValue_str;
            }
        }

        if (eCheckForPowerAttack == PAS_NONE)
        {
            unsigned char wantBlocking = (unsigned char)((pPlayer_2->uiWeaponState >> 4) & 1);
            if (!wantBlocking)
            {
                pInitialDelay = &fInitialPowerAttackDelay_G;
                pSubsequentDelay = &fSubsequentPowerAttackDelay_G;
            }
            else
            {
                pInitialDelay = &fInitialPowerBashDelay_G_2;
                pSubsequentDelay = &fSubsequentPowerBashDelay_G_2;
            }
            eCheckForPowerAttack = PAS_RIGHT;
        }
    }
}
}   // namespace ns_AttackBlockHandler_DoRightAttack

// @f4 0x140f48e80  game/ai/movement/PlayerControls.cpp:1323
namespace ns_AttackBlockHandler_HandleDualAttackEvent {
namespace MagicSystem {
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
}

class MagicItem {
public:
  bool IsSelfTargetedOnly();
};


class ActorState {
public:
  virtual void ActorStateVirtual0();
  unsigned movement;
  unsigned weaponFlags : 1;
  unsigned weaponState : 3;
};

class Actor {
public:
  virtual void ActorVirtual0(); virtual void ActorVirtual1(); virtual void ActorVirtual2(); virtual void ActorVirtual3(); virtual void ActorVirtual4(); virtual void ActorVirtual5(); virtual void ActorVirtual6(); virtual void ActorVirtual7(); virtual void ActorVirtual8(); virtual void ActorVirtual9(); virtual void ActorVirtual10(); virtual void ActorVirtual11(); virtual void ActorVirtual12(); virtual void ActorVirtual13(); virtual void ActorVirtual14(); virtual void ActorVirtual15(); virtual void ActorVirtual16(); virtual void ActorVirtual17(); virtual void ActorVirtual18(); virtual void ActorVirtual19(); virtual void ActorVirtual20(); virtual void ActorVirtual21(); virtual void ActorVirtual22(); virtual void ActorVirtual23(); virtual void ActorVirtual24(); virtual void ActorVirtual25(); virtual void ActorVirtual26(); virtual void ActorVirtual27(); virtual void ActorVirtual28(); virtual void ActorVirtual29(); virtual void ActorVirtual30(); virtual void ActorVirtual31(); virtual void ActorVirtual32(); virtual void ActorVirtual33(); virtual void ActorVirtual34(); virtual void ActorVirtual35(); virtual void ActorVirtual36(); virtual void ActorVirtual37(); virtual void ActorVirtual38(); virtual void ActorVirtual39(); virtual void ActorVirtual40(); virtual void ActorVirtual41(); virtual void ActorVirtual42(); virtual void ActorVirtual43(); virtual void ActorVirtual44(); virtual void ActorVirtual45(); virtual void ActorVirtual46(); virtual void ActorVirtual47(); virtual void ActorVirtual48(); virtual void ActorVirtual49(); virtual void ActorVirtual50(); virtual void ActorVirtual51(); virtual void ActorVirtual52(); virtual void ActorVirtual53(); virtual void ActorVirtual54(); virtual void ActorVirtual55(); virtual void ActorVirtual56(); virtual void ActorVirtual57(); virtual void ActorVirtual58(); virtual void ActorVirtual59(); virtual void ActorVirtual60(); virtual void ActorVirtual61(); virtual void ActorVirtual62(); virtual void ActorVirtual63(); virtual void ActorVirtual64(); virtual void ActorVirtual65(); virtual void ActorVirtual66(); virtual void ActorVirtual67(); virtual void ActorVirtual68(); virtual void ActorVirtual69(); virtual void ActorVirtual70(); virtual void ActorVirtual71(); virtual void ActorVirtual72(); virtual void ActorVirtual73(); virtual void ActorVirtual74(); virtual void ActorVirtual75(); virtual void ActorVirtual76(); virtual void ActorVirtual77(); virtual void ActorVirtual78(); virtual void ActorVirtual79(); virtual void ActorVirtual80(); virtual void ActorVirtual81(); virtual void ActorVirtual82(); virtual void ActorVirtual83(); virtual void ActorVirtual84(); virtual void ActorVirtual85(); virtual void ActorVirtual86(); virtual void ActorVirtual87(); virtual void ActorVirtual88(); virtual void ActorVirtual89(); virtual void ActorVirtual90(); virtual void ActorVirtual91(); virtual void ActorVirtual92(); virtual void ActorVirtual93(); virtual void ActorVirtual94(); virtual void ActorVirtual95(); virtual void ActorVirtual96(); virtual void ActorVirtual97(); virtual void ActorVirtual98(); virtual void ActorVirtual99(); virtual void ActorVirtual100(); virtual void ActorVirtual101(); virtual void ActorVirtual102(); virtual void ActorVirtual103(); virtual void ActorVirtual104(); virtual void ActorVirtual105(); virtual void ActorVirtual106(); virtual void ActorVirtual107(); virtual void ActorVirtual108(); virtual void ActorVirtual109(); virtual void ActorVirtual110(); virtual void ActorVirtual111(); virtual void ActorVirtual112(); virtual void ActorVirtual113(); virtual void ActorVirtual114(); virtual void ActorVirtual115(); virtual void ActorVirtual116(); virtual void ActorVirtual117(); virtual void ActorVirtual118(); virtual void ActorVirtual119(); virtual void ActorVirtual120(); virtual void ActorVirtual121(); virtual void ActorVirtual122(); virtual void ActorVirtual123();
  virtual ActorMagicCaster *GetMagicCaster(MagicSystem::CastingSource aeSource);
  virtual void ActorVirtual125(); virtual void ActorVirtual126(); virtual void ActorVirtual127(); virtual void ActorVirtual128(); virtual void ActorVirtual129(); virtual void ActorVirtual130(); virtual void ActorVirtual131(); virtual void ActorVirtual132(); virtual void ActorVirtual133(); virtual void ActorVirtual134(); virtual void ActorVirtual135(); virtual void ActorVirtual136(); virtual void ActorVirtual137(); virtual void ActorVirtual138(); virtual void ActorVirtual139(); virtual void ActorVirtual140(); virtual void ActorVirtual141(); virtual void ActorVirtual142(); virtual void ActorVirtual143(); virtual void ActorVirtual144(); virtual void ActorVirtual145(); virtual void ActorVirtual146(); virtual void ActorVirtual147(); virtual void ActorVirtual148(); virtual void ActorVirtual149(); virtual void ActorVirtual150(); virtual void ActorVirtual151(); virtual void ActorVirtual152(); virtual void ActorVirtual153(); virtual void ActorVirtual154(); virtual void ActorVirtual155(); virtual void ActorVirtual156(); virtual void ActorVirtual157(); virtual void ActorVirtual158(); virtual void ActorVirtual159(); virtual void ActorVirtual160(); virtual void ActorVirtual161(); virtual void ActorVirtual162(); virtual void ActorVirtual163(); virtual void ActorVirtual164(); virtual void ActorVirtual165(); virtual void ActorVirtual166(); virtual void ActorVirtual167(); virtual void ActorVirtual168(); virtual void ActorVirtual169(); virtual void ActorVirtual170(); virtual void ActorVirtual171(); virtual void ActorVirtual172(); virtual void ActorVirtual173(); virtual void ActorVirtual174(); virtual void ActorVirtual175(); virtual void ActorVirtual176(); virtual void ActorVirtual177(); virtual void ActorVirtual178(); virtual void ActorVirtual179(); virtual void ActorVirtual180(); virtual void ActorVirtual181(); virtual void ActorVirtual182(); virtual void ActorVirtual183(); virtual void ActorVirtual184(); virtual void ActorVirtual185(); virtual void ActorVirtual186(); virtual void ActorVirtual187(); virtual void ActorVirtual188(); virtual void ActorVirtual189(); virtual void ActorVirtual190(); virtual void ActorVirtual191(); virtual void ActorVirtual192(); virtual void ActorVirtual193(); virtual void ActorVirtual194(); virtual void ActorVirtual195(); virtual void ActorVirtual196(); virtual void ActorVirtual197(); virtual void ActorVirtual198(); virtual void ActorVirtual199(); virtual void ActorVirtual200();
  virtual void DrawWeaponMagicHands(bool abDraw);
  char pad08[0x120];
  ActorState actorState;
  char pad138[0x3e8 - 0x138];
  MagicItem *selectedSpell[4];
  MagicItem *GetSelectedSpell(MagicSystem::CastingSource aeSource) { return selectedSpell[aeSource]; }
  bool HasCastableSpell(MagicSystem::CastingSource aeWhichHand) const;
  bool DualCastSpell(TESObjectREFR *apTarget);
};
enum PLAYER_ACTION { kPlayerActionNone, kCast = 2, kSelf = 12 };
enum DEFAULT_OBJECT { kDefaultObjectNone };
namespace ActionInput {
enum ACTIONPRIORITY { kPriorityNone };
}
class PlayerCharacter : public Actor {
public:
  void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR *apActObject);
};

class PlayerControls {
public:
  bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class ButtonEvent {
public:
  virtual ~ButtonEvent();
  char pad08[0x30];
  float value;
  float heldDownSecs;
  bool QJustPressed() const { return value != 0.0f && heldDownSecs == 0.0f; }
  bool QReleased() const { return value == 0.0f && heldDownSecs >= 0.0f; }
  bool QHeldDown(float afSeconds) const {
    return value != 0.0f && heldDownSecs >= afSeconds;
  }
};

namespace SpellAttack {
struct Event {
  MagicItem *spell;
};
}

extern BSTEventSource<SpellAttack::Event> &SpellAttack_QEventSource();
extern void BSTEventSource_SpellAttack_Event_Notify(BSTEventSource<SpellAttack::Event> *self,
                          SpellAttack::Event const &arEvent);

extern PlayerCharacter *pPlayer_2;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern SettingT<INISettingCollection> fInitialPowerBashDelay_G;
extern SettingT<INISettingCollection> fSubsequentPowerBashDelay_G;

class HeldStateHandler {
public:
  virtual ~HeldStateHandler();
  char pad08[0x20];
};

class AttackBlockHandler : public HeldStateHandler {
public:
  enum POWER_ATTACK_STATE { kNone, kState1, kState2, kCheck };
  unsigned __int64 uiDualAttackStartTime;
  const char *strDebounceEvent;
  POWER_ATTACK_STATE eCheckForPowerAttack;
  unsigned uiNumPowerAttacks;
  SettingT<INISettingCollection> *pInitialDelay;
  SettingT<INISettingCollection> *pSubsequentDelay;
  float fAttackTimer;
  unsigned __int64 uiRightAttackTimestamp;
  float fRightAttackHeldSeconds;
  float fRightAttackLastHeldSeconds;
  float fRightAttackLatchEngage;
  float fRightAttackLatchRelease;
  bool bDebounce;
  bool bCastAttemptMade;
  bool bLeftAttackButtonHeld;
  bool bRightAttackButtonHeld;
  bool bRightAttackQueued;
  bool bRightAttackPrevFrame;
  bool bSetAttackTimer;
  bool bCheckPostMeleeActions;
  bool bCheckPostThrowActions;

protected:
  void HandleMagicEvent(const ButtonEvent &arEvent,
                        MagicSystem::CastingSource aeHand);
  void HandlePowerAttacks(float afHeldTime);
  void HandleDualAttackEvent(const ButtonEvent &arEvent);
};

// src: PC_PDB_2019 0x140f48e80
void AttackBlockHandler::HandleDualAttackEvent(const ButtonEvent &arEvent) {
  if (pPlayer_2->HasCastableSpell(MagicSystem::LEFT_HAND) &&
      pPlayer_2->HasCastableSpell(MagicSystem::RIGHT_HAND)) {
    if (arEvent.QJustPressed()) {
      if (static_cast<int>(pPlayer_2->actorState.weaponState) >= 3) {
        ActorMagicCaster *caster = pPlayer_2->GetMagicCaster(MagicSystem::LEFT_HAND);
        PlayerCharacter *player = pPlayer_2;
        MagicItem *spell = player->selectedSpell[caster->GetCastingSource()];
        pPlayer_2->DualCastSpell(0);
        bCastAttemptMade = true;
        if (spell->IsSelfTargetedOnly())
          pPlayer_2->AddPlayerAction(kSelf, 0);
        else
          pPlayer_2->AddPlayerAction(kCast, 0);
        SpellAttack::Event event = {spell};
        BSTEventSource_SpellAttack_Event_Notify(&SpellAttack_QEventSource(), event);
      } else {
        pPlayer_2->DrawWeaponMagicHands(true);
      }
    } else {
      HandleMagicEvent(arEvent, MagicSystem::LEFT_HAND);
    }
  } else if (arEvent.QJustPressed()) {
    BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(static_cast<DEFAULT_OBJECT>(0x29),
                            static_cast<ActionInput::ACTIONPRIORITY>(2));
    if (eCheckForPowerAttack == kNone) {
      eCheckForPowerAttack = kCheck;
      pInitialDelay = &fInitialPowerBashDelay_G;
      pSubsequentDelay = &fSubsequentPowerBashDelay_G;
    }
  } else if (eCheckForPowerAttack == kCheck && arEvent.QHeldDown(0.0f)) {
    HandlePowerAttacks(arEvent.heldDownSecs);
  } else if (arEvent.QReleased()) {
    BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(static_cast<DEFAULT_OBJECT>(0x2a),
                            static_cast<ActionInput::ACTIONPRIORITY>(2));
    if (eCheckForPowerAttack == kCheck) {
      eCheckForPowerAttack = kNone;
      uiNumPowerAttacks = 0;
    }
  }
}
}   // namespace ns_AttackBlockHandler_HandleDualAttackEvent

// @f4 0x140f49510  game/ai/movement/PlayerControls.cpp:2128
namespace ns_AutoMoveHandler_HandleEvent {
// AutoMoveHandler::HandleEvent(const ButtonEvent*): when the auto-move button is let go (value 0, held time not
// negative), auto-move is switched on or off; the event is marked as fully used (2).
// src: modding community (CommonLibF4: BSInputEventUser's button HandleEvent is vtable slot 8; ButtonEvent's value
// and held-down time)


// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData {
    uint64_t MoveInputVec;     // 00
    uint64_t LookInputVec;     // 08
    uint64_t LookInputVecNormalized;     // 10
    uint64_t PrevMoveVec;     // 18
    uint64_t PrevLookVec;     // 20
    uint64_t unk28;     // 28
    uint64_t unk30;     // 30
    uint64_t unk38;     // 38
    uint32_t RotationSpeedSpring_fSpringConstant;     // 40
    bool     bAutoMove;  // 44
};

// Handles the auto-move control.  src: RTTI
class AutoMoveHandler {
public:
    virtual void HandleEvent(ButtonEvent* a_event);

    uint64_t                      unk08;  // 08
    PlayerControlsData* data;   // 10
};

void AutoMoveHandler::HandleEvent(ButtonEvent* apEvent)
{
    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f) {
        data->bAutoMove = !data->bAutoMove;
    }
    apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
}
}   // namespace ns_AutoMoveHandler_HandleEvent

// @f4 0x140f49540  game/ai/movement/PlayerControls.cpp:1787
namespace ns_GrabRotationHandler_HandleEvent {
struct StringRef
{
    void* value;
};

struct ButtonEvent
{
    virtual void unk00() = 0;
    virtual void HasIDCode() = 0;
    virtual StringRef* QUserEvent() = 0;
    uint64_t unk08Data;
    uint64_t unk10Data;
    uint64_t pNext;
    uint32_t uiTimeCode;
    uint32_t eHandled;
    uint64_t strUserEvent;
    uint64_t unk30Data;
    float fValue;
    float fHeldDownSecs;
};

struct GrabRotationHandler
{
    uint64_t unk00Data;
    uint64_t unk08Data;
    uint64_t rData;
    uint64_t unk18Data;
    uint64_t unk20Data;
    uint8_t ucCurrentGrabRotAxis;
};

extern "C" {
extern uint32_t UserEvents_QSprint_local_static_guard;
extern void* UserEvents_QSprint_SprintStr;
extern uint32_t UserEvents_QPrimaryAttack_local_static_guard;
extern void* UserEvents_QPrimaryAttack_PrimaryAttackStr;
extern uint8_t atexit_UserEvents_QSprint_SprintStr;
extern uint8_t atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr;
extern void* pPlayer_2;
extern float real_3f800000;
extern float real_bf800000;
extern float real_3d4ccccd;
extern char str_Sprint[];
extern char str_PrimaryAttack[];
void BSFixedString_ctor_char(void* str, const char* value);
void atexit_atonexit(void* registry);
void PlayerCharacter_ModGrabUserRotation(void* target, uint8_t index, float value);
}

void GrabRotationHandler_HandleEvent(GrabRotationHandler* source, ButtonEvent* apEvent)
{
    if ((UserEvents_QSprint_local_static_guard & 1) == 0)
    {
        UserEvents_QSprint_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QSprint_SprintStr, str_Sprint);
        atexit_atonexit(&atexit_UserEvents_QSprint_SprintStr);
    }

    StringRef* ref = apEvent->QUserEvent();
    if (ref->value == UserEvents_QSprint_SprintStr)
    {
        if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
            source->ucCurrentGrabRotAxis = (source->ucCurrentGrabRotAxis + 1) % 3;
    }
    else
    {
        if ((UserEvents_QPrimaryAttack_local_static_guard & 1) == 0)
        {
            UserEvents_QPrimaryAttack_local_static_guard |= 1;
            BSFixedString_ctor_char(&UserEvents_QPrimaryAttack_PrimaryAttackStr, str_PrimaryAttack);
            atexit_atonexit(&atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr);
        }

        StringRef* other = apEvent->QUserEvent();
        float scale = (other->value == UserEvents_QPrimaryAttack_PrimaryAttackStr) ? real_3f800000 : real_bf800000;
        PlayerCharacter_ModGrabUserRotation(pPlayer_2, source->ucCurrentGrabRotAxis, scale * apEvent->fValue * real_3d4ccccd);
    }

    apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
}
}   // namespace ns_GrabRotationHandler_HandleEvent

// @f4 0x140f49670  game/ai/movement/PlayerControls.cpp:2187
namespace ns_JumpHandler_HandleEvent {
// The player singleton and the sound/notification owner.  src: reasoned name
extern "C" void* pPlayer_2;
extern "C" void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// Actor and weapon-state probes used to decide whether the jump is instant.
// src: reasoned name
extern "C" void* Actor_GetCharController(void* player);
extern "C" bool Actor_IsOnMount(void* player);
extern "C" bool ActorState_DoGetMoveModeBits(void* subobject, uint32_t mask);
extern "C" void Actor_Jump(void* player, float value);
extern "C" void PlayerControls_DoAction(void* owner, uint32_t id, uint32_t mode);


// JumpHandler state: whether the airborne transition was already reported.
// src: reasoned name
struct JumpHandler {
    uint8_t pad020[0x20];
    uint8_t m_bAirborneReported;    // 0x20
};

// Handles the jump transition for this frame: an instant jump when the actor
// leaves the ground without an offset, otherwise tracks the airborne report.
// src: JumpHandler, virtual function slot 8 (RTTI)
void JumpHandler_HandleEvent(JumpHandler* self, ButtonEvent* apEvent)
{
    float height = apEvent->fValue;

    if (height != 0.0f && apEvent->fHeldDownSecs == 0.0f) {
        void* actor = Actor_GetCharController(pPlayer_2);
        bool skipAnimation = ((*(uint32_t*)((char*)actor + 0x300) >> 10) & 1) ? true : false;
        if ((actor != 0 && skipAnimation)
            || Actor_IsOnMount(pPlayer_2)
            || ActorState_DoGetMoveModeBits((char*)pPlayer_2 + 0x128, 0x400))
            Actor_Jump(pPlayer_2, -FLT_MAX);
    } else if (!self->m_bAirborneReported && height != 0.0f && apEvent->fHeldDownSecs >= 0.4f) {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_INTERACTION_EXIT_ALT, ActionInput::AP_TRY);
        self->m_bAirborneReported = 1;
    } else if (height == 0.0f && apEvent->fHeldDownSecs >= 0.0f) {
        self->m_bAirborneReported = 0;
    }

    apEvent->eHandled = InputEvent::HR_HANDLED_CONTINUE;
}
}   // namespace ns_JumpHandler_HandleEvent

// @f4 0x140f49830  game/ai/movement/PlayerControls.cpp:941
namespace ns_LookHandler_HandleEvent_ThumbstickEvent {
// LookHandler::HandleEvent(const ThumbstickEvent*): the look stick. When the stick is pushed past 0.05 on either axis
// while the camera-side check allows it (BSTSingletonSDMBase_pinstanceS_MenuTopicManager, MenuTopicManager_StopRotation) and the player is in the state PlayerCharacter_QUpdatingDialogueRotation
// tests, PlayerCharacter_StopRotation runs on the player. Unless the player is in that state, the stick's x and y become the look
// input in the player controls' data. The event is marked handled.
// src: modding community (CommonLibF4: BSInputEventUser's thumbstick HandleEvent is vtable slot 4; the event's
// handled field)


// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData {
    uint64_t MoveInputVec;  // 00
    float    LookInputVec_x;  // 08
    float    LookInputVec_y;  // 0C
};

struct Player {
    bool PlayerCharacter_QUpdatingDialogueRotation();  // (reasoned) a state in which the stick does not look around
    void PlayerCharacter_StopRotation();
};

struct CameraSide {
    bool MenuTopicManager_StopRotation();

    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint32_t unk48;  // 48
    bool     active; // 4C
};

extern Player*     pPlayer_2;  // the player
extern CameraSide* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Handles the look controls.  src: RTTI
class LookHandler {
public:
    virtual void HandleEvent(ThumbstickEvent* a_event);

    uint64_t                     unk08;  // 08
    PlayerControlsData* data;   // 10
};

void LookHandler::HandleEvent(ThumbstickEvent* apEvent)
{
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->active && (apEvent->fXValue > 0.05f || apEvent->fYValue > 0.05f) && pPlayer_2->PlayerCharacter_QUpdatingDialogueRotation() &&
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->MenuTopicManager_StopRotation()) {
        pPlayer_2->PlayerCharacter_StopRotation();
    }
    if (!pPlayer_2->PlayerCharacter_QUpdatingDialogueRotation()) {
        data->LookInputVec_x = apEvent->fXValue;
        data->LookInputVec_y = apEvent->fYValue;
    }
    apEvent->eHandled = InputEvent::HR_HANDLED_CONTINUE;
}
}   // namespace ns_LookHandler_HandleEvent_ThumbstickEvent

// @f4 0x140f498d0  game/ai/movement/PlayerControls.cpp:2323
namespace ns_MeleeThrowHandler_HandleEvent {
// src: PC_PDB_2019 0x140f498d0
struct ButtonEvent {
    virtual void Unk00() = 0;
    virtual void HasIDCode() = 0;
    virtual const void* GetName() const = 0;
    uint8_t unk08[0x1c];
    mutable uint32_t id;
    uint8_t unk28[0x10];
    float fValue;
    float fHeldDownSecs;
};

class HeldStateHandler {
public:
    virtual ~HeldStateHandler() {}
    virtual void HandleEvent(const ButtonEvent* apEvent) = 0;
    uint8_t unk10[0x20];
};

class MeleeThrowHandler : public HeldStateHandler {
public:
    bool bButtonHoldDebounce;
    bool bPressRegistered;
    bool bQueueThrow;
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

struct WeaponObject {
    uint8_t unk00[0x2cf];
    uint8_t unk2cf;
};

struct TBO_InstanceData {
    virtual void Release(uint32_t flags) = 0;
    long uiRefCount;
};

struct ObjectInstance {
    WeaponObject* object;
    TBO_InstanceData* refCounted;
};

class ActorValueInfo;

struct PowerArmorComponent {
    virtual void Unk00();
    virtual float SetValue(void* value);
};

struct Actor {
    virtual void Unk000() = 0; virtual void GetFormComponentType() = 0; virtual void InitializeDataComponent() = 0; virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0; virtual void Unk028() = 0; virtual void Unk030() = 0; virtual void InitializeData() = 0;
    virtual void ClearData() = 0; virtual void Load() = 0; virtual void LoadPartial() = 0; virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0; virtual void AddChange() = 0; virtual void RemoveChange() = 0; virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0; virtual void SaveGame() = 0; virtual void LoadGame() = 0; virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0; virtual void Revert() = 0; virtual void InitItemImpl() = 0; virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0; virtual void GetSavedFormType() = 0; virtual void GetFormDetailedString() = 0; virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0; virtual void GetPlayable() = 0; virtual void IsHeadingMarker() = 0; virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0; virtual void QHasCurrents() = 0; virtual void GetObstacle() = 0; virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0; virtual void GetMustUpdate() = 0; virtual void SetOnLocalMap() = 0; virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0; virtual void SetAltered() = 0; virtual void SaveObjectBound() = 0; virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0; virtual void LoadPreviewTransform() = 0; virtual void IsBoundObject() = 0; virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0; virtual void IsWater() = 0; virtual void Unk190() = 0; virtual void Unk198() = 0;
    virtual void GetRefCount() = 0; virtual void GetTextForParsedSubTag() = 0; virtual void Copy() = 0; virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0; virtual void GetFormEditorIDLength() = 0; virtual void GetFormEditorID() = 0; virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0; virtual void IsParentFormTree() = 0; virtual void IsFormTypeChild() = 0; virtual void LoopingActivate() = 0;
    virtual void Activate() = 0; virtual void SetFormID() = 0; virtual void GetObjectTypeName() = 0; virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0; virtual void GetPreviewTransform() = 0; virtual void GetSoundTagComponent() = 0; virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0; virtual void GetDesirability() = 0; virtual void Predestroy() = 0; virtual void PreModelLoaderQueueing() = 0;
    virtual void Unk260() = 0; virtual void Unk268() = 0; virtual void IsTalking() = 0; virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0; virtual void UpdateSoundCallBack() = 0; virtual void SetDialoguewithPlayer() = 0; virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0; virtual void GetFullLODRef() = 0; virtual void SetFullLODRef() = 0; virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0; virtual void GetAllowPromoteToPersistent() = 0; virtual void DoesFloat() = 0; virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0; virtual void SetCurrentScene() = 0; virtual void UpdateInDialogue() = 0; virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0; virtual void StopCurrentDialogue() = 0; virtual void FadeCurrentDialogue() = 0; virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0; virtual void SetActorCause() = 0; virtual void GetActorCause() = 0; virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0; virtual void GetStartingAngle() = 0; virtual void GetStartingLocation() = 0; virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0; virtual void RemoveItem() = 0; virtual void AddWornOutfitImpl() = 0; virtual void AddWornItem() = 0;
    virtual void Unk380() = 0; virtual void Unk388() = 0; virtual void SetEquipStateLocked() = 0; virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0; virtual void RemoveAllObjectsWorn() = 0; virtual void PostRemoveWornObject() = 0; virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0; virtual void AdjustItemWeight() = 0; virtual void AddObjecttoContainer() = 0; virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0; virtual void GetMagicTarget() = 0; virtual void IsChild() = 0; virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0; virtual void GetFaceNodeSkinned() = 0; virtual void GetFaceNode() = 0; virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0; virtual void InitHavok() = 0; virtual void Load3D() = 0; virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0; virtual void ShouldBackgroundClone() = 0; virtual void IsReadyForAttach() = 0; virtual void Unk458() = 0;
    virtual void Unk460() = 0; virtual void GetFullyLoaded3D() = 0; virtual void Is3rdPersonVisible() = 0; virtual void PopulateGraphProjectsToLoad() = 0;
    virtual void GetTESModel() = 0; virtual void GetVisualsRace() = 0; virtual void GetPhysicsTransform() = 0; virtual void GetBoundMin() = 0;
    virtual void GetBoundMax() = 0; virtual void GetBehaviorRootNameOverrides() = 0; virtual void GetBehaviorRootNameReplacement() = 0; virtual void GetBehaviorRootData() = 0;
    virtual void OnHeadInitialized() = 0; virtual void InitNonNPCAnimation() = 0; virtual void CheckAndFixSkinAndBoneOrder() = 0; virtual void ModifyAnimationUpdateData() = 0;
    virtual void ShouldSaveAnimationOnUnloading() = 0; virtual void ShouldSaveAnimationOnSaving() = 0; virtual void ShouldPerformRevert() = 0; virtual void UpdateAnimation() = 0;
    virtual void CollectPickNodes() = 0; virtual void Unk508() = 0; virtual void Unk510() = 0; virtual void GetCurrentBiped() = 0;
    virtual void SetBiped() = 0; virtual void AttachWeapon() = 0; virtual void RemoveWeapon() = 0; virtual void CreateInventoryList() = 0;
    virtual void DestroyInventoryList() = 0; virtual void SetRunsInLow() = 0; virtual void SetObjectReference() = 0; virtual void MoveHavok() = 0;
    virtual void GetLinearVelocity() = 0; virtual void ApplyMovementDelta() = 0; virtual void SetActionComplete() = 0; virtual void SetMovementComplete() = 0;
    virtual void Disable() = 0; virtual void ResetInventory() = 0; virtual void GetCurrent3D() = 0; virtual void Unk598() = 0;
    virtual void Unk5a0() = 0; virtual void Unk5a8() = 0; virtual void Unk5b0() = 0; virtual void OnAddCellPerformQueueReference() = 0;
    virtual void DoMoveToHigh() = 0; virtual void TryMoveToMiddleLow() = 0; virtual void TryChangeSkyCellActorsProcessLevel() = 0; virtual void SetDisplayGeometry() = 0;
    virtual void TryUpdateActorLastSeenTime() = 0; virtual void SaveGameTest() = 0; virtual void GetSaveParentCell() = 0; virtual void SetParentCell() = 0;
    virtual void IsDead() = 0; virtual void ProcessInWater() = 0; virtual void ApplyCurrent() = 0; virtual void GetDecalGroup() = 0;
    virtual void InitDefaultWornImpl() = 0; virtual void HasKeywordHelper() = 0; virtual void PlayPickUpSound() = 0; virtual void GetHeading() = 0;
    virtual void SetAvoidanceDisabled() = 0;
    virtual void HandleAction(uint8_t enabled) = 0;
    uint8_t unk08[0x50];
    PowerArmorComponent powerArmor;
    uint8_t unk60[0xd4];
    uint32_t flags134;
    uint8_t pad138[0x1c8];
    AIProcess* pCurrentProcess;
};

extern Actor* pPlayer_2;
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
bool PowerArmor_QActorInPowerArmor(Actor* actor);
void PowerArmor_FireFusionCore(Actor* actor);
void* PowerArmor_GetFusionCoreLaunchPerk();
uint8_t Actor_GetPerkRank(Actor* actor, void* perk);

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
bool PlayerControls_CanPerformAction(PlayerControls* controls, uint32_t action);
bool PlayerControls_DoAction(PlayerControls* controls, uint32_t action, uint32_t count);

void BGSObjectInstance_ctor_TESForm(ObjectInstance* instance, void* form, void* data);
void AIProcess_ForEachEquippedItem_lambda_d7ee3447(void* manager, uint8_t action, ObjectInstance** out);
void PerkUtilities_CreateGrenadeTrajectory(ObjectInstance* instance);
void PerkUtilities_RemoveGrenadeTrajectory();
bool BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor* actor, float* value);

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    void* data;
};
extern BSFixedString UserEvents_QForceRelease_ForceReleaseStr;
extern uint32_t UserEvents_QForceRelease_local_static_guard;
extern uint8_t atexit_UserEvents_QForceRelease_ForceReleaseStr;
extern float fThrowDelay_G_uValue_str;

extern Sound* PlayerGrenadeMineArmedSound_DO_pForm;
void UIUtils_PlayMenuSound_BGSSoundDescriptorForm(Sound* sound, bool play);

struct EventSource { uint8_t unk00[0x10]; };
extern Factory BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent;
extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
struct Helper { uint8_t unk00[0x10]; uint8_t target; };
extern Helper* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
Helper* BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(void* factory, uint8_t* source);
void BSTEventSource_MeleeAttackJustReleasedEvent_Notify(uint8_t* target, bool* flag);


struct BoolEvt_ { bool v; };
struct ThrowLambda { ObjectInstance** out; };
void AIProcess_ForEachEquippedItem_lambda_d7ee3447(void* manager, uint8_t action, ThrowLambda* lambda);
inline void ForEachEquipped_(void* m, uint8_t a, ObjectInstance** o) { ThrowLambda f; f.out = o; AIProcess_ForEachEquippedItem_lambda_d7ee3447(m, a, &f); }
void HandleEvent(MeleeThrowHandler* self, const ButtonEvent* apEvent);
void HandleEvent(MeleeThrowHandler* self, const ButtonEvent* apEvent)
{
    if (0.0f != apEvent->fValue && 0.0f == apEvent->fHeldDownSecs)
    {
        self->bButtonHoldDebounce = 0;
        self->bPressRegistered = 1;
    }

    if (self->bPressRegistered && !self->bButtonHoldDebounce &&
        0.0f != apEvent->fValue && apEvent->fHeldDownSecs >= fThrowDelay_G_uValue_str)
    {
        ObjectInstance thrownWeapon;
        BGSObjectInstance_ctor_TESForm(&thrownWeapon, 0, 0);
        ObjectInstance* candidate = &thrownWeapon;
        ForEachEquipped_(pPlayer_2->pCurrentProcess, 0x2b, &candidate);

        if (thrownWeapon.object)
        {
            if (PlayerControls_CanPerformAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_THROW))
            {
                float fshowGrenadeTrajectory = 0.0f;
                if (thrownWeapon.object->unk2cf == 0xa &&
                    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::SHOW_GRENADE_TRAJECTORY, pPlayer_2, &fshowGrenadeTrajectory) &&
                    fshowGrenadeTrajectory > 0.0f)
                    PerkUtilities_CreateGrenadeTrajectory(&thrownWeapon);

                UIUtils_PlayMenuSound_BGSSoundDescriptorForm(PlayerGrenadeMineArmedSound_DO_pForm, true);
                self->bButtonHoldDebounce = true;
                self->bQueueThrow = true;
            }
        }
        else
        {
            bool entered = false;
            if (PowerArmor_QActorInPowerArmor(pPlayer_2))
            {
                Actor* p1 = pPlayer_2;
                ActorValue* av = BSTSingletonImplicit_ActorValue_QInstance();
                if (p1->powerArmor.SetValue(av->pPOWER_ARMOR_BATTERY) > 0.0f && PowerArmor_GetFusionCoreLaunchPerk())
                {
                    Actor* p2 = pPlayer_2;
                    if (Actor_GetPerkRank(p2, PowerArmor_GetFusionCoreLaunchPerk()))
                    {
                        PowerArmor_FireFusionCore(pPlayer_2);
                        self->bButtonHoldDebounce = true;
                        entered = true;
                    }
                }
            }
            if (entered) {}
            else if (((int)(pPlayer_2->flags134 >> 1) & 7) < 3)
                pPlayer_2->HandleAction(1);
            else if (!PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_RIGHT_SYNC_ATTACK, ActionInput::AP_TRY))
                self->bButtonHoldDebounce = PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_MELEE, ActionInput::AP_TRY);
        }

        TBO_InstanceData* ref = thrownWeapon.refCounted;
        if (ref && _InterlockedDecrement(&ref->uiRefCount) == 0)
            ref->Release(1);
    }

    if (0.0f == apEvent->fValue && 0.0f <= apEvent->fHeldDownSecs)
    {
        if (!(UserEvents_QForceRelease_local_static_guard & 1))
        {
            UserEvents_QForceRelease_local_static_guard |= 1;
            new (&UserEvents_QForceRelease_ForceReleaseStr) BSFixedString("ForceRelease");
            atexit((void (*)())&atexit_UserEvents_QForceRelease_ForceReleaseStr);
        }

        const void* name = apEvent->GetName();
        if (*(void* const*)name != UserEvents_QForceRelease_ForceReleaseStr.data)
        {
            if (!self->bButtonHoldDebounce && self->bPressRegistered &&
                !PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_RIGHT_SYNC_ATTACK, ActionInput::AP_TRY))
            {
                if (((int)(pPlayer_2->flags134 >> 1) & 7) < 3)
                    pPlayer_2->HandleAction(1);
                else
                    PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_MELEE, ActionInput::AP_TRY);
            }
            else if (self->bQueueThrow)
            {
                if (!PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_THROW, ActionInput::AP_TRY))
                    PerkUtilities_RemoveGrenadeTrajectory();
            }

            if (self->bPressRegistered)
            {
                BoolEvt_ evt = BoolEvt_();
                Helper* helper = BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
                if (!helper)
                {
                    helper = BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk00 + 0x10);
                    BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = helper;
                }
                BSTEventSource_MeleeAttackJustReleasedEvent_Notify(&helper->target, &evt.v);
            }
        }
        else if (self->bQueueThrow)
            PerkUtilities_RemoveGrenadeTrajectory();

        self->bButtonHoldDebounce = false;
        self->bPressRegistered = false;
        self->bQueueThrow = false;
    }

    apEvent->id = 2;
}
}   // namespace ns_MeleeThrowHandler_HandleEvent

// @f4 0x140f49c20  game/ai/movement/PlayerControls.cpp:897
namespace ns_MovementHandler_HandleEvent_ButtonEvent {
extern "C" unsigned int UserEvents_QForward_local_static_guard;
extern "C" char UserEvents_QForward_ForwardStr;
extern "C" const char str_Forward[];
extern "C" void BSFixedString_ctor_char(void* str, const char* text);
extern "C" void atexit_atonexit(void (*fn)());
extern "C" void atexit_UserEvents_QForward_ForwardStr();
extern "C" void* UserEvents_QBack();
extern "C" void* UserEvents_QStrafeLeft();
extern "C" void* UserEvents_QStrafeRight();

struct BSFixedString
{
	const char* p;
	bool operator==(const BSFixedString& other) const { return p == other.p; }
};

struct ButtonEvent
{
	void** vptr;
	char pad1[0x24 - 8];
	mutable int handled;
	char pad2[0x38 - 0x28];
	float value38;
	float value3c;
};

struct PlayerControlsData
{
	char pad0[4];
	float MoveInputVec_y;
	char pad1[0x44 - 8];
	char bAutoMove;
};

struct MovementHandler
{
	char pad0[0x10];
	PlayerControlsData* data;
};

// src: PC_PDB_2019 0x140f49c20
void MovementHandler_HandleEvent_ButtonEvent(MovementHandler* self, const ButtonEvent* apEvent)
{
	if (apEvent->value38 == 0.0f || 0.0f > apEvent->value3c)
	{
		apEvent->handled = 1;
		return;
	}

	unsigned int guard = UserEvents_QForward_local_static_guard;
	if ((guard & 1) == 0)
	{
		UserEvents_QForward_local_static_guard = guard | 1;
		BSFixedString_ctor_char(&UserEvents_QForward_ForwardStr, str_Forward);
		atexit_atonexit(atexit_UserEvents_QForward_ForwardStr);
	}

	typedef BSFixedString* (__fastcall *PFN)(const ButtonEvent*);
	BSFixedString* evt = ((PFN*)*(void***)apEvent)[2](apEvent);
	BSFixedString* forward = (BSFixedString*)&UserEvents_QForward_ForwardStr;
	if (*evt == *forward)
	{
		self->data->MoveInputVec_y = 1.0f;
		self->data->bAutoMove = 0;
		apEvent->handled = 1;
		return;
	}

	{
		BSFixedString* back = (BSFixedString*)UserEvents_QBack();
		evt = ((PFN*)*(void***)apEvent)[2](apEvent);
		if (*evt == *back)
		{
			self->data->MoveInputVec_y = -1.0f;
			self->data->bAutoMove = 0;
			apEvent->handled = 1;
			return;
		}
	}

	BSFixedString* left = (BSFixedString*)UserEvents_QStrafeLeft();
	evt = ((PFN*)*(void***)apEvent)[2](apEvent);
	if (*evt == *left)
	{
		*(float*)self->data = -1.0f;
		apEvent->handled = 1;
		return;
	}

	BSFixedString* right = (BSFixedString*)UserEvents_QStrafeRight();
	evt = ((PFN*)*(void***)apEvent)[2](apEvent);
	if (*evt == *right)
		*(float*)self->data = 1.0f;
	apEvent->handled = 1;
}
}   // namespace ns_MovementHandler_HandleEvent_ButtonEvent

// @f4 0x140f49d80  game/ai/movement/PlayerControls.cpp:1816
namespace ns_ReadyWeaponHandler_HandleEvent {
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xe0-0x30];
    TESForm* pObjectReference;
};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->Release(); }
    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    void Set(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value) value->IncRefCount();
            ptr = value;
            if (old) old->Release();
        }
    }
};
template<unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.reset();
    return out.ptr != 0;
  }
};

template<class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle) throw() {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
    }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class TESAmmo { public: static bool GetReloadsWithAmmoRef(const TESAmmo*) throw(); };
class TESObjectWEAP : public TESForm {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char weaponProperties[0x68-sizeof(TBO_InstanceData)];
        TESAmmo* pAmmo;
    };
    char components[0x198-sizeof(TESForm)];
    InstanceData weaponData;
};
class BGSNote : public TESForm {
public:
    char noteData[0x100-sizeof(TESForm)];
    char cType;
    enum NoteType { Program = 2, Terminal = 3 };
    NoteType GetType() const { return static_cast<NoteType>(cType); }
};
class Actor;
struct ActorVTable {
    void* preceding[201];
    void (*DrawWeaponMagicHands)(Actor*, bool);
};
enum ATTACK_STATE_ENUM {};
class Actor {
public:
    ActorVTable* methods;
    char stateData[0x134-8];
    unsigned bReanimating : 1;
    unsigned nWeaponState : 3;
    void DrawWeaponMagicHands(bool draw) throw() { methods->DrawWeaponMagicHands(this, draw); }
    bool IsSheathed() const { return static_cast<int>(nWeaponState) < 3; }
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const throw();
};
extern TESAmmo* Actor_GetCurrentAmmo(const Actor*, BGSEquipIndex) throw();
class PlayerCharacter : public Actor {
public:
    char playerData[0xa40-sizeof(Actor)];
    BGSNote* pCurrHolotape;
    char grabState[0xce8-0xa48];
    unsigned eGrabType;
    void StopHolotape(BGSNote*) throw();
    void PlayHolotape(BGSNote*) throw();
    bool ActivatePickRef() throw();
    void ThrowGrabObject(float) throw();
};
class ViewCasterBase {
public:
    RefHandle QActivatePickRef() const;
};
class PipboyManager { public: void PlayPipboyLoadHolotapeAnim(BGSNote*, bool) throw(); };
namespace PowerArmor { bool QActorInPowerArmor(const Actor&) throw(); }
enum DEFAULT_OBJECT { InterruptRight = 40, ReloadAction = 108 };
class ActionInput { public: enum ACTIONPRIORITY { Normal = 2 }; };
class PlayerControls { public: bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY) throw(); };
extern ViewCasterBase* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern PlayerCharacter* pPlayer_2;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float fReloadReadyDelay_uValue_str;
struct PickRefStateChangedEvent {
  bool changed, success;
  PickRefStateChangedEvent(bool value) : changed(value), success(true) {}
};
struct EventSource {
  char globalState[16];
  char listeners;
};
struct GlobalEvents {
  char eventState[16];
  char shutdown;
};
extern GlobalEvents *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern EventSource *BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern EventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;
extern EventSource *BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(EventSource *, void *) throw();
extern void BSTEventSource_PickRefStateChangedEvent_Notify(void *, const PickRefStateChangedEvent &) throw();
inline void NotifyPickChanged(const PickRefStateChangedEvent &event) {
  if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
    BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->shutdown);
  BSTEventSource_PickRefStateChangedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->listeners, event);
}

class ButtonEvent {
public:
    char inputData[0x24];
    mutable unsigned eHandled;
    char idData[0x38-0x28];
    float fValue, fHeldDownSecs;
    bool QReleased() const { return fValue == 0 && fHeldDownSecs >= 0; }
};
class PlayerInputHandler {
public:
    virtual ~PlayerInputHandler();
    char handlerState[0x18-8];
    bool bInQuickContainer;
    char inputState[7];
};
class ReadyWeaponHandler : public PlayerInputHandler {
public:
    virtual void HandleEvent(const ButtonEvent*);
    bool bActionTaken;
};
// src: PC_PDB_2019 0x140f49d80
void ReadyWeaponHandler::HandleEvent(const ButtonEvent* apEvent) {
    if (!bActionTaken && apEvent->fValue != 0 && apEvent->fHeldDownSecs >= fReloadReadyDelay_uValue_str &&
        !pPlayer_2->eGrabType) {
        const ATTACK_STATE_ENUM state = pPlayer_2->GetAttackState(BGSEquipIndex_DEFAULT);
        if (state >= 8 && state <= 10)
            BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(InterruptRight, ActionInput::Normal);
        else
            pPlayer_2->DrawWeaponMagicHands( pPlayer_2->IsSheathed());
        bActionTaken = true;
        apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
    } else if (apEvent->QReleased()) {
        BSPointerHandleSmartPointer<TESObjectREFR> sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
        bool holotape = sppickRef && sppickRef->pObjectReference->cFormType == 0x32;
        if (!bActionTaken && !bInQuickContainer) {
            if (holotape) {
                BGSNote* note = static_cast<BGSNote*>(sppickRef->pObjectReference);
                bool playImmediately = PowerArmor::QActorInPowerArmor(*pPlayer_2);
                switch (note->GetType()) {
                case BGSNote::Program:
                case BGSNote::Terminal:
                    playImmediately = false;
                    break;
                }
                pPlayer_2->StopHolotape(0);
                pPlayer_2->pCurrHolotape = note;
                if (playImmediately)
                    pPlayer_2->PlayHolotape(0);
                else
                    BSTSingletonSDMBase_pinstanceS_PipboyManager->PlayPipboyLoadHolotapeAnim(static_cast<BGSNote*>(sppickRef->pObjectReference),false);
                pPlayer_2->ActivatePickRef();
                NotifyPickChanged(PickRefStateChangedEvent(true));
            } else if (pPlayer_2->eGrabType == 1)
                pPlayer_2->ThrowGrabObject(apEvent->fHeldDownSecs);
            else if (!pPlayer_2->IsSheathed()) {
                bool reload = Actor_GetCurrentAmmo(pPlayer_2,BGSEquipIndex_DEFAULT) != 0;
                if (!reload) {
                    BGSObjectInstanceT<TESObjectWEAP> pweapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
                    TESObjectWEAP* weapon = static_cast<TESObjectWEAP*>(pweapon.pObject);
                    if (weapon) {
                        TESObjectWEAP::InstanceData* data = static_cast<TESObjectWEAP::InstanceData*>(pweapon.spInstanceData);
                        if (TESAmmo::GetReloadsWithAmmoRef(data ? data->pAmmo : weapon->weaponData.pAmmo))
                            reload = true;
                    }
                }
                if (reload)
                    BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(ReloadAction,ActionInput::Normal);
            } else
                pPlayer_2->DrawWeaponMagicHands(true);
            apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
        }
        bActionTaken = false;
    }
}
}   // namespace ns_ReadyWeaponHandler_HandleEvent

// @f4 0x140f4a0c0  game/ai/movement/PlayerControls.cpp:2164
struct Sub {
    uint8_t pad00[0x45];
    bool flag45;
};

struct Self {
    uint8_t pad00[0x10];
    Sub* sub;    // +0x10
    uint8_t pad18[0x10];
    bool flag28; // +0x28
};

struct Arg {
    uint8_t pad00[0x24];
    uint32_t state24; // +0x24
    uint8_t pad28[0x10];
    float f38;        // +0x38
    float f3C;        // +0x3C
};

void RunHandler_HandleEvent(Self* self, Arg* arg) {
    bool flag = self->flag28;
    bool enter = (!flag && arg->f38 != 0.0f && arg->f3C == 0.0f);
    bool exit = (flag && arg->f38 == 0.0f && arg->f3C >= 0.0f);
    if (enter || exit) {
        self->flag28 = (arg->f38 != 0.0f && arg->f3C == 0.0f);
        self->sub->flag45 = !self->sub->flag45;
    }
    arg->state24 = 2;
}

// @f4 0x140f4a200  game/ai/movement/PlayerControls.cpp:1006
extern uint64_t pPlayer_2;
extern void Actor_StopSneaking(uint64_t);
extern uint32_t Actor_GetWantSprinting(uint64_t);
extern uint32_t Actor_GetMobilityCrippled(uint64_t);
extern void PlayerCharacter_ToggleControllerSprint(uint64_t);

void SprintHandler_HandleEvent(uint64_t self,int64_t apEvent)
{
  char value1;

  if ((((fields::ButtonEvent *)apEvent)->fValue == 0.0) || (((fields::ButtonEvent *)apEvent)->fHeldDownSecs != 0.0)) {
    *(uint32_t *)&((fields::ButtonEvent *)apEvent)->eHandled = 2;
    return;
  }
  Actor_StopSneaking((uint64_t)(pPlayer_2));
  value1 = Actor_GetWantSprinting((uint64_t)(pPlayer_2));
  if (value1 == '\0') {
    value1 = Actor_GetMobilityCrippled((uint64_t)(pPlayer_2));
    if (value1 != '\0') goto finish;
  }
  PlayerCharacter_ToggleControllerSprint((uint64_t)(pPlayer_2));
finish:
  *(uint32_t *)&((fields::ButtonEvent *)apEvent)->eHandled = 2;
  return;
}

// @f4 0x140f4a270  game/ai/movement/PlayerControls.cpp:2240
namespace ns_TogglePOVHandler_HandleEvent {
extern float fTogglePOVDelay_uValue_str;
extern float fEnterWorkshopDelay_uValue_str;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* pPlayer_2;




struct PlayerControlsData
{
    unsigned char pad00[0x46];
    bool bTogglePOV;
    bool bVanityModeEnabled;
};

// Embedded state object whose virtual table is consulted for the sit/sleep state.
struct ActorState
{
    virtual void unknown00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int GetSitSleepState();
};

struct PlayerCharacter
{
    unsigned char pad00[0x128];
    ActorState actorState;
    unsigned char pad34[4];
    unsigned int gunState;
};

struct TogglePOVHandler
{
    unsigned char pad00[0x10];
    PlayerControlsData* rData;
    unsigned char pad18[0x10];
    BSInputEnableLayer* spInputLayer;
    bool bPressRegistered;
    bool NearbyWorkshop;
};

extern void* Workshop_FindNearbyWorkshop(unsigned char* status);
extern void* Workshop_StartNearbyWorkshop(unsigned char* status);
extern float Actor_GetDesiredSpeed(void* actor);
extern bool Actor_ChangeGunState(void* actor, int state);
extern void PlayerCharacter_StopDialogueCamera(void* player, bool first, bool second);
extern void DialogueMenuUtils_CloseMenu();
extern void MemoryManager_Deallocate(void* manager, void* block, bool immediate);
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
extern void BSInputEnableManager_AllocateNewLayer(void* manager, BSInputEnableLayer** layer, const char* name);
extern bool BSInputEnableManager_UserEventEnabled(void* manager, unsigned event);
extern void BSInputEnableManager_EnableUserEvent(void* manager, unsigned layer, unsigned event, bool enable, int sender);
extern int BSInputEnableLayer_DecRef(BSInputEnableLayer* layer);
extern bool UI_GetMenuOpen_BSFixedString(void* ui, const BSFixedString* name);
extern BSFixedString* InterfaceStrings_QScopeMenu();
extern BSFixedString* InterfaceStrings_QWorkshopMenu();

void TogglePOVHandler_HandleEvent(TogglePOVHandler* self, ButtonEvent* apEvent)
{
    if (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f)
    {
        self->bPressRegistered = true;
        if (BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0x100u))
        {
            unsigned char status;
            void* nearby = Workshop_FindNearbyWorkshop(&status);
            self->NearbyWorkshop = nearby != nullptr && status == Workshop::OK;
        }
        unsigned int gunState = (((PlayerCharacter*)pPlayer_2)->gunState >> 14) & 0xF;
        if (((gunState - 6) & ~2u) == 0)
        {
            void* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QScopeMenu()))
                Actor_ChangeGunState(pPlayer_2, GUN_STATE_NONE);
        }
    }

    self->rData->bTogglePOV =
        self->bPressRegistered
        && apEvent->fValue != 0.0f
        && fTogglePOVDelay_uValue_str <= apEvent->fHeldDownSecs
        && Actor_GetDesiredSpeed(pPlayer_2) == 0.0f;

    void* workshopUi = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    self->rData->bVanityModeEnabled =
        !UI_GetMenuOpen_BSFixedString(workshopUi, InterfaceStrings_QWorkshopMenu())
        && (!self->NearbyWorkshop
            || ((apEvent->fValue == 0.0f || fEnterWorkshopDelay_uValue_str > apEvent->fHeldDownSecs)
                && apEvent->fValue == 0.0f
                && fTogglePOVDelay_uValue_str <= apEvent->fHeldDownSecs));

    bool userEventEnabled = BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 1u);
    if (self->bPressRegistered && userEventEnabled && self->NearbyWorkshop
        && apEvent->fValue != 0.0f && fEnterWorkshopDelay_uValue_str <= apEvent->fHeldDownSecs)
    {
        if (((PlayerCharacter*)pPlayer_2)->actorState.GetSitSleepState() == 0)
        {
            DialogueMenuUtils_CloseMenu();
            PlayerCharacter_StopDialogueCamera(pPlayer_2, false, false);
            unsigned char status;
            if (Workshop_StartNearbyWorkshop(&status) != nullptr && status == Workshop::OK)
                self->rData->bTogglePOV = false;
            self->NearbyWorkshop = false;
        }
    }

    bool wantLayer = self->rData->bTogglePOV;
    if (wantLayer && self->spInputLayer == nullptr)
    {
        BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &self->spInputLayer, "Toggle POV Input Layer");
        BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, self->spInputLayer->uiLayerID, 0x100u, false, 2);
    }
    else if (!self->rData->bTogglePOV && self->spInputLayer != nullptr)
    {
        BSInputEnableLayer* layer = self->spInputLayer;
        self->spInputLayer = nullptr;
        if (BSInputEnableLayer_DecRef(layer) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, layer, false);
        }
    }

    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
        self->bPressRegistered = false;
    apEvent->eHandled = InputEvent::HR_HANDLED_CONTINUE;
}
}   // namespace ns_TogglePOVHandler_HandleEvent

// @f4 0x140f4a510  game/ai/movement/PlayerControls.cpp:2146
__m128 ToggleRunHandler_HandleEvent(uint64_t self, uint64_t apEvent)
{
    const float value31 = *reinterpret_cast<const float*>(apEvent + 0x38);
    if (!(_mm_cvtss_f32(_mm_setzero_ps()) != value31)) {
        const float value91 = *reinterpret_cast<const float*>(apEvent + 0x3c);
        if (!(_mm_cvtss_f32(_mm_setzero_ps()) > value91)) {
            const uint64_t value151 = *reinterpret_cast<const uint64_t*>(self + 0x10);
            const uint8_t value191 = *reinterpret_cast<const uint8_t*>(value151 + 0x45);
            *reinterpret_cast<uint8_t*>(value151 + 0x45) = static_cast<uint8_t>(value191 == 0);
        }
    }
    *reinterpret_cast<uint32_t*>(apEvent + 0x24) = 2;
    return _mm_setzero_ps();
}

// @f4 0x140f4a540  game/ai/movement/PlayerControls.cpp:1502
namespace ns_AttackBlockHandler_HandleLeftAttackEvent {
class TESObjectWEAP;
struct AttackBlockHandler;

// src: PC_PDB_2019
class BSFixedString {
public:
    __declspec(nothrow) BSFixedString(const char* text);
    __declspec(nothrow) BSFixedString(const BSFixedString& other);
    __declspec(nothrow) ~BSFixedString();

private:
    const char* data;
};


class ButtonEvent : public IDEvent {
public:
    bool IsDown() const { return IsPressed() && 0.0f == fHeldDownSecs; }
    bool IsUp() const { return 0.0f == fValue && !(fHeldDownSecs < 0.0f); }
    bool IsPressed() const { return 0.0f != fValue; }

    float fValue;
    float fHeldDownSecs;
};

// src: RTTI for TBO_InstanceData; reasoned intrusive reference layout.
class TBO_InstanceData {
public:
    struct VirtualFunctions {
        void* (*Delete)(TBO_InstanceData* instance, unsigned int flags);
    };

    void Release()
    {
        if (_InterlockedExchangeAdd(&refCount, -1) - 1 == 0) {
            virtualFunctions->Delete(this, 1);
        }
    }

private:
    const VirtualFunctions* virtualFunctions;
    long refCount;
};

// src: PC_PDB_2019 for the type names; reasoned names for the object instance fields.
template <class T>
class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT()
    {
        if (instanceData) {
            instanceData->Release();
        }
    }

    T* object;
    TBO_InstanceData* instanceData;
};


class TESObjectWEAP {
public:
    enum WEAPON_TYPE : unsigned char { kGun = 9 };

    std::aligned_storage<0x2cf, 1>::type weaponData;
    WEAPON_TYPE weaponType;
};

// src: PC_PDB_2019 for the type and function names; reasoned names for the state flags.
enum GUN_STATE {
    kGunReady = 0,
    kIronSights = 6,
    kIronSightsTransition = 8
};

namespace MagicSystem {
enum CastingSource { kLeftHand };
}


bool IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder* holder, const BSFixedString& variable, int value);
extern BSFixedString FixedStrings_strSyncSightedState;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

enum WEAPON_STATE { kWeaponDrawn = 3 };

class Actor;

struct ActorVirtualFunctions {
    std::aligned_storage<0x648, 8>::type inheritedFunctions;
    bool (*SetWeaponMagicDrawn)(Actor* actor, bool drawn);
};

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    bool HasCastableSpell(MagicSystem::CastingSource source) const;
    bool ChangeGunState(GUN_STATE state);
    bool IsMeleeAttacking() const;

    const ActorVirtualFunctions* virtualFunctions;
    std::aligned_storage<0x40, 8>::type referenceData;
    IAnimationGraphManagerHolder animationGraph;
    std::aligned_storage<0xe4, 4>::type actorData;
    unsigned int actorStateFlags;

    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>((actorStateFlags >> 1) & 7); }
    bool IsBlocking() const { return ((actorStateFlags >> 4) & 1) != 0; }
    GUN_STATE GetGunState() const { return static_cast<GUN_STATE>((actorStateFlags >> 14) & 15); }
};

class PlayerCharacter : public Actor {
public:
    bool CanEnterIronSights();
};

extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 for the types and methods; reasoned names for the event payload and action values.
class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& eventName, void* argument) : name(eventName), context(argument) {}

    BSFixedString name;
    void* context;
};

template <class Event>
class BSTEventSource {
public:
    __declspec(nothrow) void Notify(const Event& event);
};

class UI {
public:
    std::aligned_storage<0x120, 8>::type uiData;
    BSTEventSource<TutorialEvent> tutorialEvents;
};

enum DEFAULT_OBJECT { kLeftReleaseAction = 0x23 };

namespace ActionInput {
enum ACTIONPRIORITY { kReleasePriority = 2 };
}

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// src: Reasoned capture types and order for the pressed-input handler.
class PlayerControlsActionHandler {
public:
    bool& gunWeapon;
    AttackBlockHandler* handler;

    void operator()();
};

// src: PC_PDB_2019 for the attack handler, state fields and original local names.
class HeldStateHandler {
    std::aligned_storage<0x28, 8>::type handlerData;
};

struct AttackBlockHandler : HeldStateHandler {
protected:
    enum POWER_ATTACK_STATE { kPowerAttackInactive, kPowerAttackPending };

    uint64_t uiDualAttackStartTime;
    BSFixedString strDebounceEvent;
    POWER_ATTACK_STATE eCheckForPowerAttack;
    unsigned int uiNumPowerAttacks;
    SettingT<INISettingCollection>* pInitialDelay;
    SettingT<INISettingCollection>* pSubsequentDelay;
    float fAttackTimer;
    uint64_t uiRightAttackTimestamp;
    float fRightAttackHeldSeconds;
    float fRightAttackLastHeldSeconds;
    float fRightAttackLatchEngage;
    float fRightAttackLatchRelease;
    bool bDebounce;
    bool bCastAttemptMade;
    bool bLeftAttackButtonHeld;
    bool bRightAttackButtonHeld;
    bool bRightAttackQueued;
    bool bRightAttackPrevFrame;
    bool bSetAttackTimer;
    bool bCheckPostMeleeActions;
    bool bCheckPostThrowActions;

    void HandleLeftAttackEvent(const ButtonEvent& arEvent);
    void HandleMagicEvent(const ButtonEvent& arEvent, MagicSystem::CastingSource source);
    void HandlePowerAttacks(float heldSeconds);

public:
    bool IsPlayerThrowingWeapon();
};

// src: PC_PDB_2019 0x140f4a540
void AttackBlockHandler::HandleLeftAttackEvent(const ButtonEvent& arEvent)
{
    TESObjectWEAP* weapon;
    {
        BGSObjectInstanceT<TESObjectWEAP> currentWeapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        weapon = currentWeapon.object;
    }
    bool bgunWeapon = weapon && weapon->weaponType == TESObjectWEAP::kGun;
    PlayerControlsActionHandler handlePressedInput = {bgunWeapon, this};

    if (bgunWeapon && arEvent.IsDown() && pPlayer_2->CanEnterIronSights()) {
        IAnimationGraphManagerHolder_SetGraphVariable_int(&pPlayer_2->animationGraph, FixedStrings_strSyncSightedState, 1);
    } else if (arEvent.IsUp()) {
        IAnimationGraphManagerHolder_SetGraphVariable_int(&pPlayer_2->animationGraph, FixedStrings_strSyncSightedState, 0);
    }

    if (pPlayer_2->GetWeaponState() < kWeaponDrawn && arEvent.IsDown()) {
        pPlayer_2->virtualFunctions->SetWeaponMagicDrawn(pPlayer_2, true);
        return;
    }

    if (pPlayer_2->HasCastableSpell(MagicSystem::kLeftHand) && !pPlayer_2->IsBlocking()) {
        HandleMagicEvent(arEvent, MagicSystem::kLeftHand);
        return;
    }

    if (arEvent.fValue != 0.0f && 0.0f == arEvent.fHeldDownSecs) {
        handlePressedInput();
        return;
    }

    if (eCheckForPowerAttack == kPowerAttackPending && (arEvent.fValue != 0.0f)) {
        const float heldSeconds = arEvent.fHeldDownSecs;
        if (heldSeconds >= 0.0f) {
            HandlePowerAttacks(heldSeconds);
            return;
        }
    }

    if (arEvent.fValue == 0.0f && !(arEvent.fHeldDownSecs < 0.0f)) {
        const GUN_STATE gunState = pPlayer_2->GetGunState();
        // The transition differs from the aiming state by one bit after normalization.
        const int sightState = gunState - kIronSights;
        const int transitionBit = kIronSightsTransition - kIronSights;
        if ((sightState & ~transitionBit) == 0) {
            if (pPlayer_2->ChangeGunState(kGunReady)) {
                BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorialEvents.Notify(TutorialEvent(BSFixedString("IronSightsExited"), nullptr));
            }
        } else {
            BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kLeftReleaseAction, ActionInput::kReleasePriority);
        }
        if (eCheckForPowerAttack == kPowerAttackPending) {
            eCheckForPowerAttack = kPowerAttackInactive;
            uiNumPowerAttacks = 0;
        }
    } else if ((arEvent.fValue != 0.0f) && !(arEvent.fHeldDownSecs < 0.0f) &&
               ((bCheckPostMeleeActions && !pPlayer_2->IsMeleeAttacking()) ||
                (bCheckPostThrowActions && !IsPlayerThrowingWeapon()))) {
        handlePressedInput();
    }
}
}   // namespace ns_AttackBlockHandler_HandleLeftAttackEvent

// @f4 0x140f4a7b0  game/ai/movement/PlayerControls.cpp:2072
namespace ns_ActivateHandler_HandleLoopingActivate {
struct ActivateHandler;
struct Type;
struct Local10;
struct Result1;


struct ActivateHandler
{
	char pad00[0x28];
	BSInputEnableLayer* spInputLayer;
	char pad30[0x4];
	unsigned char bProcessingLoopingActivate;
    void HandleLoopingActivate(ButtonEvent* apArg1);
};

struct Type
{
	char pad00[0xa5c];
	unsigned int ua5c;
};

struct Local10
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};


extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern Type* pPlayer_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern char str_Activation_Handler_Disable[];
void PlayerControls_DoAction(unsigned __int64, unsigned int, unsigned int);
Result1* ViewCasterBase_QActivatePickRef(unsigned __int64, void*);
void BSInputEnableManager_AllocateNewLayer(unsigned __int64, void*, void*);
void BSInputEnableManager_EnableUserEvent(unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int);
void ActivateHandler_ReenableInput(ActivateHandler*);

void ActivateHandler::HandleLoopingActivate(ButtonEvent* apArg1)
{
	Local10 kLocal10;
	if (0.0f != apArg1->fValue)
	{
	if (0.0f == apArg1->fHeldDownSecs)
	{
	PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_BEGIN_LOOPING_ACTIVATE, ActionInput::AP_TRY);
	bProcessingLoopingActivate = 1;
	Type* v0 = pPlayer_2;
	Result1* activatePickRef = ViewCasterBase_QActivatePickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster, &kLocal10);
	v0->ua5c = activatePickRef->u0;
	apArg1->eHandled = InputEvent::HR_HANDLED_STOP;
	if (!spInputLayer)
	{
	BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &spInputLayer, str_Activation_Handler_Disable);
	BSInputEnableLayer* p282 = spInputLayer;
	if (p282)
	{
	BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, p282->uiLayerID, 0x100, 0, 2);
	}
	}
	}
	}
	if (0.0f == apArg1->fValue)
	{
	if (0.0f <= apArg1->fHeldDownSecs)
	{
	PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_END_LOOPING_ACTIVATE, ActionInput::AP_TRY);
	bProcessingLoopingActivate = 0;
	pPlayer_2->ua5c = BSUntypedPointerHandle_21_5_hNull;
	apArg1->eHandled = InputEvent::HR_HANDLED_STOP;
	ActivateHandler_ReenableInput(this);
	}
	}
}
}   // namespace ns_ActivateHandler_HandleLoopingActivate

// @f4 0x140f4a8d0  game/ai/movement/PlayerControls.cpp:1430
namespace ns_AttackBlockHandler_HandleMagicEvent {
namespace MagicSystem {
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT };
}

class MagicItem {
public:
  virtual void MagicItemVirtual0();
  virtual void MagicItemVirtual1();
  virtual void MagicItemVirtual2();
  virtual void MagicItemVirtual3();
  virtual void MagicItemVirtual4();
  virtual void MagicItemVirtual5();
  virtual void MagicItemVirtual6();
  virtual void MagicItemVirtual7();
  virtual void MagicItemVirtual8();
  virtual void MagicItemVirtual9();
  virtual void MagicItemVirtual10();
  virtual void MagicItemVirtual11();
  virtual void MagicItemVirtual12();
  virtual void MagicItemVirtual13();
  virtual void MagicItemVirtual14();
  virtual void MagicItemVirtual15();
  virtual void MagicItemVirtual16();
  virtual void MagicItemVirtual17();
  virtual void MagicItemVirtual18();
  virtual void MagicItemVirtual19();
  virtual void MagicItemVirtual20();
  virtual void MagicItemVirtual21();
  virtual void MagicItemVirtual22();
  virtual void MagicItemVirtual23();
  virtual void MagicItemVirtual24();
  virtual void MagicItemVirtual25();
  virtual void MagicItemVirtual26();
  virtual void MagicItemVirtual27();
  virtual void MagicItemVirtual28();
  virtual void MagicItemVirtual29();
  virtual void MagicItemVirtual30();
  virtual void MagicItemVirtual31();
  virtual void MagicItemVirtual32();
  virtual void MagicItemVirtual33();
  virtual void MagicItemVirtual34();
  virtual void MagicItemVirtual35();
  virtual void MagicItemVirtual36();
  virtual void MagicItemVirtual37();
  virtual void MagicItemVirtual38();
  virtual void MagicItemVirtual39();
  virtual void MagicItemVirtual40();
  virtual void MagicItemVirtual41();
  virtual void MagicItemVirtual42();
  virtual void MagicItemVirtual43();
  virtual void MagicItemVirtual44();
  virtual void MagicItemVirtual45();
  virtual void MagicItemVirtual46();
  virtual void MagicItemVirtual47();
  virtual void MagicItemVirtual48();
  virtual void MagicItemVirtual49();
  virtual void MagicItemVirtual50();
  virtual void MagicItemVirtual51();
  virtual void MagicItemVirtual52();
  virtual void MagicItemVirtual53();
  virtual void MagicItemVirtual54();
  virtual void MagicItemVirtual55();
  virtual void MagicItemVirtual56();
  virtual void MagicItemVirtual57();
  virtual void MagicItemVirtual58();
  virtual void MagicItemVirtual59();
  virtual void MagicItemVirtual60();
  virtual void MagicItemVirtual61();
  virtual void MagicItemVirtual62();
  virtual void MagicItemVirtual63();
  virtual void MagicItemVirtual64();
  virtual void MagicItemVirtual65();
  virtual void MagicItemVirtual66();
  virtual void MagicItemVirtual67();
  virtual void MagicItemVirtual68();
  virtual void MagicItemVirtual69();
  virtual void MagicItemVirtual70();
  virtual void MagicItemVirtual71();
  virtual void MagicItemVirtual72();
  virtual void MagicItemVirtual73();
  virtual void MagicItemVirtual74();
  virtual void MagicItemVirtual75();
  virtual void MagicItemVirtual76();
  virtual void MagicItemVirtual77();
  virtual void MagicItemVirtual78();
  virtual void MagicItemVirtual79();
  virtual void MagicItemVirtual80();
  virtual void MagicItemVirtual81();
  virtual void MagicItemVirtual82();
  virtual void MagicItemVirtual83();
  virtual void MagicItemVirtual84();
  virtual void MagicItemVirtual85();
  virtual void MagicItemVirtual86();
  virtual void MagicItemVirtual87();
  virtual void MagicItemVirtual88();
  virtual void MagicItemVirtual89();
  virtual void MagicItemVirtual90();
  virtual void MagicItemVirtual91();
  virtual void MagicItemVirtual92();
  virtual void MagicItemVirtual93();
  virtual void MagicItemVirtual94();
  virtual void MagicItemVirtual95();
  virtual void MagicItemVirtual96();
  virtual void MagicItemVirtual97();
  virtual void MagicItemVirtual98();
  virtual void MagicItemVirtual99();
  virtual void MagicItemVirtual100();
  virtual void MagicItemVirtual101();
  virtual void MagicItemVirtual102();
  virtual void MagicItemVirtual103();
  virtual void MagicItemVirtual104();
  virtual int GetCastingType() const;
  virtual void MagicItemVirtual106();
  virtual void MagicItemVirtual107();
  virtual void MagicItemVirtual108();
  virtual float GetChargeTime() const;
  virtual void MagicItemVirtual110();
  virtual void MagicItemVirtual111();
  virtual void MagicItemVirtual112();
  virtual void MagicItemVirtual113();
  virtual void MagicItemVirtual114();
  virtual void MagicItemVirtual115();
  virtual void MagicItemVirtual116();
  virtual void MagicItemVirtual117();
  virtual void MagicItemVirtual118();
  virtual void MagicItemVirtual119();
  virtual void MagicItemVirtual120();
  virtual void MagicItemVirtual121();
  virtual void MagicItemVirtual122();
  virtual bool IsTwoHanded() const;
};

class MagicCaster {
public:
  enum State {
    kNone,
    kUnk1,
    kUnk2,
    kUnk3,
    kUnk4,
    kUnk5,
    kUnk6
  };
  virtual ~MagicCaster();
  char pad08[0x20];
  MagicItem *currentSpell;
  State state;
};
class ActorMagicCaster : public MagicCaster {};

class Actor {
public:
  virtual void ActorVirtual0();
  virtual void ActorVirtual1();
  virtual void ActorVirtual2();
  virtual void ActorVirtual3();
  virtual void ActorVirtual4();
  virtual void ActorVirtual5();
  virtual void ActorVirtual6();
  virtual void ActorVirtual7();
  virtual void ActorVirtual8();
  virtual void ActorVirtual9();
  virtual void ActorVirtual10();
  virtual void ActorVirtual11();
  virtual void ActorVirtual12();
  virtual void ActorVirtual13();
  virtual void ActorVirtual14();
  virtual void ActorVirtual15();
  virtual void ActorVirtual16();
  virtual void ActorVirtual17();
  virtual void ActorVirtual18();
  virtual void ActorVirtual19();
  virtual void ActorVirtual20();
  virtual void ActorVirtual21();
  virtual void ActorVirtual22();
  virtual void ActorVirtual23();
  virtual void ActorVirtual24();
  virtual void ActorVirtual25();
  virtual void ActorVirtual26();
  virtual void ActorVirtual27();
  virtual void ActorVirtual28();
  virtual void ActorVirtual29();
  virtual void ActorVirtual30();
  virtual void ActorVirtual31();
  virtual void ActorVirtual32();
  virtual void ActorVirtual33();
  virtual void ActorVirtual34();
  virtual void ActorVirtual35();
  virtual void ActorVirtual36();
  virtual void ActorVirtual37();
  virtual void ActorVirtual38();
  virtual void ActorVirtual39();
  virtual void ActorVirtual40();
  virtual void ActorVirtual41();
  virtual void ActorVirtual42();
  virtual void ActorVirtual43();
  virtual void ActorVirtual44();
  virtual void ActorVirtual45();
  virtual void ActorVirtual46();
  virtual void ActorVirtual47();
  virtual void ActorVirtual48();
  virtual void ActorVirtual49();
  virtual void ActorVirtual50();
  virtual void ActorVirtual51();
  virtual void ActorVirtual52();
  virtual void ActorVirtual53();
  virtual void ActorVirtual54();
  virtual void ActorVirtual55();
  virtual void ActorVirtual56();
  virtual void ActorVirtual57();
  virtual void ActorVirtual58();
  virtual void ActorVirtual59();
  virtual void ActorVirtual60();
  virtual void ActorVirtual61();
  virtual void ActorVirtual62();
  virtual void ActorVirtual63();
  virtual void ActorVirtual64();
  virtual void ActorVirtual65();
  virtual void ActorVirtual66();
  virtual void ActorVirtual67();
  virtual void ActorVirtual68();
  virtual void ActorVirtual69();
  virtual void ActorVirtual70();
  virtual void ActorVirtual71();
  virtual void ActorVirtual72();
  virtual void ActorVirtual73();
  virtual void ActorVirtual74();
  virtual void ActorVirtual75();
  virtual void ActorVirtual76();
  virtual void ActorVirtual77();
  virtual void ActorVirtual78();
  virtual void ActorVirtual79();
  virtual void ActorVirtual80();
  virtual void ActorVirtual81();
  virtual void ActorVirtual82();
  virtual void ActorVirtual83();
  virtual void ActorVirtual84();
  virtual void ActorVirtual85();
  virtual void ActorVirtual86();
  virtual void ActorVirtual87();
  virtual void ActorVirtual88();
  virtual void ActorVirtual89();
  virtual void ActorVirtual90();
  virtual void ActorVirtual91();
  virtual void ActorVirtual92();
  virtual void ActorVirtual93();
  virtual void ActorVirtual94();
  virtual void ActorVirtual95();
  virtual void ActorVirtual96();
  virtual void ActorVirtual97();
  virtual void ActorVirtual98();
  virtual void ActorVirtual99();
  virtual void ActorVirtual100();
  virtual void ActorVirtual101();
  virtual void ActorVirtual102();
  virtual void ActorVirtual103();
  virtual void ActorVirtual104();
  virtual void ActorVirtual105();
  virtual void ActorVirtual106();
  virtual void ActorVirtual107();
  virtual void ActorVirtual108();
  virtual void ActorVirtual109();
  virtual void ActorVirtual110();
  virtual void ActorVirtual111();
  virtual void ActorVirtual112();
  virtual void ActorVirtual113();
  virtual void ActorVirtual114();
  virtual void ActorVirtual115();
  virtual void ActorVirtual116();
  virtual void ActorVirtual117();
  virtual void ActorVirtual118();
  virtual void ActorVirtual119();
  virtual void ActorVirtual120();
  virtual void ActorVirtual121();
  virtual void ActorVirtual122();
  virtual void ActorVirtual123();
  virtual ActorMagicCaster *GetMagicCaster(MagicSystem::CastingSource aeSource);
  char pad08[0x3e0];
  MagicItem *selectedSpell[4];
};
class PlayerCharacter : public Actor {};

class ButtonEvent {
public:
  virtual ~ButtonEvent();
  char pad08[0x30];
  float value;
  float heldDownSecs;
  bool QJustPressed() const { return value != 0.0f && heldDownSecs == 0.0f; }
  bool QReleased() const { return value == 0.0f && heldDownSecs >= 0.0f; }
  bool QHeldDown(float afSeconds) const {
    return value != 0.0f && heldDownSecs >= afSeconds;
  }
};

namespace SpellAttack {
struct Event {
  MagicItem *spell;
};
}

extern bool Actor_GetIsDualCasting(Actor const *self) throw();
extern void MagicCaster_InterruptCast(MagicCaster *self, bool abRefund) throw();
extern void MagicCaster_StartCast(MagicCaster *self) throw();
extern void VATS_ProcessSpell(VATS *self, ActorMagicCaster &arCaster) throw();
extern void PlayerCharacter_AddPlayerAction(PlayerCharacter *self, int aeAction,
                          TESObjectREFR *apActObject) throw();
extern BSTEventSource<SpellAttack::Event> &SpellAttack_QEventSource() throw();
extern void BSTEventSource_SpellAttack_Event_Notify(BSTEventSource<SpellAttack::Event> *self,
                          SpellAttack::Event const &arEvent) throw();

extern PlayerCharacter *pPlayer_2;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;

class HeldStateHandler {
public:
  virtual ~HeldStateHandler();
  char pad08[0x20];
};

class AttackBlockHandler : public HeldStateHandler {
public:
  unsigned __int64 uiDualAttackStartTime;
  const char *strDebounceEvent;
  int eCheckForPowerAttack;
  unsigned uiNumPowerAttacks;
  void *pInitialDelay;
  void *pSubsequentDelay;
  float fAttackTimer;
  unsigned __int64 uiRightAttackTimestamp;
  float fRightAttackHeldSeconds;
  float fRightAttackLastHeldSeconds;
  float fRightAttackLatchEngage;
  float fRightAttackLatchRelease;
  bool bDebounce;
  bool bCastAttemptMade;
  bool bLeftAttackButtonHeld;
  bool bRightAttackButtonHeld;
  bool bRightAttackQueued;
  bool bRightAttackPrevFrame;
  bool bSetAttackTimer;
  bool bCheckPostMeleeActions;
  bool bCheckPostThrowActions;

protected:
  void CastSpell(ActorMagicCaster *apCaster, bool abDual) throw();
  void HandleMagicEvent(const ButtonEvent &arEvent,
                        MagicSystem::CastingSource aeHand);
};

// src: PC_PDB_2019 0x140f4a8d0
void AttackBlockHandler::HandleMagicEvent(const ButtonEvent &arEvent,
                                          MagicSystem::CastingSource aeHand) {
  if (Actor_GetIsDualCasting(pPlayer_2) ||
      pPlayer_2->selectedSpell[aeHand]->IsTwoHanded())
    aeHand = MagicSystem::LEFT_HAND;
  ActorMagicCaster *caster = pPlayer_2->GetMagicCaster(aeHand);
  if (arEvent.QReleased())
    bCastAttemptMade = false;
  if (caster) {
    if (caster->currentSpell) {
      switch (caster->state) {
      case MagicCaster::kUnk1:
      case MagicCaster::kUnk2:
        if (arEvent.QReleased())
          MagicCaster_InterruptCast(caster, true);
        break;
      case MagicCaster::kUnk3:
        if (arEvent.QReleased()) {
          MagicCaster_StartCast(caster);
          VATS_ProcessSpell(BSTSingletonSDMBase_pinstanceS_VATS, *caster);
        }
        break;
      case MagicCaster::kUnk4:
        if (arEvent.QJustPressed()) {
          MagicCaster_InterruptCast(caster, true);
          break;
        }
      case MagicCaster::kUnk5: {
        PlayerCharacter_AddPlayerAction(pPlayer_2, PLAYER_ACTION_CAST_PROJECTILE_SPELL, 0);
        SpellAttack::Event event = {caster->currentSpell};
        BSTEventSource_SpellAttack_Event_Notify(&SpellAttack_QEventSource(), event);
      }
      case MagicCaster::kUnk6:
        if (arEvent.QReleased() && caster->currentSpell->GetCastingType() == 2 &&
            caster->currentSpell->GetChargeTime() <= 0.0f)
          MagicCaster_InterruptCast(caster, false);
        break;
      }
    } else if (!Actor_GetIsDualCasting(pPlayer_2)) {
      if (arEvent.QJustPressed() ||
          (!bCastAttemptMade && arEvent.QHeldDown(1.5f)))
        CastSpell(caster, false);
    }
  }
}
}   // namespace ns_AttackBlockHandler_HandleMagicEvent

// @f4 0x140f4b080  game/ai/movement/PlayerControls.cpp:1633
namespace ns_AttackBlockHandler_HandleRightAttackEvent {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char properties[0x110 - sizeof(TBO_InstanceData)];
    unsigned flags;
  };
  char components[0x198 - sizeof(TESForm)];
  InstanceData weaponData;
};
inline bool IsAutomatic(const TESObjectWEAP::InstanceData &data) {
  return ((data.flags >> 15) & 1) != 0;
}
namespace MagicSystem {
enum CastingSource { Left, Right };
}
class Actor;
struct ActorVTable {
  void *priorMethods[201];
  void (*DrawWeaponMagicHands)(Actor *, bool);
};
class Actor {
public:
  ActorVTable *methods;
  char actorStateData[0x134 - 8];
  union {
    unsigned actorStateFlags;
    struct {
      unsigned bReanimating : 1;
      unsigned nWeaponState : 3;
    };
  };
  bool IsSheathed() const { return static_cast<int>(nWeaponState) < 3; }
  bool WantsBlocking() const { return ((actorStateFlags >> 4) & 1) != 0; }
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  BGSObjectInstance GetEquippedItem(BGSEquipIndex) const;
  bool GetGraphSprinting() const;
  bool GetWantSprinting() const;
  bool HasCastableSpell(MagicSystem::CastingSource) const;
  bool IsMeleeAttacking() const;
};
class PlayerCharacter : public Actor {
public:
  void ToggleControllerSprint();
};
enum DEFAULT_OBJECT { ReleaseRight = 39, StopSprint = 55 };
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
};
class PlayerControls {
public:
  bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY);
};
class BGSEquipType {
public:
  static short GetEquipTypeID(TESForm *);
};
extern bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager const *);
extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern PlayerCharacter *pPlayer_2;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float fTriggerLatchEngagePercent_uValue_str, fTriggerLatchReleasePercent_uValue_str, fAttackQueueThresholdSec_uValue_str;
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
namespace UserEvents {
const BSFixedString &QForceRelease();
}
inline bool operator==(const BSFixedString &lhs, const BSFixedString &rhs) {
  return lhs.pData == rhs.pData;
}
class ButtonEvent {
public:
  virtual ~ButtonEvent();
  virtual bool HasIDCode() const;
  virtual const BSFixedString &QUserEvent() const;
  char eventData[0x38 - 8];
  float fValue, fHeldDownSecs;
  bool QJustPressed() const { return fValue != 0 && fHeldDownSecs == 0; }
  bool QHeldDown() const { return fValue != 0 && fHeldDownSecs >= 0; }
  bool QReleased() const { return fValue == 0 && fHeldDownSecs >= 0; }
};
class HeldStateHandler {
public:
  virtual ~HeldStateHandler();
  char pad08[0x20];
};

class AttackBlockHandler : public HeldStateHandler {
public:
  enum POWER_ATTACK_STATE { kNone, kState1, kState2, kCheck };
  unsigned __int64 uiDualAttackStartTime;
  BSFixedString strDebounceEvent;
  POWER_ATTACK_STATE eCheckForPowerAttack;
  unsigned uiNumPowerAttacks;
  SettingT<INISettingCollection> *pInitialDelay;
  SettingT<INISettingCollection> *pSubsequentDelay;
  float fAttackTimer;
  unsigned __int64 uiRightAttackTimestamp;
  float fRightAttackHeldSeconds;
  float fRightAttackLastHeldSeconds;
  float fRightAttackLatchEngage;
  float fRightAttackLatchRelease;
  bool bDebounce;
  bool bCastAttemptMade;
  bool bLeftAttackButtonHeld;
  bool bRightAttackButtonHeld;
  bool bRightAttackQueued;
  bool bRightAttackPrevFrame;
  bool bSetAttackTimer;
  bool bCheckPostMeleeActions;
  bool bCheckPostThrowActions;
  bool IsPlayerThrowingWeapon();

protected:
  void DoRightAttack();
  void HandleMagicEvent(const ButtonEvent &, MagicSystem::CastingSource);
  void HandlePowerAttacks(float);
  void HandleRightAttackEvent(const ButtonEvent &arEvent) throw();
};
// src: PC_PDB_2019 0x140f4b080
void AttackBlockHandler::HandleRightAttackEvent(
    const ButtonEvent &arEvent) throw() {
  if (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
    float pressure = arEvent.fValue;
    fRightAttackLatchRelease = fRightAttackLatchRelease < pressure
                                   ? fRightAttackLatchRelease
                                   : pressure;
    if (arEvent.fValue - fRightAttackLatchRelease > fTriggerLatchEngagePercent_uValue_str &&
        (fRightAttackLatchRelease == 0 ||
         fRightAttackLatchEngage - fRightAttackLatchRelease >= fTriggerLatchReleasePercent_uValue_str)) {
      bRightAttackQueued = true;
      fRightAttackLatchEngage = arEvent.fValue;
      fRightAttackLatchRelease = arEvent.fValue;
    }
  } else if (arEvent.QJustPressed())
    bRightAttackQueued = true;
  BGSObjectInstanceT<TESObjectWEAP> playerWeapon =
      pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
  TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(playerWeapon.pObject);
  TESObjectWEAP::InstanceData *instance =
      static_cast<TESObjectWEAP::InstanceData *>(playerWeapon.spInstanceData);
  bool automatic = weapon && (instance ? IsAutomatic(*instance)
                                       : IsAutomatic(weapon->weaponData));
  BGSObjectInstance rightHandObject =
      pPlayer_2->GetEquippedItem(BGSEquipIndex_DEFAULT);
  if (pPlayer_2->GetGraphSprinting() &&
      BGSEquipType::GetEquipTypeID(rightHandObject.pObject) == 9) {
    if (pPlayer_2->GetWantSprinting()) {
      BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(StopSprint, ActionInput::Normal);
      pPlayer_2->ToggleControllerSprint();
    }
  } else {
    if (fAttackTimer > fAttackQueueThresholdSec_uValue_str)
      bRightAttackQueued = false;
    if (pPlayer_2->IsSheathed() && bRightAttackQueued)
      pPlayer_2->methods->DrawWeaponMagicHands(pPlayer_2, true);
    else if (pPlayer_2->HasCastableSpell(MagicSystem::Right) &&
             !pPlayer_2->WantsBlocking())
      HandleMagicEvent(arEvent, MagicSystem::Right);
    else if (bRightAttackQueued) {
      DoRightAttack();
      fRightAttackHeldSeconds = 0;
    } else if (arEvent.QHeldDown()) {
      if (eCheckForPowerAttack == kState2)
        HandlePowerAttacks(arEvent.fHeldDownSecs);
      fRightAttackHeldSeconds = arEvent.fHeldDownSecs;
      if (automatic &&
          ((bCheckPostMeleeActions && !pPlayer_2->IsMeleeAttacking()) ||
           (bCheckPostThrowActions && !IsPlayerThrowingWeapon())))
        bRightAttackQueued = true;
    }
  }
  if (arEvent.QReleased()) {
    BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(ReleaseRight, ActionInput::Normal);
    if (eCheckForPowerAttack == kState2) {
      eCheckForPowerAttack = kNone;
      uiNumPowerAttacks = 0;
    }
    if (fRightAttackLastHeldSeconds < 0)
      fRightAttackLastHeldSeconds =
          static_cast<float>(GetTickCount64() - uiRightAttackTimestamp) *
          0.001f;
    fRightAttackHeldSeconds = 0;
    if (fAttackTimer >= fAttackQueueThresholdSec_uValue_str || automatic ||
        arEvent.QUserEvent() == UserEvents::QForceRelease())
      bRightAttackQueued = false;
  }
}
}   // namespace ns_AttackBlockHandler_HandleRightAttackEvent

// @f4 0x140f4bc80  game/ai/movement/PlayerControls.cpp:983
namespace ns_LookHandler_PerFrameUpdate {
// LookHandler::PerFrameUpdate: while a gamepad is the input device (BSInputDeviceManager_IsGamepadConnected on BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager), counts how long
// the look stick has been held all the way over (its length within 0.0001 of 1), adding this frame's time
// (appTimer_fRealTimeDelta); otherwise the count starts again from zero.
// src: modding community (CommonLibF4: PlayerInputHandler::PerFrameUpdate is vtable slot 9)

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData {
    uint64_t MoveInputVec;  // 00
    float    LookInputVec_x;  // 08
    float    LookInputVec_y;  // 0C
};

struct InputDeviceManager {
    bool BSInputDeviceManager_IsGamepadConnected();  // (reasoned) whether the gamepad is the active device
};

extern InputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern float                         appTimer_fRealTimeDelta;  // this frame's time in seconds (reasoned)

// Handles the look controls.  src: RTTI
class LookHandler {
public:
    virtual void PerFrameUpdate();

    uint64_t                      unk08;          // 08
    PlayerControlsData* data;           // 10
    uint64_t                      unk18;          // 18
    float                         fullTiltTime;   // 20 (reasoned)
};

void LookHandler::PerFrameUpdate()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->BSInputDeviceManager_IsGamepadConnected()) {
        PlayerControlsData* d = data;
        if (fabsf(d->LookInputVec_x * d->LookInputVec_x + d->LookInputVec_y * d->LookInputVec_y - 1.0f) <= 0.0001f) {
            fullTiltTime += appTimer_fRealTimeDelta;
            return;
        }
    }
    fullTiltTime = 0.0f;
}
}   // namespace ns_LookHandler_PerFrameUpdate

// @f4 0x140f4cbb0  game/ai/movement/PlayerControls.cpp:1001
namespace ns_SprintHandler_ShouldHandleEvent {
// SprintHandler::ShouldHandleEvent: whether an input event is the "Sprint" user event, sprinting is allowed now
// (Actor_CanRun on the manager pPlayer_2) and the movement stick is pushed further than fSprintStopSpeedPercentageThreshold_G_uValue_str.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Sprint");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Sprint", "Jump", ...)
};

extern uint32_t      UserEvents_QSprint_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QSprint_SprintStr;  // the static "Sprint"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QSprint_SprintStr();                  // releases the static at exit

// A 2D value (a stick position).  src: modding community
struct NiPoint2 {
    float Length() const { return sqrtf(x * x + y * y); }

    float x;  // 0
    float y;  // 4
};

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData {
    uint64_t MoveInputVec;      // 00
    uint64_t LookInputVec;      // 08
    uint64_t LookInputVecNormalized;      // 10
    NiPoint2 PrevMoveVec;  // 18
};

struct Manager {
    bool Actor_CanRun();  // whether the player may sprint now (reasoned)
};

extern Manager* pPlayer_2;
extern float              fSprintStopSpeedPercentageThreshold_G_uValue_str;  // the stick deflection needed to sprint

// Handles the sprint control.  src: RTTI
class SprintHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);

    uint64_t                     unk08;  // 08
    PlayerControlsData* data;   // 10
};

bool SprintHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QSprint_local_static_guard & 1)) {
        UserEvents_QSprint_local_static_guard |= 1;
        UserEvents_QSprint_SprintStr.BSFixedString::BSFixedString("Sprint");
        atexit_atonexit(atexit_UserEvents_QSprint_SprintStr);
    }
    return apEvent->QUserEvent() == UserEvents_QSprint_SprintStr && pPlayer_2->Actor_CanRun() &&
           data->PrevMoveVec.Length() > fSprintStopSpeedPercentageThreshold_G_uValue_str;
}
}   // namespace ns_SprintHandler_ShouldHandleEvent

// @f4 0x140f4cec0  game/ai/movement/PlayerControls.cpp:1197
namespace ns_AttackBlockHandler_UpdateAttackTimer {
namespace {

struct EquipIndex
{
    unsigned int index;
};

struct WeaponInstance
{
    virtual void Destroy(unsigned int flags) = 0;
    volatile long refCount;              // 0x08
    unsigned int pad0c;
    unsigned long long unk10[25];        // 0x10 .. 0xd7
    float attackDelaySec;                // 0xd8
    unsigned int unkdc;
    unsigned long long unke0[6];         // 0xe0 .. 0x10f
    union
    {
        unsigned int flags;              // 0x110
        struct
        {
            unsigned char flagsByte0;
            unsigned char flagsByte1;
            unsigned char flagsByte2;    // 0x112
            unsigned char flagsByte3;
        };
    };
};

struct Weapon
{
    unsigned long long unk00[78];        // 0x00 .. 0x26f
    float attackDelaySec;                // 0x270
    unsigned int unk274;
    unsigned long long unk278[6];        // 0x278 .. 0x2a7
    union
    {
        unsigned int flags;              // 0x2a8
        struct
        {
            unsigned char flagsByte0;
            unsigned char flagsByte1;
            unsigned char flagsByte2;    // 0x2aa
            unsigned char flagsByte3;
        };
    };

    bool IsCharging(const WeaponInstance* instance) const
    {
        return instance ? ((instance->flags & 0x400000) ? true : false) : ((flags & 0x400000) ? true : false);
    }

    bool IsAutomatic(const WeaponInstance* instance) const
    {
        return instance ? ((instance->flagsByte2 & 1) ? true : false) : ((flagsByte2 & 1) ? true : false);
    }
};

struct CurrentWeapon
{
    Weapon* object;
    WeaponInstance* instance;
};

struct AttackHandler
{
    unsigned long long held00;
    unsigned long long held08;
    unsigned long long held10;
    unsigned long long held18;
    unsigned long long held20;
    unsigned long long dualAttackStart;  // 0x28
    const char* debounceEvent;           // 0x30
    unsigned int powerAttackState;       // 0x38
    unsigned int numPowerAttacks;        // 0x3c
    void* initialDelay;                  // 0x40
    void* subsequentDelay;               // 0x48
    float attackTimer;                   // 0x50
    unsigned int pad54;
    unsigned long long rightTimestamp;   // 0x58
    float rightHeldSeconds;              // 0x60
    float rightLastHeldSeconds;          // 0x64
    float latchEngage;                   // 0x68
    float latchRelease;                  // 0x6c
    bool debounce;                       // 0x70
    bool castAttemptMade;                // 0x71
    bool leftButtonHeld;                 // 0x72
    bool rightButtonHeld;                // 0x73
    bool rightQueued;                    // 0x74
    bool rightPrevFrame;                 // 0x75
    bool setAttackTimer;                 // 0x76
    bool checkPostMelee;                 // 0x77
    bool checkPostThrow;                 // 0x78
};

inline void ReleaseInstance(WeaponInstance* instance)
{
    if (instance && _InterlockedDecrement(&instance->refCount) == 0)
        instance->Destroy(1);
}

} // namespace

extern "C" bool Actor_IsRangedAttacking(Actor* actor, EquipIndex equipIndex);
extern "C" void Actor_GetCurrentWeapon(Actor* actor, CurrentWeapon* result, EquipIndex equipIndex);
extern "C" unsigned int Actor_GetCurrentAmmoCount(Actor* actor, EquipIndex equipIndex);
extern "C" float TESObjectWEAP_GetBoltChargeTime(const Weapon* weapon, const WeaponInstance* instance);
extern "C" float TESObjectWEAP_GetShotsPerSecond(const Weapon* weapon, const WeaponInstance* instance);

extern Actor* pPlayer_2;
extern float appTimer_fRealTimeDelta;
extern EquipIndex BGSEquipIndex_DEFAULT;
extern float real_3f800000;

// src: PC_PDB_2019 0x140f4cec0
void AttackBlockHandler_UpdateAttackTimer(AttackHandler* h)
{
    if (!pPlayer_2)
        return;

    const float prev = h->attackTimer;
    float t = prev - appTimer_fRealTimeDelta;
    if (t < 0.0f)
        t = 0.0f;
    h->attackTimer = t;

    if (h->setAttackTimer && t <= 0.0f && Actor_IsRangedAttacking(pPlayer_2, BGSEquipIndex_DEFAULT))
    {
        h->setAttackTimer = false;
        CurrentWeapon weapon;
        Actor_GetCurrentWeapon(pPlayer_2, &weapon, BGSEquipIndex_DEFAULT);
        WeaponInstance* inst = weapon.instance;
        if (weapon.object)
        {
            if (weapon.object->IsCharging(inst))
            {
                h->attackTimer = TESObjectWEAP_GetBoltChargeTime(weapon.object, inst);
            }
            else
            {
                const float delay = inst ? inst->attackDelaySec : weapon.object->attackDelaySec;
                if (delay > 0.0f)
                {
                    const float rate = TESObjectWEAP_GetShotsPerSecond(weapon.object, inst);
                    t = (rate > 0.0f) ? (real_3f800000 / rate) : 0.0f;
                    inst = weapon.instance;
                    h->attackTimer = t;
                }
            }
        }
        if (inst && _InterlockedDecrement(&inst->refCount) == 0)
            inst->Destroy(1);
    }

    if (h->attackTimer <= 0.0f && prev > 0.0f && h->rightButtonHeld &&
        Actor_GetCurrentAmmoCount(pPlayer_2, BGSEquipIndex_DEFAULT) != 0)
    {
        CurrentWeapon weapon;
        Actor_GetCurrentWeapon(pPlayer_2, &weapon, BGSEquipIndex_DEFAULT);
        if (weapon.object)
        {
            if (weapon.object->IsAutomatic(weapon.instance))
                h->rightQueued = true;
        }
        ReleaseInstance(weapon.instance);
    }
}
}   // namespace ns_AttackBlockHandler_UpdateAttackTimer
