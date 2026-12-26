// src/f4staging/f4blk_1412b0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x1412b0130
namespace f4m_1412b0130 {
class BGSDefaultObjectManager;
class BGSKeyword;
class BSFixedString;
class PlayerCharacter;
class TESFurniture;
class UIMessageQueue;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&refCount)); }
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char pad30[0xe0 - 0x30];
    TESForm *pBaseObject;
};

template <class T> struct NiPointer {
    T *p;
    NiPointer() : p(0) {}
    explicit NiPointer(T *o) : p(o) {}
    ~NiPointer() { if (p) p->DecRefCount(); }
};

template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle(const BSPointerHandle &o) { this->value = o.value; }
};
template <unsigned A, unsigned B> struct BSUntypedPointerHandle {
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern bool FUN_14000ab60(ObjectRefHandle &aHandle, TESObjectREFR *&spSmartPointerOut);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const void *apInstanceData);
};

class TESFurniture : public TESForm {
public:
    char padData[0xd8 - sizeof(TESForm)];
    IKeywordFormBase keywords;
    bool IsWorkbench(const TESObjectREFR *apRef) const;
    bool CanSitOn();
    bool CanSleepOn();
};

class BGSDefaultObjectManager {
public:
    char pad00[0x708];
    BGSKeyword *pFurnitureKeyword;
};
extern BGSDefaultObjectManager &FUN_14006b2a0();

class PlayerCharacter {
public:
    bool CanPassTime(TESObjectREFR *apBedRef, bool abShowFailureMessage, bool aAllowWaitWhileJumping);
};
extern const BSFixedString &FUN_14204c270();
extern void FUN_14204cb90(UIMessageQueue *self, const BSFixedString &arMenu, int aeType);

extern unsigned DAT_1438cce04;
extern unsigned DAT_145adc3b4;
extern PlayerCharacter *DAT_145aa4388;
extern UIMessageQueue *DAT_1458d0ac8;
extern BGSKeyword *DAT_1458e3410;

class SitWaitMenu {
public:
    static void OnEnterFurniture(ObjectRefHandle ahFurniture);
};

// src: PC_PDB_2019 0x1412b0130
void SitWaitMenu::OnEnterFurniture(ObjectRefHandle ahFurniture) {
    bool bShow = false;
    if (ahFurniture.value != DAT_1438cce04 && ahFurniture.value != DAT_145adc3b4) {
        TESObjectREFR *pOut = 0;
        FUN_14000ab60(ahFurniture, pOut);
        NiPointer<TESObjectREFR> spFurnitureRef(pOut);
        {
            if (spFurnitureRef.p) {
                TESForm *pBase = spFurnitureRef.p->pBaseObject;
                if (pBase && pBase->cFormType == 0x2a) {
                    TESFurniture *pFurniture = static_cast<TESFurniture *>(pBase);
                    if (!pFurniture->IsWorkbench(0) && pFurniture->CanSitOn() && !pFurniture->CanSleepOn() && DAT_145aa4388->CanPassTime(spFurnitureRef.p, false, true)) {
                        BGSKeyword *pKeyword = FUN_14006b2a0().pFurnitureKeyword;
                        BGSKeyword *pOther = DAT_1458e3410;
                        if (pFurniture->keywords.HasKeyword(pKeyword, 0) || pFurniture->keywords.HasKeyword(pOther, 0))
                            bShow = false;
                        else
                            bShow = true;
                    }
                }
            }
        }
    }
    if (bShow) {
        DAT_145adc3b4 = ahFurniture.value;
        UIMessageQueue *pQueue = DAT_1458d0ac8;
        FUN_14204cb90(pQueue, FUN_14204c270(), 1);
    } else if (DAT_145adc3b4 != DAT_1438cce04) {
        UIMessageQueue *pQueue = DAT_1458d0ac8;
        FUN_14204cb90(pQueue, FUN_14204c270(), 3);
    }
}
}   // namespace f4m_1412b0130

// @f4 0x1412b0ba0
namespace f4m_1412b0ba0 {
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
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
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
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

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
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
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

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QSleepWaitMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void FUN_140ae1ff0(const HUDModeType& mode);

// The input devices.  src: PC_PDB_2019 (class name)
class BSInputDeviceManager {
public:
    // BSInputDeviceManager::IsGamepadConnected  // src: PC_PDB_2019 0x141b2bf40
    bool FUN_141b2bf40();
};
// The input device manager singleton.  src: PC_PDB_2019 (BSInputDeviceManager* pinstanceS)
extern BSInputDeviceManager* DAT_145a5f668;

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
extern BSTGlobalEvent* DAT_1458cec18;

struct BGSAppPausedEvent;
// The pause event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS and cBuffer of
// BSTGlobalEvent::EventSource<BGSAppPausedEvent>)
extern BSTGlobalEvent::EventSource<BGSAppPausedEvent>* DAT_145adc2e0;
extern uint64_t DAT_145adc2f0[];
// The pause event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<BGSAppPausedEvent>* GetAppPausedEventSource()
{
    if (!DAT_145adc2e0) {
        DAT_145adc2e0 = new (DAT_145adc2f0) BSTGlobalEvent::EventSource<BGSAppPausedEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145adc2e0;
}

// The handle of a game object.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct ObjectHandle {
    uint32_t handle;
};
// The empty handle.  src: reasoned
extern const ObjectHandle DAT_1438cce04;

class BSInputEnableLayer;
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    T* ptr;
};

// A Scaleform movie, with the virtual functions the menus call.  src: PC_PDB_2019 (class name)
class SleepWaitMovie {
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
    : hFurnitureRef(DAT_1438cce04), fElapsedRestingSecs(0.0f), bSleeping(false), bResting(false), bPauseUpdate(false)
{
    DAT_1458de410->LoadMovie(*this, pUIMovie, "SleepWaitMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, MenuObj);
    BSGFxShaderFXTarget& menu = *filterHolder;
    menu.CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(filterHolder.get());
    SetUpButtonBar(menu, "ButtonHintBar_mc", kNoColorMultiplier);
    BSGFxObject::make_unique_ptr(pBGRect_mc, MenuObj, "BGRect_mc");
    BSGFxShaderFXTarget& background = *pBGRect_mc;
    background.EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    shaderFXObjects.push_back(&background);
    uiMenuFlags |= 0x8418989;
    BSInputDeviceManager* devices = DAT_145a5f668;
    if (!devices->FUN_141b2bf40()) {
        uiMenuFlags |= 4;
        reinterpret_cast<SleepWaitMovie*>(pUIMovie.pObject)->SetMouseCursorCount(1);
    }
    ucDepthPriority = 10;
    UpdateCurrentTime();
    FUN_140ae1ff0(HUDMode::QSleepWaitMode());
    GetAppPausedEventSource()->source.RegisterSink(this);
}
}   // namespace f4m_1412b0ba0

// @f4 0x1412b0df0
namespace f4m_1412b0df0 {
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
extern BSPauseRequester *DAT_145adc2e0;
class BSInputEnableLayer;
class HUDModeType;
class MemoryManager;
extern void FUN_1412b2ad0(void *self, void *pSink);
extern HUDModeType const &FUN_140a50620();
extern void FUN_140ae2030(HUDModeType const &arHUDMode);
extern unsigned FUN_141b22460(BSInputEnableLayer *self);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
class BSInputEnableLayer {
public:
  static void operator delete(void *ptr) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), ptr, false);
  }
};
struct InputLayerPtr {
  BSInputEnableLayer *ptr;
  ~InputLayerPtr() {
    BSInputEnableLayer *layer = ptr;
    if (layer && !FUN_141b22460(layer))
      delete layer;
  }
};
class BSGFxShaderFXTarget {
public:
  virtual ~BSGFxShaderFXTarget();
};
struct HandleRef {
  void *vtable;
  unsigned refCount;
};
struct HandleEntry {
  unsigned state;
  HandleRef *object;
};
extern HandleEntry DAT_1438cd030[];
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
class TESObjectREFR;
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
  ~BSPointerHandle() {}
  bool IsValid() const {
    unsigned index = value & 0x1fffff;
    const HandleEntry &entry = DAT_1438cd030[index];
    if ((entry.state & (1u << 26)) && ((entry.state ^ value) & 0x3e00000) == 0)
      return (entry.object->refCount >> 11) == index;
    return false;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
extern void FUN_1412b0130(ObjectRefHandle ahFurniture);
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
  if (DAT_145adc2e0)
    FUN_1412b2ad0(&DAT_145adc2e0->eventSource,
                  static_cast<BSTEventSink<BGSAppPausedEvent> *>(this));
  FUN_140ae2030(FUN_140a50620());
  if (!bSleeping && hFurnitureRef.IsValid())
    FUN_1412b0130(hFurnitureRef);
}
}   // namespace f4m_1412b0df0

// @f4 0x1412b0f40
namespace f4m_1412b0f40 {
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

class TESObjectREFR;
class HandleManager;

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle
{
    uint32_t packedHandle;
};

template <class T, class Storage>
class BSPointerHandle
{
    Storage handle;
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

extern "C" BSInputEnableManager* DAT_1458d0780;

class BSInputEnableLayer
{
    unsigned int layerID;

public:
    void EnableUserEvent(unsigned int flags, bool enable, UserEvents::SENDER_ID sender)
    {
        DAT_1458d0780->EnableUserEvent(layerID, flags, enable, sender);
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
void FUN_140ae2a20();
BSTEventSource<HoursPassed::Event>* FUN_1412b1920();
extern UIThreadState* DAT_145aa4278;
extern PlayerCharacter* DAT_145aa4388;
extern UIMessageQueue* DAT_1458d0ac8;
extern const int DAT_143809d58;
extern float DAT_145b5b6d0;
extern __declspec(thread) MemoryContext DAT_146a8c9c0;
}

class ScopedMemoryContext
{
    MemoryContext previousContext;

public:
    explicit ScopedMemoryContext(MemoryContext context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~ScopedMemoryContext() { DAT_146a8c9c0 = previousContext; }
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

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSGFxShaderFXTarget;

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
            elapsedSeconds += DAT_145b5b6d0;
            if (elapsedSeconds >= 1.0f) {
                DAT_145aa4388->PlayerSleep();

                Scaleform::GFx::Value hours;
                menuObject.GetMember("hours", &hours);

                const int secondsPerHour = 3600;
                const int hoursRemaining = (DAT_145aa4388->sleepSecondsRemaining + secondsPerHour - 1) /
                                           secondsPerHour;
                if (hoursRemaining == 0) {
                    ScopedMemoryContext context(MemoryContext::kSleepWait);
                    elapsedSeconds = 0.0f;
                    waiting = false;
                    UIMessageQueue& queue = *DAT_1458d0ac8;
                    queue.AddMessage(InterfaceStrings::QSleepWaitMenu(), kHide);

                    HoursPassed::Event event = { sleeping };
                    FUN_1412b1920()->Notify(event);
                } else if (hours.GetInt() > hoursRemaining) {
                    elapsedSeconds = 0.0f;
                    const Scaleform::GFx::Value hoursDelta(-1);
                    menuObject.Invoke("ModifyHours", nullptr, &hoursDelta, 1);
                    UpdateCurrentTime();

                    HoursPassed::Event event = { sleeping };
                    FUN_1412b1920()->Notify(event);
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
        menuObject.SetMember("hours", Scaleform::GFx::Value(DAT_143809d58));
        {
            const Scaleform::GFx::Value sleepMode(sleeping);
            menuObject.Invoke("SetSleeping", nullptr, &sleepMode, 1);
        }
        break;
    case kHide:
        if (waiting) {
            DAT_145aa4388->InterruptSleep();
            UIUtils::PlayMenuSound(InterfaceStrings::QSoundMenuCancel().QString());
        }
        FUN_140ae2a20();
        if (!sleeping && BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::IsValid(bed) &&
            !inputLayer.get()) {
            DAT_1458d0780->AllocateNewLayer(inputLayer, "Waiting for wait menu");
            inputLayer->EnableUserEvent(UserEvents::kActivate, false, UserEvents::kDefaultSender);
        }
        break;
    default:
        if (GetCurrentThreadId() == DAT_145aa4278->threadID) {
            result = IMenu::ProcessMessage(message);
        }
        break;
    }
    return result;
}
}   // namespace f4m_1412b0f40
