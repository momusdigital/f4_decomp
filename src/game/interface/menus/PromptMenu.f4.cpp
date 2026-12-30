// Functions of game/interface/menus/PromptMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <cstdint>
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/NiColor.h"
#include "BSTEventSink.h"
#include "shared/BSTValueEventSink.h"
#include "shared/BSTOptional.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/IPromptMenuRequest.h"
#include "types/BSFixedStringCS.h"
#include "types/IUIMessageData.h"
#include "types/SaveLoadMessageStringEvent.h"

// @f4 0x140ba8b40  game/interface/menus/PromptMenu.cpp:63
namespace ns_PromptMenu_ctor {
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
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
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
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    // src: PC_PDB_2019 (bound name)
    uint32_t Add(const T& item);

    Allocator allocator;
    BSTArrayBase base;
};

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
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(0) {}
    T* ptr;
};
// What the prompt menu was asked to show.  src: PC_PDB_2019 (class name)

// A timer counted down by hand.  src: PC_PDB_2019 (class name); layout src: reasoned
class ManualCountdownTimer {
public:
    ManualCountdownTimer() : remaining(0), running(false) {}
    uint64_t remaining;
    bool running;
};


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
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, name, "root1", Scaleform::GFx::Movie::kExactFit, 0.0f);
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenCloseEventSource.RegisterSink(this);
    BSGFxObject::make_unique_ptr(filterHolder, MenuObj, "PromptMenuPanel_mc.MessageHolder_mc");
    filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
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
}   // namespace ns_PromptMenu_ctor

// @f4 0x140ba8de0  game/interface/menus/PromptMenu.cpp:98
namespace ns_PromptMenu_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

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

extern SaveLoadMessageStringEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;


// Sink that caches the latest value of a value event.  src: RTTI
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink() {
        if (BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent) {
            BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent->UnregisterSink(this);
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
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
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
class BSGFxShaderFXTarget;
class ButtonHintBar;
class GameMenuBase : public IMenu {
protected:
    virtual ~GameMenuBase();

public:
    BSTArrayHeapAllocator shaderFXObjectsAllocator;
    BSTArrayBase shaderFXObjectsBase;
    BSGFxShaderFXTarget* filterHolder;
    ButtonHintBar* pButtonHintBar_mc__Myptr;
    void* CachedColorFXInfosA_pBuffer;
    void* unkA0;
    void* unkA8;
    void* CachedBackgroundFXInfosA_pBuffer;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* MenuHUDMode_AlignedBuffer;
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

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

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
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenCloseEventSource.UnregisterSink(this);
}
}   // namespace ns_PromptMenu_dtor

// @f4 0x140ba8f30  game/interface/menus/PromptMenu.cpp:106
namespace ns_PromptMenu_ProcessMessage {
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
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;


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
            Scaleform::GFx::Value arg(spRequestObj->message.QString());
            menuObj.SetMember("message", arg);
            // The timer counts whole milliseconds.
            float time = static_cast<float>(static_cast<unsigned int>(spRequestObj->duration * 1000.0f)) * 0.001f;
            DisplayTimer.running = true;
            DisplayTimer.timeLeft = time;
            DisplayTimer.duration = time;
            UpdateVisibility();
        } else {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings::QPromptMenu(), kMessage_Hide);
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_PromptMenu_ProcessMessage

// @f4 0x140ba91f0  game/interface/menus/PromptMenu.cpp:190
namespace ns_PromptMenu_Call {
class PromptMenu;
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* data);
    };

    ObjectInterface* objectInterface;
    uint32_t type;
    union {
        const char* str;
        const char** managedStr;
        void* data;
    };

    bool IsManaged() const {
        return ((type >> 6) & 1) != 0;
    }

    const char* GetString() const {
        if (IsManaged()) {
            return *managedStr;
        }
        return str;
    }

    __forceinline void SetString(const char* s) {
        if (IsManaged()) {
            objectInterface->ObjectRelease(this, data);
            objectInterface = nullptr;
        }
        type = 6;
        str = s;
    }
};

struct Params {
    Value* retVal;
    uint8_t pad08[0x18];
    Value* args;
    uint32_t argCount;
    uint32_t pad2C;
    uint32_t userData;
};
}
}

class BSFixedStringCS {
public:
    const char* data;
    BSFixedStringCS(const char* s);
    ~BSFixedStringCS();
};

class DynamicMemoryManagementPol {
public:
    char* data;
    uint16_t size;
    uint16_t capacity;
    DynamicMemoryManagementPol() : data(nullptr), size(0), capacity(0) {}
    ~DynamicMemoryManagementPol();
};

template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    const char* c_str() const {
        return this->data ? this->data : "";
    }
};

namespace UIUtils {
bool GetButtonHTMLFromUserEvent(const BSFixedStringCS& eventName, BSStringT<char, -1, DynamicMemoryManagementPol>& outHTML, uint32_t device);
}

extern "C" uint32_t S3_PromptMenu;
extern "C" BSStringT<char, -1, DynamicMemoryManagementPol> strtemp;
extern "C" void atexit_PromptMenu_Call_strtemp();
extern "C" int atexit(void (*func)());

void PromptMenu_Call(PromptMenu* self, Scaleform::GFx::Params& params) {
    if (params.userData == 0 && params.argCount == 1 && (params.args[0].type & 0x8F) == 6) {
        if ((S3_PromptMenu & 1) == 0) {
            S3_PromptMenu |= 1;
            strtemp.data = nullptr;
            strtemp.size = 0;
            strtemp.capacity = 0;
            atexit(atexit_PromptMenu_Call_strtemp);
        }
        BSFixedStringCS strinput(params.args[0].GetString());
        UIUtils::GetButtonHTMLFromUserEvent(strinput, strtemp, 0);
        params.retVal->SetString(strtemp.c_str());
    }
}
}   // namespace ns_PromptMenu_Call

// @f4 0x140ba93f0  game/interface/menus/PromptMenu.cpp:150
namespace ns_PromptMenu_UpdateVisibility {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

class RefHandle
{
public:
    RefHandle(const RefHandle& other)
    {
        BSFixedStringCS_ctor_2(other);
    }
    ~RefHandle()
    {
        BSFixedStringCS_dtor();
    }

    void BSFixedStringCS_ctor_2(const RefHandle& other);
    void BSFixedStringCS_dtor();

    void* ptr;
};

struct PendingRequest
{
    RefHandle target;
    BSFixedString name;
};

template <class T>
struct Optional
{
    Optional(const Optional& other) :
        engaged(false)
    {
        if (other.engaged) {
            new (storage) T(other.Get());
            engaged = true;
        }
    }
    ~Optional()
    {
        if (engaged) {
            Get().~T();
        }
    }

    T& Get() { return *reinterpret_cast<T*>(storage); }
    const T& Get() const { return *reinterpret_cast<const T*>(storage); }

    union {
        char storage[sizeof(T)];
        void* alignment;
    };
    bool engaged;
};

struct RequestState
{
    Optional<PendingRequest> request;
    bool flag;
};

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock& a_lock) :
        lock(&a_lock)
    {
        lock->Lock();
    }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

bool UI_GetMenuOpen_BSTArray(void* manager, void* key);
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class PromptMenu
{
public:
    void IMenu_SetMenuCanBeVisible(bool idle);
    void PromptMenu_UpdateVisibility();

    RequestState GetRequestState()
    {
        BSAutoLock guard(lock);
        return state;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t OverridingMenusA_pBuffer;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t spRequestObj;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    RequestState state;
    BSSpinLock lock;
};

void PromptMenu::PromptMenu_UpdateVisibility()
{
    const bool idle = !UI_GetMenuOpen_BSTArray(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, &OverridingMenusA_pBuffer) && !GetRequestState().request.engaged;
    IMenu_SetMenuCanBeVisible(idle);
}
}   // namespace ns_PromptMenu_UpdateVisibility

// @f4 0x140ba9540  game/interface/menus/PromptMenu.cpp:47
namespace ns_nsPromptMenu_ShowMenu {
extern char MemoryManager_Instance_cbuffer[];        // memory manager storage
extern uint32_t MemoryManager_Instance_uiinitFence;      // memory manager init fence

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiBytes, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

namespace InterfaceStrings {
const BSFixedString& QPromptMenu();
}

enum UI_MESSAGE_TYPE {
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1
};


class IPromptMenuRequest {
public:
    virtual ~IPromptMenuRequest();

    BSIntrusiveRefCounted refCounted;   // 0x08
    BSFixedString strPromptInput;       // 0x10
    BSFixedString strPromptMessage;     // 0x18
    float MessageDurationSecs;          // 0x20
    bool bUseHeldInput;                 // 0x24
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->refCounted.uiRefCount));
    }

    T* pPtr;
};

class UIMessage {
protected:
    UIMessage();

public:
    virtual ~UIMessage();

    BSFixedString strMenu;              // 0x08
    UI_MESSAGE_TYPE eType;              // 0x10
};

class PromptMenuData : public UIMessage {
public:
    PromptMenuData(IPromptMenuRequest* apRequest) : spRequest(apRequest) {}
    virtual ~PromptMenuData();

    static void* operator new(size_t auiBytes) { return MemoryManager::GetSingleton().Allocate(auiBytes, 0, false); }
    static void operator delete(void* apMemory);

    BSTSmartPointer<IPromptMenuRequest> spRequest;  // 0x18
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& arpData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace nsPromptMenu {

// src: PC_PDB_2019 0x140ba9540
void ShowMenu(IPromptMenuRequest* apRequestObj)
{
    if (apRequestObj) {
        std::unique_ptr<UIMessage> pdata(new PromptMenuData(apRequestObj));
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings::QPromptMenu(), UI_MESSAGE_SHOW, pdata);
    }
}

}
}   // namespace ns_nsPromptMenu_ShowMenu

// @f4 0x140ba9840  bsmenu/UIMessageQueue.h:69
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};

struct Object {
    virtual ~Object();
};

struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct Container {
    char field_000[8];
    SmallArray array;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(Object* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void UIMessageQueue_AddMessage_UIMessage(Container* self, void* source, int count, Object** objectSlot)
{
    SpinLockGuard guard(&self->lock);
    UIMessage_SetMenuAndType(*objectSlot, source, count);
    Object* object = *objectSlot;
    *objectSlot = 0;
    SmallArray* array = &self->array;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    Object** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<Object**>(&array->allocator.localData) : static_cast<Object**>(array->allocator.heapData);
    Object** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}

// @f4 0x140ba9db0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_PromptMenu_g_pPromptMenuNameA_CreateMenu {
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
class PromptMenu : public IMenu {
public:
    // PromptMenu::PromptMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    PromptMenu* PromptMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pPromptMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a PromptMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<PromptMenu, &g_pPromptMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x148);  // sizeof(PromptMenu)
    if (memory) {
        return static_cast<PromptMenu*>(memory)->PromptMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_PromptMenu_g_pPromptMenuNameA_CreateMenu

// @f4 0x142a8a180  game/interface/menus/PromptMenu.cpp:26
namespace ns_init_fPrompt_DurationSecs {
// src: PC_PDB_2019 0x142a8a180: fPrompt_DurationSecs. One definition, two functions: its dynamic initializer 0x142a8a180 and its atexit
// destructor 0x142bcfc40.
SettingT<INISettingCollection> fPrompt_DurationSecs("fPrompt_DurationSecs:Interface", 20.0f);
}   // namespace ns_init_fPrompt_DurationSecs

// @f4 0x142a8a1f0  game/interface/menus/PromptMenu.cpp:25
namespace ns_init_fPrompt_HoldDownSecs {
// src: PC_PDB_2019 0x142a8a1f0: fPrompt_HoldDownSecs. One definition, two functions: its dynamic initializer 0x142a8a1f0 and its atexit
// destructor 0x142bcfc80.
SettingT<INISettingCollection> fPrompt_HoldDownSecs("fPrompt_HoldDownSecs:Interface", 0.3f);
}   // namespace ns_init_fPrompt_HoldDownSecs

// @f4 0x142bcfc40
namespace ns_atexit_fPrompt_DurationSecs {
// src: PC_PDB_2019 0x142a8a180: fPrompt_DurationSecs. One definition, two functions: its dynamic initializer 0x142a8a180 and its atexit
// destructor 0x142bcfc40.
SettingT<INISettingCollection> fPrompt_DurationSecs("fPrompt_DurationSecs:Interface", 20.0f);
}   // namespace ns_atexit_fPrompt_DurationSecs

// @f4 0x142bcfc80
// src: PC_PDB_2019 0x142a8a1f0: fPrompt_HoldDownSecs. One definition, two functions: its dynamic initializer 0x142a8a1f0 and its atexit
// destructor 0x142bcfc80.
SettingT<INISettingCollection> fPrompt_HoldDownSecs("fPrompt_HoldDownSecs:Interface", 0.3f);
