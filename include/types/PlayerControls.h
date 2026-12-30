// PlayerControls: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "types/BSInputEventReceiver.h"
#include "types/IMovementPlayerControls.h"

struct ActivateHandler;
class Actor;
struct AttackBlockHandler;
struct AutoMoveHandler;
class BGSSaveGameBuffer;
struct GrabRotationHandler;
class HeldStateHandler;
class InputEvent;
struct JumpHandler;
struct LookHandler;
struct MeleeThrowHandler;
class MenuModeChangeEvent;
class MenuOpenCloseEvent;
struct MovementHandler;
class NiPoint2;
struct PlayerControlsMovementData;
class PlayerInputHandler;
class QuickContainerStateEvent;
struct ReadyWeaponHandler;
struct RunHandler;
struct SneakHandler;
struct SprintHandler;
struct TESFurnitureEvent;
struct TogglePOVHandler;
struct ToggleRunHandler;
class UserEventEnabledEvent;

class BGSLoadGameBuffer;
class PlayerControls : public BSInputEventReceiver, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<MenuModeChangeEvent>, public BSTSingletonSDM<PlayerControls,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<TESFurnitureEvent>, public BSTEventSink<UserEventEnabledEvent>, public IMovementPlayerControls, public BSTEventSink<QuickContainerStateEvent>
{
public:
    // src: PC_PDB_2019
    enum LERP_GRAPH
    {
        LG_MOVEMENT_THIRD,
        LG_MOVEMENT_FIRST,
        LG_LOOKING,
        LG_COUNT,
    };

    virtual ~PlayerControls();
    virtual int ProcessEvent(const QuickContainerStateEvent &, BSTEventSource<QuickContainerStateEvent> *);
    virtual int ProcessEvent(const UserEventEnabledEvent &, BSTEventSource<UserEventEnabledEvent> *);
    virtual int ProcessEvent(const TESFurnitureEvent &, BSTEventSource<TESFurnitureEvent> *);
    virtual int ProcessEvent(const MenuModeChangeEvent &, BSTEventSource<MenuModeChangeEvent> *);
    virtual int ProcessEvent(const MenuOpenCloseEvent &, BSTEventSource<MenuOpenCloseEvent> *);
    bool QAllowChangePOV() const;
    void ClearLerpGraph(int);
    bool AddLerpGraphPoint(int, float, float);
    float GetLerpGraphValue(int, float) const;
    bool CanPerformAction(int) const;
    bool DoAction(int, int);
    void SetupHeldStatesForForceRelease();
    void ForceReleaseHeldStateHandlers();
    void SetCameraAutoRotation(float, float);
    void ProcessLookInput(NiPoint2 &, NiPoint2 *);
    void SaveGame(BGSSaveGameBuffer *) const;
    virtual void PerformInputProcessing(const InputEvent *);
    bool ShouldProcessPlayerInput() const;
    void NotifyHandlers(const InputEvent *);
    void HandleMovementInput();
    virtual void GetControllerOutput(const unsigned int, PlayerControlsMovementData &);
    void RegisterHandlers();
    void RegisterHandler(PlayerInputHandler *, bool);
    void UnregisterHandler(PlayerInputHandler *);
    void CalculateCameraLockedMovement(const Actor &, PlayerControlsMovementData &);
    void CalculateScreenSpaceMovement(const Actor &, PlayerControlsMovementData &);

    __declspec(align(4)) uint8_t Data[0x4c];   // PlayerControlsData, 0x44
    BSTArray<PlayerInputHandler *,BSTArrayHeapAllocator> HandlersA;   // 0x90
    BSTArray<HeldStateHandler *,BSTArrayHeapAllocator> HeldStateHandlersA;   // 0xa8
    unsigned int uiTopGraphPoint[3];   // 0xc0
    float pfGraphPointsA[3][10][2];   // 0xcc
    __declspec(align(8)) uint8_t ActionInterestedActorA[0x18];   // BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>, 0x1c0
    BSSpinLock ActorArraySpinLock;   // 0x1d8
    MovementHandler *pMovementHandler;   // 0x1e0
    LookHandler *pLookHandler;   // 0x1e8
    SprintHandler *pSprintHandler;   // 0x1f0
    ReadyWeaponHandler *pReadyWeaponHandler;   // 0x1f8
    AutoMoveHandler *pAutoMoveHandler;   // 0x200
    ToggleRunHandler *pToggleRunHandler;   // 0x208
    ActivateHandler *pActivateHandler;   // 0x210
    JumpHandler *pJumpHandler;   // 0x218
    AttackBlockHandler *pAttackHandler;   // 0x220
    RunHandler *pRunHandler;   // 0x228
    SneakHandler *pSneakHandler;   // 0x230
    TogglePOVHandler *pTogglePOVHandler;   // 0x238
    MeleeThrowHandler *pMeleeThrowHandler;   // 0x240
    GrabRotationHandler *pGrabRotationHandler;   // 0x248
    bool bNotifyingHandlers;   // 0x250
    bool bBlockPlayerInput;   // 0x251
    float CameraAutoRotationX;   // 0x254
    float CameraAutoRotationY;   // 0x258

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint2 &QMoveInputVec() const;
    bool QIsRunning() const;
    void ClearTogglePOV();
    void ResetRightAttackHeldSeconds();
    float GetRightAttackHeldSeconds() const;
    float GetRightAttackLastHeldSeconds() const;
    void LoadGame(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
};   // 0x260
