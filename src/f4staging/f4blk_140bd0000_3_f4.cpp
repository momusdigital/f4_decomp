// src/f4staging/f4blk_140bd0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x140bd3a50
namespace f4m_140bd3a50 {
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
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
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

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QVATS();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void FUN_140ae1ff0(const HUDModeType& mode);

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

namespace VATSMenuPrivate {
// The VATS menu's movie object.  src: PC_PDB_2019 (class name)
class VatsMenuObj : public BSGFxShaderFXTarget {
};
}

// The VATS menu.  src: PC_PDB_2019 (class name, bases and field name)
class VATSMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    VATSMenu(const UIMessage& arMessage);
    virtual ~VATSMenu();

    std::unique_ptr<VATSMenuPrivate::VatsMenuObj> pVatsMenuObj;   // +E8
};

// Builds the VATS menu: the HUD's VATS mode, its movie and movie object, kept with the shaded objects, the button
// bar, and the menu events.
// src: PC_PDB_2019 0x140bd3a50
VATSMenu::VATSMenu(const UIMessage&)
{
    MemoryContextScope context(66);
    menuFlags |= 0x818400;
    inputContext = 13;
    depthPriority = 6;
    FUN_140ae1ff0(HUDMode::QVATS());
    DAT_1458de410->LoadMovie(*this, uiMovie, "VATSMenu", "root1.MenuInstance", Scaleform::GFx::Movie::kExactFit, 0.0f);
    BSGFxObject::make_unique_ptr(pVatsMenuObj, *uiMovie.pObject);
    shaderFXObjects.Add(pVatsMenuObj.get());
    SetUpButtonBar(*pVatsMenuObj, "ButtonHintInstance", kGameplayHUDColor);
    DAT_1458d0898->menuOpenCloseEventSource.RegisterSink(this);
}
}   // namespace f4m_140bd3a50

// @f4 0x140bd3fe0
namespace f4m_140bd3fe0 {
// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_ScaleformEvent = 5,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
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

class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        float f;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QPauseMenu();
    const BSFixedString& QFavoritesMenu();
    const BSFixedString& QPipboyMenu();
}

// The menu system.  src: PC_PDB_2019 (class name)
class UI {
public:
    // src: PC_PDB_2019 (bound name)
    bool GetMenuOpen(const BSFixedString& menu);
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* DAT_1458d0898;
// The menu system.  src: reasoned
inline UI* GetUI() { return DAT_1458d0898; }

// The Pip-Boy.  src: PC_PDB_2019 (class name); layout src: reasoned (the three states the VATS menu checks)
class PipboyManager {
public:
    uint8_t pad00[0x1a8];
    unsigned int unknown1A8;         // +1A8
    uint8_t pad1AC[0x1a];
    bool unknown1C6;                 // +1C6
    bool unknown1C7;                 // +1C7
};
// The Pip-Boy singleton.  src: PC_PDB_2019 (PipboyManager* pinstanceS)
extern PipboyManager* DAT_1459d9dd0;

class TESObjectREFR;
class TESForm;

// Instance data of an object (a weapon's own values).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// virtual destructor, the count at +8)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;           // +08
};

// A weapon's own values.  src: PC_PDB_2019 (class name); layout src: reasoned (the flags at +110)
class TESObjectWEAP {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        uint8_t pad10[0x100];
        unsigned int flags;           // +110
    };
    uint8_t pad00[0x2a8];
    unsigned int flags;               // +2A8, the form's own instance data
};

// A pointer that keeps its object alive with the object's own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pointer;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
    T* pointer;
};

// A form with its instance data.  src: PC_PDB_2019 (class name); layout src: reasoned (16 bytes)
template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

// Which hand's equipment.  src: PC_PDB_2019 (class name)
class BGSEquipIndex {
public:
    unsigned int index;
};
// The default equip index.  src: reasoned
extern BGSEquipIndex DAT_1458e2998;

// Ammunition.  src: PC_PDB_2019 (class name)
class TESAmmo {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetReloadsWithAmmoRef(const TESAmmo* ammo);
};

// An actor.  src: PC_PDB_2019 (class name)
class Actor {
public:
    // src: PC_PDB_2019 (bound names)
    bool PerformAction(unsigned int action, TESObjectREFR* target);
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    TESAmmo* GetCurrentAmmo(BGSEquipIndex index) const;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex index) const;
};
// The player.  src: reasoned
extern Actor* DAT_145aa4388;

// The game's default objects.  src: PC_PDB_2019 (enum name)
enum DEFAULT_OBJECT {
    kDefaultObject_ActionReload = 0x6c,   // src: reasoned
};
// src: PC_PDB_2019 (namespace name)
namespace ActionInput {
    // src: PC_PDB_2019 (enum name)
    enum ACTIONPRIORITY {
        kPriority_Queue = 2,              // src: reasoned
    };
}

// The player's controls.  src: PC_PDB_2019 (class name)
class PlayerControls {
public:
    // src: PC_PDB_2019 (bound name)
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* DAT_1459da218;

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 (bound name)
    void Clear(bool freeMemory);
};

// The VATS menu's own parts.  src: PC_PDB_2019 (namespace name)
namespace VATSMenuPrivate {
    // A target VATS can pick.  src: PC_PDB_2019 (struct name)
    struct PotentialVATSTarget;

    // What the menu's states lead to.  src: reasoned (24-byte records, the state's kind at +4)
    struct MenuStateInfo {
        int unknown00;
        int kind;
        uint8_t pad08[0x10];
    };

    // The menu's states.  src: PC_PDB_2019 (enum name)
    enum MenuStateIndex {
        kState_Open = 0,      // src: reasoned
        kState_Close = 6,     // src: reasoned
        kState_CloseFromTarget = 7,  // src: reasoned
    };

    // The VATS menu's movie object.  src: PC_PDB_2019 (class name); layout src: reasoned
    class VatsMenuObj {
    public:
        // src: PC_PDB_2019 (bound names)
        void HandleMessage(UIMessage& message);
        void SetMenuState(MenuStateIndex state);

        uint8_t pad00[0x1238];
        int currentState;             // +1238
        uint8_t pad123C[0x390];
        bool unknown15CC;             // +15CC
    };
}
// The menu state records.  src: reasoned
extern const VATSMenuPrivate::MenuStateInfo DAT_142d273c0[];
// The targets VATS can pick.  src: reasoned
extern BSTArray<VATSMenuPrivate::PotentialVATSTarget, BSTArrayHeapAllocator> DAT_145a68fa8;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0xd8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

struct MenuOpenCloseEvent;

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The VATS menu.  src: PC_PDB_2019 (class name and layout)
class VATSMenu : public GameMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    std::unique_ptr<VATSMenuPrivate::VatsMenuObj> pVatsMenuObj;   // +E8
};

// Whether the message opens VATS on a target.  src: reasoned
__forceinline bool IsTargetMessage(UIMessage& message)
{
    if (message.QData() && static_cast<BSUIMessageData*>(message.QData())->data2.u == 4) {
        return true;
    }
    return false;
}

// Handles a message to the VATS menu: opening it (unless another menu or the Pip-Boy is busy), closing it (through
// its closing state, then a reload when the weapon is empty), and passing updates and movie events to its object.
// src: PC_PDB_2019 0x140bd3fe0
UI_MESSAGE_RESULTS VATSMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Update:
    case kMessage_ScaleformEvent:
        pVatsMenuObj->HandleMessage(arMessage);
        result = IMenu::ProcessMessage(arMessage);
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    case kMessage_Hide: {
        int state = pVatsMenuObj->currentState;
        if (DAT_142d273c0[state].kind != 8) {
            pVatsMenuObj->SetMenuState(state == 5 ? VATSMenuPrivate::kState_CloseFromTarget
                                                  : VATSMenuPrivate::kState_Close);
            result = kMessageResult_Ignore;
        } else if (state != 8) {
            result = kMessageResult_Ignore;
        } else {
            DAT_145a68fa8.Clear(true);
            DAT_145aa4388->PerformAction(0x6f, 0);
            BGSObjectInstanceT<TESObjectWEAP> weapon = DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
            if (DAT_145aa4388->GetCurrentAmmo(DAT_1458e2998) && DAT_145aa4388->GetCurrentAmmoCount(DAT_1458e2998) == 0
                && weapon.object
                && !(weapon.instanceData.pointer
                        ? static_cast<bool>((static_cast<TESObjectWEAP::InstanceData*>(weapon.instanceData.pointer)->flags >> 3) & 1)
                        : static_cast<bool>((weapon.object->flags >> 3) & 1))
                && !TESAmmo::GetReloadsWithAmmoRef(DAT_145aa4388->GetCurrentAmmo(DAT_1458e2998))) {
                DAT_1459da218->DoAction(kDefaultObject_ActionReload, ActionInput::kPriority_Queue);
            }
        }
        break;
    }
    case kMessage_Show:
        if (GetUI()->GetMenuOpen(InterfaceStrings::QPauseMenu())
            || GetUI()->GetMenuOpen(InterfaceStrings::QFavoritesMenu())
            || GetUI()->GetMenuOpen(InterfaceStrings::QPipboyMenu())
            || DAT_1459d9dd0->unknown1C6 || DAT_1459d9dd0->unknown1C7 || DAT_1459d9dd0->unknown1A8) {
            result = kMessageResult_Ignore;
            DAT_145a68fa8.Clear(true);
        } else {
            pVatsMenuObj->unknown15CC = IsTargetMessage(arMessage);
            pVatsMenuObj->SetMenuState(VATSMenuPrivate::kState_Open);
        }
        break;
    }
    return result;
}
}   // namespace f4m_140bd3fe0
