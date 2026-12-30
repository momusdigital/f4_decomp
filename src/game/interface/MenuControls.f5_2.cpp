// Functions of game/interface/MenuControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include "shared/BSInputEventUser.h"
#include "NiPointer.h"
#include "types/BSGFxEventBuffer.h"
#include "types/ExtraDataList.h"
#include "types/InputEvent.h"

// @f4 0x1412aaa00  game/interface/MenuControls.cpp:228
namespace ns_GFxConvertHandler_HandleEvent_ButtonEvent {
extern SettingT<INISettingCollection> fKeyboardRepeatDelay_G;
extern SettingT<INISettingCollection> fKeyboardRepeatRate_G;

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    static const BSFixedString& QEmptyString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace UserEvents {
const BSFixedString& QAccept();
const BSFixedString& QLand();
const BSFixedString& QPageUp();
const BSFixedString& QPageDown();
const BSFixedString& QCancel();
const BSFixedString& QUp();
const BSFixedString& QKeyUp();
const BSFixedString& QDown();
const BSFixedString& QKeyDown();
const BSFixedString& QLeft();
const BSFixedString& QRight();
const BSFixedString& QForward();
const BSFixedString& QBack();
const BSFixedString& QStrafeLeft();
const BSFixedString& QStrafeRight();
const BSFixedString& QActivate();
}

namespace InterfaceStrings {
const BSFixedString& QTopMenu();
}

namespace Scaleform {
namespace GFx {
class Event {
public:
    enum EventType { None };
};
class MouseEvent;
class KeyEvent;
}
namespace Key {
enum Code { None };
}
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& arMenuName, Scaleform::GFx::Event* apEvent);
};


enum INPUT_DEVICE { INPUT_DEVICE_KEYBOARD = 0 };

class BSInputDeviceManager {
public:
    bool GetKeyCodeFromID(INPUT_DEVICE aeDevice, int aiID, unsigned int& auiKeyCode) const;
};
bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager* apThis);

class MenuCursor {
public:
    char pad[0x24];
    int iCursorX;
    int iCursorY;
};

class ControlMap {
public:
    char pad[0x140];
    unsigned char ucTextEntryCount;
};

class UI {
public:
    char pad[0x200];
    unsigned int uiMenuCount;
};

class ButtonEvent {
public:
    virtual ~ButtonEvent();
    virtual void HasIDCode();
    virtual const BSFixedString& QUserEvent() const;
    bool IsDown() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool IsHeld() const { return fValue != 0.0f && fHeldDownSecs != 0.0f; }
    bool IsUp() const { return fValue == 0.0f && !(0.0f > fHeldDownSecs); }

    unsigned int eType;
    char pad0C[0x18];
    unsigned int uiHandled;
    BSFixedString strUserEvent;
    unsigned int uiIDCode;
    char pad34[4];
    float fValue;
    float fHeldDownSecs;
};


class AutoMemContext {
public:
    AutoMemContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~AutoMemContext() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern float GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime;


class GFxConvertHandler : public BSInputEventUser {
public:
    Scaleform::GFx::Event* GetGFxKeyboardEvent(unsigned int auiCode, const ButtonEvent* apEvent);
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

static inline Scaleform::GFx::Event* GetMouse(int t, unsigned int b, float d)
{
    int iX = BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorX;
    int iY = BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorY;
    return (Scaleform::GFx::Event*)BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetMouseEvent((Scaleform::GFx::Event::EventType)t, b, iX, iY, d, 0);
}

inline Scaleform::GFx::Event* GFxConvertHandler::GetGFxKeyboardEvent(unsigned int auiCode, const ButtonEvent* apEvent)
{
    if (auiCode == 0) {
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->GetKeyCodeFromID(INPUT_DEVICE_KEYBOARD, apEvent->uiIDCode, auiCode);
        if (auiCode == 0)
            return 0;
    }
    if (auiCode > 0xE5)
        return 0;
    if (apEvent->IsDown())
        return (Scaleform::GFx::Event*)BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetKeyEvent((Scaleform::GFx::Event::EventType)5, (Scaleform::Key::Code)auiCode, 0, 0, 0);
    if (apEvent->IsUp()) {
        Scaleform::GFx::Event* pKey = (Scaleform::GFx::Event*)BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetKeyEvent((Scaleform::GFx::Event::EventType)6, (Scaleform::Key::Code)auiCode, 0, 0, 0);
        GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime = 0.0f;
        return pKey;
    }
    float fNext = GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime == 0.0f ? fKeyboardRepeatDelay_G.uValue.f : fKeyboardRepeatRate_G.uValue.f + GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime;
    if (fNext > apEvent->fHeldDownSecs)
        return 0;
    Scaleform::GFx::Event* pKey = (Scaleform::GFx::Event*)BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetKeyEvent((Scaleform::GFx::Event::EventType)5, (Scaleform::Key::Code)auiCode, 0, 0, 0);
    GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime = apEvent->fHeldDownSecs;
    return pKey;
}

// src: PC_PDB_2019 0x1412aaa00
void GFxConvertHandler::HandleEvent(const ButtonEvent* apEvent)
{
    AutoMemContext kContext(0x42);
    Scaleform::GFx::Event* pEvent = 0;

    if (apEvent->eType == 1 && !BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
        if (apEvent->IsDown()) {
            unsigned int uiButton = apEvent->uiIDCode;
            if (uiButton - 1 <= 1) {
                pEvent = GetMouse(2, uiButton, 0.0f);
            } else if ((uiButton - 0x800 & 0xfffffeff) == 0) {
                float fDelta = uiButton == 0x800 ? 1.0f : -1.0f;
                pEvent = GetMouse(4, 0, fDelta);
            }
        } else if (apEvent->IsUp() && apEvent->uiIDCode - 1 <= 1) {
            pEvent = GetMouse(3, apEvent->uiIDCode, 0.0f);
        }
    } else if ((apEvent->eType == 0 && (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) || BSTSingletonSDMBase_pinstanceS_ControlMap->ucTextEntryCount > 0)) || apEvent->eType == 2) {
        unsigned int uiCode = 0;
        if (apEvent->QUserEvent() == BSShaderDataEmptyPath()) {
        } else if (apEvent->QUserEvent() == UserEvents::QAccept() || apEvent->QUserEvent() == UserEvents::QLand()) {
            uiCode = 0xD;
        } else if (apEvent->QUserEvent() == UserEvents::QPageUp()) {
            uiCode = 0x21;
        } else if (apEvent->QUserEvent() == UserEvents::QPageDown()) {
            uiCode = 0x22;
        } else if (apEvent->QUserEvent() == UserEvents::QCancel()) {
            uiCode = 0x1B;
        } else if (apEvent->QUserEvent() == UserEvents::QUp()) {
            uiCode = 0x26;
        } else if (apEvent->QUserEvent() == UserEvents::QKeyUp()) {
            uiCode = 0x26;
        } else if (apEvent->QUserEvent() == UserEvents::QDown()) {
            uiCode = 0x28;
        } else if (apEvent->QUserEvent() == UserEvents::QKeyDown()) {
            uiCode = 0x28;
        } else if (apEvent->QUserEvent() == UserEvents::QLeft()) {
            uiCode = 0x25;
        } else if (apEvent->QUserEvent() == UserEvents::QRight()) {
            uiCode = 0x27;
        }

        if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiMenuCount > 0 && apEvent->eType == 0 && !(apEvent->strUserEvent == BSFixedString::QEmptyString()) && !(BSTSingletonSDMBase_pinstanceS_ControlMap->ucTextEntryCount > 0)) {
            if (apEvent->strUserEvent == UserEvents::QForward())
                uiCode = 0x26;
            else if (apEvent->strUserEvent == UserEvents::QBack())
                uiCode = 0x28;
            else if (apEvent->strUserEvent == UserEvents::QStrafeLeft())
                uiCode = 0x25;
            else if (apEvent->strUserEvent == UserEvents::QStrafeRight())
                uiCode = 0x27;
        }

        if (!(BSTSingletonSDMBase_pinstanceS_ControlMap->ucTextEntryCount > 0) && apEvent->strUserEvent == UserEvents::QActivate()) {
            Scaleform::GFx::Event* pKey = GetGFxKeyboardEvent(0xD, apEvent);
            if (pKey)
                BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), pKey);
        }

        pEvent = GetGFxKeyboardEvent(uiCode, apEvent);
    }
    if (pEvent)
        BSUIScaleformData::SendUIScaleformEvent(InterfaceStrings::QTopMenu(), pEvent);
    const_cast<ButtonEvent*>(apEvent)->uiHandled = 1;
}
}   // namespace ns_GFxConvertHandler_HandleEvent_ButtonEvent

// @f4 0x1412ab100  game/interface/MenuControls.cpp:567
namespace ns_MenuOpenHandler_HandleEvent {
// src: PC_PDB_2019 0x1412ab100 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, enumerator and parameter names, layouts, virtual
// slots; the memory context guard, the user event helpers with their local strings, the singletons and their members)

// src: PDB 1.10.155 (enumeration, the enumerator used here)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// src: PDB 1.10.155 (member, constructor and its parameters, destructor): files the thread's allocations under one
// context while it lives (the thread's context is the shared Setting.h's placeholder)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (member)
struct BSStringPool
{
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructor from a C string, the destructor, the comparison)
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

// src: f4decomp symbol map (QPause 0x1412ac430, QConsole 0x1412ac1d0, QVATS, QConsoleToggles, QCameraPath); the names
// of the user events, each a function-local static of its function
namespace UserEvents
{
    const BSFixedString& QPause();
    const BSFixedString& QConsole();
    const BSFixedString& QVATS();
    const BSFixedString& QConsoleToggles();
    const BSFixedString& QCameraPath();

    // src: PDB 1.10.155 (enumeration, the enumerators used here)
    enum USER_EVENT_FLAG
    {
        UEF_MENU = 8,
        UEF_FIGHTING = 0x40,
        UEF_VATS = 0x800
    };
}

// src: PDB 1.10.155 (namespace, enumeration, the enumerator used here)
namespace OtherInputEvents
{
    enum OTHER_EVENT_FLAG
    {
        OEF_VATS = 0x10
    };
}

extern unsigned int UserEvents_QPause_local_static_guard;    // QPause's guard bit
extern BSFixedString UserEvents_QPause_PauseStr;   // QPause's PauseStr (src: PDB 1.10.155)
void atexit_UserEvents_QPause_PauseStr();                 // PauseStr's destructor, run at exit
extern unsigned int UserEvents_QConsole_local_static_guard;    // QConsole's guard bit
extern BSFixedString UserEvents_QConsole_ConsoleStr;   // QConsole's ConsoleStr (src: PDB 1.10.155)
void atexit_UserEvents_QConsole_ConsoleStr();                 // ConsoleStr's destructor, run at exit

// The function-local static of UserEvents::QPause, which the game inlines here, written out as the compiler generates it
// (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& UserEvents::QPause()
{
    if ((UserEvents_QPause_local_static_guard & 1) == 0)
    {
        UserEvents_QPause_local_static_guard |= 1;
        new (&UserEvents_QPause_PauseStr) BSFixedString("Pause");
        atexit(atexit_UserEvents_QPause_PauseStr);
    }
    return UserEvents_QPause_PauseStr;
}

// The function-local static of UserEvents::QConsole, which the game inlines here, written out as the compiler generates
// it (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& UserEvents::QConsole()
{
    if ((UserEvents_QConsole_local_static_guard & 1) == 0)
    {
        UserEvents_QConsole_local_static_guard |= 1;
        new (&UserEvents_QConsole_ConsoleStr) BSFixedString("Console");
        atexit(atexit_UserEvents_QConsole_ConsoleStr);
    }
    return UserEvents_QConsole_ConsoleStr;
}

// src: PDB 1.10.155 (members, enumeration and the enumerator used here, virtual slots 1 and 2)
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint8_t unknown008[0x1c];
    mutable HANDLED_RESULT eHandled;
};

// src: PDB 1.10.155 (members, QReleased)
class ButtonEvent : public InputEvent
{
public:
    bool QReleased(float heldSeconds) const { return fValue == 0.0f && fHeldDownSecs >= heldSeconds; }

    uint8_t unknown028[0x10];
    float fValue;
    float fHeldDownSecs;
};

// src: PDB 1.10.155 (UserEventEnabled, OtherEventEnabled and its parameter, BSTSingletonSDM's QInstance)
class BSInputEnableManager
{
public:
    static BSInputEnableManager& QInstance();

    bool UserEventEnabled(unsigned int) const;
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const;
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;   // the input enable manager's singleton

inline BSInputEnableManager& BSInputEnableManager::QInstance()
{
    return *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
}

// src: PDB 1.10.155 (member at 0x40, its enumeration and the enumerator used here, BSTSingletonSDM's QInstance)
class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE = 0
    };

    static VATS& QInstance();

    uint8_t unknown000[0x40];
    VATS_MODE_ENUM eMode;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;   // the VATS singleton

inline VATS& VATS::QInstance()
{
    return *BSTSingletonSDMBase_pinstanceS_VATS;
}

// src: PDB 1.10.155 (member, BSTAtomicValue)
template <class T>
class BSTAtomicValue
{
public:
    T Value;
};

// src: PDB 1.10.155 (members at 0x1e0 / 0x1e8, QMenuMode, QPauseMenuDisabled, BSTSingletonSDM's QInstance)
class UI
{
public:
    static UI& QInstance();

    bool QMenuMode() const { return uiMenuMode > 0; }
    bool QPauseMenuDisabled() const { return _PauseMenuDisableCt.Value > 0; }

    uint8_t unknown000[0x1e0];
    unsigned int uiMenuMode;
    uint8_t unknown1e4[0x4];
    BSTAtomicValue<unsigned int> _PauseMenuDisableCt;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;   // the UI singleton

inline UI& UI::QInstance()
{
    return *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}

// src: PDB 1.10.155 (member at 0x1c6, BSTSingletonSDM's QInstance)
class PipboyManager
{
public:
    static PipboyManager& QInstance();

    uint8_t unknown000[0x1c6];
    bool bPipboyOpening;
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;   // the Pip-Boy manager's singleton

inline PipboyManager& PipboyManager::QInstance()
{
    return *BSTSingletonSDMBase_pinstanceS_PipboyManager;
}

// src: PDB 1.10.155 (QInstance, slots 1 to 5)
class BSGameStreamUtility
{
public:
    static BSGameStreamUtility& QInstance();

    virtual ~BSGameStreamUtility();
    virtual bool IsChunkInstalled(unsigned int);
    virtual void doInitialize(bool, bool, unsigned int, unsigned int, unsigned int, bool, bool);
    virtual void doDestroy();
    virtual float doGetInstallProgress();
    virtual bool doGetAllGameDataAvailable();
};


// src: PDB 1.10.155 (member, operator->)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (enumeration, the enumerators used here)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2
};

// src: PDB 1.10.155 (member bit fields, GetLifeState)
class ActorState
{
public:
    virtual ~ActorState();

    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
};

// src: PDB 1.10.155 (enumeration, the enumerator used here)
enum DifficultyLevel
{
    DIFFICULTY_TRUE_SURVIVAL = 6
};

// src: PDB 1.10.155 (member at 0x100); a private stand-in until include/ has the reference types
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint8_t unknown008[0xf8];
    BSTSmartPointer<ExtraDataList> spExtraList;
    uint8_t unknown108[0x20];
};

// src: PDB 1.10.155 (bases: the ActorState base at 0x128)
class Actor : public TESObjectREFR, public ActorState
{
};

// src: PDB 1.10.155 (base, GetDifficultyLevel)
class PlayerCharacter : public Actor
{
public:
    DifficultyLevel GetDifficultyLevel() const;
};


extern NiPointer<PlayerCharacter> pPlayer_2;   // pPlayer (src: PDB 1.10.155)

// src: PDB 1.10.155 (class and function names)
class VATSMenu
{
public:
    static void HandleMenuButton(const ButtonEvent&);
};

// src: PDB 1.10.155 (class and function names)
class Console
{
public:
    static void ToggleOpenConsole();
    static void ToggleOpenConsoleToggles();
};

// src: PDB 1.10.155 (class and function names)
class PauseMenu
{
public:
    static void TogglePauseMenu();
};

// src: PDB 1.10.155 (class and function names)
class BGSSaveLoadManager
{
public:
    void BufferSceneScreenShot();
};

extern BGSSaveLoadManager* pSaveLoadManager;   // pSaveLoadManager (src: PDB 1.10.155)

// src: PDB 1.10.155 (namespace and function names)
namespace SettingHandlerMap
{
    void SettingUpdated(const Setting&);
}

// src: f4decomp symbol map (the two settings)
extern SettingT<INISettingCollection> bCameraPathStart;
extern SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival;

extern bool MainMenu_bNewGameSelected;   // MainMenu::bNewGameSelected (src: PDB 1.10.155)
extern bool MenuOpenHandler_bMenuOpenedThisFrame;   // MenuOpenHandler::bMenuOpenedThisFrame (src: PDB 1.10.155)


// src: PDB 1.10.155 (struct, base, HandleEvent)
struct MenuOpenHandler : public BSInputEventUser
{
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// Opens the menus the buttons ask for: VATS while the player is alive and out of menus, then on release the console
// and its toggles (in survival only when the setting allows), the camera path, and the pause menu.
void MenuOpenHandler::HandleEvent(const ButtonEvent* apEvent)
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
    const bool pauseOrConsole =
        apEvent->QUserEvent() == UserEvents::QPause() || apEvent->QUserEvent() == UserEvents::QConsole();
    const bool menusAllowed = BSInputEnableManager::QInstance().UserEventEnabled(UserEvents::UEF_MENU) &&
        VATS::QInstance().eMode == VATS::VATS_MODE_NONE;
    const bool playerDying = pPlayer_2 &&
        (pPlayer_2->GetLifeState() == ACTOR_LIFE_STATE_DYING || pPlayer_2->GetLifeState() == ACTOR_LIFE_STATE_DEAD);
    const int powerArmorState = pPlayer_2 ? pPlayer_2->spExtraList->GetPowerArmorState() : 0;

    if (!UI::QInstance().QMenuMode() && !playerDying && apEvent->QUserEvent() == UserEvents::QVATS() &&
        BSInputEnableManager::QInstance().UserEventEnabled(UserEvents::UEF_VATS | UserEvents::UEF_FIGHTING) &&
        BSInputEnableManager::QInstance().OtherEventEnabled(OtherInputEvents::OEF_VATS) &&
        (powerArmorState == 0 || powerArmorState == 2 || powerArmorState == 7))
    {
        VATSMenu::HandleMenuButton(*apEvent);
        MenuOpenHandler_bMenuOpenedThisFrame = true;
    }
    else if (apEvent->QReleased(0.0f) && !MenuOpenHandler_bMenuOpenedThisFrame && (menusAllowed || pauseOrConsole))
    {
        if (pPlayer_2->GetDifficultyLevel() != DIFFICULTY_TRUE_SURVIVAL || bEnableConsoleMenuDuringSurvival.uValue.b)
        {
            if (apEvent->QReleased(0.0f) && apEvent->QUserEvent() == UserEvents::QConsole() &&
                BSGameStreamUtility::QInstance().doGetAllGameDataAvailable())
            {
                Console::ToggleOpenConsole();
                MenuOpenHandler_bMenuOpenedThisFrame = true;
            }
            if (apEvent->QReleased(0.0f) && apEvent->QUserEvent() == UserEvents::QConsoleToggles() &&
                BSGameStreamUtility::QInstance().doGetAllGameDataAvailable())
            {
                Console::ToggleOpenConsoleToggles();
                MenuOpenHandler_bMenuOpenedThisFrame = true;
            }
        }
        if (!UI::QInstance().QMenuMode() && !playerDying && apEvent->QUserEvent() == UserEvents::QCameraPath())
        {
            bCameraPathStart.uValue.b = true;
            SettingHandlerMap::SettingUpdated(bCameraPathStart);
        }
        else if (apEvent->QUserEvent() == UserEvents::QPause() && !UI::QInstance().QPauseMenuDisabled() &&
            !PipboyManager::QInstance().bPipboyOpening && !MainMenu_bNewGameSelected)
        {
            pSaveLoadManager->BufferSceneScreenShot();
            PauseMenu::TogglePauseMenu();
            MenuOpenHandler_bMenuOpenedThisFrame = true;
        }
    }
    apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
}
}   // namespace ns_MenuOpenHandler_HandleEvent

// @f4 0x1412ab7f0  game/interface/MenuControls.cpp:645
namespace ns_ScreenshotHandler_HandleEvent {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

// The base of every input event.
class IDEvent
{
public:
    virtual void Slot0();
    virtual void HasIDCode();
    virtual const BSFixedString* GetUserEvent() const;

    unsigned int device;            // 0x08
    unsigned int _DeviceID;             // 0x0C
    void* unk10;                    // 0x10
    InputEvent* pNext;                    // 0x18
    unsigned int uiTimeCode;             // 0x20
    unsigned int eHandled;             // 0x24
    void* strUserEvent_pData;                    // 0x28
    unsigned int id;                // 0x30
    unsigned int unk34;             // 0x34
};

// One button of a device: its value and how long it has been held.
class ButtonEvent : public IDEvent
{
public:
    float fValue;                   // 0x38
    float fHeldDownSecs;            // 0x3C
};


// src: PC_PDB_2019 0x1412ab7f0
class ScreenshotHandler : public BSInputEventUser
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool bScreenshotQueued;         // 0x10
    bool bMultiScreenshotQueued;    // 0x11
};

// The thread's memory context.
extern __declspec(thread) unsigned int etMemContextS;
extern unsigned int UserEvents_QScreenshot_local_static_guard;      // guard of ScreenshotStr
extern BSFixedString UserEvents_QScreenshot_ScreenshotStr;     // ScreenshotStr
extern void atexit_UserEvents_QScreenshot_ScreenshotStr();            // destructor of ScreenshotStr

// Files what is allocated inside a scope under the given memory context, and restores the old one at its end.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int a_context)
        : m_oldContext(etMemContextS)
    {
        etMemContextS = a_context;
    }

    ~ScopedMemoryContext()
    {
        etMemContextS = m_oldContext;
    }

private:
    unsigned int m_oldContext;
};

// src: PC_PDB_2019 0x1412ab7f0
void ScreenshotHandler::HandleEvent(const ButtonEvent* apEvent)
{
    ScopedMemoryContext memoryContext(0x42);

    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        // Q14: initialisation of the local static ScreenshotStr, written out.
        unsigned int flags = UserEvents_QScreenshot_local_static_guard;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            UserEvents_QScreenshot_local_static_guard = flags;
            new (&UserEvents_QScreenshot_ScreenshotStr) BSFixedString("Screenshot");
            atexit(atexit_UserEvents_QScreenshot_ScreenshotStr);
        }

        bScreenshotQueued = apEvent->GetUserEvent()->pData == UserEvents_QScreenshot_ScreenshotStr.pData;
    }
    const_cast<ButtonEvent*>(apEvent)->eHandled = 2;
}
}   // namespace ns_ScreenshotHandler_HandleEvent
