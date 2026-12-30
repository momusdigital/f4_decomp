// Functions of game/interface/MenuControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/BSInputEventUser.h"
#include "fields/ButtonEvent.h"
#include "types/IDEvent.h"
#include "types/ButtonEvent.h"
#include "types/BSInputEnableManager.h"
#include "types/BGSKeyword.h"
#include "types/BSInputEnableLayer.h"
#include "enums/bnet_EventLogType.h"
#include "shared/BGSSaveLoadManager.h"

// @f4 0x1412aa4c0  game/interface/MenuControls.cpp:191
namespace ns_GFxConvertHandler_GetGFxKeyboardEvent {
// Scaleform input identifiers used by the interface layer.
// src: PDB 1.10.155
namespace Scaleform
{
namespace Key
{
enum Code
{
    KeyCount = 0xe5
};
}

namespace GFx
{
class Event
{
public:
    enum EventType
    {
        None = 0,
        MouseDown = 1,
        MouseUp = 2,
        MouseMove = 3,
        MouseWheel = 4,
        KeyDown = 5,
        KeyUp = 6
    };

    EventType Type;   // 0x00
    int Modifiers;    // 0x04
};

class KeyEvent : public Event
{
};
}
}

// Input device kind handed to the device manager lookup.
// src: PC_PDB_2019 0x1412aa4c0
enum INPUT_DEVICE
{
    ID_KEYBOARD = 0
};



class BSInputDeviceManager
{
public:
    bool GetKeyCodeFromID(INPUT_DEVICE aDevice, int aID, unsigned int& aKeyCode) const;
};

class BSGFxEventBuffer
{
public:
    Scaleform::GFx::KeyEvent* GetKeyEvent(Scaleform::GFx::Event::EventType aType, Scaleform::Key::Code aCode,
                                         unsigned char aArg4, unsigned long aArg5, unsigned char aArg6);
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
extern float GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime;
extern float fKeyboardRepeatDelay_G_uValue_str;
extern float fKeyboardRepeatRate_G_uValue_str;

class GFxConvertHandler
{
public:
    // src: PC_PDB_2019 0x1412aa4c0
    Scaleform::GFx::Event* GetGFxKeyboardEvent(unsigned int aKeyCode, const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x1412aa4c0
Scaleform::GFx::Event* GFxConvertHandler::GetGFxKeyboardEvent(unsigned int aKeyCode, const ButtonEvent* apEvent)
{
    if (aKeyCode == 0)
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->GetKeyCodeFromID(ID_KEYBOARD, apEvent->iIDCode, aKeyCode);
    if (aKeyCode == 0 || aKeyCode > Scaleform::Key::KeyCount)
        return nullptr;

    if (apEvent->fValue != 0.0f)
    {
        if (apEvent->fHeldDownSecs == 0.0f)
        {
            return BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetKeyEvent(Scaleform::GFx::Event::KeyDown, (Scaleform::Key::Code)aKeyCode, 0, 0,
                                              0);
        }
    }
    if (apEvent->fValue == 0.0f)
    {
        if (apEvent->fHeldDownSecs >= 0.0f)
        {
            Scaleform::GFx::KeyEvent* pEvent =
                BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetKeyEvent(Scaleform::GFx::Event::KeyUp, (Scaleform::Key::Code)aKeyCode, 0, 0, 0);
            GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime = 0.0f;
            return pEvent;
        }
    }

    float fNextTime = GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime == 0.0f ? fKeyboardRepeatDelay_G_uValue_str : fKeyboardRepeatRate_G_uValue_str + GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime;
    if (fNextTime > apEvent->fHeldDownSecs)
        return nullptr;

    Scaleform::GFx::KeyEvent* pEvent =
        BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetKeyEvent(Scaleform::GFx::Event::KeyDown, (Scaleform::Key::Code)aKeyCode, 0, 0, 0);
    GFxConvertHandler_GetGFxKeyboardEvent_flastRepeatTime = apEvent->fHeldDownSecs;
    return pEvent;
}
}   // namespace ns_GFxConvertHandler_GetGFxKeyboardEvent

// @f4 0x1412aa7d0  game/interface/MenuControls.cpp:391
namespace ns_CameraZoomHandler_HandleEvent {
struct BSFixedString
{
    const char* text;
};

struct ButtonEvent
{
    virtual ~ButtonEvent();
    virtual void HasIDCode();
    virtual const BSFixedString* QUserEvent() const;
    uint8_t pad18[0x30];
    float fValue;
    float fHeldDownSecs;
};

struct BSInputEnableLayer
{
    uint32_t value;
};

template<class T>
struct BSTSmartPointer
{
    T* ptr;
};

struct BSInputEventUser
{
    virtual ~BSInputEventUser();
    virtual void ShouldHandleEvent();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

struct CameraZoomHandler : BSInputEventUser
{
    uint8_t pad8[8];
    float fDisablePipboyOnZoomTimer;
    uint8_t pad14[4];
    BSTSmartPointer<BSInputEnableLayer> spInputLayer;
    virtual void HandleEvent(const ButtonEvent* apEvent) override;
};

extern uint32_t UserEvents_QZoomIn_local_static_guard;
extern BSFixedString UserEvents_QZoomIn_ZoomInStr;
extern uint8_t atexit_UserEvents_QZoomIn_ZoomInStr;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern const char str_ZoomIn[];
extern const char str_Camera_Zoom_Disable_Pipboy[];

extern "C" int atexit_atonexit(void (*func)());
extern "C" void BSFixedString_ctor_char(BSFixedString* string, const char* value);
extern "C" const BSFixedString& UserEvents_QZoomOut();
extern "C" void BSInputEnableManager_AllocateNewLayer(void* manager, BSTSmartPointer<BSInputEnableLayer>* layer, const char* name);
extern "C" void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t event, uint32_t a3, bool a4, uint32_t sender);

// src: PC_PDB_2019 0x1412aa7d0
void CameraZoomHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        uint32_t flags = UserEvents_QZoomIn_local_static_guard;
        if ((flags & 1) == 0)
        {
            UserEvents_QZoomIn_local_static_guard = flags | 1;
            BSFixedString_ctor_char(&UserEvents_QZoomIn_ZoomInStr, str_ZoomIn);
            atexit_atonexit((void (*)())&atexit_UserEvents_QZoomIn_ZoomInStr);
        }

        const BSFixedString* name = apEvent->QUserEvent();
        if (name->text != UserEvents_QZoomIn_ZoomInStr.text)
        {
            const BSFixedString& zoomOut = UserEvents_QZoomOut();
            name = apEvent->QUserEvent();
            if (name->text != zoomOut.text)
                return;
        }

        fDisablePipboyOnZoomTimer = 0.0f;
        BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &spInputLayer, str_Camera_Zoom_Disable_Pipboy);
        BSInputEnableLayer* layer = spInputLayer.ptr;
        if (layer != 0)
            BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, layer->value, 0x100, false, 2);
    }
}
}   // namespace ns_CameraZoomHandler_HandleEvent

// @f4 0x1412aa8c0  game/interface/MenuControls.cpp:353
namespace ns_ClickHandler_HandleEvent {

namespace Scaleform {
namespace GFx {
class Event {
public:
    enum EventType {
        None = 0,
        MouseMove = 1,
        MouseDown = 2,
        MouseUp = 3
    };
};

class MouseEvent : public Event {};
} // namespace GFx
} // namespace Scaleform

class BSGFxEventBuffer {
public:
    Scaleform::GFx::MouseEvent* GetMouseEvent(
        Scaleform::GFx::Event::EventType aeType,
        unsigned int auiButton,
        int aiX,
        int aiY,
        float afScrollDelta,
        unsigned int auiMouseIndex) throw();
};

namespace InterfaceStrings {
const BSFixedString& QTopMenu() throw();
}

class BSUIScaleformData {
public:
    static void SendUIScaleformEvent(const BSFixedString& arMenuName, Scaleform::GFx::Event* apEvent) throw();
};

struct MenuCursor {
    uint8_t pad[0x24];
    int32_t iCursorX;
    int32_t iCursorY;
};

extern "C" {
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
extern __declspec(thread) uint32_t etMemContextS;
}

struct ScopedContextGuard {
    uint32_t uiPrev;
    ScopedContextGuard(uint32_t auiContext) : uiPrev(etMemContextS) {
        etMemContextS = auiContext;
    }
    ~ScopedContextGuard() {
        etMemContextS = uiPrev;
    }
};

class InputEvent {
public:
    virtual ~InputEvent();
    uint8_t pad08[0x1C];
    mutable int32_t iHandled;
};

class IDEvent : public InputEvent {
public:
    uint8_t pad28[0x10];
};

class ButtonEvent : public IDEvent {
public:
    float fValue;
    float fHeldDownSecs;

    bool QJustPressed() const {
        return fValue != 0.0f && fHeldDownSecs == 0.0f;
    }

    bool QJustReleased() const {
        return fValue == 0.0f && fHeldDownSecs >= 0.0f;
    }
};


struct ClickHandler : public BSInputEventUser {
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x1412aa8c0
void ClickHandler::HandleEvent(const ButtonEvent* apEvent) {
    ScopedContextGuard guard(0x42);
    if (apEvent->QJustPressed() || apEvent->QJustReleased()) {
        int iCursorY = BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorY;
        int iCursorX = BSTSingletonSDMBase_pinstanceS_MenuCursor->iCursorX;
        Scaleform::GFx::Event::EventType type = apEvent->QJustPressed()
            ? Scaleform::GFx::Event::MouseDown
            : Scaleform::GFx::Event::MouseUp;
        BSUIScaleformData::SendUIScaleformEvent(
            InterfaceStrings::QTopMenu(),
            BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->GetMouseEvent(type, 0, iCursorX, iCursorY, 0.0f, 0));
        apEvent->iHandled = 1;
    }
}
}   // namespace ns_ClickHandler_HandleEvent

// @f4 0x1412ab480  game/interface/MenuControls.cpp:433
namespace ns_PipboyHandler_HandleEvent {
class InputEvent {
public:
  virtual ~InputEvent();
  virtual bool HasIDCode() const;
  virtual const BSFixedString &QUserEvent() const;
  unsigned device;
  int deviceID;
  int eventType;
  InputEvent *next;
  unsigned timeCode;
  enum HANDLED_RESULT { kUnhandled, kContinue, kStop };
  mutable HANDLED_RESULT handled;
};
class IDEvent : public InputEvent {
public:
  BSFixedString strUserEvent;
  unsigned idCode;
  bool disabled;
};
class ButtonEvent : public IDEvent {
public:
  float value;
  float heldDownSecs;
  bool Released() const { return value == 0.0f && heldDownSecs >= 0.0f; }
  bool JustPressed() const { return value != 0.0f && heldDownSecs == 0.0f; }
  bool Held(float threshold) const {
    return value != 0.0f && heldDownSecs >= threshold;
  }
};
class PipboyHandler : public BSInputEventUser {
public:
  virtual void HandleEvent(const ButtonEvent *apEvent);
  bool IsValidPipboyOpenEvent(const BSFixedString &);

protected:
  bool GetPipboyBlocked() const;
  bool bButtonHoldDebounce;
  bool bPressRegistered;
};
class UI {
public:
  bool GetMenuOpen(const BSFixedString &);
};
namespace InterfaceStrings {
const BSFixedString &QTerminalMenu();
const BSFixedString &QPipboyMenu();
} // namespace InterfaceStrings
namespace UserEvents {
const BSFixedString &QPipboy();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool);
}
class TESObjectREFR {
public:
  bool WornHasKeyword(BGSKeyword *) const;
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char actorState[0x300];
  AIProcess *pCurrentProcess;
  void SetCommandState(bool, bool);
};
class PlayerCharacter : public Actor {
public:
  bool GetUnderAIControl();
  Actor *GetActorDoingPlayerCommand();
};
class TESPackage;
class TESTopic;
enum COMMAND_TYPE {};
enum DIALOGUE_TYPE {};
enum DIALOGUE_SUBTYPE {};
class AIProcess {
public:
  COMMAND_TYPE QCommandType();
  TESPackage *GetCommandPackage() const;
  void QueueDialogueToSay(Actor *, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESTopic *,
                          TESObjectREFR *);
};
namespace PowerArmor {
bool QActorInPowerArmor(const Actor &);
}
extern BGSKeyword *PowerArmor_GetPipboyLightOverrideKeyword();
class TaskQueueInterface {
public:
  void QueueTogglePipboyLight();
};
class BGSSaveLoadManager {
public:
  void BufferSceneScreenShot();
};
class PipboyMenu {
public:
  static void UpdateStoredPipboyPage(const BSFixedString &);
};
class PipboyManager {
public:
  void PlayPipboyOpenAnim(const BSFixedString &);
};
extern PlayerCharacter *pPlayer_2;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern const char *sPipboyUnavailable_uValue_str;
extern float fPipboyLightDelay_uValue_str;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern BGSSaveLoadManager *pSaveLoadManager;
extern PipboyManager *BSTSingletonSDMBase_pinstanceS_PipboyManager;

// src: PC_PDB_2019 0x1412ab480
void PipboyHandler::HandleEvent(const ButtonEvent *apEvent) {
  bool openingDisabled = false;
  if (apEvent->Released() && apEvent->eventType == bnet::EventLogType::GameStart &&
      IsValidPipboyOpenEvent(apEvent->strUserEvent) &&
      !BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(0x100)) {
    UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!ui->GetMenuOpen(InterfaceStrings::QTerminalMenu())) {
      SendHUDMessage::ShowHUDMessage(sPipboyUnavailable_uValue_str, 0, true, true);
      openingDisabled = true;
    }
  }
  if (!pPlayer_2 || pPlayer_2->GetUnderAIControl())
    return;
  if (apEvent->JustPressed()) {
    bButtonHoldDebounce = false;
    bPressRegistered = true;
    apEvent->handled = InputEvent::kContinue;
  }
  if (bPressRegistered && !bButtonHoldDebounce) {
    const BSFixedString &pipboy = UserEvents::QPipboy();
    if (apEvent->QUserEvent().pData == pipboy.pData &&
        apEvent->Held(fPipboyLightDelay_uValue_str)) {
      if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->OtherEventEnabled(0x40)) {
        bool allowLight = true;
        if (PowerArmor::QActorInPowerArmor(*pPlayer_2)) {
          PlayerCharacter *player = pPlayer_2;
          allowLight = player->WornHasKeyword(PowerArmor_GetPipboyLightOverrideKeyword());
        }
        if (allowLight) {
          TaskQueueInterface_pInstance->QueueTogglePipboyLight();
          apEvent->handled = InputEvent::kStop;
        }
      }
      bButtonHoldDebounce = true;
    }
  }
  if (apEvent->Released()) {
    if (!bButtonHoldDebounce && bPressRegistered) {
      Actor *commanded = pPlayer_2->GetActorDoingPlayerCommand();
      if (commanded) {
        if (pPlayer_2->pCurrentProcess->QCommandType() != COMMAND_TYPE(9)) {
          commanded->SetCommandState(false, false);
          if (commanded->pCurrentProcess &&
              !commanded->pCurrentProcess->GetCommandPackage()) {
            pPlayer_2->pCurrentProcess->QueueDialogueToSay(
                pPlayer_2, DIALOGUE_TYPE(1), DIALOGUE_SUBTYPE(11), 0,
                commanded);
          }
        }
        apEvent->handled = InputEvent::kStop;
      } else if (!GetPipboyBlocked() && !openingDisabled) {
        pSaveLoadManager->BufferSceneScreenShot();
        PipboyMenu::UpdateStoredPipboyPage(apEvent->QUserEvent());
        PipboyManager *manager = BSTSingletonSDMBase_pinstanceS_PipboyManager;
        manager->PlayPipboyOpenAnim(InterfaceStrings::QPipboyMenu());
        apEvent->handled = InputEvent::kStop;
      }
    }
    bButtonHoldDebounce = false;
    bPressRegistered = false;
  }
}
}   // namespace ns_PipboyHandler_HandleEvent

// @f4 0x1412ab6f0  game/interface/MenuControls.cpp:669
// src: PC_PDB_2019 0x1412ab6f0 (declaration types; members are read and written at byte offsets)

extern uint64_t pSaveLoadManager;
extern uint64_t pPlayer_2;
bool BGSSaveLoadManager_IsSavingAllowed(uint8_t*);
bool BGSSaveLoadManager_IsLoadingAllowed(uint8_t*);
int32_t PlayerCharacter_GetDifficultyLevel(uint8_t*);
uint8_t* UserEvents_QQuickload();
uint8_t* UserEvents_QQuicksave();
uint8_t* BSGameStreamUtility_QInstance();
void BGSSaveLoadManager_QueueSaveLoadTask(uint8_t*, int32_t);

void QuickSaveLoadHandler_HandleEvent(uint8_t* self, uint8_t* apEvent)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* v2;
    uint8_t* instance;
    uint64_t t1;
    uint64_t r2;
    uint8_t* quicksave;
    uint64_t t4;
    uint64_t r5;
    uint64_t t6;
    bool savingAllowed;
    uint64_t t8;
    int32_t difficultyLevel;
    uint8_t* quickload;
    uint64_t t11;
    uint64_t r12;
    uint64_t t13;
    bool loadingAllowed;
    uint8_t* quickload2;
    uint64_t t16;
    uint64_t r17;
    uint64_t t18;
    bool loadingAllowed2;
    uint8_t* quickload3;
    uint64_t t21;
    uint64_t r22;
    uint64_t t23;
    bool loadingAllowed3;
    if ((0.0f == ((fields::ButtonEvent *)apEvent)->fValue)) {
        if (!(0.0f > ((fields::ButtonEvent *)apEvent)->fHeldDownSecs)) {
            instance = BSGameStreamUtility_QInstance();
            t1 = *(uint64_t*)(instance);
            r2 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x28))(instance);
            if (((uint8_t)r2 != (uint8_t)0x0)) {
                quicksave = UserEvents_QQuicksave();
                t4 = *(uint64_t*)(apEvent);
                r5 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x10))(apEvent);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)r5) == *(uint64_t*)(quicksave))) {
                    t6 = pSaveLoadManager;
                    savingAllowed = BGSSaveLoadManager_IsSavingAllowed((uint8_t*)t6);
                    if (((uint8_t)savingAllowed != (uint8_t)0x0)) {
                        t8 = pPlayer_2;
                        difficultyLevel = PlayerCharacter_GetDifficultyLevel((uint8_t*)t8);
                        if (((uint32_t)difficultyLevel != 6)) {
                            BGSSaveLoadManager_QueueSaveLoadTask((uint8_t*)pSaveLoadManager, ::BGSSaveLoadManager::QUEUED_QUICK_SAVE);
                            BGSSaveLoadManager_QueueSaveLoadTask((uint8_t*)pSaveLoadManager, ::BGSSaveLoadManager::QUEUED_REFRESH_SCREENSHOT);
                            v0 = quicksave;
                        } else {
                            quickload = UserEvents_QQuickload();
                            t11 = *(uint64_t*)(apEvent);
                            r12 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t11 + 0x10))(apEvent);
                            if ((*(uint64_t*)((uint8_t*)(uint8_t*)r12) == *(uint64_t*)(quickload))) {
                                t13 = pSaveLoadManager;
                                loadingAllowed = BGSSaveLoadManager_IsLoadingAllowed((uint8_t*)t13);
                                if (((uint8_t)loadingAllowed != (uint8_t)0x0)) {
                                    BGSSaveLoadManager_QueueSaveLoadTask((uint8_t*)pSaveLoadManager, ::BGSSaveLoadManager::QUEUED_QUICK_LOAD);
                                }
                            }
                            v0 = quickload;
                        }
                        v1 = v0;
                    } else {
                        quickload2 = UserEvents_QQuickload();
                        t16 = *(uint64_t*)(apEvent);
                        r17 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t16 + 0x10))(apEvent);
                        if ((*(uint64_t*)((uint8_t*)(uint8_t*)r17) == *(uint64_t*)(quickload2))) {
                            t18 = pSaveLoadManager;
                            loadingAllowed2 = BGSSaveLoadManager_IsLoadingAllowed((uint8_t*)t18);
                            if (((uint8_t)loadingAllowed2 != (uint8_t)0x0)) {
                                BGSSaveLoadManager_QueueSaveLoadTask((uint8_t*)pSaveLoadManager, ::BGSSaveLoadManager::QUEUED_QUICK_LOAD);
                            }
                        }
                        v1 = quickload2;
                    }
                    v2 = v1;
                } else {
                    quickload3 = UserEvents_QQuickload();
                    t21 = *(uint64_t*)(apEvent);
                    r22 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t21 + 0x10))(apEvent);
                    if ((*(uint64_t*)((uint8_t*)(uint8_t*)r22) == *(uint64_t*)(quickload3))) {
                        t23 = pSaveLoadManager;
                        loadingAllowed3 = BGSSaveLoadManager_IsLoadingAllowed((uint8_t*)t23);
                        if (((uint8_t)loadingAllowed3 != (uint8_t)0x0)) {
                            BGSSaveLoadManager_QueueSaveLoadTask((uint8_t*)pSaveLoadManager, ::BGSSaveLoadManager::QUEUED_QUICK_LOAD);
                        }
                    }
                    v2 = quickload3;
                }
                *(uint32_t *)&((fields::ButtonEvent *)apEvent)->eHandled = 2;
                return;
            } else {
                *(uint32_t *)&((fields::ButtonEvent *)apEvent)->eHandled = 2;
                return;
            }
        } else {
            *(uint32_t *)&((fields::ButtonEvent *)apEvent)->eHandled = 2;
            return;
        }
    } else {
        *(uint32_t *)&((fields::ButtonEvent *)apEvent)->eHandled = 2;
        return;
    }
}

// @f4 0x1412ace70  game/interface/MenuControls.cpp:372
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern float appTimer_fDelta;
extern float fPermitPipboyInvocationTimer_uValue_str;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
uint32_t BSInputEnableLayer_DecRef(void*);

struct CameraZoomHandler {
    uint8_t pad0[0x10];
    float fDisablePipboyOnZoomTimer;
    uint8_t pad14[0x4];
    BSInputEnableLayer* spInputLayer;
    void UpdateTimer();
};

void CameraZoomHandler::UpdateTimer()
{
    void* inputLayer = spInputLayer;
    if (spInputLayer != 0)
    {
        void* layer2 = spInputLayer;
        float timer = appTimer_fDelta + fDisablePipboyOnZoomTimer;
        fDisablePipboyOnZoomTimer = timer;
        if (!(timer < fPermitPipboyInvocationTimer_uValue_str))
        {
            fDisablePipboyOnZoomTimer = 0.0f;
            spInputLayer = 0;
            if (layer2 != 0)
            {
                if (BSInputEnableLayer_DecRef(layer2) == 0)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, layer2, 0);
                    return;
                }
            }
        }
    }
}
