// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/ButtonEvent.h"
#include "types/CharacterEvent.h"
#include "types/CursorMoveEvent.h"
#include "types/DeviceConnectEvent.h"
#include "types/KinectEvent.h"
#include "types/MouseMoveEvent.h"
#include "types/ThumbstickEvent.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/UserEventEnabledEvent.h"
#include "types/NiNode.h"
#include "shared/TESCameraState.h"
#include "types/TESCamera.h"
#include "types/IMovementPlayerControls.h"

// @f4 0x140f443b0  game/ai/movement/PlayerControls.cpp:274
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PlayerControls_PerformInputProcessing {
#define BSTARRAYHEAP_SPECIAL_MEMBERS


class MenuModeChangeEvent;
class TESFurnitureEvent;
class QuickContainerStateEvent;

class MovementHandler;
class LookHandler;
class SprintHandler;
class ReadyWeaponHandler;
class AutoMoveHandler;
class ToggleRunHandler;
class JumpHandler;
class AttackBlockHandler;
class RunHandler;
class SneakHandler;
class TogglePOVHandler;
class MeleeThrowHandler;
class GrabRotationHandler;

// src: PDB 1.10.155 (enumeration INPUT_EVENT_TYPE)
enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_MOUSE_MOVE = 1,
    IET_CURSOR_MOVE = 2,
    IET_CHAR = 3,
    IET_THUMBSTICK = 4,
    IET_DEVICE_CONNECT = 5,
    IET_KINECT = 6,
    IET_NONE = 7
};

enum INPUT_DEVICE
{
};


// Const begin/end helpers over BSTArray_inst.h's BSTArray (QBuffer + size).
template <class T, class TAllocator>
inline BSTArrayConstIterator<T> ArrayBegin(const BSTArray<T, TAllocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()));
}

template <class T, class TAllocator>
inline BSTArrayConstIterator<T> ArrayEnd(const BSTArray<T, TAllocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()) + arArray.size);
}

// src: PDB 1.10.155 (class InputEvent, size 0x28)
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_UNHANDLED = 0,
        HR_HANDLED_CONTINUE = 1,
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    INPUT_DEVICE eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    HANDLED_RESULT eHandled;
};

class BSInputEventReceiver;
class BSInputEventQueue;

// Singleton instance pointer of BSInputEventQueue (BSTSingletonSDM::QInstancePtr's static pinstanceS).
extern BSInputEventQueue* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

// src: PC_PDB_2019 0x141b2d300, 0x141b2d3a0
class BSInputEventQueue
{
public:
    void StartInputProcessing(BSInputEventReceiver& arReceiver);
    void RestartTimeCount(BSInputEventReceiver& arReceiver);

    // Q14: models BSTSingletonSDMBase::QInstancePtr() -> QInstance() returning T* via T*&.
    static BSInputEventQueue*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_BSInputEventQueue; }
    static BSInputEventQueue* QInstance() { return QInstancePtr(); }
};

// src: PDB 1.10.155 (class BSInputEventReceiver, size 0x10)
class BSInputEventReceiver
{
public:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead) = 0;

    unsigned int uiCurrInputTimeCount;
};

// src: PDB 1.10.155 (class BSInputEventUser, size 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);
    virtual void HandleEvent(const CharacterEvent* apEvent);
    virtual void HandleEvent(const MouseMoveEvent* apEvent);
    virtual void HandleEvent(const CursorMoveEvent* apEvent);
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    virtual void HandleEvent(const DeviceConnectEvent* apEvent);
    virtual void HandleEvent(const KinectEvent* apEvent);

    bool bEnabled;
};

// src: PDB 1.10.155 (struct PlayerControlsData, size 0x4c; fields +0x28..+0x40 from ctor 0x140f47930)
struct PlayerControlsData
{
    NiPoint2 MoveInputVec;
    NiPoint2 LookInputVec;
    NiPoint2 LookInputVecNormalized;
    NiPoint2 PrevMoveVec;
    NiPoint2 PrevLookVec;
    NiPoint3 unk28;
    NiPoint3 unk34;
    float RotationSpeedSpring_fSpringConstant;
    bool bAutoMove;
    bool bRunning;
    bool bTogglePOV;
    bool bVanityModeEnabled;
    bool bCheckHeldStates;
    bool bSetupHeldStatesForRelease;
};

// src: PDB 1.10.155 (class PlayerInputHandler, size 0x20)
class PlayerInputHandler : public BSInputEventUser
{
public:
    virtual void PerFrameUpdate();

    PlayerControlsData& rData;
    bool InQuickContainer;
};

// src: PDB 1.10.155 (class HeldStateHandler, size 0x28)
class HeldStateHandler : public PlayerInputHandler
{
public:
    virtual void UpdateHeldStateActive(const ButtonEvent* apEvent);
    virtual void SetHeldStateActive(bool abFlag);

    bool bHeldStateActive;
    bool bTriggerReleaseEvent;
};

// src: PC_PDB_2019 0x140f4c230
class ActivateHandler
{
public:
    void ReenableInput();
};

namespace PlayerControlsUtils
{
    // src: PC_PDB_2019 0x140f46000
    void ProcessLookControls(PlayerControlsData& arData);
}

// src: PDB 1.10.155 (class TESCamera, size 0x38; fields from ctor 0x14082e640)

class PlayerCamera;

// Singleton instance pointer of PlayerCamera (BSTSingletonSDM::QInstancePtr's static pinstanceS).
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PDB 1.10.155 (class PlayerCamera; BSInputEventReceiver secondary base at +0x38)
class PlayerCamera : public TESCamera, public BSInputEventReceiver
{
public:
    // Q14: models BSTSingletonSDMBase::QInstancePtr() -> QInstance() returning T* via T*&.
    static PlayerCamera*& QInstancePtr() { return BSTSingletonSDMBase_pinstanceS_PlayerCamera; }
    static PlayerCamera* QInstance() { return QInstancePtr(); }
};


// NiPoint2::ZERO (unnamed in shared symbol map).
extern NiPoint2 NiPoint2_ZERO;

// Read-write locks guarding HandlersA and HeldStateHandlersA (unnamed in shared symbol map).
extern BSReadWriteLock nsPlayerControls_HandlerArrayLock;
extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;

// src: PC_PDB_2019 (class PlayerControls, size 0x260)
class PlayerControls :
    public BSInputEventReceiver,
    public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>,
    public BSTEventSink<TESFurnitureEvent>,
    public BSTEventSink<UserEventEnabledEvent>,
    public IMovementPlayerControls,
    public BSTEventSink<QuickContainerStateEvent>,
    public BSTSingletonSDM<PlayerControls, BSTSingletonSDMOpStaticBuffer>
{
protected:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
    bool ShouldProcessPlayerInput() const;
    void NotifyHandlers(const InputEvent* apEvent);
    void HandleMovementInput();

public:
    void ForceReleaseHeldStateHandlers();

    PlayerControlsData Data;
    BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator> HandlersA;
    BSTArray<HeldStateHandler*, BSTArrayHeapAllocator> HeldStateHandlersA;
    unsigned int uiTopGraphPoint[3];
    float pfGraphPointsA[3][10][2];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ActionInterestedActorA;
    BSSpinLock ActorArraySpinLock;
    MovementHandler* pMovementHandler;
    LookHandler* pLookHandler;
    SprintHandler* pSprintHandler;
    ReadyWeaponHandler* pReadyWeaponHandler;
    AutoMoveHandler* pAutoMoveHandler;
    ToggleRunHandler* pToggleRunHandler;
    ActivateHandler* pActivateHandler;
    JumpHandler* pJumpHandler;
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    SneakHandler* pSneakHandler;
    TogglePOVHandler* pTogglePOVHandler;
    MeleeThrowHandler* pMeleeThrowHandler;
    GrabRotationHandler* pGrabRotationHandler;
    bool bNotifyingHandlers;
    bool bBlockPlayerInput;
    float CameraAutoRotationX;
    float CameraAutoRotationY;
};

// src: PC_PDB_2019 0x140f443b0
void PlayerControls::PerformInputProcessing(const InputEvent* apQueueHead)
{
    Data.MoveInputVec = NiPoint2_ZERO;
    Data.LookInputVec = NiPoint2_ZERO;
    if (pActivateHandler)
    {
        pActivateHandler->ReenableInput();
    }

    if (ShouldProcessPlayerInput())
    {
        for (const InputEvent* pEvent = apQueueHead; pEvent; pEvent = pEvent->pNext)
        {
            NotifyHandlers(pEvent);
        }

        nsPlayerControls_HandlerArrayLock.LockForRead();
        for (BSTArrayConstIterator<PlayerInputHandler*> it = ArrayBegin(HandlersA), itEnd = ArrayEnd(HandlersA); it != itEnd; ++it)
        {
            (*it)->PerFrameUpdate();
        }
        nsPlayerControls_HandlerArrayLock.UnlockRead();

        if (PlayerCamera::QInstance())
        {
            BSInputEventQueue::QInstance()->StartInputProcessing(*PlayerCamera::QInstance());
        }

        if (Data.bSetupHeldStatesForRelease)
        {
            // Inlined body of PlayerControls::SetupHeldStatesForForceRelease (0x140f435a0).
            if (!bNotifyingHandlers)
            {
                nsPlayerControls_HeldStateHandlerArrayLock.LockForRead();
                for (BSTArrayConstIterator<HeldStateHandler*> it = ArrayBegin(HeldStateHandlersA), itEnd = ArrayEnd(HeldStateHandlersA); it != itEnd; ++it)
                {
                    HeldStateHandler* pHandler = *it;
                    if (pHandler->bHeldStateActive)
                    {
                        pHandler->bTriggerReleaseEvent = true;
                    }
                }
                nsPlayerControls_HeldStateHandlerArrayLock.UnlockRead();
            }
            else
            {
                Data.bSetupHeldStatesForRelease = true;
            }
            Data.bSetupHeldStatesForRelease = false;
        }

        // Q14: binding Data to a local reference matches the game's register allocation
        // (this in rsi, apQueueHead in rdi, HandlersA end in r14, folded address in r15).
        PlayerControlsData& rData = Data;
        if (rData.bCheckHeldStates)
        {
            ForceReleaseHeldStateHandlers();
            rData.bCheckHeldStates = false;
        }

        PlayerControlsUtils::ProcessLookControls(rData);
        HandleMovementInput();
        rData.PrevMoveVec = rData.MoveInputVec;
        rData.PrevLookVec = rData.LookInputVec;
    }
    else if (PlayerCamera::QInstance())
    {
        BSInputEventQueue::QInstance()->RestartTimeCount(*PlayerCamera::QInstance());
    }

    for (const InputEvent* pEvent = apQueueHead; pEvent; pEvent = pEvent->pNext)
    {
        if (pEvent->eEventType == IET_DEVICE_CONNECT)
        {
            Data.bAutoMove = false;
        }
    }
}
}   // namespace ns_PlayerControls_PerformInputProcessing
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
