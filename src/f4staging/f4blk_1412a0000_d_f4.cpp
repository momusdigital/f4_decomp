// src/f4staging/f4blk_1412a0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include <memory>

// @f4 0x1412ad0b0
namespace f4m_1412ad0b0 {
void FUN_141b10fc0(void* base);
void FUN_141b11250(void* allocator);

extern void* DAT_1458d0ae8;

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    uint32_t writerThread;
    volatile uint32_t lockValue;
};

struct BSAutoWriteLock {
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock* lock) : pLock(lock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
};

struct MessageBoxData {
    virtual ~MessageBoxData();
};

struct MsgIt { MessageBoxData** p; MsgIt(MessageBoxData** q) : p(q) {} bool operator!=(const MsgIt& o) const { return p != o.p; } void operator++() { ++p; } MessageBoxData* operator*() const { return *p; } };
struct MessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    MsgIt begin() { return MsgIt(!size ? 0 : (MessageBoxData**)data); }
    MsgIt end() { return MsgIt(!size ? 0 : (MessageBoxData**)data + size); }
    void clear() { if (data) { Deallocate(); size = 0; } }
    ~MessageArray() {
        clear();
        FUN_141b10fc0((char*)this + 0x10);
        FUN_141b11250(this);
    }
};

template <class T, class Op>
struct __declspec(novtable) BSTSingletonSDM {
    ~BSTSingletonSDM() { DAT_1458d0ae8 = 0; }
    uint8_t pad;
};
struct BSTSingletonSDMOpStaticBuffer {};

class MessageMenuManager : public BSTSingletonSDM<MessageMenuManager, BSTSingletonSDMOpStaticBuffer> {
public:
    ~MessageMenuManager();

    BSReadWriteLock MessageRWLock;
    MessageArray MessagesA;
    uint32_t CurrentWarningContext;
    bool DisabledWarningsA[34];
};

// src: PC_PDB_2019 0x1412ad0b0
MessageMenuManager::~MessageMenuManager()
{
    BSAutoWriteLock lock(&MessageRWLock);
    for (MessageBoxData* p : MessagesA)
        delete p;
    MessagesA.clear();
}
}   // namespace f4m_1412ad0b0

// @f4 0x1412ad190
namespace f4m_1412ad190 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown1412ad190ContextScope {
    explicit Unknown1412ad190ContextScope(uint32_t value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~Unknown1412ad190ContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The engine heap and its initialisation state.
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void FUN_141b0f450(MemoryManager* apManager, int32_t* apState);

// The engine heap, initialised on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// The heap policy of a BSStringT.  src: PC_PDB_2019 DynamicMemoryManagementPol
class DynamicMemoryManagementPol {
public:
    static void Deallocate(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

// The empty string.
extern const char DAT_142c4bb83[];

// A string on the heap.  src: PC_PDB_2019 BSStringT (layout), f4decomp_symbols.json (Set)
template <class T, int N, class Pol>
class BSStringT {
public:
    BSStringT(const T* apString) : pString(nullptr), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT()
    {
        if (pString) {
            Pol::Deallocate(pString);
            pString = nullptr;
        }
    }

    bool Set(const T* apString, size_t auiLength);

    const T* c_str() const { return pString ? pString : DAT_142c4bb83; }
    int Compare(const T* apString) const
    {
        const T* pText = c_str();
        if (apString) {
            return _stricmp(pText, apString);
        }
        if (pString) {
            return 1;
        }
        return 0;
    }

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1412ad190Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            T* item = static_cast<T*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    void Add(const char* apString)
    {
        Unknown1412ad190Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<T*>(pBuffer) + index) T(apString);
        }
    }
};

// A reader-writer lock.  src: PC_PDB_2019 BSReadWriteLock
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// Locks a BSReadWriteLock for reading.  src: PC_PDB_2019 (BSAutoLock<BSReadWriteLock,BSReadLockPolicy>)
template <class T>
struct BSReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

// A position in a BSTArray.
template <class T>
class Unknown1412ad190Iterator {
public:
    explicit Unknown1412ad190Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown1412ad190Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown1412ad190Iterator& other) const { return item != other.item; }

    T* item;
};

class MessageBoxData;

// A BSTArray<MessageBoxData*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
class Unknown1412ad190MessageArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1412ad190Iterator<MessageBoxData*> begin()
    {
        MessageBoxData** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<MessageBoxData**>(data);
        }
        return Unknown1412ad190Iterator<MessageBoxData*>(first);
    }
    Unknown1412ad190Iterator<MessageBoxData*> end()
    {
        MessageBoxData** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<MessageBoxData**>(data) + size;
        }
        return Unknown1412ad190Iterator<MessageBoxData*>(last);
    }
};

// The data of one queued message box.  src: PC_PDB_2019 MessageBoxData
class MessageBoxData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BSString strHeaderText;
    BSString strBodyText;
};

// Receives the button a message box was closed with.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback;

// The kinds of message box.  src: PC_PDB_2019 WARNING_TYPES
enum WARNING_TYPES {
};

// Shows message boxes.  src: PC_PDB_2019 MessageMenuManager
class MessageMenuManager {
public:
    void Create(const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, WARNING_TYPES aWarningContext, const char* apBtn1, const char* apBtn2, const char* apBtn3, const char* apBtn4, bool aEnsureUnique);
    void Create_VariableButtons(const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, WARNING_TYPES aWarningContext, const BSScrapArray<BSString>& arButtonA, bool abModal, bool aEnsureUnique);

    uint32_t unk00;
    BSReadWriteLock MessageRWLock;
    Unknown1412ad190MessageArray MessagesA;
};

// Queues a message box with up to four buttons, unless one with the same body text is already queued and only one
// is wanted.  src: PC_PDB_2019 0x1412ad190
void MessageMenuManager::Create(const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, WARNING_TYPES aWarningContext, const char* apBtn1, const char* apBtn2, const char* apBtn3, const char* apBtn4, bool aEnsureUnique)
{
    Unknown1412ad190ContextScope contextScope(0x42);
    bool bCreate = true;
    if (aEnsureUnique) {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> guard(MessageRWLock);
        for (auto it = MessagesA.begin(), last = MessagesA.end(); it != last; ++it) {
            if ((*it)->strBodyText.Compare(apBodyText) == 0) {
                bCreate = false;
                break;
            }
        }
    }
    if (bCreate) {
        BSScrapArray<BSString> kbuttonNames;
        kbuttonNames.Add(apBtn1);
        if (apBtn2) {
            kbuttonNames.Add(apBtn2);
        }
        if (apBtn3) {
            kbuttonNames.Add(apBtn3);
        }
        if (apBtn4) {
            kbuttonNames.Add(apBtn4);
        }
        Create_VariableButtons(apHeaderText, apBodyText, apCallback, aWarningContext, kbuttonNames, true, aEnsureUnique);
    }
}
}   // namespace f4m_1412ad190

// @f4 0x1412adcb0
namespace f4m_1412adcb0 {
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

class MenuModeChangeEvent;
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};

// The menu system.  src: PC_PDB_2019 (class name); layout src: reasoned (the menu mode event source at +70)
class UI {
public:
    uint8_t pad00[0x70];
    BSTEventSource<MenuModeChangeEvent> menuModeChangeEventSource;   // +70
};
// The menu system singleton.  src: PC_PDB_2019 (UI* pinstanceS)
extern UI* DAT_1458d0898;

class MessageBoxData;

// The message box menu.  src: PC_PDB_2019 (class name, bases and field name)
class MessageBoxMenu : public GameMenuBase, public BSTEventSink<MenuModeChangeEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    MessageBoxMenu(const UIMessage& arMessage);
    virtual ~MessageBoxMenu();

    // The message box's movie object.  src: PC_PDB_2019 (class name)
    class FXMessageBoxMenu : public BSGFxShaderFXTarget {
    };

    MessageBoxData* pCurrMessage;   // +E8
};

// Builds the message box menu: its movie, its movie object, kept with the shaded objects, and the menu mode events.
// src: PC_PDB_2019 0x1412adcb0
MessageBoxMenu::MessageBoxMenu(const UIMessage&)
    : pCurrMessage(0)
{
    menuFlags |= 0x8018499;
    DAT_1458de410->LoadMovie(*this, uiMovie, "MessageBoxMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kNoBorder, 0.0f);
    BSGFxObject::make_unique_ptr<FXMessageBoxMenu>(filterHolder, menuObj);
    shaderFXObjects.push_back(filterHolder.get());
    DAT_1458d0898->menuModeChangeEventSource.RegisterSink(this);
}
}   // namespace f4m_1412adcb0
