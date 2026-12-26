// src/f4staging/f4blk_140be0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x140be9500
namespace f4m_140be9500 {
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

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QVertibirdMenu();
}
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QVertibirdMode();
}

// The menu shown while the player rides a vertibird.  src: PC_PDB_2019 (class name)
class VertibirdMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    VertibirdMenu(const UIMessage& arMessage);
    virtual ~VertibirdMenu();
};

// Builds the vertibird menu: its movie, the HUD mode, the shaded filter holder and the button bar.
// src: PC_PDB_2019 0x140be9500
VertibirdMenu::VertibirdMenu(const UIMessage&)
{
    menuFlags |= 0x84c800;
    inputContext = 29;
    const char* name = InterfaceStrings::QVertibirdMenu().QString();
    DAT_1458de410->LoadMovie(*this, uiMovie, name, "root1", Scaleform::GFx::Movie::kExactFit, 0.0f);
    SetMenuHUDMode(HUDMode::QVertibirdMode());
    BSGFxObject::make_unique_ptr(filterHolder, menuObj);
    BSGFxShaderFXTarget& menu = *filterHolder;
    menu.CreateAndSetFiltersToHUD(kGameplayHUDColor, DAT_142c48d60);
    shaderFXObjects.push_back(filterHolder.get());
    SetUpButtonBar(menu, "ButtonHintBar_mc", kGameplayHUDColor);
}
}   // namespace f4m_140be9500

// @f4 0x140be9660
namespace f4m_140be9660 {
struct MountPtr {
    __int64 m_p;
    ~MountPtr();
};

struct RefObj {
    virtual void f0();
    virtual void f1();
    long m_count;
};

inline MountPtr::~MountPtr()
{
    void* p = (void*)m_p;
    if (p != 0) {
        RefObj* ref = (RefObj*)((uint8_t*)p + 0x20);
        long n = _InterlockedDecrement(&ref->m_count);
        if ((n & 0x3ff) == 0)
            ref->f1();
    }
}

extern void* DAT_145aa4388;

unsigned char FUN_140e0f2c0(__int64, __int64);
unsigned char FUN_140e49f10(__int64);
void FUN_1420b9c80(__int64, __int64, __int64);
void FUN_1420d05e0(__int64, __int64, const char*, __int64, unsigned char);

void FUN_140be9660(__int64 a0, __int64 a1)
{
    struct { __int64 q[3]; } lframe;
    __int64 v1005, v1006, v1038;
    unsigned int v1007;
    unsigned char v1012, v1026, v1041, t13;

    if (*(int*)((char*)a1 + 48) == 0) {
        MountPtr spmount;
        v1005 = (__int64)DAT_145aa4388;
        v1006 = (__int64)&spmount;
        v1007 = 0;
        spmount.m_p = (__int64)v1007;
        v1012 = FUN_140e0f2c0(v1005, v1006);
        if (v1012 != 0) {
            v1026 = FUN_140e49f10(spmount.m_p);
            *(unsigned char*)((char*)&lframe + 16) = (unsigned char)(v1026 == 0);
            *(__int64*)((char*)&lframe) = (__int64)v1007;
            *(int*)((char*)&lframe + 8) = 2;
            v1038 = (__int64)&lframe;
            v1041 = (unsigned char)(((*(int*)((char*)a0 + 40)) & 0x8f) == 10);
            FUN_1420d05e0(*(__int64*)((char*)a0 + 32), *(__int64*)((char*)a0 + 48), "canLand", v1038, v1041);
            t13 = (unsigned char)((*(unsigned int*)((char*)&lframe + 8) >> 6) & 1);
            if (t13 != 0) {
                FUN_1420b9c80(*(__int64*)((char*)&lframe), (__int64)&lframe, *(__int64*)((char*)&lframe + 16));
                *(__int64*)((char*)&lframe) = (__int64)v1007;
            }
            *(int*)((char*)&lframe + 8) = (int)v1007;
        }
    }
}
}   // namespace f4m_140be9660

// @f4 0x140be9c30
namespace f4m_140be9c30 {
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
class VertibirdMenu : public IMenu {
public:
    // VertibirdMenu::VertibirdMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    VertibirdMenu* FUN_140be9500(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pVertibirdMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a VertibirdMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<VertibirdMenu, &g_pVertibirdMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0xE0);  // sizeof(VertibirdMenu)
    if (memory) {
        return static_cast<VertibirdMenu*>(memory)->FUN_140be9500(message);
    }
    return 0;
}
}   // namespace f4m_140be9c30

// @f4 0x140be9f00
namespace f4m_140be9f00 {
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
class VignetteMenu : public IMenu {
public:
    // VignetteMenu::VignetteMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    VignetteMenu* FUN_140be9cb0(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pVignetteMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a VignetteMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<VignetteMenu, &g_pVignetteMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0xE8);  // sizeof(VignetteMenu)
    if (memory) {
        return static_cast<VignetteMenu*>(memory)->FUN_140be9cb0(message);
    }
    return 0;
}
}   // namespace f4m_140be9f00
