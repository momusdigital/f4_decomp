// Functions of game/interface/menus/CreditsMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "types/UIMessage.h"

// @f4 0x14126a1a0  game/interface/menus/CreditsMenu.cpp:39
namespace ns_CreditsMenu_ctor {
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

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


// The credits menu.  src: PC_PDB_2019 (class name and field names)
class CreditsMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    CreditsMenu(const UIMessage& arMessage);
    virtual ~CreditsMenu();

    std::unique_ptr<BSGFxShaderFXTarget> pCreditsContainer;   // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pBackground;         // +E8
};

// Builds the credits menu: its movie, the button bar, the list of credits shaded for the HUD, and a dark grey
// background.
// src: PC_PDB_2019 0x14126a1a0
CreditsMenu::CreditsMenu(const UIMessage&)
{
    menuFlags |= 0x28009;
    depthPriority = 15;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "CreditsMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, menuObj);
    BSGFxShaderFXTarget& menu = *filterHolder;
    SetUpButtonBar(menu, "ButtonHintBar_mc", kGameplayHUDColor);
    BSGFxObject::make_unique_ptr(pCreditsContainer, menu, "CreditsContainer");
    pCreditsContainer->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
    shaderFXObjects.push_back(pCreditsContainer.get());
    BSGFxObject::make_unique_ptr(pBackground, menu, "Background_mc");
    shaderFXObjects.push_back(pBackground.get());
    NiColor background(0.1f, 0.1f, 0.1f);
    pBackground->EnableShadedBackground(background, real_3f800000);
}
}   // namespace ns_CreditsMenu_ctor

// @f4 0x14126aa90  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu {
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
class CreditsMenu : public IMenu {
public:
    // CreditsMenu::CreditsMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    CreditsMenu* CreditsMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pCreditsMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a CreditsMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<CreditsMenu, &g_pCreditsMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xF0);  // sizeof(CreditsMenu)
    if (memory) {
        return static_cast<CreditsMenu*>(memory)->CreditsMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_CreditsMenu_g_pCreditsMenuNameA_CreateMenu

// @f4 0x142ac7cd0  game/interface/menus/CreditsMenu.cpp:23
namespace ns_init_sCreditsFile {
// src: PC_PDB_2019 0x142ac7cd0: sCreditsFile. One definition, two functions: its dynamic initializer 0x142ac7cd0 and its atexit
// destructor 0x142bf1100.
SettingT<INISettingCollection> sCreditsFile("sCreditsFile:Interface", "Interface/Credits.txt");
}   // namespace ns_init_sCreditsFile

// @f4 0x142bf1100
// src: PC_PDB_2019 0x142ac7cd0: sCreditsFile. One definition, two functions: its dynamic initializer 0x142ac7cd0 and its atexit
// destructor 0x142bf1100.
SettingT<INISettingCollection> sCreditsFile("sCreditsFile:Interface", "Interface/Credits.txt");
