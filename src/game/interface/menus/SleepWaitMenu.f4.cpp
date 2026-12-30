// Functions of game/interface/menus/SleepWaitMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/NiColor.h"
#include "MemoryManager.h"
#include "shared/HandleManager.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/BSInputDeviceManager.h"
#include "types/BSInputEnableLayer.h"
#include "types/UI.h"

// @f4 0x1412b0ba0  game/interface/menus/SleepWaitMenu.cpp:90
namespace ns_SleepWaitMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&data[index]) T(item);
        }
        return index;
    }
};

class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QSleepWaitMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

// The input device manager singleton.  src: PC_PDB_2019 (BSInputDeviceManager* pinstanceS)
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct BGSAppPausedEvent;
// The pause event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS and cBuffer of
// BSTGlobalEvent::EventSource<BGSAppPausedEvent>)
extern BSTGlobalEvent::EventSource<BGSAppPausedEvent>* BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent[];
// The pause event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<BGSAppPausedEvent>* GetAppPausedEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent) {
        BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BGSAppPausedEvent) BSTGlobalEvent::EventSource<BGSAppPausedEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
}

// The handle of a game object.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct ObjectHandle {
    uint32_t handle;
};
// The empty handle.  src: reasoned
extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    T* ptr;
};

// A Scaleform movie, with the virtual functions the menus call.  src: PC_PDB_2019 (class name)
class Movie {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    // Sets how many mouse cursors the movie shows.  src: modding community (Scaleform SDK); slot src: reasoned
    virtual void SetMouseCursorCount(unsigned int count);
};

// The menu that lets the player sleep or wait.  src: PC_PDB_2019 (class name, bases and field names)
class SleepWaitMenu : public GameMenuBase, public BSTEventSink<BGSAppPausedEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    SleepWaitMenu(const UIMessage& arMessage);
    virtual ~SleepWaitMenu();

protected:
    // src: PC_PDB_2019 (bound name)
    void UpdateCurrentTime();

public:
    ObjectHandle hFurnitureRef;                                         // +E8
    BSTSmartPointer<BSInputEnableLayer> spDisableGetUpLayer;            // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pBGRect_mc;                    // +F8
    float fElapsedRestingSecs;                                          // +100
    bool bSleeping;                                                     // +104
    bool bResting;                                                      // +105
    bool bPauseUpdate;                                                  // +106
};

// Builds the sleep and wait menu: its movie, the shaded filter holder, the button bar and the shaded background;
// with no gamepad connected the movie shows the mouse cursor. Then it shows the time, sets the HUD mode and listens
// for the game being paused.
// src: PC_PDB_2019 0x1412b0ba0
SleepWaitMenu::SleepWaitMenu(const UIMessage&)
    : hFurnitureRef(BSUntypedPointerHandle_21_5_hNull), fElapsedRestingSecs(0.0f), bSleeping(false), bResting(false), bPauseUpdate(false)
{
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, "SleepWaitMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, MenuObj);
    BSGFxShaderFXTarget& menu = *filterHolder;
    menu.CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
    shaderFXObjects.push_back(filterHolder.get());
    SetUpButtonBar(menu, "ButtonHintBar_mc", kNoColorMultiplier);
    BSGFxObject::make_unique_ptr(pBGRect_mc, MenuObj, "BGRect_mc");
    BSGFxShaderFXTarget& background = *pBGRect_mc;
    background.EnableShadedBackground(kBackgroundColor_HUD, real_3f800000);
    shaderFXObjects.push_back(&background);
    uiMenuFlags |= 0x8418989;
    BSInputDeviceManager* devices = BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
    if (!devices->QUsingGamepad()) {
        uiMenuFlags |= 4;
        reinterpret_cast<Movie*>(pUIMovie.pObject)->SetMouseCursorCount(1);
    }
    ucDepthPriority = 10;
    UpdateCurrentTime();
    SendHUDMessage_PushHudMode(HUDMode::QSleepWaitMode());
    GetAppPausedEventSource()->source.RegisterSink(this);
}
}   // namespace ns_SleepWaitMenu_ctor

// @f4 0x1412b0df0  game/interface/menus/SleepWaitMenu.cpp:130
namespace ns_SleepWaitMenu_dtor {
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
  char menuState[0x50];
};
class GameMenuBase : public IMenu {
  char gameMenuState[0x70];

protected:
  virtual ~GameMenuBase();
};
struct BGSAppPausedEvent;
template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual unsigned ProcessEvent(const Event &, void *) = 0;
};
struct BSPauseRequester {
  char pauseState[16];
  char eventSource;
};
extern BSPauseRequester *BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent;
class BSInputEnableLayer;
extern void BSTEventSource_BGSAppPausedEvent_UnregisterSink(void *self, void *pSink);
extern HUDModeType const &HUDMode_QSleepWaitMode();
extern void SendHUDMessage_PopHudMode(HUDModeType const &arHUDMode);
extern unsigned BSInputEnableLayer_DecRef(BSInputEnableLayer *self);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
class BSInputEnableLayer {
public:
  static void operator delete(void *ptr) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), ptr, false);
  }
};
struct InputLayerPtr {
  BSInputEnableLayer *ptr;
  ~InputLayerPtr() {
    BSInputEnableLayer *layer = ptr;
    if (layer && !BSInputEnableLayer_DecRef(layer))
      delete layer;
  }
};
struct HandleRef {
  void *vtable;
  unsigned refCount;
};
struct HandleEntry {
  unsigned state;
  HandleRef *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
  ~BSPointerHandle() {}
  bool IsValid() const {
    unsigned index = value & 0x1fffff;
    const HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    if ((entry.state & (1u << 26)) && ((entry.state ^ value) & 0x3e00000) == 0)
      return (entry.object->refCount >> 11) == index;
    return false;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
extern void SitWaitMenu_OnEnterFurniture(ObjectRefHandle ahFurniture);
class SleepWaitMenu : public GameMenuBase,
                      public BSTEventSink<BGSAppPausedEvent> {
public:
  virtual ~SleepWaitMenu();
  virtual unsigned ProcessEvent(const BGSAppPausedEvent &, void *);
  ObjectRefHandle hFurnitureRef;
  InputLayerPtr spDisableGetUpLayer;
  std::unique_ptr<BSGFxShaderFXTarget> pBGRect_mc;
  float fElapsedRestingSecs;
  bool bSleeping, bResting, bPauseUpdate;
};

// src: PC_PDB_2019 0x1412b0df0
SleepWaitMenu::~SleepWaitMenu() {
  if (BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent)
    BSTEventSource_BGSAppPausedEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_BGSAppPausedEvent->eventSource,
                  static_cast<BSTEventSink<BGSAppPausedEvent> *>(this));
  SendHUDMessage_PopHudMode(HUDMode_QSleepWaitMode());
  if (!bSleeping && hFurnitureRef.IsValid())
    SitWaitMenu_OnEnterFurniture(hFurnitureRef);
}
}   // namespace ns_SleepWaitMenu_dtor

// @f4 0x1412b0f40  game/interface/menus/SleepWaitMenu.cpp:142
namespace ns_SleepWaitMenu_ProcessMessage {
namespace InterfaceStrings
{
const BSFixedString& QSleepWaitMenu();
const BSFixedString& QSoundMenuCancel();
}

namespace UIUtils
{
void PlayMenuSound(const char* name);
}

enum UI_MESSAGE_TYPE
{
    kUpdate = 0,
    kShow = 1,
    kHide = 3
};

enum UI_MESSAGE_RESULTS
{
    kHandled = 0
};


template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle
{
    uint32_t packedHandle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct SleepWaitMenuData
{
    ObjectRefHandle bed;
    bool sleeping;
};

class IUIMessageData
{
public:
    virtual ~IUIMessageData();
};

class BSUIMessageData : public IUIMessageData
{
    unsigned char messageData[0x20];

public:
    void* payload;
};

class UIMessage
{
public:
    virtual ~UIMessage();
    virtual IUIMessageData* GetEventData() const;
    virtual IUIMessageData* GetData() const;

    BSFixedString menuName;
    UI_MESSAGE_TYPE type;
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& menuName, UI_MESSAGE_TYPE type);
};

namespace Scaleform
{
namespace GFx
{
class Value
{
    enum ValueType
    {
        kUndefined = 0,
        kBoolean = 2,
        kInt = 3,
        kObject = 8,
        kDisplayObject = 10,
        kClosure = 11,
        kTypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* object, const char* name, Value* result, bool isDisplayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* object, Value* result, const char* name, const Value* args, size_t count,
                    bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    union Data
    {
        bool boolean;
        int integer;
        void* object;
    };

    ObjectInterface* objectInterface;
    unsigned int type;
    Data data;
    uint64_t auxiliaryData;

    unsigned int GetType() const { return type & kTypeMask; }
    bool IsDisplayObject() const { return GetType() == kDisplayObject; }
    bool IsManagedValue() const { return ((type >> 6) & 1) != 0; }

public:
    Value() : objectInterface(nullptr), type(kUndefined) {}
    explicit Value(bool value) : objectInterface(nullptr), type(kBoolean) { data.boolean = value; }
    explicit Value(int value) : objectInterface(nullptr), type(kInt) { data.integer = value; }

    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = kUndefined;
    }

    bool IsObject() const
    {
        return GetType() - kObject <= kClosure - kObject;
    }

    int GetInt() const { return data.integer; }

    bool GetMember(const char* name, Value* result) const
    {
        return objectInterface->GetMember(data.object, name, result, IsDisplayObject());
    }

    bool SetMember(const char* name, const Value& value)
    {
        return objectInterface->SetMember(data.object, name, value, IsDisplayObject());
    }

    bool Invoke(const char* name, Value* result, const Value* args, size_t count)
    {
        return objectInterface->Invoke(data.object, result, name, args, count, IsDisplayObject());
    }
};
}
}

class BSInputEnableLayer;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
    T* ptr;

public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
};

namespace UserEvents
{
enum SENDER_ID
{
    kDefaultSender = 0
};

enum EventFlag
{
    kActivate = 1 << 2
};
}

class BSInputEnableManager
{
    friend class BSInputEnableLayer;

    void EnableUserEvent(unsigned int layer, unsigned int flags, bool enable, UserEvents::SENDER_ID sender);

public:
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& layer, const char* debugName);
};

extern "C" BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

class BSInputEnableLayer
{
    unsigned int layerID;

public:
    void EnableUserEvent(unsigned int flags, bool enable, UserEvents::SENDER_ID sender)
    {
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableUserEvent(layerID, flags, enable, sender);
    }
};

class PlayerCharacter
{
    unsigned char actorState[0xb6c];

public:
    unsigned int sleepSecondsRemaining;
    void PlayerSleep();
    void InterruptSleep();
};

class UIThreadState
{
    unsigned char threadState[0x40];

public:
    unsigned long threadID;
};

namespace HoursPassed
{
struct Event
{
    bool sleeping;
};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& event);
};

enum class MemoryContext : unsigned int
{
    kSleepWait = 0x42
};

extern "C" {
__declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
void SendHUDMessage_RefreshMeters();
BSTEventSource<HoursPassed::Event>* HoursPassed_QEventSource();
extern UIThreadState* appMain;
extern PlayerCharacter* pPlayer_2;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern const int iDefaultWaitHours_uValue_str;
extern float appTimer_fDelta;
extern __declspec(thread) MemoryContext etMemContextS;
}

class ScopedMemoryContext
{
    MemoryContext previousContext;

public:
    explicit ScopedMemoryContext(MemoryContext context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~ScopedMemoryContext() { etMemContextS = previousContext; }
};

class IMenu
{
    unsigned char menuBaseState[0x18];

protected:
    Scaleform::GFx::Value menuObject;

public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
};

class GameMenuBase : public IMenu
{
    unsigned char gameMenuState[0xa0];
};

class BGSAppPausedEvent;



class SleepWaitMenu : public GameMenuBase, public BSTEventSink<BGSAppPausedEvent>
{
    ObjectRefHandle bed;
    BSTSmartPointer<BSInputEnableLayer> inputLayer;
    BSGFxShaderFXTarget* background;
    float elapsedSeconds;
    bool sleeping;
    bool waiting;
    bool appPaused;

protected:
    void UpdateCurrentTime();

public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
};

// src: RTTI SleepWaitMenu; ProcessMessage from the decorated symbol.
UI_MESSAGE_RESULTS SleepWaitMenu::ProcessMessage(UIMessage& message)
{
    UI_MESSAGE_RESULTS result = kHandled;
    switch (message.type) {
    case kUpdate:
        if (waiting && menuObject.IsObject() && !appPaused) {
            elapsedSeconds += appTimer_fDelta;
            if (elapsedSeconds >= 1.0f) {
                pPlayer_2->PlayerSleep();

                Scaleform::GFx::Value ihours;
                menuObject.GetMember("hours", &ihours);

                const int secondsPerHour = 3600;
                const int hoursRemaining = (pPlayer_2->sleepSecondsRemaining + secondsPerHour - 1) /
                                           secondsPerHour;
                if (hoursRemaining == 0) {
                    ScopedMemoryContext context(MemoryContext::kSleepWait);
                    elapsedSeconds = 0.0f;
                    waiting = false;
                    UIMessageQueue& queue = *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                    queue.AddMessage(InterfaceStrings::QSleepWaitMenu(), kHide);

                    HoursPassed::Event event = { sleeping };
                    HoursPassed_QEventSource()->Notify(event);
                } else if (ihours.GetInt() > hoursRemaining) {
                    elapsedSeconds = 0.0f;
                    const Scaleform::GFx::Value hoursDelta(-1);
                    menuObject.Invoke("ModifyHours", nullptr, &hoursDelta, 1);
                    UpdateCurrentTime();

                    HoursPassed::Event event = { sleeping };
                    HoursPassed_QEventSource()->Notify(event);
                }
            }
        }
        break;
    case kShow:
        if (message.GetData()) {
            const BSUIMessageData* data = static_cast<const BSUIMessageData*>(message.GetData());
            const SleepWaitMenuData* sleepWaitData = static_cast<const SleepWaitMenuData*>(data->payload);
            bed = sleepWaitData->bed;
            sleeping = sleepWaitData->sleeping;
        }
        menuObject.SetMember("hours", Scaleform::GFx::Value(iDefaultWaitHours_uValue_str));
        {
            const Scaleform::GFx::Value sleepMode(sleeping);
            menuObject.Invoke("SetSleeping", nullptr, &sleepMode, 1);
        }
        break;
    case kHide:
        if (waiting) {
            pPlayer_2->InterruptSleep();
            UIUtils::PlayMenuSound(InterfaceStrings::QSoundMenuCancel().QString());
        }
        SendHUDMessage_RefreshMeters();
        if (!sleeping && BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(bed) &&
            !inputLayer.get()) {
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(inputLayer, "Waiting for wait menu");
            inputLayer->EnableUserEvent(UserEvents::kActivate, false, UserEvents::kDefaultSender);
        }
        break;
    default:
        if (GetCurrentThreadId() == appMain->threadID) {
            result = IMenu::ProcessMessage(message);
        }
        break;
    }
    return result;
}
}   // namespace ns_SleepWaitMenu_ProcessMessage

// @f4 0x1412b1510  game/interface/menus/SleepWaitMenu.cpp:310
namespace ns_SleepWaitMenu_ToggleOpenSleepWaitMenu {

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
private:
    Handle handle;
};

namespace InterfaceStrings {
const BSFixedString& QSleepWaitMenu();
const BSFixedString& QWorkshopMenu();
}


class PlayerCharacter {
public:
    bool CanPassTime(TESObjectREFR* furniture, bool showReason, bool isSleeping);
};

enum UI_MESSAGE_TYPE { kShow = 1, kHide = 3 };

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

class BSUIMessageData {
public:
    static void SendUIPtrMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, void* data);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern PlayerCharacter* pPlayer_2;
extern __declspec(thread) unsigned int etMemContextS;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned int replacement) : previous(etMemContextS) {
        etMemContextS = replacement;
    }
    ~ScopedMemoryContext() { etMemContextS = previous; }
private:
    unsigned int previous;
};

struct SleepWaitRequest {
    BSPointerHandle<TESObjectREFR> furniture;
    bool sleeping;

    SleepWaitRequest(const BSPointerHandle<TESObjectREFR>& ref, bool sleep) : furniture(ref), sleeping(sleep) {}
    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
};
static_assert(sizeof(SleepWaitRequest) == 8, "Sleep/wait message payload layout");

class SleepWaitMenu {
public:
    static void ToggleOpenSleepWaitMenu(BSPointerHandle<TESObjectREFR> furniture, bool sleeping);
};

// src: PC_PDB_2019 0x1412b1510
void SleepWaitMenu::ToggleOpenSleepWaitMenu(BSPointerHandle<TESObjectREFR> ahFurnitureRef, bool abSleeping) {
    ScopedMemoryContext memoryContext(0x42);
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!ui->GetMenuOpen(InterfaceStrings::QSleepWaitMenu())) {
        if (pPlayer_2->CanPassTime(0, true, false)) {
            ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (!ui->GetMenuOpen(InterfaceStrings::QWorkshopMenu())) {
                SleepWaitRequest* request = new SleepWaitRequest(ahFurnitureRef, abSleeping);
                BSUIMessageData::SendUIPtrMessage(InterfaceStrings::QSleepWaitMenu(), kShow, request);
            }
        }
    } else {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings::QSleepWaitMenu(), kHide);
    }
}
}   // namespace ns_SleepWaitMenu_ToggleOpenSleepWaitMenu

// @f4 0x1412b1720  game/interface/menus/SleepWaitMenu.cpp:281
namespace ns_SleepWaitMenu_OnAccept {
namespace Scaleform {
namespace GFx {
class Value {
public:
    Value() : objectInterface(nullptr), type(kUndefined) {}
    explicit Value(bool value) : objectInterface(nullptr), type(kBoolean) { data.boolean = value; }
    ~Value() {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = kUndefined;
    }

    bool GetMember(const char* name, Value* result) const {
        return objectInterface->GetMember(data.object, name, result, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = nullptr, const Value* args = nullptr, size_t count = 0) {
        return objectInterface->Invoke(data.object, result, name, args, count, IsDisplayObject());
    }
    int GetInt() const { return data.integer; }

private:
    enum { kUndefined, kBoolean = 2, kDisplayObject = 10, kManagedBit = 6, kTypeMask = 0x8f };
    bool IsManagedValue() const { return ((type >> kManagedBit) & 1) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool Invoke(void*, Value*, const char*, const Value*, size_t, bool);
        void ObjectRelease(Value*, void*);
    };

    ObjectInterface* objectInterface;
    unsigned int type;
    union {
        void* object;
        int integer;
        bool boolean;
    } data;
    void* auxiliaryData;
};
}
}


template <unsigned IndexBits, unsigned GenerationBits>
class BSUntypedPointerHandle {
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class AIProcess {
public:
    void SetPlayerBed(BSPointerHandle<TESObjectREFR> furniture);
};

class PlayerCharacter {
public:
    void Wait(int hours);
    void Sleep(int hours);

    char actorState[0x300];
    AIProcess* currentProcess;
};

extern PlayerCharacter* pPlayer_2;

class SleepWaitMenu {
    void OnAccept();

    char menuBase[0x20];
    Scaleform::GFx::Value menuObj;
    char menuState[0xa8];
    BSPointerHandle<TESObjectREFR> furniture;
    char timingState[0x14];
    unsigned int elapsedHours;
    bool sleeping;
    bool waiting;
};

// src: PC_PDB_2019 0x1412b1720
void SleepWaitMenu::OnAccept() {
    if (!waiting) {
        Scaleform::GFx::Value ihours;
        menuObj.GetMember("hours", &ihours);
        if (sleeping) {
            menuObj.Invoke("FadeInBackgroundRect");
            pPlayer_2->currentProcess->SetPlayerBed(furniture);
            pPlayer_2->Sleep(ihours.GetInt());
        } else {
            pPlayer_2->Wait(ihours.GetInt());
        }
        Scaleform::GFx::Value bwaiting(true);
        menuObj.Invoke("SetWaiting", nullptr, &bwaiting, 1);
        waiting = true;
        elapsedHours = 0;
    }
}
}   // namespace ns_SleepWaitMenu_OnAccept

// @f4 0x1412b2340  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_SleepWaitMenu_g_pSleepWaitMenuNameA_CreateMenu {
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
class SleepWaitMenu : public IMenu {
public:
    // SleepWaitMenu::SleepWaitMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    SleepWaitMenu* SleepWaitMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pSleepWaitMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a SleepWaitMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<SleepWaitMenu, &g_pSleepWaitMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x108);  // sizeof(SleepWaitMenu)
    if (memory) {
        return static_cast<SleepWaitMenu*>(memory)->SleepWaitMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_SleepWaitMenu_g_pSleepWaitMenuNameA_CreateMenu

// @f4 0x142acee70  game/interface/menus/SleepWaitMenu.cpp:35
namespace ns_init_iDefaultWaitHours {
// src: PC_PDB_2019 0x142acee70: iDefaultWaitHours. One definition, two functions: its dynamic initializer 0x142acee70 and its atexit
// destructor 0x142bf5500.
SettingT<INISettingCollection> iDefaultWaitHours("iDefaultWaitHours:Interface", 1);
}   // namespace ns_init_iDefaultWaitHours

// @f4 0x142bf5500
// src: PC_PDB_2019 0x142acee70: iDefaultWaitHours. One definition, two functions: its dynamic initializer 0x142acee70 and its atexit
// destructor 0x142bf5500.
SettingT<INISettingCollection> iDefaultWaitHours("iDefaultWaitHours:Interface", 1);
