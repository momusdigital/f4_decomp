// src/f4staging/f4blk_141260000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <memory>
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x14126b180
namespace f4m_14126b180 {
class BSScaleformManager;
class BSInputEnableManager;
class HUDModeType;
class MenuCursor;
class UIMessage;
class IMenu;

extern void FUN_14126ce00(void *self, void *pSink);
extern void FUN_14126c730(void *self);
extern bool FUN_142110ad0(BSScaleformManager *self, class IMenu &arMenu,
                          void *aspMovie, char const *apMenuName,
                          char const *apMenuObjPath, int aeScaleMode,
                          float afBackgroundAlpha);
extern bool FUN_141b20a70(BSInputEnableManager *self, void *arpNewLayer,
                          char const *asDebugName);
extern bool FUN_1420b1d20(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);
extern class HUDModeType const &FUN_140a4ff60();
extern void FUN_140ae2070(class HUDModeType const &arHUDMode, bool aPush);
extern void FUN_142113cd0(MenuCursor *self);
extern void FUN_140c8de10(int aeType);
extern char *FUN_140a7cc90(void *, void *);

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  void *object;
  unsigned __int64 dataAux;
  bool Invoke(const char *name, const Value *args = 0, size_t n = 0) {
    return FUN_1420b1d20(pObjectInterface, object, 0, name,
                         const_cast<Value *>(args), n, (Type & 0x8f) == 10);
  }
};
class SWFToCodeFunctionHandler {
  unsigned refCount;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
  bool enabled;

public:
  virtual ~BSInputEventUser();
};
class BSFixedString {
  const char *value;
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
class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget();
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

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
template <class T> class BSTValueRequestEvent {};
class ShowingDialogueSpeechChallengeAnim;
extern char *DAT_1458cec18;
extern char *DAT_145a65390;
extern char DAT_145a65560[];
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
  if (!DAT_145a65390)
    DAT_145a65390 = FUN_140a7cc90(DAT_145a65560, DAT_1458cec18 + 16);
  FUN_14126ce00(DAT_145a65390 + 16, this);
  FUN_14126c730(this);
}

class BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent {
public:
  char state[0x38];
  BSTValueEventSink_HUDPerkVaultBoySwfDisplayEvent();
};
class BSInputEnableLayer;
struct BSInputEnableLayerPtr {
  BSInputEnableLayer *ptr;
  BSInputEnableLayerPtr() : ptr(0) {}
};

extern BSScaleformManager *DAT_1458de410;
extern BSInputEnableManager *DAT_1458d0780;
extern bool DAT_143805f68;
extern MenuCursor *DAT_145a67210;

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
      FUN_140ae2070(FUN_140a4ff60(), IsLookingAtPlayer);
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
  FUN_142110ad0(DAT_1458de410, *this, &uiMovie, "DialogueMenu",
                "root1.Menu_mc", 1, 0.0f);
  FUN_141b20a70(DAT_1458d0780, &spInputLayer, "DialogueMenu Input Layer");
  SetIsLookingAtPlayer(true);
  if (DAT_143805f68)
    FUN_142113cd0(DAT_145a67210);
  FUN_140c8de10(2);
}
}   // namespace f4m_14126b180

// @f4 0x14126b350
namespace f4m_14126b350 {
class SWFToCodeFunctionHandler {
  unsigned refs;

public:
  virtual ~SWFToCodeFunctionHandler();
};
class BSInputEventUser {
  bool inputEnabled;

public:
  virtual ~BSInputEventUser();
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
extern GlobalEvent<HUDPerkVaultBoySwfDisplayEvent> *DAT_145a65198;

template <class E> class BSTValueEventSink : public BSTEventSink<E> {
  __declspec(align(8)) char value[sizeof(E)];
  bool present;
  char lock[0x10];

public:
  virtual int ProcessEvent(const E &, BSTEventSource<E> *);
  ~BSTValueEventSink() throw() {
    if (DAT_145a65198)
      DAT_145a65198->source.UnregisterSink(this);
    if (present) {
      reinterpret_cast<E *>(value)->~E();
      present = false;
    }
  }
};

extern void FUN_14126c560(void *self) throw();
class ShowingDialogueSpeechChallengeAnim;
template <class T> class BSTValueEventSource {
  char state[0x18];

public:
  ~BSTValueEventSource() throw() { FUN_14126c560(this); }
};

class MemoryManager;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
class BSInputEnableLayer;
extern unsigned FUN_141b22460(BSInputEnableLayer *self) throw();
class BSInputEnableLayer {
public:
  unsigned DecRef() throw() { return FUN_141b22460(this); }
  static __forceinline void operator delete(void *ptr) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), ptr, false);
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

class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget();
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
extern ControlMap *DAT_1459da210;
extern PlayerControls *DAT_1459da218;
extern bool FUN_141b28690(ControlMap *self, int aeContext) throw();
extern HUDModeType const &FUN_140a4ff60() throw();
extern void FUN_140ae2030(HUDModeType const &arHUDMode) throw();
extern void FUN_140c8de50(int aeType) throw();
extern void FUN_140f437d0(PlayerControls *self, float aDirectionX, float aDirectionY) throw();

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
  if (DAT_1459da210 && CurrentContext != 34)
    FUN_141b28690(DAT_1459da210, CurrentContext);
  FUN_140ae2030(FUN_140a4ff60());
  spInputLayer = 0;
  FUN_140c8de50(2);
  if (DAT_1459da218)
    FUN_140f437d0(DAT_1459da218, 0.0f, 0.0f);
}
}   // namespace f4m_14126b350

// @f4 0x14126b510
namespace f4m_14126b510 {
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

class IUIMessageData;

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

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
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
class DynamicMemoryManagementPol;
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
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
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

class BSGFxShaderFXTarget;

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
            Scaleform::GFx::Value args[2] = { static_cast<unsigned int>(data->buttonIndex), data->buttonText.c_str() };
            menuObj.Invoke("SetButtonText", 0, args, 2);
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
}   // namespace f4m_14126b510

// @f4 0x14126b8c0
namespace f4m_14126b8c0 {
class BSFixedString;
class TESCamera;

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

class UI {
public:
    bool GetMenuOpen(const BSFixedString& menuName);
};

namespace InterfaceStrings {
const BSFixedString& QCursorMenu();
}

class PlayerControls {
public:
    void SetCameraAutoRotation(float yaw, float pitch);
};

extern PlayerCamera* DAT_1458ceb28;
extern UI* DAT_1458d0898;
extern PlayerControls* DAT_1459da218;
extern unsigned int DAT_146541f70;
extern unsigned int DAT_146541f74;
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
void DialogueMenu::HandleEvent(const CursorMoveEvent* event) {
    const BSTSmartPointer<TESCameraState> cameraState(DAT_1458ceb28->currentState.get());
    bool cursorMenuOpen = false;
    if (useCursor && bUseDialogueCursor.uValue.b) {
        UI* ui = DAT_1458d0898;
        cursorMenuOpen = ui->GetMenuOpen(InterfaceStrings::QCursorMenu());
    }
    if (cursorMenuOpen) {
        const unsigned int width = DAT_146541f70;
        const float divider = fDialogueScreenDivider.uValue.f;
        const int side = static_cast<int>(width * divider);
        const int x = event->x;
        float horizontal;
        if (x <= side)
            horizontal = static_cast<float>(side - x) / static_cast<float>(side) * -1.0f;
        else if (x >= static_cast<int>(width) - side)
            horizontal = static_cast<float>(x - static_cast<int>(width) + side) / static_cast<float>(side);
        else
            horizontal = 0.0f;
        const float yaw = fDialogueMaxCursorLookSpeed.uValue.f * horizontal;

        const unsigned int height = DAT_146541f74;
        const int top = static_cast<int>(height * divider);
        const int bottom = static_cast<int>(height * fDialogueScreenBottomDivider.uValue.f);
        const int y = event->y;
        float vertical = 0.0f;
        if (y <= top)
            vertical = static_cast<float>(top - y) / static_cast<float>(top);
        else if (y >= static_cast<int>(height) - bottom)
            vertical =
                static_cast<float>(y - static_cast<int>(height) + bottom) / static_cast<float>(bottom) * -1.0f;
        const float pitch = fDialogueMaxCursorLookSpeed.uValue.f * vertical;
        DAT_1459da218->SetCameraAutoRotation(yaw, pitch);
    } else {
        DAT_1459da218->SetCameraAutoRotation(0.0f, 0.0f);
    }
    event->handled = CursorMoveEvent::kHandled;
}
}   // namespace f4m_14126b8c0

// @f4 0x14126bf80
namespace f4m_14126bf80 {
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

class BSInputEnableLayer;
class BSGFxShaderFXTarget;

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
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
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
    void* spInputLayer;                                                             // +158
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
    BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>::ValueData perkEvent = CurrentPerkVB.TakeData();
    if (perkEvent.changed && perkEvent.value.HasValue()) {
        HUDPerkVaultBoySwfDisplayEvent displayEvent = *perkEvent.value;
        if (displayEvent.playSpeechChallengeAnim) {
            menuObj.Invoke("PlaySpeechChallengeAnim");
            UIUtils::PlayMenuSound("UISpeechChallengePass");
            bool showing = true;
            ShowingSpeechChallenge.SetValueIfDifferent(showing);
        }
    }
}
}   // namespace f4m_14126bf80
