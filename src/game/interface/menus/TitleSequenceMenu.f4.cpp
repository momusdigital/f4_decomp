// Functions of game/interface/menus/TitleSequenceMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <ctype.h>
#include <string.h>
#include "shared/IMenu.h"
#include "BSFixedString.h"

// @f4 0x1412b4ce0  game/interface/menus/TitleSequenceMenu.cpp:39
namespace ns_TitleSequenceMenu_ProcessMessage {

namespace Scaleform {
namespace GFx {
class Movie {
public:
    bool IsAvailable(const char* path) const;
};

class Value {
    enum ValueType { Undefined = 0, Managed = 0x40 };
public:
    explicit Value(ValueType valueType = Undefined) : objectInterface(nullptr), type(valueType) {}
    ~Value() {
        if (IsManaged())
            ReleaseManagedValue();
    }

    bool GotoAndPlay(unsigned int frame) { return objectInterface->GotoAndPlay(object, frame, false); }

private:
    bool IsManaged() const { return (type & Managed) == Managed; }
    void ReleaseManagedValue() {
        objectInterface->ObjectRelease(this, object);
        objectInterface = nullptr;
    }
    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* object);
        bool GotoAndPlay(void* object, unsigned int frame, bool stop);
    };
    ObjectInterface* objectInterface;
    ValueType type;
    void* object;
    void* auxiliaryData;
};
static_assert(sizeof(Value) == 0x20, "GFx value layout");
}
}

extern "C" bool Scaleform_GFx_Movie_GetVariable(const Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value,
                              const char* path);
int FormatTextBuffer(char* buffer, size_t capacity, const char* format, ...);

inline void Lowercase(char* text, unsigned int capacity) {
    for (unsigned int index = 0; text[index]; ++index) {
        if (index >= capacity)
            break;
        text[index] = static_cast<char>(tolower(text[index]));
    }
}

enum UI_MESSAGE_TYPE { kUpdate = 0 };
enum UI_MESSAGE_RESULTS { kHandled = 0, kPassOn = 2 };

class UIMessage {
public:
    virtual ~UIMessage();
    virtual void* GetData();
    virtual const void* GetData() const;

    BSFixedString menuName;
    UI_MESSAGE_TYPE type;
};

class BSUIMessageData : public UIMessage {
public:
    void* argument;
    BSFixedString string;
};

class IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);

protected:
    unsigned char menuState[0x38];
    Scaleform::GFx::Movie* movie;
};

class TitleSequenceMenu : public IMenu {
public:
    UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message) override;
};

// src: PC_PDB_2019 0x1412b4ce0
UI_MESSAGE_RESULTS TitleSequenceMenu::ProcessMessage(UIMessage& arMessage) {
    UI_MESSAGE_RESULTS result = kPassOn;
    if (arMessage.type == kUpdate && arMessage.GetData()) {
        result = kHandled;
        Scaleform::GFx::Value anim;
        const BSUIMessageData& data = *static_cast<const BSUIMessageData*>(arMessage.GetData());
        char pseq[260];
        FormatTextBuffer(pseq, sizeof(pseq), "_root.%s", data.string.QString());
        Lowercase(pseq, sizeof(pseq));

        if (movie->IsAvailable(pseq)) {
            Scaleform_GFx_Movie_GetVariable(*movie, &anim, pseq);
            anim.GotoAndPlay(1);
        }
    }
    return result;
}
}   // namespace ns_TitleSequenceMenu_ProcessMessage

// @f4 0x1412b4e20  game/interface/menus/TitleSequenceMenu.cpp:67
namespace ns_TitleSequenceMenu_ShowTitleSequenceMenu {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QTitleSequenceMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class TitleSequenceMenu {
public:
    static void ShowTitleSequenceMenu();
};

// Asks the Title Sequence Menu to open.  src: modding community (Buffout 4 PDB)
void TitleSequenceMenu::ShowTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QTitleSequenceMenu(), kShow);
}
}   // namespace ns_TitleSequenceMenu_ShowTitleSequenceMenu

// @f4 0x1412b4e90  game/interface/menus/TitleSequenceMenu.cpp:75
namespace ns_TitleSequenceMenu_HideTitleSequenceMenu {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QTitleSequenceMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI
class TitleSequenceMenu {
public:
    static void HideTitleSequenceMenu();
};

// Asks the Title Sequence Menu to close.  src: modding community (Buffout 4 PDB)
void TitleSequenceMenu::HideTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QTitleSequenceMenu(), kHide);
}
}   // namespace ns_TitleSequenceMenu_HideTitleSequenceMenu

// @f4 0x1412b4f60  game/interface/menus/TitleSequenceMenu.cpp:19
namespace ns_TitleSequenceMenuUtils_ShowTitleSequenceMenu {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QTitleSequenceMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace TitleSequenceMenuUtils {

// Asks the Title Sequence Menu to open.  src: modding community (Buffout 4 PDB)
void ShowTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QTitleSequenceMenu(), kShow);
}
}
}   // namespace ns_TitleSequenceMenuUtils_ShowTitleSequenceMenu

// @f4 0x1412b4fd0  game/interface/menus/TitleSequenceMenu.cpp:20
namespace ns_TitleSequenceMenuUtils_HideTitleSequenceMenu {
// A pooled, case-insensitive game string.  class key unknown (no RTTI)
class BSFixedString;

// What a UI message asks a menu to do.  src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4
};

// The queue of messages for the menus.  class key unknown (no RTTI)
class UIMessageQueue {
public:
    // UIMessageQueue::AddMessage  // src: modding community (Buffout 4 PDB)
    void AddMessage(BSFixedString& menu, UI_MESSAGE_TYPE type);
};

// The UIMessageQueue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The menus' names.  src: modding community (Buffout 4 PDB)
namespace InterfaceStrings {
    // InterfaceStrings::QTitleSequenceMenu  // src: modding community (Buffout 4 PDB)
    BSFixedString& QTitleSequenceMenu();
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace TitleSequenceMenuUtils {

// Asks the Title Sequence Menu to close.  src: modding community (Buffout 4 PDB)
void HideTitleSequenceMenu()
{
    MemoryContextScope context(66);
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->AddMessage(InterfaceStrings::QTitleSequenceMenu(), kHide);
}
}
}   // namespace ns_TitleSequenceMenuUtils_HideTitleSequenceMenu

// @f4 0x1412b5160  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_TitleSequenceMenu_g_pTitleSequenceMenuNameA_CreateMenu {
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
class TitleSequenceMenu : public IMenu {
public:
    // TitleSequenceMenu::TitleSequenceMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    TitleSequenceMenu* TitleSequenceMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pTitleSequenceMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a TitleSequenceMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<TitleSequenceMenu, &g_pTitleSequenceMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0xE0);  // sizeof(TitleSequenceMenu)
    if (memory) {
        return static_cast<TitleSequenceMenu*>(memory)->TitleSequenceMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_TitleSequenceMenu_g_pTitleSequenceMenuNameA_CreateMenu
