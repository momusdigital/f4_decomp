// src/f4staging/f4blk_140bb0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x140bb80b0
namespace f4m_140bb80b0 {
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
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class ScopeMenu : public IMenu {
public:
    // ScopeMenu::ScopeMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    ScopeMenu* FUN_140bb6df0(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pScopeMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a ScopeMenu.  src: reasoned (the TMenuFactory shape; it constructs a ScopeMenu)
template <>
IMenu* TMenuFactory<ScopeMenu, &g_pScopeMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x100);  // sizeof(ScopeMenu)
    if (memory) {
        return static_cast<ScopeMenu*>(memory)->FUN_140bb6df0(message);
    }
    return 0;
}
}   // namespace f4m_140bb80b0

// @f4 0x140bb8780
namespace f4m_140bb8780 {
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
    Value() : pObjectInterface(0), Type(0) {}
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

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QSpecialMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void FUN_140ae1ff0(const HUDModeType& mode);

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_Menu = 3,
    };
}
// The map of the game's controls.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// A handle to a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// `anonymous namespace'::LoadValidChars  // src: PC_PDB_2019 0x140bba600 (the characters a name may use)
void FUN_140bba600();

// The menu that sets the player's S.P.E.C.I.A.L. and name.  src: PC_PDB_2019 (class name and field names)
class SPECIALMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    SPECIALMenu(const UIMessage& arMessage);
    virtual ~SPECIALMenu();

    bool bVirtualKeyboardPendingEvt;                              // +E0
    Scaleform::GFx::Value DataArray;                              // +E8
    BSSoundHandle hPerkSound;                                     // +108
    std::unique_ptr<BSGFxShaderFXTarget> pBackgroundBrackets_mc;  // +110
};

// Builds the S.P.E.C.I.A.L. menu: its input context and movie, the shaded filter holder and background, the button
// bar, the HUD mode and a viewport with a 5% margin; then loads the characters a name may use.
// src: PC_PDB_2019 0x140bb8780
SPECIALMenu::SPECIALMenu(const UIMessage&)
    : bVirtualKeyboardPendingEvt(false)
{
    uiMenuFlags |= 0x84184a9;
    DAT_1459da210->PushInputContext(UserEvents::kContext_Menu);
    DAT_1458de410->LoadMovie(*this, pUIMovie, "SPECIALMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kNoBorder, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, *pUIMovie.pObject, "root1.Menu_mc");
    filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(filterHolder.get());
    BSGFxObject::make_unique_ptr(pBackgroundBrackets_mc, *filterHolder, "Background_mc");
    pBackgroundBrackets_mc->EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    shaderFXObjects.push_back(pBackgroundBrackets_mc.get());
    SetUpButtonBar(*filterHolder, "ButtonHintBar_mc", kGameplayHUDColor);
    FUN_140ae1ff0(HUDMode::QSpecialMode());
    NiRect<float> viewport = { 0.05f, 0.95f, 0.05f, 0.95f };
    SetViewportRect(viewport);
    FUN_140bba600();
}
}   // namespace f4m_140bb8780

// @f4 0x140bb89a0
namespace f4m_140bb89a0 {
struct EventSource;
extern EventSource* DAT_1459da210;
void FUN_141b28690(EventSource* source, uint32_t type);
struct MenuTimer;
void FUN_141ac8110(MenuTimer* timer);
struct UIManager;
UIManager* FUN_140a50680();
void FUN_140ae2030(UIManager* manager);
struct ScaleformTexture;
void FUN_1420b9c80(void* data, ScaleformTexture* texture, void* allocator);
class IMenu;
void FUN_140b325a0(IMenu* menu);

struct ScaleformTexture {
    bool IsManaged() const { return (flags >> 6) & 1; }
    __forceinline void Clear() {
        if (IsManaged()) {
            FUN_1420b9c80(data, this, allocator);
            data = 0;
        }
        flags = 0;
    }
    __forceinline ~ScaleformTexture() { Clear(); }

    void* data;
    uint32_t flags;
    uint32_t unk0c;
    void* allocator;
    uint64_t unk18;
};

class OwnedObject {
public:
    virtual ~OwnedObject();
};

struct OwnedPointer {
    __forceinline ~OwnedPointer() {
        if (object) {
            delete object;
        }
    }

    OwnedObject* object;
};

class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    __forceinline virtual ~SWFToCodeFunctionHandler() {}

    uint64_t unk08;
};

class __declspec(novtable) BSInputEventUser {
public:
    __forceinline virtual ~BSInputEventUser() {}

    uint64_t unk18;
};

class __declspec(novtable) IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    __forceinline virtual ~IMenu() { FUN_140b325a0(this); }
    virtual void OnMenuStart();

    uint8_t unk20[0xc8];
};

class __declspec(novtable) GameMenuBase : public IMenu {
public:
    __forceinline virtual ~GameMenuBase() {}
    virtual void UpdateButtons();
};

class SPECIALMenu : public GameMenuBase {
public:
    __forceinline virtual ~SPECIALMenu() {
        FUN_141b28690(DAT_1459da210, 3);
        FUN_141ac8110(reinterpret_cast<MenuTimer*>(&timer));
        FUN_140ae2030(FUN_140a50680());
        texture.Clear();
    }

    ScaleformTexture texture;
    uint64_t timer;
    OwnedPointer owned;
};

// src: RTTI (SPECIALMenu dtor body, non-deleting)
void FUN_140bb89a0(SPECIALMenu* menu) {
    menu->SPECIALMenu::~SPECIALMenu();
}
}   // namespace f4m_140bb89a0

// @f4 0x140bb8a70
namespace f4m_140bb8a70 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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
    void SetString(const char* value)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = value;
    }
    void SetBoolean(bool value)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = value;
    }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool BValue;
        const char* pString;
        void* pData;
    } mValue;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The name part of a form.  src: PC_PDB_2019 (class name); virtual order src: reasoned (the name at slot 8)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    // The name.  src: modding community (CommonLibF4 TESFullName::GetFullName)
    virtual const char* GetFullName() const;
};

// The parts of an NPC form before its name.  src: reasoned (the name at +120)
class TESNPCHead {
public:
    virtual ~TESNPCHead();
    uint8_t pad08[0x118];
};

// An NPC form.  src: PC_PDB_2019 (class name)
class TESNPC : public TESNPCHead, public TESFullName {
};

// An actor.  src: PC_PDB_2019 (class name)
class Actor {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC* GetNPC() const;
};
// The player.  src: reasoned
extern Actor* DAT_145aa4388;

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void SetTextEntryMode(bool enabled);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The S.P.E.C.I.A.L. menu.  src: PC_PDB_2019 (class name and layout)
class SPECIALMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    bool bVirtualKeyboardPendingEvt;       // +E0
};

// Advances the S.P.E.C.I.A.L. menu: when the on-screen keyboard has closed, gives the movie the player's name and
// ends text entry.
// src: PC_PDB_2019 0x140bb8a70
void SPECIALMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    if (bVirtualKeyboardPendingEvt) {
        Scaleform::GFx::Value args[2];
        args[0].SetString(DAT_145aa4388->GetNPC()->GetFullName());
        args[1].SetBoolean(true);
        menuObj.Invoke("onVirtualKeyboardResult", 0, args, 2);
        DAT_1459da210->SetTextEntryMode(false);
        bVirtualKeyboardPendingEvt = false;
    }
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace f4m_140bb8a70
