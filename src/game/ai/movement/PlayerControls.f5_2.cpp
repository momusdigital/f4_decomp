// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/BSInputEnableLayer.h"
#include "types/VATS.h"
#include "types/MenuTopicManager.h"
#include "types/BSInputEnableManager.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x140f49160  game/ai/movement/PlayerControls.cpp:1090
namespace ns_AttackBlockHandler_HandleEvent {
// src: PC_PDB_2019 0x140f49160
// AttackBlockHandler::HandleEvent: feeds one button event into the attack handlers. A debounced release is
// swallowed, a forced release ends every held attack, and any other event is checked for a dual attack and then
// dispatched to the left and the right attack handler.

namespace BSStringPool {
    class Entry;
}

// The members of the engine's interned string handle that this function uses.
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arRHS);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;   // 0x0
};

extern const char str_empty[];   // ""

// The empty string the default input event starts with.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(str_empty);
    return empty;
}

namespace UserEvents
{
    const BSFixedString& QForceRelease();
    const BSFixedString& QPrimaryAttack();
    const BSFixedString& QSecondaryAttack();
}

// File-scope statics of the inlined UserEvents accessors this function uses.
extern BSFixedString UserEvents_QDualAttack_DualAttackStr;   // UserEvents::QDualAttack's "DualAttack"
extern unsigned int UserEvents_QDualAttack_local_static_guard;    // init guard of that string
extern BSFixedString UserEvents_QPrimaryAttack_PrimaryAttackStr;   // UserEvents::QPrimaryAttack's "PrimaryAttack"
extern unsigned int UserEvents_QPrimaryAttack_local_static_guard;    // init guard of that string
extern BSFixedString UserEvents_QSecondaryAttack_SecondaryAttackStr;   // UserEvents::QSecondaryAttack's "SecondaryAttack"
extern unsigned int UserEvents_QSecondaryAttack_local_static_guard;    // init guard of that string
extern const char str_DualAttack[];    // "DualAttack"
extern const char str_PrimaryAttack[];    // "PrimaryAttack"
extern const char str_SecondaryAttack[];    // "SecondaryAttack"
void atexit_UserEvents_QDualAttack_DualAttackStr();   // dynamic atexit destructor for "DualAttack"
void atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr();   // dynamic atexit destructor for "PrimaryAttack"
void atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr();   // dynamic atexit destructor for "SecondaryAttack"

extern BSFixedString IDEvent_DisabledEventSC;   // IDEvent::DisabledEventSC, the user event of a disabled event

// The values the attack code stores in an input event (src: PDB 1.10.155).
enum INPUT_DEVICE_ID
{
    ID_NONE = -1
};

enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_NONE = 7
};

enum HANDLED_RESULT
{
    HR_UNHANDLED = 0,
    HR_HANDLED_CONTINUE = 1,
    HR_HANDLED_STOP = 2
};

class InputEvent
{
public:
    InputEvent()
        : eDevice(ID_NONE), deviceID(0), eEventType(IET_NONE), pNext(0), uiTimeCode(0xFFFFFFFF),
          eHandled(HR_UNHANDLED)
    {
    }
    virtual ~InputEvent() {}
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    void SetHandled(HANDLED_RESULT aeResult) const { eHandled = aeResult; }   // src: reasoned

    int eDevice;                       // 0x08
    int deviceID;                      // 0x0C
    int eEventType;                    // 0x10
    InputEvent* pNext;                 // 0x18
    unsigned int uiTimeCode;           // 0x20
    mutable HANDLED_RESULT eHandled;   // 0x24
};

class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(BSShaderDataEmptyPath()), iIDCode(-1), bDisabled(false) {}
    virtual bool HasIDCode() const { return true; }
    virtual const BSFixedString& QUserEvent() const { return bDisabled ? IDEvent_DisabledEventSC : strUserEvent; }

    BSFixedString strUserEvent;   // 0x28
    int iIDCode;                  // 0x30
    bool bDisabled;               // 0x34
};

class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = IET_BUTTON; }
    ButtonEvent(const ButtonEvent& arEvent);

    bool IsDown() const { return fValue != 0.0f; }   // src: reasoned
    bool IsPressed() const { return IsDown() || fHeldDownSecs < 0.0f; }   // src: reasoned
    bool IsReleased() const { return !IsDown() && fHeldDownSecs >= 0.0f; }   // src: reasoned

    float fValue;         // 0x38
    float fHeldDownSecs;  // 0x3C
};

// The handler state HandleEvent reads, on top of the input user and held state bases (src: PDB 1.10.155).
class BSInputEventUser
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool bInputEventHandlingEnabled;   // 0x08
};

class PlayerInputHandler : public BSInputEventUser
{
public:
    void* pData;               // 0x10
    bool bInQuickContainer;    // 0x18
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    bool bHeldStateActive;       // 0x20
    bool bTriggerReleaseEvent;   // 0x21
};

class AttackBlockHandler : public HeldStateHandler
{
public:
    void HandleEvent(const ButtonEvent* apEvent) override;

protected:
    void CheckForDualAttackInput(const ButtonEvent* apEvent, ButtonEvent& arOutEvent);
    void HandleDualAttackEvent(const ButtonEvent& arEvent);
    void HandleLeftAttackEvent(const ButtonEvent& arEvent);
    void HandleRightAttackEvent(const ButtonEvent& arEvent);
    bool PerformDualAttackCheck() const;

public:
    unsigned __int64 uiDualAttackStartTime;    // 0x28
    BSFixedString strDebounceEvent;            // 0x30
    int eCheckForPowerAttack;                  // 0x38
    unsigned int uiNumPowerAttacks;            // 0x3C
    void* pInitialDelay;                       // 0x40
    void* pSubsequentDelay;                    // 0x48
    float fAttackTimer;                        // 0x50
    unsigned __int64 uiRightAttackTimestamp;   // 0x58
    float fRightAttackHeldSeconds;             // 0x60
    float fRightAttackLastHeldSeconds;         // 0x64
    float fRightAttackLatchEngage;             // 0x68
    float fRightAttackLatchRelease;            // 0x6C
    bool bDebounce;                            // 0x70
    bool bCastAttemptMade;                     // 0x71
    bool bLeftAttackButtonHeld;                // 0x72
    bool bRightAttackButtonHeld;               // 0x73
    bool bRightAttackQueued;                   // 0x74
    bool bRightAttackPrevFrame;                // 0x75
    bool bSetAttackTimer;                      // 0x76
    bool bCheckPostMeleeActions;               // 0x77
    bool bCheckPostThrowActions;               // 0x78
};

void AttackBlockHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (bDebounce)
    {
        if (apEvent->IsPressed())
        {
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }

        if (apEvent->QUserEvent().pData == strDebounceEvent.pData)
        {
            bDebounce = false;
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }

        apEvent->SetHandled(HR_HANDLED_STOP);
        return;
    }

    if (bHeldStateActive)
    {
        const BSFixedString& rForceRelease = UserEvents::QForceRelease();
        if (apEvent->QUserEvent().pData == rForceRelease.pData)
        {
            {
                ButtonEvent dummyEvent;
                CheckForDualAttackInput(apEvent, dummyEvent);
                HandleDualAttackEvent(*apEvent);
                HandleLeftAttackEvent(*apEvent);
                HandleRightAttackEvent(*apEvent);
                bLeftAttackButtonHeld = false;
                bRightAttackButtonHeld = false;
            }
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }
    }

    {
        ButtonEvent attackEvent(*apEvent);

        if (PerformDualAttackCheck())
            CheckForDualAttackInput(apEvent, attackEvent);

        if ((UserEvents_QDualAttack_local_static_guard & 1) == 0)
        {
            UserEvents_QDualAttack_local_static_guard |= 1;
            new (&UserEvents_QDualAttack_DualAttackStr) BSFixedString(str_DualAttack);
            atexit(atexit_UserEvents_QDualAttack_DualAttackStr);
        }
        if (attackEvent.QUserEvent().pData == UserEvents_QDualAttack_DualAttackStr.pData)
        {
            bLeftAttackButtonHeld = bRightAttackButtonHeld = !attackEvent.IsReleased();
            HandleDualAttackEvent(attackEvent);
            if (attackEvent.IsReleased())
            {
                bDebounce = true;
                const BSFixedString& rSecondaryAttack = UserEvents::QSecondaryAttack();
                strDebounceEvent = apEvent->QUserEvent().pData == rSecondaryAttack.pData
                                       ? UserEvents::QPrimaryAttack()
                                       : UserEvents::QSecondaryAttack();
            }
        }

        if ((UserEvents_QSecondaryAttack_local_static_guard & 1) == 0)
        {
            UserEvents_QSecondaryAttack_local_static_guard |= 1;
            new (&UserEvents_QSecondaryAttack_SecondaryAttackStr) BSFixedString(str_SecondaryAttack);
            atexit(atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr);
        }
        if (attackEvent.QUserEvent().pData == UserEvents_QSecondaryAttack_SecondaryAttackStr.pData)
        {
            bLeftAttackButtonHeld = !attackEvent.IsReleased();
            HandleLeftAttackEvent(attackEvent);
        }

        if ((UserEvents_QPrimaryAttack_local_static_guard & 1) == 0)
        {
            UserEvents_QPrimaryAttack_local_static_guard |= 1;
            new (&UserEvents_QPrimaryAttack_PrimaryAttackStr) BSFixedString(str_PrimaryAttack);
            atexit(atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr);
        }
        if (attackEvent.QUserEvent().pData == UserEvents_QPrimaryAttack_PrimaryAttackStr.pData)
        {
            bRightAttackButtonHeld = !attackEvent.IsReleased();
            HandleRightAttackEvent(attackEvent);
        }
    }

    apEvent->SetHandled(HR_HANDLED_STOP);
}
}   // namespace ns_AttackBlockHandler_HandleEvent

// @f4 0x140f4a130  game/ai/movement/PlayerControls.cpp:2218
namespace ns_SneakHandler_HandleEvent {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    const char* pData;
};

class IDEvent
{
public:
    virtual ~IDEvent();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint32_t uiUnknown20;   // meaning unknown
    uint32_t uiUnknown24;   // set to 2 once the event is handled (meaning is a guess)
    BSFixedString strUserEvent;
    uint64_t uiUnknown30;   // meaning unknown
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;
};

class TutorialEvent
{
public:
    TutorialEvent(const BSFixedString& arEventName) : strEventName(arEventName), uiUnknown08(0) {}

    BSFixedString strEventName;
    uint64_t uiUnknown08;   // meaning unknown
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

enum DEFAULT_OBJECT { DEFAULT_OBJECT_SNEAK = 0x30 };

struct ActionInput
{
    enum ACTIONPRIORITY { kPriority2 = 2 };
};

class PlayerCharacterState
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint32_t uiUnknown130;   // meaning unknown
    uint32_t uiMoveFlags;   // bits 0x3800 hold the sneak state (guess)

    bool IsSneaking() const { return (uiMoveFlags & 0x3800) == 0x800; }
};

class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class UI
{
public:

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    BSTEventSource<TutorialEvent> kTutorialEventSource;
};

class PlayerInputHandler
{
public:
    virtual ~PlayerInputHandler();

    uint64_t uiUnknown08;   // meaning unknown
};

class SneakHandler : public PlayerInputHandler
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

extern PlayerCharacterState* pPlayer_2;

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls; // PlayerControls::pinstanceS (unbound in the map)
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; // UI::pinstanceS (unbound in the map)

// src: PC_PDB_2019 0x140f4a130
void SneakHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        if (BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DEFAULT_OBJECT_SNEAK, ActionInput::kPriority2))
        {
            BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->kTutorialEventSource.Notify(TutorialEvent(BSFixedString(pPlayer_2->IsSneaking() ? "SneakModeExited" : "SneakModeEntered")));
        }
    }
    const_cast<ButtonEvent*>(apEvent)->uiUnknown24 = 2;
}
}   // namespace ns_SneakHandler_HandleEvent

// @f4 0x140f4aac0  game/ai/movement/PlayerControls.cpp:1931
namespace ns_ActivateHandler_HandleNormalActivate {
class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum HandledResult { HR_UNHANDLED, HR_HANDLED_CONTINUE, HR_HANDLED_STOP };

    unsigned eDevice;
    int deviceID;
    unsigned eEventType;
    InputEvent* pNext;
    unsigned uiTimeCode;
    mutable HandledResult eHandled;

    void SetHandled(HandledResult result) const { eHandled = result; }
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

    bool IsDown() const { return fValue != 0.0f; }
    bool IsPressed() const { return IsDown() && fHeldDownSecs == 0.0f; }
    bool IsReleased() const { return !IsDown() && fHeldDownSecs >= 0.0f; }
    bool IsHeld(float seconds) const { return IsDown() && fHeldDownSecs >= seconds; }
};

class PlayerCharacter;
struct PlayerControlsData;

struct ActivateHandler
{
    unsigned char inputEventUser[0x10];
    PlayerControlsData* rData;
    bool InQuickContainer;
    unsigned char heldState[0xF];
    BSInputEnableLayer* spInputLayer;
    bool bPressRegistered;
    bool bButtonHoldDebounceGrab;
    bool bButtonHoldDebounceExitPowerArmor;
    bool bHeldButtonActionSuccess;

    void HandleNormalActivate(const ButtonEvent* apEvent);
    void DisableInput();
    bool CanActivateRegisteredPress(const PlayerCharacter& player) const;
};


template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned iBits;
};


class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template<class T>
class NiPointer
{
public:
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ReferenceHandle GetHandle();

    template<class T>
    T* As()
    {
        return cFormType == T::FORM_TYPE ? static_cast<T*>(this) : nullptr;
    }

    unsigned char referenceData[0xe0];
};

enum GunState : unsigned { GUN_STATE_SIGHTED = 6, GUN_STATE_FIRING_SIGHTED = 8 };

class ActorState
{
public:
    virtual ~ActorState();
    unsigned nMoveMode : 14;
    unsigned nFlyState : 3;
    unsigned nLifeState : 4;
    unsigned movementFlags : 11;
    unsigned combatFlags : 14;
    GunState nGunState : 4;
    unsigned interactionFlags : 14;

    GunState GetGunState() const
    {
        return nGunState;
    }

    bool IsSighting() const
    {
        // Q14: A single offset mask recognizes both sighted gun states.
        const unsigned firingOffset = GUN_STATE_FIRING_SIGHTED - GUN_STATE_SIGHTED;
        const unsigned stateOffset = GetGunState() - GUN_STATE_SIGHTED;
        return (stateOffset & ~firingOffset) == 0;
    }
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    enum { FORM_TYPE = 0x41 };

    bool IsOnMount() const;
    bool IsJumping();
    bool IsFalling();
    bool GetCanDoFavor(bool) const;
    void SetCommandState(bool, bool);
};

enum GrabType { GRAB_NONE, GRAB_NORMAL };

class PlayerCharacter : public Actor
{
public:
    unsigned char playerState[0xbb0];
    GrabType eGrabType;

    GrabType GetGrabType() const { return eGrabType; }

    Actor* GetActorDoingPlayerCommand();
    void GetAutoAimActor(NiPointer<Actor>&) const;
    bool ActivatePickRef();
    void StartGrabObject();
    void EndGrabObject();
};

template<class T>
struct HandleSmartPointer : NiPointer<T>
{
    using NiPointer<T>::m_pObject;

    explicit HandleSmartPointer(T* object)
    {
        m_pObject = object;
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~HandleSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    void AssignTo(NiPointer<T>& destination) const
    {
        T* oldObject = destination.m_pObject;
        if (oldObject != m_pObject)
        {
            if (m_pObject)
                m_pObject->IncRefCount();
            destination.m_pObject = m_pObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
    }
};



class PlayerControls
{
public:
    unsigned char controlState[0x8a];
    bool bTogglePOV;
};

template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ReferenceHandle&, NiPointer<T>&);

    static NiPointer<T> Resolve(const ReferenceHandle& handle, NiPointer<T>& pointer)
    {
        pointer.m_pObject = nullptr;
        GetSmartPointer(handle, pointer);
        return pointer;
    }
};

class ViewCasterBase
{
public:
    ReferenceHandle QActivatePickRef() const;
};

class ViewCaster : public ViewCasterBase
{
};



namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor&);
    bool IsExitLocationClear(const Actor&, TESObjectREFR**);
    void SwitchFromPowerArmorStart(Actor&);
}

namespace ActorUtils
{
    bool PlayerCanCommandHealTarget(const Actor&);
}

namespace TESAudio
{
    BGSSoundDescriptorForm* GetNoActivationSound();
}

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm*, bool);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char*, const char*, bool, bool);
}

extern unsigned UserEvents_QForceRelease_local_static_guard;
extern BSFixedString UserEvents_QForceRelease_ForceReleaseStr;
extern const char str_ForceRelease[];  // "ForceRelease"
extern float fZKeyDelay_uValue_str;
extern float fPowerArmorExitDelay_uValue_str;
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;
extern const char* sCantExitPowerArmor_uValue_str;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern ViewCaster* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern bool CompanionListener_CompanionModeActiveS;
extern unsigned CompanionListener_CurrCompanion;
extern NiPointer<PlayerCharacter> pPlayer_2;

void BSFixedString_ctor_char(BSFixedString*, const char*);
void atexit_UserEvents_QForceRelease_ForceReleaseStr();
int atexit_atonexit(void (*)());

inline bool ActivateHandler::CanActivateRegisteredPress(const PlayerCharacter& player) const
{
    // Q14: Keep the gun-state snapshot separate from the registration test.
    const unsigned firingOffset = GUN_STATE_FIRING_SIGHTED - GUN_STATE_SIGHTED;
    const unsigned stateOffset = player.GetGunState() - GUN_STATE_SIGHTED;
    return bPressRegistered && (stateOffset & ~firingOffset) != 0;
}

// src: PC_PDB_2019 0x140f4aac0
void ActivateHandler::HandleNormalActivate(const ButtonEvent* apEvent)
{
    if (!(UserEvents_QForceRelease_local_static_guard & 1))
    {
        UserEvents_QForceRelease_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QForceRelease_ForceReleaseStr, str_ForceRelease);
        atexit_atonexit(atexit_UserEvents_QForceRelease_ForceReleaseStr);
    }

    if (apEvent->QUserEvent().pData == UserEvents_QForceRelease_ForceReleaseStr.pData)
        return;

    if (apEvent->IsPressed())
    {
        bButtonHoldDebounceGrab = false;
        bButtonHoldDebounceExitPowerArmor = false;
        bHeldButtonActionSuccess = false;
    }

    if (apEvent->IsPressed() && !InQuickContainer)
    {
        bPressRegistered = true;
    }
    else if (!bButtonHoldDebounceGrab && apEvent->IsHeld(fZKeyDelay_uValue_str) &&
        !pPlayer_2->GetActorDoingPlayerCommand() && BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->OtherEventEnabled(0x80))
    {
        if (pPlayer_2->eGrabType == GRAB_NONE)
        {
            pPlayer_2->StartGrabObject();
            bHeldButtonActionSuccess = pPlayer_2->eGrabType != GRAB_NONE;
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        bButtonHoldDebounceGrab = true;
    }

    NiPointer<TESObjectREFR> sppickRef;
    auto pickedObject = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Resolve(
        BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef(), sppickRef);

    if (!bButtonHoldDebounceExitPowerArmor && apEvent->IsHeld(fPowerArmorExitDelay_uValue_str) &&
        !pPlayer_2->GetActorDoingPlayerCommand())
    {
        const bool canExitWithTarget =
            BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef().iBits == BSUntypedPointerHandle_21_5_hNull.iBits ||
            pickedObject.m_pObject->As<Actor>() != nullptr;

        if (pPlayer_2->eGrabType == GRAB_NONE && canExitWithTarget && !bHeldButtonActionSuccess &&
            PowerArmor::QActorInPowerArmor(*pPlayer_2) && !pPlayer_2->IsJumping() &&
            !pPlayer_2->IsFalling() && !pPlayer_2->IsOnMount() &&
            BSTSingletonSDMBase_pinstanceS_VATS->eMode == 0)
        {
            if (!pPlayer_2->IsSighting() && !BSTSingletonSDMBase_pinstanceS_PlayerControls->bTogglePOV)
            {
                if (PowerArmor::IsExitLocationClear(*pPlayer_2, nullptr))
                {
                    PowerArmor::SwitchFromPowerArmorStart(*pPlayer_2);
                    bPressRegistered = false;
                }
                else
                {
                    UIUtils::PlayMenuSound(TESAudio::GetNoActivationSound(), true);
                    SendHUDMessage::ShowHUDMessage(sCantExitPowerArmor_uValue_str, nullptr, true, true);
                }
            }
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
            bHeldButtonActionSuccess = true;
        }
        bButtonHoldDebounceExitPowerArmor = true;
    }

    if (apEvent->IsReleased())
    {
        NiPointer<Actor> spCompanionActor = { nullptr };
        pPlayer_2->GetAutoAimActor(spCompanionActor);
        if (!spCompanionActor.m_pObject && pickedObject.m_pObject)
        {
            Actor* actor = pickedObject.m_pObject->As<Actor>();
            if (actor)
            {
                HandleSmartPointer<Actor>(actor).AssignTo(spCompanionActor);
                pickedObject = sppickRef;
            }
        }
        const bool commandCompanion = spCompanionActor.m_pObject &&
            spCompanionActor.m_pObject->GetCanDoFavor(true) &&
            pickedObject.m_pObject == spCompanionActor.m_pObject &&
            !ActorUtils::PlayerCanCommandHealTarget(*spCompanionActor.m_pObject);

        if (pPlayer_2->GetActorDoingPlayerCommand() && pPlayer_2->ActivatePickRef())
        {
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        else if (commandCompanion)
        {
            if (spCompanionActor.m_pObject->nLifeState != 7 &&
                !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen)
            {
                spCompanionActor.m_pObject->SetCommandState(true, false);
                const ReferenceHandle companionHandle = spCompanionActor.m_pObject->GetHandle();
                CompanionListener_CurrCompanion = companionHandle.iBits;
                CompanionListener_CompanionModeActiveS = true;
                bHeldButtonActionSuccess = pPlayer_2->GetActorDoingPlayerCommand() != nullptr;
                if (pPlayer_2->eGrabType == GRAB_NORMAL)
                    pPlayer_2->EndGrabObject();
            }
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        else if (!bHeldButtonActionSuccess)
        {
            const NiPointer<PlayerCharacter> player = pPlayer_2;
            if (player->GetGrabType() == GRAB_NORMAL)
            {
                player->EndGrabObject();
                apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
            }
            else if (CanActivateRegisteredPress(*player))
            {
                DisableInput();
                apEvent->SetHandled(pPlayer_2->ActivatePickRef() ?
                    InputEvent::HR_HANDLED_STOP : InputEvent::HR_HANDLED_CONTINUE);
            }
        }
        bPressRegistered = false;
        if (spCompanionActor.m_pObject)
        {
            spCompanionActor.m_pObject->DecRefCount();
            pickedObject = sppickRef;
        }
    }
    if (pickedObject.m_pObject)
        pickedObject.m_pObject->DecRefCount();
}
}   // namespace ns_ActivateHandler_HandleNormalActivate
