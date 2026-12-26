// src/f4staging/f4blk_140ba0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140ba8b40
namespace f4m_140ba8b40 {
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

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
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
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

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

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QPromptMenu();
    const BSFixedString& QBarterMenu();
    const BSFixedString& QBookMenu();
    const BSFixedString& QContainerMenu();
    const BSFixedString& QCookingMenu();
    const BSFixedString& QDialogueMenu();
    const BSFixedString& QExamineMenu();
    const BSFixedString& QFavoritesMenu();
    const BSFixedString& QLevelUpMenu();
    const BSFixedString& QLooksMenu();
    const BSFixedString& QMultiActivateMenu();
    const BSFixedString& QPauseMenu();
    const BSFixedString& QPipboyMenu();
    const BSFixedString& QSitWaitMenu();
    const BSFixedString& QSleepWaitMenu();
    const BSFixedString& QSPECIALMenu();
    const BSFixedString& QTerminalMenu();
    const BSFixedString& QVATSMenu();
    const BSFixedString& QVertibirdMenu();
    const BSFixedString& QWorkshopMenu();
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    // src: PC_PDB_2019 (bound name)
    uint32_t Add(const T& item);

    Allocator allocator;
    BSTArrayBase base;
};

class MenuOpenCloseEvent;
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The menu system.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu event source at +18)
class UI {
public:
    uint8_t pad00[0x18];
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;   // +18
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* DAT_1458d0898;

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    T* ptr;
};
// What the prompt menu was asked to show.  src: PC_PDB_2019 (class name)
class IPromptMenuRequest;

// A timer counted down by hand.  src: PC_PDB_2019 (class name); layout src: reasoned
class ManualCountdownTimer {
public:
    ManualCountdownTimer() : remaining(0), running(false) {}
    uint64_t remaining;
    bool running;
};

// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[0x30];
};
class SaveLoadMessageStringEvent;

// The menu that asks the player a question.  src: PC_PDB_2019 (class name, bases and field names)
class PromptMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    PromptMenu(const UIMessage& arMessage);
    virtual ~PromptMenu();

    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;     // +E8
    BSTSmartPointer<IPromptMenuRequest> spRequestObj;                   // +100
    ManualCountdownTimer DisplayTimer;                                   // +108
    BSTValueEventSink<SaveLoadMessageStringEvent> SaveLoadMessage;      // +118
};

// Builds the prompt menu: its movie, the menu events, the shaded message holder, and the menus that override it.
// src: PC_PDB_2019 0x140ba8b40
PromptMenu::PromptMenu(const UIMessage&)
{
    uiMenuFlags |= 0x84c800;
    ucDepthPriority = 5;
    const char* name = InterfaceStrings::QPromptMenu().QString();
    DAT_1458de410->LoadMovie(*this, pUIMovie, name, "root1", Scaleform::GFx::Movie::kExactFit, 0.0f);
    DAT_1458d0898->menuOpenCloseEventSource.RegisterSink(this);
    BSGFxObject::make_unique_ptr(filterHolder, MenuObj, "PromptMenuPanel_mc.MessageHolder_mc");
    filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(filterHolder.get());
    OverridingMenusA.Add(InterfaceStrings::QBarterMenu());
    OverridingMenusA.Add(InterfaceStrings::QBookMenu());
    OverridingMenusA.Add(InterfaceStrings::QContainerMenu());
    OverridingMenusA.Add(InterfaceStrings::QCookingMenu());
    OverridingMenusA.Add(InterfaceStrings::QDialogueMenu());
    OverridingMenusA.Add(InterfaceStrings::QExamineMenu());
    OverridingMenusA.Add(InterfaceStrings::QFavoritesMenu());
    OverridingMenusA.Add(InterfaceStrings::QLevelUpMenu());
    OverridingMenusA.Add(InterfaceStrings::QLooksMenu());
    OverridingMenusA.Add(InterfaceStrings::QMultiActivateMenu());
    OverridingMenusA.Add(InterfaceStrings::QPauseMenu());
    OverridingMenusA.Add(InterfaceStrings::QPipboyMenu());
    OverridingMenusA.Add(InterfaceStrings::QSitWaitMenu());
    OverridingMenusA.Add(InterfaceStrings::QSleepWaitMenu());
    OverridingMenusA.Add(InterfaceStrings::QSPECIALMenu());
    OverridingMenusA.Add(InterfaceStrings::QTerminalMenu());
    OverridingMenusA.Add(InterfaceStrings::QVATSMenu());
    OverridingMenusA.Add(InterfaceStrings::QVertibirdMenu());
    OverridingMenusA.Add(InterfaceStrings::QWorkshopMenu());
}
}   // namespace f4m_140ba8b40

// @f4 0x140ba8de0
namespace f4m_140ba8de0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Pooled string handle.  src: modding community
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// Case-sensitive pooled string handle.  src: modding community
class BSFixedStringCS {
public:
    ~BSFixedStringCS();

    const char* data;
};

class MenuOpenCloseEvent;
class KillSDMEvent;

// The value event sent with a save/load message.  src: RTTI
class SaveLoadMessageStringEvent {
public:
    BSFixedStringCS messageID;
    BSFixedString message;
};

// Event sink interface.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// An event source: lock and the sink lists.  src: modding community
template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);

    BSSpinLock lock;
    BSTArrayHeapAllocator sinksAllocator;
    BSTArrayBase sinksBase;
    BSTArrayHeapAllocator pendingRegistersAllocator;
    BSTArrayBase pendingRegistersBase;
    BSTArrayHeapAllocator pendingUnregistersAllocator;
    BSTArrayBase pendingUnregistersBase;
    bool notifying;
};

// Registers the global event source as a singleton.
class EventSourceSingleton {
public:
    uint8_t unk08;
};

// The global source of save/load message events.  src: RTTI
class SaveLoadMessageStringEventSource : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<SaveLoadMessageStringEvent> {
public:
    int ProcessEvent(const KillSDMEvent& event, void* source);
};

extern SaveLoadMessageStringEventSource* DAT_145a64380;

// A value kept in place, constructed on demand.
template <class T>
class BSTOptional {
public:
    ~BSTOptional() {
        if (initialized) {
            reinterpret_cast<T*>(storage)->~T();
            initialized = false;
        }
    }

    uint64_t storage[sizeof(T) / sizeof(uint64_t)];
    bool initialized;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink() {
        if (DAT_145a64380) {
            DAT_145a64380->UnregisterSink(this);
        }
    }
    int ProcessEvent(const Event& event, void* source);

    BSTOptional<Event> optionalValue;
    bool eventRequested;
    BSSpinLock dataLock;
};

// Interface of a prompt request; intrusively reference counted.  src: PC_PDB_2019
class IPromptMenuRequest {
public:
    virtual ~IPromptMenuRequest();

    volatile long refCount;
};

// Smart pointer releasing its object when the last reference goes.  src: PC_PDB_2019
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    T* ptr;
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>.
template <class T>
class BSTArray {
public:
    ~BSTArray() {
        T* items = static_cast<T*>(allocator.data);
        if (items) {
            uint32_t count = base.size;
            if (count) {
                for (uint64_t i = count; i != 0; --i) {
                    items->~T();
                    ++items;
                }
            }
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A countdown advanced by hand.  src: PC_PDB_2019
class ManualCountdownTimer {
public:
    float countdown;
    float duration;
    uint64_t unk08;
};

// Scaleform callback interface.  src: RTTI
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    void* unk08;
};

// Input event receiver.  src: RTTI
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};

// Base of every menu.  src: modding community
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual ~IMenu();

    void* menuObjUnk20;
    void* menuObjUnk28;
    void* menuObjUnk30;
    void* menuObjUnk38;
    void* uiMovie;
    BSFixedString* customRendererName;
    BSFixedString* menuName;
    uint32_t menuFlags;
    uint32_t advanceWithoutRenderCount;
    bool passesTopMenuTest;
    bool menuCanBeVisible;
    bool hasQuadsForCustomRenderer;
    bool hasDoneFirstAdvanceMovie;
    uint32_t depthPriority;
    uint32_t inputContext;
};

// Base of the game's own menus.  src: modding community
class GameMenuBase : public IMenu {
protected:
    virtual ~GameMenuBase();

public:
    BSTArrayHeapAllocator shaderFXObjectsAllocator;
    BSTArrayBase shaderFXObjectsBase;
    void* filterHolder;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
};

// The UI manager; its menu open/close event source.  src: modding community
class UI {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    BSTEventSource<MenuOpenCloseEvent> menuOpenCloseEventSource;
};

extern UI* DAT_1458d0898;

// The yes/no prompt menu.  src: PC_PDB_2019
class PromptMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual ~PromptMenu();
    int ProcessEvent(const MenuOpenCloseEvent& event, void* source);

    BSTArray<BSFixedString> OverridingMenusA;
    BSTSmartPointer<IPromptMenuRequest> spRequestObj;
    ManualCountdownTimer DisplayTimer;
    BSTValueEventSink<SaveLoadMessageStringEvent> SaveLoadMessage;
};

// src: PC_PDB_2019 0x140ba8de0
PromptMenu::~PromptMenu()
{
    DAT_1458d0898->menuOpenCloseEventSource.UnregisterSink(this);
}
}   // namespace f4m_140ba8de0

// @f4 0x140ba8f30
namespace f4m_140ba8f30 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
    };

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
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        const char* pString;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's case-sensitive shared string.  src: PC_PDB_2019 (class name)
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 (bound name)
    const char* QString() const;
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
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

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QPromptMenu();
}

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;


// What a prompt shows.  src: PC_PDB_2019 (class name); layout src: reasoned (the fields the menu reads)
class IPromptMenuRequest {
public:
    uint8_t pad00[0x18];
    BSFixedStringCS message;      // +18
    float duration;               // +20
};

// A timer counted down by hand.  src: PC_PDB_2019 (class name); layout src: reasoned
struct ManualCountdownTimer {
    float timeLeft;               // +00
    float duration;               // +04
    bool running;                 // +08
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
    uint8_t pad40[0x30];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
public:
    uint8_t pad70[0x70];
};

// The menu that shows a timed prompt.  src: PC_PDB_2019 (class name); layout src: reasoned
class PromptMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

private:
    // src: PC_PDB_2019 (bound names)
    void AcquireRequestObject(UIMessage& arMessage);
    void UpdateVisibility();

public:
    uint8_t padE0[0x20];                     // +E0: the BSTEventSink<MenuOpenCloseEvent> base, OverridingMenusA
    IPromptMenuRequest* spRequestObj;        // +100 (a BSTSmartPointer in the game)
    ManualCountdownTimer DisplayTimer;       // +108
};

// Handles a message to the prompt menu: opening or reopening it takes the prompt request, shows its message and
// starts its timer; without a request the menu asks to be closed.
// src: PC_PDB_2019 0x140ba8f30
UI_MESSAGE_RESULTS PromptMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
    case kMessage_Reshow:
        AcquireRequestObject(arMessage);
        if (spRequestObj) {
            Scaleform::GFx::Value message(spRequestObj->message.QString());
            menuObj.SetMember("message", message);
            // The timer counts whole milliseconds.
            float time = static_cast<float>(static_cast<unsigned int>(spRequestObj->duration * 1000.0f)) * 0.001f;
            DisplayTimer.running = true;
            DisplayTimer.timeLeft = time;
            DisplayTimer.duration = time;
            UpdateVisibility();
        } else {
            UIMessageQueue* queue = DAT_1458d0ac8;
            queue->AddMessage(InterfaceStrings::QPromptMenu(), kMessage_Hide);
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace f4m_140ba8f30
