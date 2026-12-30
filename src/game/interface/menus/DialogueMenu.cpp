// Functions of game/interface/menus/DialogueMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <cmath>
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/TESCamera.h"
#include "types/IUIMessageData.h"
#include "types/UI.h"
#include "types/PlayerControls.h"
#include "types/BSInputEnableLayer.h"
#include "types/BSInputEnableManager.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/TESAudio.h"

// @f4 0x14126b180  game/interface/menus/DialogueMenu.cpp:81
namespace ns_DialogueMenu_ctor {
class BSScaleformManager;
class HUDModeType;
class MenuCursor;
class UIMessage;
class IMenu;

extern void BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim(void *self, void *pSink);
extern void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(void *self);
extern bool BSScaleformManager_LoadMovie(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);
extern bool BSInputEnableManager_AllocateNewLayer(BSInputEnableManager *self, void *arpNewLayer,
                          char const *asDebugName);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);
extern class HUDModeType const &HUDMode_QDialogueMode();
extern void SendHUDMessage_SetHUDMode(class HUDModeType const &arHUDMode, bool aPush);
extern void MenuCursor_ForceCenterCursor(MenuCursor *self);
extern void TESAudio_ActivateCategoryDucking(int aeType);
extern char *BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void *, void *);

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  void *object;
  unsigned __int64 dataAux;
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, object, 0, name,
                         const_cast<Value *>(args), n, (Type & 0x8f) == 10);
  }
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
  Value menuObj;
  void *uiMovie;
  BSFixedString menuName;
  BSFixedString menuPath;
  unsigned menuFlags;
  unsigned inputState, platform;
  unsigned char depthPriority;
  int inputContext;
};
template <class T> struct OwnedPtr {
  T *ptr;
  OwnedPtr() : ptr(0) {}
};
class GameMenuBase : public IMenu {
protected:
  GameMenuBase();
  BSTArrayHeapAllocator shaderTargetsAllocator;
  BSTArrayBase shaderTargets;
  BSGFxShaderFXTarget *shaderTarget;
  char effects[80];
};

class ShowingDialogueSpeechChallengeAnim;
extern char *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char *BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T>> {
public:
  bool value, engaged;
  struct EventLock : BSSpinLock {
    EventLock() {
      owningThread = 0;
      lockCount = 0;
    }
  } DataLock;
  BSTValueEventSource();
};
template <>
__forceinline BSTValueEventSource<
    ShowingDialogueSpeechChallengeAnim>::BSTValueEventSource()
    : value(false), engaged(true) {
  if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim)
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
  BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim + 16, this);
  BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(this);
}

class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
public:
  char state[0x38];
  BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();
};
struct BSInputEnableLayerPtr {
  BSInputEnableLayer *ptr;
  BSInputEnableLayerPtr() : ptr(0) {}
};

extern BSScaleformManager *BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern bool bUseDialogueCursor_uValue_str;
extern MenuCursor *BSTSingletonSDMBase_pinstanceS_MenuCursor;

class DialogueMenu : public GameMenuBase {
public:
  DialogueMenu(const UIMessage &);
  virtual ~DialogueMenu();

protected:
  void UpdateInputContext();

public:
  void SetIsLookingAtPlayer(bool abLooking) {
    if (IsLookingAtPlayer != abLooking) {
      IsLookingAtPlayer = abLooking;
      menuObj.Invoke(abLooking ? "EnableMenu" : "DisableMenu");
      SendHUDMessage_SetHUDMode(HUDMode_QDialogueMode(), IsLookingAtPlayer);
      UpdateInputContext();
    }
  }
  OwnedPtr<BSGFxShaderFXTarget> DialogueButtonObjs[4];
  OwnedPtr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;
  BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent CurrentPerkVB;
  BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
  BSInputEnableLayerPtr spInputLayer;
  int CurrentContext;
  bool IsLookingAtPlayer;
  bool AreButtonsShown;
};

// src: PC_PDB_2019 0x14126b180
DialogueMenu::DialogueMenu(const UIMessage &)
    : CurrentContext(34), IsLookingAtPlayer(false), AreButtonsShown(false) {
  menuFlags |= 0x18800;
  BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, *this, &uiMovie, "DialogueMenu",
                "root1.Menu_mc", 1, 0.0f);
  BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &spInputLayer, "DialogueMenu Input Layer");
  SetIsLookingAtPlayer(true);
  if (bUseDialogueCursor_uValue_str)
    MenuCursor_ForceCenterCursor(BSTSingletonSDMBase_pinstanceS_MenuCursor);
  TESAudio_ActivateCategoryDucking(TESAudio::DIALOGUE_MENU);
}
}   // namespace ns_DialogueMenu_ctor

// @f4 0x14126b350  game/interface/menus/DialogueMenu.cpp:101
namespace ns_DialogueMenu_dtor {
class SWFToCodeFunctionHandler {
  unsigned refs;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
  char menuState[0x50];
};
class GameMenuBase : public IMenu {
  char gameMenuState[0x70];

protected:
  virtual ~GameMenuBase();
};

class BSFixedString {
  const char *data;

public:
  ~BSFixedString() throw();
};

template <class E> class BSTEventSource;
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
  virtual int ProcessEvent(const E &, BSTEventSource<E> *) = 0;
};
template <class E> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<E> *pSink) throw();
};
template <class E> class GlobalEvent {
public:
  char singletonState[16];
  BSTEventSource<E> source;
};

class HUDPerkVaultBoySwfDisplayEvent {
public:
  BSFixedString swfName;
  char eventData[0x10];
};
extern GlobalEvent<HUDPerkVaultBoySwfDisplayEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;

template <class E> class BSTValueEventSink : public BSTEventSink<E> {
  __declspec(align(8)) char value[sizeof(E)];
  bool present;
  char lock[0x10];

public:
  virtual int ProcessEvent(const E &, BSTEventSource<E> *);
  ~BSTValueEventSink() throw() {
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent)
      BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent->source.UnregisterSink(this);
    if (present) {
      reinterpret_cast<E *>(value)->~E();
      present = false;
    }
  }
};

extern void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_dtor(void *self) throw();
class ShowingDialogueSpeechChallengeAnim;
template <class T> class BSTValueEventSource {
  char state[0x18];

public:
  ~BSTValueEventSource() throw() { BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_dtor(this); }
};

class MemoryManager;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
class BSInputEnableLayer;
extern unsigned BSInputEnableLayer_DecRef(BSInputEnableLayer *self) throw();
class BSInputEnableLayer {
public:
  unsigned DecRef() throw() { return BSInputEnableLayer_DecRef(this); }
  static __forceinline void operator delete(void *ptr) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), ptr, false);
  }
};
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && !p->DecRef())
      delete p;
  }
  BSTSmartPointer &operator=(T *p) throw() {
    T *old = ptr;
    if (old != p) {
      ptr = p;
      if (old && !old->DecRef())
        delete old;
    }
    return *this;
  }
};

template <class T> struct OwnedPtr {
  T *ptr;
  ~OwnedPtr() throw() {
    if (ptr)
      delete ptr;
  }
};

class ControlMap;
class PlayerControls;
class HUDModeType;
extern ControlMap *BSTSingletonSDMBase_pinstanceS_ControlMap;
extern PlayerControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern bool ControlMap_PopInputContext(ControlMap *self, int aeContext) throw();
extern HUDModeType const &HUDMode_QDialogueMode() throw();
extern void SendHUDMessage_PopHudMode(HUDModeType const &arHUDMode) throw();
extern void TESAudio_DisableCategoryDucking(int aeType) throw();
extern void PlayerControls_SetCameraAutoRotation(PlayerControls *self, float aDirectionX, float aDirectionY) throw();

class DialogueMenu : public GameMenuBase {
public:
  virtual ~DialogueMenu();

  OwnedPtr<BSGFxShaderFXTarget> DialogueButtonObjs[4];
  OwnedPtr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;
  BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;
  BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
  BSTSmartPointer<BSInputEnableLayer> spInputLayer;
  int CurrentContext;
  bool IsLookingAtPlayer;
  bool AreButtonsShown;
};

// src: PC_PDB_2019 0x14126b350
DialogueMenu::~DialogueMenu() {
  if (BSTSingletonSDMBase_pinstanceS_ControlMap && CurrentContext != 34)
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, CurrentContext);
  SendHUDMessage_PopHudMode(HUDMode_QDialogueMode());
  spInputLayer = 0;
  TESAudio_DisableCategoryDucking(TESAudio::DIALOGUE_MENU);
  if (BSTSingletonSDMBase_pinstanceS_PlayerControls)
    PlayerControls_SetCameraAutoRotation(BSTSingletonSDMBase_pinstanceS_PlayerControls, 0.0f, 0.0f);
}
}   // namespace ns_DialogueMenu_dtor

// @f4 0x14126b510  game/interface/menus/DialogueMenu.cpp:123
namespace ns_DialogueMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        void ObjectRelease(Value* value, void* data);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };

    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        unsigned int UIValue;
        const char* pString;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// The names of the game's menus and UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QDialogueMenu();
    const BSFixedString& QDialogueLookingAtSpeaker();
    const BSFixedString& QDialogueSetButtonText();
    const BSFixedString& QDialogueShowButtons();
    const BSFixedString& QDialogueHideButtons();
}
// src: PC_PDB_2019 (bound name)
void** GetDialogueInDialogueCameraString();

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_UserEvent = 6,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
};


// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};


// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The data of a dialogue menu event.  src: reasoned (the fields the menu reads)
class DialogueMenuEventData : public IUIMessageData {
public:
    uint8_t buttonIndex;          // +18
    BSString buttonText;          // +20
    BSFixedString eventName;      // +30
    uint8_t difficulty;           // +38
    bool value;                   // +39
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the menu's movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};


// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The dialogue menu.  src: PC_PDB_2019 (class name and layout)
class DialogueMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    // src: PC_PDB_2019 (bound names)
    void SetIsLookingAtSpeaker(bool looking);
protected:
    void SetClipColorByDifficulty(BSGFxShaderFXTarget& clip, unsigned char difficulty, bool value);
    void UpdateInputContext();
public:
    std::unique_ptr<BSGFxShaderFXTarget> DialogueButtonObjs[4];   // +E0
    uint8_t pad100[0x64];
    bool IsLookingAtPlayer;                                       // +164
    bool AreButtonsShown;                                         // +165
};

// Handles the dialogue menu's own events: the speaker look, a button's text and colour, the button help shown or
// hidden, and the dialogue camera; other messages go to the base menu.
// src: PC_PDB_2019 0x14126b510
UI_MESSAGE_RESULTS DialogueMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    if (arMessage.eType != kMessage_UserEvent) {
        result = IMenu::ProcessMessage(arMessage);
    } else if (arMessage.QData() && arMessage.Menu == InterfaceStrings::QDialogueMenu()) {
        MemoryContextScope context(0x42);
        DialogueMenuEventData* data = static_cast<DialogueMenuEventData*>(arMessage.QData());
        if (data->eventName == InterfaceStrings::QDialogueLookingAtSpeaker()) {
            SetIsLookingAtSpeaker(data->value);
        } else if (data->eventName == InterfaceStrings::QDialogueSetButtonText()) {
            SetClipColorByDifficulty(*DialogueButtonObjs[data->buttonIndex], data->difficulty, data->value);
            Scaleform::GFx::Value params[2] = { static_cast<unsigned int>(data->buttonIndex), data->buttonText.c_str() };
            menuObj.Invoke("SetButtonText", 0, params, 2);
        } else if (data->eventName == InterfaceStrings::QDialogueShowButtons()) {
            menuObj.Invoke("ShowButtonHelp");
            AreButtonsShown = true;
            UpdateInputContext();
        } else if (data->eventName == InterfaceStrings::QDialogueHideButtons()) {
            menuObj.Invoke("HideButtonHelp");
            AreButtonsShown = false;
            UpdateInputContext();
        } else if (data->eventName.data == *GetDialogueInDialogueCameraString()) {
            UpdateInputContext();
        }
    }
    return result;
}
}   // namespace ns_DialogueMenu_ProcessMessage

// @f4 0x14126b8c0  game/interface/menus/DialogueMenu.cpp:412
namespace ns_DialogueMenu_HandleEvent_CursorMoveEvent {

class TESCameraState {
public:
    virtual ~TESCameraState();
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            delete this;
    }

private:
    TESCamera* camera;
    volatile long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    explicit BSTSmartPointer(T* object) : ptr(object) {
        if (object)
            object->IncRef();
    }
    T* get() const { return ptr; }
    ~BSTSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }

private:
    T* ptr;
};

class PlayerCamera {
public:
    unsigned char cameraData[0x28];
    BSTSmartPointer<TESCameraState> currentState;
};


namespace InterfaceStrings {
const BSFixedString& QCursorMenu();
}


extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern unsigned int BSGraphics_gState_uiScreenWidth;
extern unsigned int BSGraphics_gState_uiScreenHeight;
extern SettingT<INISettingCollection> bUseDialogueCursor;
extern SettingT<INISettingCollection> fDialogueScreenDivider;
extern SettingT<INISettingCollection> fDialogueScreenBottomDivider;
extern SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed;

class CursorMoveEvent {
public:
    enum HandledState { kUnhandled, kHandled };

    unsigned char inputEventData[0x24];
    mutable HandledState handled;
    unsigned char idEventData[0x10];
    int x;
    int y;
};

class BSWFToCodeFunctionHandler {
public:
    virtual ~BSWFToCodeFunctionHandler();

private:
    unsigned char handlerData[8];
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void HandleEvent(const CursorMoveEvent* event);
};

class IMenu : public BSWFToCodeFunctionHandler, public BSInputEventUser {
private:
    unsigned char menuData[0x148];
};

class DialogueMenu : public IMenu {
public:
    virtual void HandleEvent(const CursorMoveEvent* event);

private:
    unsigned int activeInputContext;
    bool isLookingAtSpeaker;
    bool useCursor;
};

// src: PC_PDB_2019 0x14126b8c0
void DialogueMenu::HandleEvent(const CursorMoveEvent* apEvent) {
    const BSTSmartPointer<TESCameraState> cameraState(BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState.get());
    bool cursorMenuOpen = false;
    if (useCursor && bUseDialogueCursor.uValue.b) {
        UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        cursorMenuOpen = ui->GetMenuOpen(InterfaceStrings::QCursorMenu());
    }
    if (cursorMenuOpen) {
        const unsigned int width = BSGraphics_gState_uiScreenWidth;
        const float divider = fDialogueScreenDivider.uValue.f;
        const int side = static_cast<int>(width * divider);
        const int x = apEvent->x;
        float horizontal;
        if (x <= side)
            horizontal = static_cast<float>(side - x) / static_cast<float>(side) * -1.0f;
        else if (x >= static_cast<int>(width) - side)
            horizontal = static_cast<float>(x - static_cast<int>(width) + side) / static_cast<float>(side);
        else
            horizontal = 0.0f;
        const float yaw = fDialogueMaxCursorLookSpeed.uValue.f * horizontal;

        const unsigned int height = BSGraphics_gState_uiScreenHeight;
        const int top = static_cast<int>(height * divider);
        const int bottom = static_cast<int>(height * fDialogueScreenBottomDivider.uValue.f);
        const int y = apEvent->y;
        float vertical = 0.0f;
        if (y <= top)
            vertical = static_cast<float>(top - y) / static_cast<float>(top);
        else if (y >= static_cast<int>(height) - bottom)
            vertical =
                static_cast<float>(y - static_cast<int>(height) + bottom) / static_cast<float>(bottom) * -1.0f;
        const float pitch = fDialogueMaxCursorLookSpeed.uValue.f * vertical;
        BSTSingletonSDMBase_pinstanceS_PlayerControls->SetCameraAutoRotation(yaw, pitch);
    } else {
        BSTSingletonSDMBase_pinstanceS_PlayerControls->SetCameraAutoRotation(0.0f, 0.0f);
    }
    apEvent->handled = CursorMoveEvent::kHandled;
}
}   // namespace ns_DialogueMenu_HandleEvent_CursorMoveEvent

// @f4 0x14126bf80  game/interface/menus/DialogueMenu.cpp:253
namespace ns_DialogueMenu_AdvanceMovie {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};


// What the HUD's perk Vault Boy is asked to show.  src: PC_PDB_2019 (class name); layout src: reasoned (the copy the
// dialogue menu makes)
class HUDPerkVaultBoySwfDisplayEvent {
public:
    BSFixedString swfName;            // +00
    BSSoundHandle soundHandle;        // +08
    bool queueEvent;                  // +10
    bool replaceQueue;                // +11
    bool playSpeechChallengeAnim;     // +12
};

// A value that may be missing.  src: PC_PDB_2019 (class name BSTOptional); layout src: reasoned
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& other) : hasValue(false)
    {
        if (other.hasValue) {
            new (storage.buffer) T(*other);
            hasValue = true;
        }
    }
    ~BSTOptional()
    {
        if (hasValue) {
            (**this).~T();
        }
    }
    bool HasValue() const { return hasValue; }
    T& operator*() { return *reinterpret_cast<T*>(storage.buffer); }
    const T& operator*() const { return *reinterpret_cast<const T*>(storage.buffer); }

    union {
        char buffer[sizeof(T)];
        uint64_t align;
    } storage;
    bool hasValue;
};

// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTValueEventSink {
public:
    virtual ~BSTValueEventSink();
    // The latest value and whether it arrived since the last look.  src: reasoned
    struct ValueData {
        BSTOptional<T> value;         // +00
        bool changed;                 // +20
    };
    // Takes the latest value and clears its arrival.  src: reasoned
    ValueData TakeData()
    {
        BSAutoLock<BSSpinLock> locker(dataLock);
        ValueData result(data);
        data.changed = false;
        return result;
    }

    ValueData data;                   // +08
    BSSpinLock dataLock;              // +30
};

// Whether the dialogue menu shows the speech challenge animation.  src: PC_PDB_2019 (class name)
class ShowingDialogueSpeechChallengeAnim;

// Sends value events of one kind.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    bool SetValueIfDifferent(const bool& value);
    uint8_t pad00[0x18];
};


// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the menu's movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void Unknown20();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The dialogue menu.  src: PC_PDB_2019 (class name and layout)
class DialogueMenu : public GameMenuBase {
protected:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
public:
    std::unique_ptr<BSGFxShaderFXTarget> DialogueButtonObjs[4];                     // +E0
    std::unique_ptr<BSGFxShaderFXTarget> SpeechChallengeAnimObj;                    // +100
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> CurrentPerkVB;                // +108
    BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;  // +140
    BSInputEnableLayer* spInputLayer;                                                             // +158
    unsigned int CurrentContext;                                                    // +160
    bool IsLookingAtPlayer;                                                         // +164
    bool AreButtonsShown;                                                           // +165
};

// Advances the dialogue menu's movie, then takes the latest perk display event; when one has arrived that asks for
// the speech challenge animation, plays it with its sound and reports that it is showing.
// src: PC_PDB_2019 0x14126bf80
void DialogueMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ValueData vaultBoyAnim = CurrentPerkVB.TakeData();
    if (vaultBoyAnim.changed && vaultBoyAnim.value.HasValue()) {
        HUDPerkVaultBoySwfDisplayEvent vbDisplayData = *vaultBoyAnim.value;
        if (vbDisplayData.playSpeechChallengeAnim) {
            menuObj.Invoke("PlaySpeechChallengeAnim");
            UIUtils::PlayMenuSound("UISpeechChallengePass");
            bool showing = true;
            ShowingSpeechChallenge.SetValueIfDifferent(showing);
        }
    }
}
}   // namespace ns_DialogueMenu_AdvanceMovie

// @f4 0x14126c430  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ctor {
// The value this source holds: one byte (layout from this constructor).
class ShowingDialogueSpeechChallengeAnim
{
public:
	unsigned char m_value;
};



// An optional value: storage for one T and a flag saying whether it holds one.
template <class T>
class BSTOptional
{
public:
	BSTOptional(const T& a_value) : m_hasValue(false)
	{
		new (m_storage) T(a_value);
		m_hasValue = true;
	}

	char m_storage[sizeof(T)];
	bool m_hasValue;
};

class BSReadWriteLock
{
public:
	BSReadWriteLock() : writerThread(0), lockCount(0) {}

	volatile long writerThread;
	volatile long lockCount;
};

struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

struct HeapLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
};

extern ValueRequestEventSourceLayout* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
extern HeapLayout* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

ValueRequestEventSourceLayout* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void* a_storage, void* a_heap);
void BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim(void* a_sinks, void* a_sink);
void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(void* a_source);

inline ValueRequestEventSourceLayout* GetRequestSource()
{
	if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim)
		BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->m_unk10);
	return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
}

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	BSTValueEventSource(const T& a_value);
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	BSReadWriteLock m_lock;
};

template <>
BSTValueEventSource<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSource(const ShowingDialogueSpeechChallengeAnim& a_value) :
	m_value(a_value)
{
	BSTEventSource_RegisterSink_ShowingDialogueSpeechChallengeAnim(&GetRequestSource()->m_sinks, this);
	BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ctor

// @f4 0x14126c800  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ClearValue {
// Under the object's spin lock, clears the pending flag and runs the update helper.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct Owner {
    uint64_t unk00;
    uint8_t unk08;
    bool pending;
    uint16_t unk0A;
    BSSpinLock lock;
};

void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(Owner* self);

struct Locker {
    Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ClearValue(Owner* self)
{
    Locker locker(&self->lock);
    if (self->pending) {
        self->pending = false;
    }
    BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(self);
}
}   // namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ClearValue

// @f4 0x14126c860  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_DialogueMenu_g_pDialogueMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class DialogueMenu : public IMenu {
public:
    // DialogueMenu::DialogueMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    DialogueMenu* DialogueMenu_ctor(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pDialogueMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a DialogueMenu.  src: reasoned (the TMenuFactory shape; it constructs a DialogueMenu)
template <>
IMenu* TMenuFactory<DialogueMenu, &g_pDialogueMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x168);  // sizeof(DialogueMenu)
    if (memory) {
        return static_cast<DialogueMenu*>(memory)->DialogueMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_DialogueMenu_g_pDialogueMenuNameA_CreateMenu

// @f4 0x14126cbe0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct ValueEvent {
    uint8_t value;
    bool valid;

    ValueEvent() : valid(false) {}
    explicit ValueEvent(uint8_t a_value) : value(a_value), valid(true) {}
};

struct ValueSink {
    virtual ~ValueSink();
    virtual int ProcessEvent(const ValueEvent& event, void* source);
};

struct ValueSource {
    uint64_t unk00;
    uint8_t value;
    bool hasValue;
    BSSpinLock lock;
};

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

// Sends the source's current value (or an empty event when it has none) to one sink under the source's lock.
int BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ProcessEvent(ValueSource* self, ValueSink** arEvent)
{
    LockScope guard(&self->lock);
    ValueSink* target = *arEvent;
    if (self->hasValue) {
        target->ProcessEvent(ValueEvent(self->value), 0);
    } else {
        target->ProcessEvent(ValueEvent(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_ProcessEvent

// @f4 0x14126d030  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_SetValueIfDifferent_ShowingDialogueSpeechChallengeAnim {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_SetValueIfDifferent_ShowingDialogueSpeechChallengeAnim(LockedValue* object, const uint8_t* arValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *arValue);
    if (changed) {
        object->value = *arValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_ShowingDialogueSpeechChallengeAnim_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_SetValueIfDifferent_ShowingDialogueSpeechChallengeAnim

// @f4 0x142ac7ed0  game/interface/menus/DialogueMenu.cpp:42
namespace ns_init_bUseDialogueCursor {
// src: PC_PDB_2019 0x142ac7ed0: bUseDialogueCursor. One definition, two functions: its dynamic initializer 0x142ac7ed0 and its atexit
// destructor 0x142bf1210.
SettingT<INISettingCollection> bUseDialogueCursor("bUseDialogueCursor:Dialogue", true);
}   // namespace ns_init_bUseDialogueCursor

// @f4 0x142ac7fc0  game/interface/menus/DialogueMenu.cpp:40
namespace ns_init_fDialogueScreenBottomDivider {
// src: PC_PDB_2019 0x142ac7fc0: fDialogueScreenBottomDivider. One definition, two functions: its dynamic initializer 0x142ac7fc0 and its atexit
// destructor 0x142bf1290.
SettingT<INISettingCollection> fDialogueScreenBottomDivider("fDialogueScreenBottomDivider:Dialogue", 0.1f);
}   // namespace ns_init_fDialogueScreenBottomDivider

// @f4 0x142ac8140  game/interface/menus/DialogueMenu.cpp:52
namespace ns_init_iDialogueSC_Easy_GlowB {
// src: PC_PDB_2019 0x142ac8140: iDialogueSC_Easy_GlowB. One definition, two functions: its dynamic initializer 0x142ac8140 and its atexit
// destructor 0x142bf1310.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowB("iDialogueSC_Easy_GlowB:Interface", 45);
}   // namespace ns_init_iDialogueSC_Easy_GlowB

// @f4 0x142ac81a0  game/interface/menus/DialogueMenu.cpp:51
// src: PC_PDB_2019 0x142ac81a0: iDialogueSC_Easy_GlowG. One definition, two functions: its dynamic initializer 0x142ac81a0 and its atexit
// destructor 0x142bf1350.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowG("iDialogueSC_Easy_GlowG:Interface", 73);

// @f4 0x142ac8200  game/interface/menus/DialogueMenu.cpp:50
namespace ns_init_iDialogueSC_Easy_GlowR {
// src: PC_PDB_2019 0x142ac8200: iDialogueSC_Easy_GlowR. One definition, two functions: its dynamic initializer 0x142ac8200 and its atexit
// destructor 0x142bf1390.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowR("iDialogueSC_Easy_GlowR:Interface", 125);
}   // namespace ns_init_iDialogueSC_Easy_GlowR

// @f4 0x142ac8260  game/interface/menus/DialogueMenu.cpp:49
namespace ns_init_iDialogueSC_Easy_TintB {
// src: PC_PDB_2019 0x142ac8260: iDialogueSC_Easy_TintB. One definition, two functions: its dynamic initializer 0x142ac8260 and its atexit
// destructor 0x142bf13d0.
SettingT<INISettingCollection> iDialogueSC_Easy_TintB("iDialogueSC_Easy_TintB:Interface", 57);
}   // namespace ns_init_iDialogueSC_Easy_TintB

// @f4 0x142ac82c0  game/interface/menus/DialogueMenu.cpp:48
namespace ns_init_iDialogueSC_Easy_TintG {
// src: PC_PDB_2019 0x142ac82c0: iDialogueSC_Easy_TintG. One definition, two functions: its dynamic initializer 0x142ac82c0 and its atexit
// destructor 0x142bf1410.
SettingT<INISettingCollection> iDialogueSC_Easy_TintG("iDialogueSC_Easy_TintG:Interface", 255);
}   // namespace ns_init_iDialogueSC_Easy_TintG

// @f4 0x142ac8320  game/interface/menus/DialogueMenu.cpp:47
// src: PC_PDB_2019 0x142ac8320: iDialogueSC_Easy_TintR. One definition, two functions: its dynamic initializer 0x142ac8320 and its atexit
// destructor 0x142bf1450.
SettingT<INISettingCollection> iDialogueSC_Easy_TintR("iDialogueSC_Easy_TintR:Interface", 240);

// @f4 0x142ac8380  game/interface/menus/DialogueMenu.cpp:66
namespace ns_init_iDialogueSC_Hard_GlowB {
// src: PC_PDB_2019 0x142ac8380: iDialogueSC_Hard_GlowB. One definition, two functions: its dynamic initializer 0x142ac8380 and its atexit
// destructor 0x142bf1490.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowB("iDialogueSC_Hard_GlowB:Interface", 6);
}   // namespace ns_init_iDialogueSC_Hard_GlowB

// @f4 0x142ac83e0  game/interface/menus/DialogueMenu.cpp:65
namespace ns_init_iDialogueSC_Hard_GlowG {
// src: PC_PDB_2019 0x142ac83e0: iDialogueSC_Hard_GlowG. One definition, two functions: its dynamic initializer 0x142ac83e0 and its atexit
// destructor 0x142bf14d0.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowG("iDialogueSC_Hard_GlowG:Interface", 12);
}   // namespace ns_init_iDialogueSC_Hard_GlowG

// @f4 0x142ac8440  game/interface/menus/DialogueMenu.cpp:64
namespace ns_init_iDialogueSC_Hard_GlowR {
// src: PC_PDB_2019 0x142ac8440: iDialogueSC_Hard_GlowR. One definition, two functions: its dynamic initializer 0x142ac8440 and its atexit
// destructor 0x142bf1510.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowR("iDialogueSC_Hard_GlowR:Interface", 124);
}   // namespace ns_init_iDialogueSC_Hard_GlowR

// @f4 0x142ac84a0  game/interface/menus/DialogueMenu.cpp:63
// src: PC_PDB_2019 0x142ac84a0: iDialogueSC_Hard_TintB. One definition, two functions: its dynamic initializer 0x142ac84a0 and its atexit
// destructor 0x142bf1550.
SettingT<INISettingCollection> iDialogueSC_Hard_TintB("iDialogueSC_Hard_TintB:Interface", 55);

// @f4 0x142ac8500  game/interface/menus/DialogueMenu.cpp:62
namespace ns_init_iDialogueSC_Hard_TintG {
// src: PC_PDB_2019 0x142ac8500: iDialogueSC_Hard_TintG. One definition, two functions: its dynamic initializer 0x142ac8500 and its atexit
// destructor 0x142bf1590.
SettingT<INISettingCollection> iDialogueSC_Hard_TintG("iDialogueSC_Hard_TintG:Interface", 86);
}   // namespace ns_init_iDialogueSC_Hard_TintG

// @f4 0x142ac8560  game/interface/menus/DialogueMenu.cpp:61
namespace ns_init_iDialogueSC_Hard_TintR {
// src: PC_PDB_2019 0x142ac8560: iDialogueSC_Hard_TintR. One definition, two functions: its dynamic initializer 0x142ac8560 and its atexit
// destructor 0x142bf15d0.
SettingT<INISettingCollection> iDialogueSC_Hard_TintR("iDialogueSC_Hard_TintR:Interface", 238);
}   // namespace ns_init_iDialogueSC_Hard_TintR

// @f4 0x142ac85c0  game/interface/menus/DialogueMenu.cpp:59
namespace ns_init_iDialogueSC_Med_GlowB {
// src: PC_PDB_2019 0x142ac85c0: iDialogueSC_Med_GlowB. One definition, two functions: its dynamic initializer 0x142ac85c0 and its atexit
// destructor 0x142bf1610.
SettingT<INISettingCollection> iDialogueSC_Med_GlowB("iDialogueSC_Med_GlowB:Interface", 14);
}   // namespace ns_init_iDialogueSC_Med_GlowB

// @f4 0x142ac8620  game/interface/menus/DialogueMenu.cpp:58
// src: PC_PDB_2019 0x142ac8620: iDialogueSC_Med_GlowG. One definition, two functions: its dynamic initializer 0x142ac8620 and its atexit
// destructor 0x142bf1650.
SettingT<INISettingCollection> iDialogueSC_Med_GlowG("iDialogueSC_Med_GlowG:Interface", 58);

// @f4 0x142ac8680  game/interface/menus/DialogueMenu.cpp:57
namespace ns_init_iDialogueSC_Med_GlowR {
// src: PC_PDB_2019 0x142ac8680: iDialogueSC_Med_GlowR. One definition, two functions: its dynamic initializer 0x142ac8680 and its atexit
// destructor 0x142bf1690.
SettingT<INISettingCollection> iDialogueSC_Med_GlowR("iDialogueSC_Med_GlowR:Interface", 139);
}   // namespace ns_init_iDialogueSC_Med_GlowR

// @f4 0x142ac86e0  game/interface/menus/DialogueMenu.cpp:56
namespace ns_init_iDialogueSC_Med_TintB {
// src: PC_PDB_2019 0x142ac86e0: iDialogueSC_Med_TintB. One definition, two functions: its dynamic initializer 0x142ac86e0 and its atexit
// destructor 0x142bf16d0.
SettingT<INISettingCollection> iDialogueSC_Med_TintB("iDialogueSC_Med_TintB:Interface", 22);
}   // namespace ns_init_iDialogueSC_Med_TintB

// @f4 0x142ac8740  game/interface/menus/DialogueMenu.cpp:55
namespace ns_init_iDialogueSC_Med_TintG {
// src: PC_PDB_2019 0x142ac8740: iDialogueSC_Med_TintG. One definition, two functions: its dynamic initializer 0x142ac8740 and its atexit
// destructor 0x142bf1710.
SettingT<INISettingCollection> iDialogueSC_Med_TintG("iDialogueSC_Med_TintG:Interface", 164);
}   // namespace ns_init_iDialogueSC_Med_TintG

// @f4 0x142ac87a0  game/interface/menus/DialogueMenu.cpp:54
// src: PC_PDB_2019 0x142ac87a0: iDialogueSC_Med_TintR. One definition, two functions: its dynamic initializer 0x142ac87a0 and its atexit
// destructor 0x142bf1750.
SettingT<INISettingCollection> iDialogueSC_Med_TintR("iDialogueSC_Med_TintR:Interface", 240);

// @f4 0x142bf1210
namespace ns_atexit_bUseDialogueCursor {
// src: PC_PDB_2019 0x142ac7ed0: bUseDialogueCursor. One definition, two functions: its dynamic initializer 0x142ac7ed0 and its atexit
// destructor 0x142bf1210.
SettingT<INISettingCollection> bUseDialogueCursor("bUseDialogueCursor:Dialogue", true);
}   // namespace ns_atexit_bUseDialogueCursor

// @f4 0x142bf1250
namespace ns_atexit_fDialogueMaxCursorLookSpeed {
// src: PC_PDB_2019 0x142ac7f50: fDialogueMaxCursorLookSpeed. One definition, two functions: its dynamic initializer 0x142ac7f50 and its atexit
// destructor 0x142bf1250.
SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed("fDialogueMaxCursorLookSpeed:Dialogue", 10.0f);
}   // namespace ns_atexit_fDialogueMaxCursorLookSpeed

// @f4 0x142bf1290
namespace ns_atexit_fDialogueScreenBottomDivider {
// src: PC_PDB_2019 0x142ac7fc0: fDialogueScreenBottomDivider. One definition, two functions: its dynamic initializer 0x142ac7fc0 and its atexit
// destructor 0x142bf1290.
SettingT<INISettingCollection> fDialogueScreenBottomDivider("fDialogueScreenBottomDivider:Dialogue", 0.1f);
}   // namespace ns_atexit_fDialogueScreenBottomDivider

// @f4 0x142bf12d0
// src: PC_PDB_2019 0x142ac8030: fDialogueScreenDivider. One definition, two functions: its dynamic initializer 0x142ac8030 and its atexit
// destructor 0x142bf12d0.
SettingT<INISettingCollection> fDialogueScreenDivider("fDialogueScreenDivider:Dialogue", 0.2f);

// @f4 0x142bf1310
namespace ns_atexit_iDialogueSC_Easy_GlowB {
// src: PC_PDB_2019 0x142ac8140: iDialogueSC_Easy_GlowB. One definition, two functions: its dynamic initializer 0x142ac8140 and its atexit
// destructor 0x142bf1310.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowB("iDialogueSC_Easy_GlowB:Interface", 45);
}   // namespace ns_atexit_iDialogueSC_Easy_GlowB

// @f4 0x142bf1350
namespace ns_atexit_iDialogueSC_Easy_GlowG {
// src: PC_PDB_2019 0x142ac81a0: iDialogueSC_Easy_GlowG. One definition, two functions: its dynamic initializer 0x142ac81a0 and its atexit
// destructor 0x142bf1350.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowG("iDialogueSC_Easy_GlowG:Interface", 73);
}   // namespace ns_atexit_iDialogueSC_Easy_GlowG

// @f4 0x142bf1390
namespace ns_atexit_iDialogueSC_Easy_GlowR {
// src: PC_PDB_2019 0x142ac8200: iDialogueSC_Easy_GlowR. One definition, two functions: its dynamic initializer 0x142ac8200 and its atexit
// destructor 0x142bf1390.
SettingT<INISettingCollection> iDialogueSC_Easy_GlowR("iDialogueSC_Easy_GlowR:Interface", 125);
}   // namespace ns_atexit_iDialogueSC_Easy_GlowR

// @f4 0x142bf13d0
// src: PC_PDB_2019 0x142ac8260: iDialogueSC_Easy_TintB. One definition, two functions: its dynamic initializer 0x142ac8260 and its atexit
// destructor 0x142bf13d0.
SettingT<INISettingCollection> iDialogueSC_Easy_TintB("iDialogueSC_Easy_TintB:Interface", 57);

// @f4 0x142bf1410
namespace ns_atexit_iDialogueSC_Easy_TintG {
// src: PC_PDB_2019 0x142ac82c0: iDialogueSC_Easy_TintG. One definition, two functions: its dynamic initializer 0x142ac82c0 and its atexit
// destructor 0x142bf1410.
SettingT<INISettingCollection> iDialogueSC_Easy_TintG("iDialogueSC_Easy_TintG:Interface", 255);
}   // namespace ns_atexit_iDialogueSC_Easy_TintG

// @f4 0x142bf1450
namespace ns_atexit_iDialogueSC_Easy_TintR {
// src: PC_PDB_2019 0x142ac8320: iDialogueSC_Easy_TintR. One definition, two functions: its dynamic initializer 0x142ac8320 and its atexit
// destructor 0x142bf1450.
SettingT<INISettingCollection> iDialogueSC_Easy_TintR("iDialogueSC_Easy_TintR:Interface", 240);
}   // namespace ns_atexit_iDialogueSC_Easy_TintR

// @f4 0x142bf1490
namespace ns_atexit_iDialogueSC_Hard_GlowB {
// src: PC_PDB_2019 0x142ac8380: iDialogueSC_Hard_GlowB. One definition, two functions: its dynamic initializer 0x142ac8380 and its atexit
// destructor 0x142bf1490.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowB("iDialogueSC_Hard_GlowB:Interface", 6);
}   // namespace ns_atexit_iDialogueSC_Hard_GlowB

// @f4 0x142bf14d0
// src: PC_PDB_2019 0x142ac83e0: iDialogueSC_Hard_GlowG. One definition, two functions: its dynamic initializer 0x142ac83e0 and its atexit
// destructor 0x142bf14d0.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowG("iDialogueSC_Hard_GlowG:Interface", 12);

// @f4 0x142bf1510
namespace ns_atexit_iDialogueSC_Hard_GlowR {
// src: PC_PDB_2019 0x142ac8440: iDialogueSC_Hard_GlowR. One definition, two functions: its dynamic initializer 0x142ac8440 and its atexit
// destructor 0x142bf1510.
SettingT<INISettingCollection> iDialogueSC_Hard_GlowR("iDialogueSC_Hard_GlowR:Interface", 124);
}   // namespace ns_atexit_iDialogueSC_Hard_GlowR

// @f4 0x142bf1550
namespace ns_atexit_iDialogueSC_Hard_TintB {
// src: PC_PDB_2019 0x142ac84a0: iDialogueSC_Hard_TintB. One definition, two functions: its dynamic initializer 0x142ac84a0 and its atexit
// destructor 0x142bf1550.
SettingT<INISettingCollection> iDialogueSC_Hard_TintB("iDialogueSC_Hard_TintB:Interface", 55);
}   // namespace ns_atexit_iDialogueSC_Hard_TintB

// @f4 0x142bf1590
namespace ns_atexit_iDialogueSC_Hard_TintG {
// src: PC_PDB_2019 0x142ac8500: iDialogueSC_Hard_TintG. One definition, two functions: its dynamic initializer 0x142ac8500 and its atexit
// destructor 0x142bf1590.
SettingT<INISettingCollection> iDialogueSC_Hard_TintG("iDialogueSC_Hard_TintG:Interface", 86);
}   // namespace ns_atexit_iDialogueSC_Hard_TintG

// @f4 0x142bf15d0
// src: PC_PDB_2019 0x142ac8560: iDialogueSC_Hard_TintR. One definition, two functions: its dynamic initializer 0x142ac8560 and its atexit
// destructor 0x142bf15d0.
SettingT<INISettingCollection> iDialogueSC_Hard_TintR("iDialogueSC_Hard_TintR:Interface", 238);

// @f4 0x142bf1610
namespace ns_atexit_iDialogueSC_Med_GlowB {
// src: PC_PDB_2019 0x142ac85c0: iDialogueSC_Med_GlowB. One definition, two functions: its dynamic initializer 0x142ac85c0 and its atexit
// destructor 0x142bf1610.
SettingT<INISettingCollection> iDialogueSC_Med_GlowB("iDialogueSC_Med_GlowB:Interface", 14);
}   // namespace ns_atexit_iDialogueSC_Med_GlowB

// @f4 0x142bf1650
namespace ns_atexit_iDialogueSC_Med_GlowG {
// src: PC_PDB_2019 0x142ac8620: iDialogueSC_Med_GlowG. One definition, two functions: its dynamic initializer 0x142ac8620 and its atexit
// destructor 0x142bf1650.
SettingT<INISettingCollection> iDialogueSC_Med_GlowG("iDialogueSC_Med_GlowG:Interface", 58);
}   // namespace ns_atexit_iDialogueSC_Med_GlowG

// @f4 0x142bf1690
namespace ns_atexit_iDialogueSC_Med_GlowR {
// src: PC_PDB_2019 0x142ac8680: iDialogueSC_Med_GlowR. One definition, two functions: its dynamic initializer 0x142ac8680 and its atexit
// destructor 0x142bf1690.
SettingT<INISettingCollection> iDialogueSC_Med_GlowR("iDialogueSC_Med_GlowR:Interface", 139);
}   // namespace ns_atexit_iDialogueSC_Med_GlowR

// @f4 0x142bf16d0
// src: PC_PDB_2019 0x142ac86e0: iDialogueSC_Med_TintB. One definition, two functions: its dynamic initializer 0x142ac86e0 and its atexit
// destructor 0x142bf16d0.
SettingT<INISettingCollection> iDialogueSC_Med_TintB("iDialogueSC_Med_TintB:Interface", 22);

// @f4 0x142bf1710
namespace ns_atexit_iDialogueSC_Med_TintG {
// src: PC_PDB_2019 0x142ac8740: iDialogueSC_Med_TintG. One definition, two functions: its dynamic initializer 0x142ac8740 and its atexit
// destructor 0x142bf1710.
SettingT<INISettingCollection> iDialogueSC_Med_TintG("iDialogueSC_Med_TintG:Interface", 164);
}   // namespace ns_atexit_iDialogueSC_Med_TintG

// @f4 0x142bf1750
namespace ns_atexit_iDialogueSC_Med_TintR {
// src: PC_PDB_2019 0x142ac87a0: iDialogueSC_Med_TintR. One definition, two functions: its dynamic initializer 0x142ac87a0 and its atexit
// destructor 0x142bf1750.
SettingT<INISettingCollection> iDialogueSC_Med_TintR("iDialogueSC_Med_TintR:Interface", 240);
}   // namespace ns_atexit_iDialogueSC_Med_TintR
