// Functions of bsmenu/UI in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdarg.h>
#include "MemoryManager.h"
#include <memory>
#include <stdlib.h>
#include <string.h>
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSInputEventUser.h"
#include "BSScrapArray.h"
#include "BSTSingletonSDM.h"
#include "BSTEventSink.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSTEventSource.h"
#include "shared/IMenu.h"
#include "shared/FixedStr.h"
#include "types/ControlMap.h"
#include "types/BSGFxEventBuffer.h"
#include "types/BSInputEventReceiver.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/MenuModeCounterChangedEvent.h"
#include "types/UIMessage.h"
#include "types/TutorialEvent.h"
#include "types/MenuModeChangeEvent.h"
#include "enums/UserEvents.h"

// @f4 0x142041d60  bsmenu/UI.cpp:102
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_UI_PreShutdown_ForceCloseAllMenus {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace Scaleform {
class RefCountVImpl {
  public:
    virtual ~RefCountVImpl();
    // Both reference operations call the base implementation directly.
    void AddRef();
    void Release();
};

template <class T> class Ptr {
  public:
    T *pObject;

    Ptr(const Ptr &rhs) {
        if (rhs.pObject)
            rhs.pObject->AddRef();
        pObject = rhs.pObject;
    }
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
    T *operator->() const { return pObject; }
};
} // namespace Scaleform

class UIMessage;
enum MENU_RENDER_CONTEXT { kMenuDelete };
// The menu dispatch and reference count both use the primary base.
class IMenu : public Scaleform::RefCountVImpl {
  public:
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual unsigned ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, uint64_t);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT, const BSFixedString &) const;
    virtual void SetIsTopButtonBar(bool);
    virtual void OnMenuStackChanged(const BSFixedString &, bool);
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    void SetCaptureThreadID();
    void ShutdownRendering();
    void DisplayMenu(bool);
    void ReleaseMenu();
};

typedef Scaleform::Ptr<IMenu> MenuPtr;
struct UIMenuEntry {
    MenuPtr spMenu;
    IMenu *(*pfCreate)(const UIMessage &);
    void (*pfStaticUpdate)();
};

extern void BSTScatterTableKernel_NoOpFunctor_UIMenuEntry(const BSFixedString &, const UIMenuEntry &);

struct MenuMap {
    struct Entry {
        BSFixedString key;
        UIMenuEntry value;
        Entry *next;
        static bool empty(const Entry *current, const Entry *end) {
            return current < end && !current->next;
        }
    };
    struct Cursor {
        Entry *item;
    };
    uint32_t hashPolicy[3];
    uint32_t capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;

    Entry *end() const { return entries ? entries + capacity : 0; }
    __forceinline void clear() {
        Cursor cursor = {entries};
        if (cursor.item) {
            for (unsigned remaining = capacity; remaining; ++cursor.item) {
                --remaining;
                if (cursor.item->next) {
                    BSTScatterTableKernel_NoOpFunctor_UIMenuEntry(cursor.item->key, cursor.item->value);
                    cursor.item->next = 0;
                    cursor.item->value.~UIMenuEntry();
                    cursor.item->key.~BSFixedString();
                }
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        lastFree = capacity;
    }
};

class MenuArray : public BSTArray<MenuPtr, BSTArrayHeapAllocator> {
  public:
    struct iterator : BSTArrayIteratorBase {
        MenuPtr *pItem;
        iterator(MenuPtr *item) : pItem(item) {}
        bool operator!=(const iterator &rhs) const { return pItem != rhs.pItem; }
    };
    MenuPtr *items() { return static_cast<MenuPtr *>(data); }
    __forceinline iterator begin() {
        if (!size)
            return iterator(0);
        return iterator(items());
    }
    __forceinline iterator end() {
        if (!size)
            return iterator(0);
        return iterator(items() + size);
    }
    __forceinline iterator RemoveFast(iterator it) {
        unsigned index = static_cast<unsigned>(it.pItem - items());
        unsigned remaining = size - index - 1;
        unsigned moved = remaining < 1 ? remaining : 1;
        items()[index].~MenuPtr();
        MoveItems(data, index, size - moved, moved, sizeof(MenuPtr));
        --size;
        if (!size)
            return iterator(0);
        return iterator(items() + index);
    }
};

extern BSReadWriteLock MenuStackRWLock, MenuMapRWLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
class BSAutoWriteLock {
    BSReadWriteLock *pLock;

  public:
    explicit BSAutoWriteLock(BSReadWriteLock *lock) : pLock(lock) {
        if (pLock)
            BSReadWriteLock_LockForWrite(pLock);
    }
    ~BSAutoWriteLock() {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
    bool owns_lock() const { return pLock != 0; }
};

namespace BSGraphics {
class Renderer;
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_Lock(BSGraphics::Renderer *);
extern void BSGraphics_Renderer_Unlock(BSGraphics::Renderer *);
extern const char str_empty[];
inline const BSFixedString &BSShaderDataEmptyPath() {
    static BSFixedString empty(str_empty);
    return empty;
}

class UI {
  public:
    char inputAndEventSources[0x178];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    MenuArray MenuStack;
    struct MenuMap MenuMap;
    void PreShutdown_ForceCloseAllMenus();
};

// src: PC_PDB_2019 0x142041d60
void UI::PreShutdown_ForceCloseAllMenus() {
    {
        BSAutoWriteLock stackLock(&MenuStackRWLock);
        MenuArray::iterator it = MenuStack.begin();
        while (stackLock.owns_lock() && it != MenuStack.end()) {
            (*it.pItem)->OnRemovedFromMenuStack();
            it = MenuStack.RemoveFast(it);
        }
    }

    BSAutoWriteLock mapLock(&MenuMapRWLock);
    MenuMap::Cursor cursor = {0};
    MenuMap::Entry *last = 0;
    if (MenuMap.entries) {
        cursor.item = MenuMap.entries;
        last = MenuMap.entries + MenuMap.capacity;
        while (MenuMap::Entry::empty(cursor.item, last))
            ++cursor.item;
    }
    while (cursor.item != MenuMap.end()) {
        if (cursor.item) {
            MenuPtr menu = cursor.item->value.spMenu;
            if (menu.pObject) {
                menu->SetCaptureThreadID();
                menu->ShutdownRendering();
                if (menu->PassesRenderConditionText(kMenuDelete, BSShaderDataEmptyPath())) {
                    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
                    menu->DisplayMenu(false);
                    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
                }
                menu->ReleaseMenu();
            }
        }
        do {
            ++cursor.item;
        } while (cursor.item < last && !cursor.item->next);
    }
    MenuMap.clear();
}
}   // namespace ns_UI_PreShutdown_ForceCloseAllMenus
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x142042340  bsmenu/UI.cpp:1225
namespace ns_UI_GetTopMenu {

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


// Walks the elements from the last to the first.
template <class T>
class BSTArrayReverseIterator
{
public:
    explicit BSTArrayReverseIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayReverseIterator() {}
    bool operator!=(const BSTArrayReverseIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayReverseIterator& operator++()
    {
        --pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayReverseIterator<T> rbegin() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + (size - 1)); }
    BSTArrayReverseIterator<T> rend() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) - 1); }
};

namespace Scaleform
{
    // src: Scaleform (RefCountVImpl: the reference count of virtual Scaleform objects)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int iRefCount;
    };

    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr& operator=(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = arOther.pObject;
            return *this;
        }
        Ptr& operator=(T* apObject)
        {
            if (apObject)
                apObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = apObject;
            return *this;
        }
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };
}

enum UI_DEPTH_PRIORITY
{
};

// src: PC_PDB_2019 (IMenu: its depth priority at 0x64)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    char cData10[0x54];
    unsigned char ucDepthPriority;   // 0x64
};

extern BSReadWriteLock MenuStackRWLock;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: the open menus at 0x190)
class UI
{
public:
    void GetTopMenu(Scaleform::Ptr<IMenu>& aspMenu, UI_DEPTH_PRIORITY aeIgnorePriority);

    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > menuStack;
};

// The topmost open menu whose depth priority is below the given one (none when there is no such menu).
// src: PC_PDB_2019 0x142042340
void UI::GetTopMenu(Scaleform::Ptr<IMenu>& aspMenu, UI_DEPTH_PRIORITY aeIgnorePriority)
{
    BSAutoReadLock kLock(&MenuStackRWLock);
    aspMenu = 0;
    for (BSTArrayReverseIterator<Scaleform::Ptr<IMenu> > it = menuStack.rbegin(); !aspMenu.GetPtr() && it != menuStack.rend(); ++it)
    {
        if ((*it)->ucDepthPriority < aeIgnorePriority)
            aspMenu = *it;
    }
}
}   // namespace ns_UI_GetTopMenu

// @f4 0x142042430  bsmenu/UI.cpp:294
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UI_ProcessMessages {
#define BSTARRAY_SPECIAL_MEMBERS

// ---- strings, locks
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aOther);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aOther);
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }
    const char* pData;
};
namespace BSCRC32 { void GenerateCRC(unsigned& aiCRC, unsigned __int64 aiValue, unsigned aiSeed); }
namespace InterfaceStrings { const BSFixedString& QTopMenu(); }
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
private:
    BSReadWriteLock* pLock;
};
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& aLock) : pLock(&aLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
private:
    BSReadWriteLock* pLock;
};
extern BSReadWriteLock MenuStackRWLock;     // the menu stack's lock
extern BSReadWriteLock MenuMapRWLock;     // the menu map's lock
extern BSSpinLock GFxStateChangeLock;          // held while a menu changes its movie
extern __declspec(thread) unsigned etMemContextS;

// Tags the allocations of one scope with a memory context.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
private:
    unsigned uiPrevious;
};

// ---- menus
namespace Scaleform
{
class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    long iRefCount;
};
template <class T> class Ptr
{
public:
    Ptr() : pObject(nullptr) {}
    Ptr(const Ptr& aOther) : pObject(aOther.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& aOther)
    {
        if (aOther.pObject)
            aOther.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = aOther.pObject;
        return *this;
    }
    // Takes over an object that already counts this reference.
    void Take(T* apObject)
    {
        if (pObject)
            pObject->Release();
        pObject = apObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};
}
enum UI_MESSAGE_TYPE { UIM_UPDATE = 0, UIM_SHOW = 1, UIM_RESHOW = 2, UIM_HIDE = 3, UIM_FORCE_HIDE = 4, UIM_SCALEFORM_EVENT = 7, UIM_USER_EVENT = 11 };
enum UI_MESSAGE_RESULTS { UIR_PASS_ON = 2, UIR_HANDLED = 0, UIR_IGNORE = 1 };
enum UI_DEPTH_PRIORITY {};
namespace UserEvents { enum INPUT_CONTEXT_ID { CONTEXT_NONE = 0x22 }; }
class UIMessage
{
public:
    UIMessage(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
    virtual ~UIMessage();
    void SetMenuAndType(const BSFixedString& aMenu, UI_MESSAGE_TYPE aeType);
    const BSFixedString& QMenu() const { return Menu; }
    UI_MESSAGE_TYPE QType() const { return eType; }
    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};
struct MenuFlags
{
    bool IsSet(unsigned auiFlag) const { return (uiFlags & auiFlag) > 0; }
    unsigned uiFlags;
};
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual ~IMenu();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    void SetCaptureThreadID();
    unsigned char unknown010[0x40];
    BSFixedString MenuName;
    MenuFlags Flags;
    unsigned AdvanceWithoutRenderCount_Value;
    unsigned unknown060;
    unsigned char cDepth;
    unsigned char unknown065[3];
    UserEvents::INPUT_CONTEXT_ID eInputContext;
};
struct UIMenuEntry
{
    UIMenuEntry() : pCreate(nullptr), pStaticUpdate(nullptr) {}
    Scaleform::Ptr<IMenu> spMenu;
    IMenu* (*pCreate)(const UIMessage& arMessage);
    void (*pStaticUpdate)();
};

// ---- arrays
class IteratorBase { public: ~IteratorBase() {} };
template <class T> class BSTArrayIterator : public IteratorBase
{
public:
    BSTArrayIterator() {}
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& aOther) : pItem(aOther.pItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    BSTArrayIterator& operator--() { --pItem; return *this; }
    bool operator!=(const BSTArrayIterator& aOther) const { return pItem != aOther.pItem; }
    T* pItem;
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    T* QItems() { return static_cast<T*>(this->data); }
    const T* QItems() const { return static_cast<const T*>(this->data); }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(size == 0 ? nullptr : QItems()); }
    iterator end() { return iterator(size == 0 ? nullptr : QItems() + size); }
    iterator rbegin() { return iterator(size == 0 ? nullptr : QItems() + (size - 1)); }
    iterator rend() { return iterator(size == 0 ? nullptr : QItems() - 1); }
    unsigned Add(const T& aItem);
    void Remove(unsigned auiIndex, unsigned auiCount);
    void RemoveFast(unsigned auiIndex, unsigned auiCount);
    int Find(const T& aItem) const
    {
        int iindex = -1;
        for (unsigned i = 0; i < size && iindex == -1; ++i)
            if (QItems()[i] == aItem)
                iindex = i;
        return iindex;
    }
};
namespace std
{
template <class T> struct default_delete { void operator()(T* ap) const { delete ap; } };
template <class T, class D = default_delete<T> > class unique_ptr
{
public:
    ~unique_ptr()
    {
        if (pObject)
            D()(pObject);
    }
    T& operator*() const { return *pObject; }
    T* get() const { return pObject; }
    T* pObject;
};
}
// The block of a small array: its first items are inside the array itself.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};
template <int SIZE> class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    struct Header
    {
        Header() : uiCapacity(0) {}
        unsigned uiCapacity : 31;
        unsigned bLocal : 1;
    };
    BSTSmallArrayHeapAllocator() { Block.bLocal = 1; }
    void* QBuffer() { return Block.bLocal ? cBuffer : pHeap; }
    Header Block;
    union
    {
        void* pHeap;
        unsigned char cBuffer[SIZE];
    };
};
template <class T, int COUNT> class BSTSmallArray : public BSTSmallArrayHeapAllocator<COUNT * sizeof(T)>, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    ~BSTSmallArray()
    {
        if (this->Block.bLocal || this->pHeap) {
            DestroyItems();
            this->Deallocate();
            size = 0;
        }
    }
    T* QItems() { return static_cast<T*>(this->QBuffer()); }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(size == 0 ? nullptr : QItems()); }
    iterator end() { return iterator(size == 0 ? nullptr : QItems() + size); }
    void DestroyItems()
    {
        T* const items = QItems();
        const unsigned uicount = size;
        for (unsigned i = 0; i < uicount; ++i)
            items[i].~T();
    }
    void Clear()
    {
        if (this->Block.bLocal || this->pHeap) {
            DestroyItems();
            size = 0;
        }
    }
};
typedef BSTSmallArray<std::unique_ptr<UIMessage>, 64> MessageArray;
class UIMessageQueue { public: void CopyOutCurrentMessages(MessageArray& arMessages); };

// ---- the menu map
struct NoOpPrevious {};
struct MenuTableEntry
{
    BSFixedString Key;
    UIMenuEntry Value;
    MenuTableEntry* pNext;
};
class MenuTable
{
public:
    class iterator
    {
    public:
        iterator() : pEntry(nullptr), pLast(nullptr) {}
        bool IsEmpty() const { return pEntry < pLast && !pEntry->pNext; }
        void Skip()
        {
            for (;;) {
                if (!IsEmpty())
                    return;
                ++pEntry;
            }
        }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pLast && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& aOther) const { return pEntry != aOther.pEntry; }
        MenuTableEntry* pEntry;
        MenuTableEntry* pLast;
    };
    iterator begin()
    {
        iterator result;
        if (pEntries) {
            result.pEntry = pEntries;
            result.pLast = pEntries + uiCapacity;
            result.Skip();
        }
        return result;
    }
    iterator end()
    {
        iterator result;
        if (pEntries)
            result.pEntry = result.pLast = pEntries + uiCapacity;
        return result;
    }
    static unsigned Hash(const BSFixedString& aKey)
    {
        unsigned ihash;
        BSCRC32::GenerateCRC(ihash, reinterpret_cast<unsigned __int64>(aKey.pData), 0);
        return ihash;
    }
    MenuTableEntry* Find(const BSFixedString& aKey)
    {
        const unsigned ihash = Hash(aKey);
        MenuTableEntry* presult = nullptr;
        if (pEntries) {
            MenuTableEntry* pentry = &pEntries[ihash & (uiCapacity - 1)];
            if (pentry && pentry->pNext) {
                do {
                    if (pentry->Key == aKey) {
                        presult = pentry;
                        break;
                    }
                    pentry = pentry->pNext;
                } while (pentry && pentry != pSentinel);
            }
        }
        return presult;
    }
    bool BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor(MenuTableEntry* apEntries, unsigned aiHash, const BSFixedString& aKey, const UIMenuEntry& aValue, NoOpPrevious& aPrevious);
    void BSTScatterTableBase_Rehash_UIMenuEntry();
    void SetAt(const BSFixedString& aKey, const UIMenuEntry& aValue)
    {
        NoOpPrevious previous;
        const unsigned ihash = Hash(aKey);
        for (;;) {
            MenuTableEntry* const pentries = pEntries;
            if (BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor(pentries, ihash, aKey, aValue, previous))
                break;
            BSTScatterTableBase_Rehash_UIMenuEntry();
        }
    }
    unsigned unknown000;
    unsigned uiCapacity;
    unsigned uiFree;
    unsigned uiLastFree;
    MenuTableEntry* pSentinel;
    void* unknown018;
    MenuTableEntry* pEntries;
};

// ---- events
class MenuOpenCloseEvent
{
public:
    MenuOpenCloseEvent(const BSFixedString& aMenu, bool abOpening) : Menu(aMenu), bOpening(abOpening) {}
    BSFixedString Menu;
    bool bOpening;
};
class MenuModeChangeEvent
{
public:
    MenuModeChangeEvent(const BSFixedString& aMenu, bool abEntering) : Menu(aMenu), bEntering(abEntering) {}
    BSFixedString Menu;
    bool bEntering;
};
class MenuModeCounterChangedEvent
{
public:
    MenuModeCounterChangedEvent(const BSFixedString& aMenu, bool abIncremented) : Menu(aMenu), bIncremented(abIncremented) {}
    BSFixedString Menu;
    bool bIncremented;
};
struct BlurEvent { unsigned uiState; };
template <class T> class BSTEventSource
{
public:
    void Notify(const T& aEvent);
    unsigned char unknown000[0x58];
};
class BSTGlobalEvent
{
public:
    template <class T> class EventSource
    {
    public:
        EventSource(void* apOwner);
        unsigned char unknown000[0x10];
        BSTEventSource<T> Source;
    };
    unsigned char unknown000[0x10];
    unsigned char Sources[1];
};
extern BSTGlobalEvent::EventSource<BlurEvent>* BSTSingletonSDMBase_pinstanceS_BlurEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent[];
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance();
    void RequireMinimumProcessorResources(bool abRequire);
};
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern BSGFxEventBuffer* BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer;
inline BSTGlobalEvent::EventSource<BlurEvent>* QBlurSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BlurEvent)
        BSTSingletonSDMBase_pinstanceS_BlurEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent) BSTGlobalEvent::EventSource<BlurEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->Sources);
    return BSTSingletonSDMBase_pinstanceS_BlurEvent;
}
inline void NotifyBlur(unsigned auiState)
{
    BlurEvent event = { auiState };
    QBlurSource()->Source.Notify(event);
}

// ---- the user interface
typedef BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuArray;
typedef BSTArrayIterator<Scaleform::Ptr<IMenu> > MenuIterator;
void BubbleSortMenus(MenuArray& arMenus);
struct AtomicCount
{
    void operator++() { _InterlockedIncrement(reinterpret_cast<long*>(&uiValue)); }
    void operator--() { _InterlockedDecrement(reinterpret_cast<long*>(&uiValue)); }
    unsigned uiValue;
};
class UI
{
public:
    void ProcessMessages();
    // The top menu below a depth.
    void GetTopMenu(Scaleform::Ptr<IMenu>& arMenu, UI_DEPTH_PRIORITY aeBelow)
    {
        BSAutoReadLock lock(MenuStackRWLock);
        arMenu.Take(nullptr);
        for (MenuIterator it = MenuStack.rbegin(); !arMenu && it != MenuStack.rend(); --it) {
            if ((*it)->cDepth < aeBelow)
                arMenu = *it;
        }
    }
    void BeginMenuStateChange();
    void EndMenuStateChange() { GFxStateChangeLock.Unlock(); }
    void RefreshCursor();
protected:
    void AddToMenuStack(UIMenuEntry& arEntry);
    void OnMenuStackChanged();
    void RemoveMenuEntry(const BSFixedString& aMenu);
    bool GetMenuOpen(IMenu* apMenu, MenuIterator& arWhere);
    __forceinline bool FindOpenMenu(IMenu* apMenu, MenuIterator& arWhere)
    {
        BSAutoReadLock lock(MenuStackRWLock);
        bool bfound = false;
        for (MenuIterator it = MenuStack.begin(); !bfound && !MenuStack.empty() && it != MenuStack.end(); ++it) {
            if (*it == apMenu) {
                arWhere = it;
                bfound = true;
            }
        }
        return bfound;
    }
    __forceinline bool IsMenuOpen(IMenu* apMenu)
    {
        BSAutoReadLock lock(MenuStackRWLock);
        bool bfound = false;
        for (MenuIterator it = MenuStack.begin(); !bfound && !MenuStack.empty() && it != MenuStack.end(); ++it) {
            if (*it == apMenu)
                bfound = true;
        }
        return bfound;
    }
    __forceinline void GetMenu(const BSFixedString& aMenu, Scaleform::Ptr<IMenu>& arMenu)
    {
        UIMenuEntry entry;
        BSAutoReadLock lock(MenuMapRWLock);
        if (MenuTableEntry* const pentry = MenuMap.Find(aMenu))
            entry = pentry->Value;
        arMenu = entry.spMenu;
    }
    __forceinline bool RemoveFromMenuStack(Scaleform::Ptr<IMenu> aspMenu)
    {
        MenuIterator where;
        const bool bopen = GetMenuOpen(aspMenu, where);
        if (bopen) {
            {
                BSAutoWriteLock lock(MenuStackRWLock);
                MenuStack.Remove(static_cast<unsigned>(where.pItem - MenuStack.QItems()), 1);
            }
            aspMenu->OnRemovedFromMenuStack();
            OnMenuStackChanged();
        }
        return bopen;
    }
    __forceinline void NotifyMenuMode(const BSFixedString& aMenu, unsigned auiOldMode)
    {
        bool bentering;
        if (auiOldMode == 0) {
            if (uiMenuMode == 0)
                return;
            bentering = true;
        } else {
            if (uiMenuMode != 0)
                return;
            bentering = false;
        }
        MenuModeChangeEvent newMenuModeEvent(aMenu, bentering);
        ModeChangeSource.Notify(newMenuModeEvent);
    }
    unsigned char unknown000[0x18];
    BSTEventSource<MenuOpenCloseEvent> OpenCloseSource;
    BSTEventSource<MenuModeChangeEvent> ModeChangeSource;
    BSTEventSource<MenuModeCounterChangedEvent> ModeCounterSource;
    unsigned char unknown120[0x58];
    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    MenuArray MenuStack;
    unsigned __int64 unknown1A8;
    MenuTable MenuMap;
    BSSpinLock ProcessMessagesLock;
    unsigned uiMenuMode;
    AtomicCount uiItemMenuMode;
    AtomicCount PauseMenuDisableCt;
    unsigned uiFreezeFrameMenuBG;
    unsigned uiFreezeFramePause;
    unsigned uiSavingDisabled;
    unsigned uiDisablesCompanion;
    unsigned uiLargeCacheRenderModeCount;
    unsigned MovementToDirectionalCount;
    unsigned char unknown204[0x44];
    bool bMenuSystemVisible;
    bool bClosingAllMenus;
};

// Works through the queued messages (at most 16 rounds, because menus queue new ones): shows and hides menus and hands
// the other messages down the menu stack; then updates the menus on top.
void UI::ProcessMessages() // src: PC_PDB_2019 0x142042430
{
    MemoryContextScope context(0x42);
    {
        BSAutoWriteLock lock(MenuStackRWLock);
        BubbleSortMenus(MenuStack);
    }
    BSAutoLock<BSSpinLock> processLock(ProcessMessagesLock);
    {
        BSAutoReadLock lock(MenuMapRWLock);
        for (MenuTable::iterator it = MenuMap.begin(), last = MenuMap.end(); it != last; ++it) {
            if (it.pEntry->Value.pStaticUpdate)
                it.pEntry->Value.pStaticUpdate();
        }
    }
    MessageArray messagesA;
    BSTSingletonSDMBase_pinstanceS_UIMessageQueue->CopyOutCurrentMessages(messagesA);
    for (unsigned uiround = 0; !messagesA.empty() && uiround < 16; ++uiround) {
        for (MessageArray::iterator iter = messagesA.begin(), last = messagesA.end(); iter != last; ++iter) {
            UIMessage& message = **iter;
            const unsigned uioldMenuMode = uiMenuMode;
            Scaleform::Ptr<IMenu> spcurrMenu;
            if (message.QMenu() == InterfaceStrings::QTopMenu())
                GetTopMenu(spcurrMenu, static_cast<UI_DEPTH_PRIORITY>(0x15));
            else
                GetMenu(message.QMenu(), spcurrMenu);
            if (!spcurrMenu && message.QType() != UIM_SHOW)
                continue;
            switch (message.QType()) {
            case UIM_SHOW: {
                UIMenuEntry menuEntry;
                {
                    BSAutoReadLock lock(MenuMapRWLock);
                    if (MenuTableEntry* const pentry = MenuMap.Find(message.QMenu()))
                        menuEntry = pentry->Value;
                }
                if (!menuEntry.spMenu) {
                    if (menuEntry.pCreate) {
                        BeginMenuStateChange();
                        menuEntry.spMenu.Take(menuEntry.pCreate(message));
                        menuEntry.spMenu->MenuName = message.QMenu();
                        EndMenuStateChange();
                        BSAutoWriteLock lock(MenuMapRWLock);
                        MenuMap.SetAt(message.QMenu(), menuEntry);
                    }
                } else {
                    menuEntry.spMenu->SetCaptureThreadID();
                }
                const bool bopen = IsMenuOpen(menuEntry.spMenu);
                if (menuEntry.spMenu) {
                    if (!bopen) {
                        BeginMenuStateChange();
                        const UI_MESSAGE_RESULTS eresult = menuEntry.spMenu->ProcessMessage(message);
                        EndMenuStateChange();
                        if (eresult != UIR_IGNORE) {
                            AddToMenuStack(menuEntry);
                            if (menuEntry.spMenu->Flags.IsSet(1)) {
                                ++uiMenuMode;
                                MenuModeCounterChangedEvent event(message.QMenu(), true);
                                ModeCounterSource.Notify(event);
                            }
                            if (menuEntry.spMenu->Flags.IsSet(0x20000))
                                BSSystemUtility::QInstance().RequireMinimumProcessorResources(true);
                            if (menuEntry.spMenu->Flags.IsSet(0x4000000))
                                ++uiLargeCacheRenderModeCount;
                            if (menuEntry.spMenu->Flags.IsSet(0x2000))
                                ++uiItemMenuMode;
                            if (menuEntry.spMenu->Flags.IsSet(0x80))
                                ++PauseMenuDisableCt;
                            if (menuEntry.spMenu->Flags.IsSet(0x20))
                                ++uiFreezeFrameMenuBG;
                            if (menuEntry.spMenu->Flags.IsSet(0x400000))
                                NotifyBlur(0);
                            if (!menuEntry.spMenu->Flags.IsSet(0x800))
                                ++uiSavingDisabled;
                            if (menuEntry.spMenu->Flags.IsSet(0x1000000))
                                ++uiFreezeFramePause;
                            if (!menuEntry.spMenu->Flags.IsSet(0x800000))
                                ++uiDisablesCompanion;
                            if (menuEntry.spMenu->Flags.IsSet(0x8000000))
                                ++MovementToDirectionalCount;
                            if (menuEntry.spMenu->Flags.IsSet(8)) {
                                BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(::UserEvents::ICI_BASIC_MENU_NAV);
                                BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(::UserEvents::ICI_THUMB_NAV);
                            }
                            if (menuEntry.spMenu->eInputContext != UserEvents::CONTEXT_NONE)
                                BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(menuEntry.spMenu->eInputContext);
                            RefreshCursor();
                            MenuOpenCloseEvent newOpenCloseEvent(message.QMenu(), true);
                            OpenCloseSource.Notify(newOpenCloseEvent);
                            NotifyMenuMode(message.QMenu(), uioldMenuMode);
                            const int iindex = ReleasedMoviesA.Find(message.QMenu());
                            if (iindex != -1)
                                ReleasedMoviesA.RemoveFast(iindex, 1);
                        } else if (!menuEntry.spMenu->Flags.IsSet(2)) {
                            RemoveMenuEntry(message.QMenu());
                            menuEntry.spMenu.Take(nullptr);
                            spcurrMenu.Take(nullptr);
                        }
                    } else {
                        message.SetMenuAndType(message.QMenu(), UIM_RESHOW);
                        BeginMenuStateChange();
                        menuEntry.spMenu->ProcessMessage(message);
                        EndMenuStateChange();
                    }
                }
                break;
            }
            case UIM_HIDE:
            case UIM_FORCE_HIDE: {
                BeginMenuStateChange();
                const UI_MESSAGE_RESULTS eresult = spcurrMenu->ProcessMessage(message);
                EndMenuStateChange();
                if (eresult != UIR_IGNORE) {
                    const bool bremoved = RemoveFromMenuStack(spcurrMenu);
                    if (bremoved) {
                        const MenuFlags& flags = spcurrMenu->Flags;
                        if (flags.IsSet(1)) {
                            --uiMenuMode;
                            MenuModeCounterChangedEvent event(message.QMenu(), false);
                            ModeCounterSource.Notify(event);
                        }
                        if (flags.IsSet(0x20000))
                            BSSystemUtility::QInstance().RequireMinimumProcessorResources(false);
                        if (flags.IsSet(0x2000))
                            --uiItemMenuMode;
                        if (flags.IsSet(0x80) && PauseMenuDisableCt.uiValue > 0)
                            --PauseMenuDisableCt;
                        if (flags.IsSet(0x20))
                            --uiFreezeFrameMenuBG;
                        if (flags.IsSet(0x400000))
                            NotifyBlur(1);
                        if (flags.IsSet(0x4000000) && uiLargeCacheRenderModeCount)
                            --uiLargeCacheRenderModeCount;
                        if (!flags.IsSet(0x800))
                            --uiSavingDisabled;
                        if (flags.IsSet(0x1000000))
                            --uiFreezeFramePause;
                        if (!flags.IsSet(0x800000))
                            --uiDisablesCompanion;
                        if (flags.IsSet(0x8000000) && MovementToDirectionalCount)
                            --MovementToDirectionalCount;
                        if (spcurrMenu->eInputContext != UserEvents::CONTEXT_NONE)
                            BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(spcurrMenu->eInputContext);
                        if (flags.IsSet(8)) {
                            BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(::UserEvents::ICI_BASIC_MENU_NAV);
                            BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(::UserEvents::ICI_THUMB_NAV);
                        }
                    }
                    if (!spcurrMenu->Flags.IsSet(2) || message.QType() == UIM_FORCE_HIDE) {
                        if (ReleasedMoviesA.Find(message.QMenu()) == -1)
                            ReleasedMoviesA.Add(message.QMenu());
                    }
                    RefreshCursor();
                    if (bremoved) {
                        MenuOpenCloseEvent newOpenCloseEvent(message.QMenu(), false);
                        OpenCloseSource.Notify(newOpenCloseEvent);
                        NotifyMenuMode(message.QMenu(), uioldMenuMode);
                    }
                }
                break;
            }
            default: {
                UI_MESSAGE_RESULTS eresult = UIR_PASS_ON;
                const bool bevent = message.QType() == UIM_SCALEFORM_EVENT || message.QType() == UIM_USER_EVENT;
                MenuIterator where;
                if (FindOpenMenu(spcurrMenu, where)) {
                    BSAutoReadLock lock(MenuStackRWLock);
                    for (; where != MenuStack.rend() && (eresult == UIR_PASS_ON || bevent); --where) {
                        BeginMenuStateChange();
                        eresult = (*where)->ProcessMessage(message);
                        EndMenuStateChange();
                        if ((*where)->Flags.IsSet(0x10) && !bevent)
                            eresult = UIR_IGNORE;
                    }
                } else {
                    BeginMenuStateChange();
                    spcurrMenu->ProcessMessage(message);
                    EndMenuStateChange();
                }
                break;
            }
            }
        }
        messagesA.Clear();
        BSTSingletonSDMBase_pinstanceS_UIMessageQueue->CopyOutCurrentMessages(messagesA);
    }
    BSTSingletonSDMBase_pinstanceS_BSGFxEventBuffer->ClearEventBuffers();
    bClosingAllMenus = false;
    Scaleform::Ptr<IMenu> sptopMenu;
    UIMessage topMenuUpdateMessage(InterfaceStrings::QTopMenu(), UIM_UPDATE);
    GetTopMenu(sptopMenu, static_cast<UI_DEPTH_PRIORITY>(15));
    if (sptopMenu) {
        MenuIterator where;
        if (FindOpenMenu(sptopMenu, where)) {
            UI_MESSAGE_RESULTS eresult = UIR_PASS_ON;
            for (; where != MenuStack.rend() && eresult == UIR_PASS_ON; --where) {
                if ((*where)->Flags.IsSet(0x100)) {
                    BeginMenuStateChange();
                    eresult = (*where)->ProcessMessage(topMenuUpdateMessage);
                    EndMenuStateChange();
                }
                if ((*where)->Flags.IsSet(0x10))
                    eresult = UIR_IGNORE;
            }
        }
    }
}
}   // namespace ns_UI_ProcessMessages
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142043530  bsmenu/UI.cpp:757
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UI_AdvanceMenus {
#define BSTARRAY_SPECIAL_MEMBERS

namespace InterfaceStrings { const BSFixedString& QPauseMenu(); }

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Release();
private:
    long RefCount;
};

template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Release(); }
    C* operator->() const { return pObject; }
private:
    C* pObject;
};

namespace GFx {
class Value {
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    enum ValueType : int;
    ValueType Type;
    union ValueUnion { void* pData; } mValue;
    uint64_t DataAux;
};
class Movie;
}
}

class SWFToCodeFunctionHandler : public Scaleform::RefCountVImpl {
};


// Flag name is a guess: menus with it set are advanced each frame.
enum {
    kAdvancesMovie = 0x40
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // Slots 0x08 to 0x18 are placeholders; this function does not call them.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void AdvanceMovie(float afInterval, unsigned __int64 auiCurrentTime);
    // Slots 0x28 to 0x60 are placeholders; this function does not call them.
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual bool CanAdvanceMovie(bool abPauseMenuShowing);

    void CacheShaderFXQuadsForRenderer();

    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
};



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    template <class U, class OtherAllocator>
    BSTArray(const BSTArray<U, OtherAllocator>& arOther);
    ~BSTArray()
    {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItem[i].~T();
            this->Deallocate();
            size = 0;
        }
    }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};


template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};


template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    signed char cNotifying;
};


struct TutorialEvent;
struct UIAdvanceMenusFunctionCompleteEvent {
};

class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent> {
public:
    virtual ~BSTGlobalEvent();
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};
    KillSDMEventSource killSDMEventSource;

    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent>, public BSTSingletonSDM<EventSource<T> > {
    public:
        explicit EventSource(void* apKillSDMEventSource);
        static EventSource* QInstance();   // guess: the BS singleton accessor name
        BSTEventSource<T> source;
    };
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;   // BSTSingletonSDM<BSTGlobalEvent>::pinstanceS
// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent> >::pinstanceS and its cBuffer
extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent[];
template <>
inline BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>* BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::QInstance()
{
    if (!BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent)
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent) BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->killSDMEventSource);
    return BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
}
extern BSSpinLock GFxStateChangeLock;        // GFxStateChangeLock
extern unsigned __int64 BSTimer_uiFrequency;  // the performance counter frequency

// Field names are guesses from BSTimer::Init and BSTimer::Update; the offsets are the real ones.
// UI reads the protected clock directly.
class BSTimer {
public:
    void Update(unsigned int auiTime);
    friend class UI;

    __int64 iStartTime;             // performance counter at BSTimer::Init
    float fUnknown08;               // meaning unknown
    float fUnknown0C;               // meaning unknown
    float fUnknown10;               // meaning unknown
    float fUnscaledDelta;           // frame delta before the time multiplier
    unsigned __int64 uiCurrentTime; // milliseconds, advanced by BSTimer::Update
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    unsigned int uiUnknown38;   // meaning unknown
    bool bUnknown3C;        // meaning unknown

protected:
    __int64 GetHighPrecisionTime() const;
};

// Unused here; the six words keep the later fields at their real offsets.
struct BSTDefaultScatterTable;
struct UIMenuEntry;
template <class Key, class Value, class Table>
class BSTHashMap {
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};


enum MEM_CONTEXT {
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent> {
public:
    void AdvanceMenus();
    bool GetMenuOpen(const BSFixedString& arMenuName);
    void BeginMenuStateChange();
protected:
    virtual void PerformInputProcessing(const void* apQueueHead);

    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
    BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable> MenuMap;
    BSSpinLock ProcessMessagesLock;
    unsigned int uiMenuMode;
    BSTAtomicValue<unsigned int> uiItemMenuMode;
    BSTAtomicValue<unsigned int> _PauseMenuDisableCt;
    unsigned int uiFreezeFrameMenuBG;
    unsigned int uiFreezeFramePause;
    unsigned int uiSavingDisabled;
    unsigned int uiDisablesCompanion;
    unsigned int uiLargeCacheRenderModeCount;
    unsigned int MovementToDirectionalCount;
    BSTimer UITimer;
    bool bMenuSystemVisible;
    bool bClosingAllMenus;
    bool bFreezeFrameScreenshotReady;
};

// src: PC_PDB_2019 0x142043530
void UI::AdvanceMenus()
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x42), false, 0, 0);
    UITimer.Update((unsigned int)((UITimer.GetHighPrecisionTime() - UITimer.iStartTime) * 1000 / BSTimer_uiFrequency));
    bool bPauseMenuShowing = GetMenuOpen(InterfaceStrings::QPauseMenu());

    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator> menuStack(MenuStack);
    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::iterator iter(0), iterEnd(0);
    for (iter = menuStack.begin(), iterEnd = menuStack.end(); iter != iterEnd; ++iter) {
        if (((*iter)->uiMenuFlags & kAdvancesMovie) > 0 && (*iter)->CanAdvanceMovie(bPauseMenuShowing)) {
            BeginMenuStateChange();
            (*iter)->AdvanceMovie(UITimer.fUnscaledDelta, UITimer.uiCurrentTime);
            GFxStateChangeLock.Unlock();
        }
    }
    BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>::iterator iter2(0), iterEnd2(0);
    for (iter2 = menuStack.begin(), iterEnd2 = menuStack.end(); iter2 != iterEnd2; ++iter2) {
        if (((*iter2)->uiMenuFlags & kAdvancesMovie) > 0) {
            BeginMenuStateChange();
            (*iter2)->CacheShaderFXQuadsForRenderer();
            GFxStateChangeLock.Unlock();
        }
    }

    BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>::QInstance()->source.Notify(UIAdvanceMenusFunctionCompleteEvent());
}
}   // namespace ns_UI_AdvanceMenus
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142043cf0  bsmenu/UI.cpp:1087
namespace ns_UI_RegisterMenu {
extern "C" __declspec(thread) uint32_t etMemContextS;

class MemoryContext {
public:
    explicit MemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }

private:
    uint32_t previous;
};


extern BSReadWriteLock MenuMapRWLock;

class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    const void* GetEntry() const { return entry; }

private:
    const void* entry;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed);
}

namespace Scaleform {
class RefCountVImpl {
public:
    void Release();
};

template <class T> class Ptr {
public:
    Ptr() : object(nullptr) {}
    ~Ptr()
    {
        if (object)
            object->Release();
    }

private:
    T* object;
};
}

class IMenu : public Scaleform::RefCountVImpl {};
typedef IMenu* (*CreateMenu)(const UIMessage&);
typedef void (*UpdateMenu)();

struct UIMenuEntry {
    Scaleform::Ptr<IMenu> menu;
    CreateMenu create;
    UpdateMenu update;
};

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& key)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.GetEntry()), 0);
        return crc;
    }
};


template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, protected Traits::HashPolicy {
protected:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor {};

public:
    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

private:
    unsigned int size;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* terminator;
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicy HashPolicy;

public:
    void SetAt(const Key& key, const Value& value)
    {
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        const unsigned int hash = HashPolicy::Hash(key);
        while (!Kernel::SetAt(entries, hash, key, value, previousValue))
            Rehash();
    }

private:
    void Rehash();

    uint64_t allocatorState;
    Entry* entries;
};

typedef BSTScatterTableEntry<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage> MenuEntry;
typedef BSTScatterTableTraits<BSFixedString, UIMenuEntry, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<MenuEntry>, 8> MenuTableTraits;

class UI {
public:
    void RegisterMenu(const char* name, CreateMenu create, UpdateMenu update);

private:
    unsigned char uiState[0x1b0];
    BSTScatterTableBase<MenuTableTraits> menuTable;
};

// src: PC_PDB_2019 0x142043cf0
void UI::RegisterMenu(const char* apMenu, CreateMenu afCreate, UpdateMenu afStaticUpdate)
{
    enum { kUIMemoryContext = 0x42 };
    MemoryContext context(kUIMemoryContext);
    UIMenuEntry menuEntry = {Scaleform::Ptr<IMenu>(), afCreate, afStaticUpdate};
    MenuMapRWLock.LockForWrite();
    menuTable.SetAt(BSFixedString(apMenu), menuEntry);
    MenuMapRWLock.UnlockWrite();
}
}   // namespace ns_UI_RegisterMenu

// @f4 0x142044260  bsmenu/UI.cpp:1242
namespace ns_UI_DisplayLoadingText {
// src: PC_PDB_2019 0x142044260

namespace BSStringPool {
    class Entry;
}


enum UI_MESSAGE_TYPE {};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    unsigned char unknown8[0x18 - 8];
};

class IUIMessageData : public UIMessage {
};


template <class T, int A, class P>
class BSStringT {
public:
    BSStringT() : pString(0), usLen(0), usMaxLen(0) {}
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    T* pString;                // 0x0
    unsigned short usLen;      // 0x8
    unsigned short usMaxLen;   // 0xa
};

class BSUIMessageData : public IUIMessageData {
public:
    BSUIMessageData() : pString(0), fData(0.0f) {}
    virtual ~BSUIMessageData();

    static void SendUIMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, unsigned int auiData);

    BSStringT<char, -1, DynamicMemoryManagementPol>* pString;   // 0x18
    BSFixedString FixedString;                                 // 0x20
    union {
        unsigned int uiData;
        void* pData;
        float fData;
        bool bData;
    };                                                         // 0x28
};

class UIMessageQueue {
public:
    template <class T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& apData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // the queue singleton
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
int PrintFormattedV(void* apBuffer, char* apFormat, char* apArgs);

namespace InterfaceStrings {
    const BSFixedString& QLoadingMenu();
}

class UI {
public:
    static void DisplayLoadingText(const char* apFormat, ...);
};

void UI::DisplayLoadingText(const char* apFormat, ...)
{
    MemoryContextScope kContext(0x42);
    BSUIMessageData* pMessage = new BSUIMessageData;
    std::unique_ptr<BSUIMessageData> pdata(pMessage);
    pMessage->pString = new BSStringT<char, -1, DynamicMemoryManagementPol>;
    va_list kArgs;
    va_start(kArgs, apFormat);
    PrintFormattedV(pMessage->pString, const_cast<char*>(apFormat), kArgs);
    va_end(kArgs);
    UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    pQueue->AddMessage(InterfaceStrings::QLoadingMenu(), (UI_MESSAGE_TYPE)0, pdata);
}
}   // namespace ns_UI_DisplayLoadingText

// @f4 0x1420447e0  bsmenu/UI.cpp:243
namespace ns_UI_OnMenuStackChanged {

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


// Walks the elements from the last to the first.
template <class T>
class BSTArrayReverseIterator
{
public:
    explicit BSTArrayReverseIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayReverseIterator() {}
    bool operator!=(const BSTArrayReverseIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayReverseIterator& operator++()
    {
        --pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayReverseIterator<T> rbegin() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + (size - 1)); }
    BSTArrayReverseIterator<T> rend() { return BSTArrayReverseIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) - 1); }

    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
};

namespace Scaleform
{
    // src: Scaleform (RefCountVImpl: the reference count of virtual Scaleform objects)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int iRefCount;
    };

    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        Ptr(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            pObject = arOther.pObject;
        }
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        Ptr& operator=(const Ptr& arOther)
        {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = arOther.pObject;
            return *this;
        }
        Ptr& operator=(T* apObject)
        {
            if (apObject)
                apObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = apObject;
            return *this;
        }
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    void* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // the first-use flags of the empty string below
extern BSFixedString BSFixedString_QEmptyString_empty;  // "empty"; src: PC_PDB_2019 data names
extern const char str_empty[];   // ""
void __cdecl atexit_BSFixedString_QEmptyString_empty();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// src: PC_PDB_2019 (IMenu: its name at 0x50, its flags at 0x58, its depth priority at 0x64)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    enum
    {
        kUsesCursor = 0x200,                // flag names assumed
        kTopmostRenderedMenu = 0x40000,
    };

    virtual void unresolved_vfunc_01();
    virtual void unresolved_vfunc_02();
    virtual void unresolved_vfunc_03();
    virtual void unresolved_vfunc_04();
    virtual void unresolved_vfunc_05();
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void SetIsTopButtonBar(bool abIsTop);                                  // slot 8 (name assumed)
    virtual void OnMenuStackChanged(const BSFixedString& asTopMenuName, bool abPassesTopMenu);   // slot 9

    char cData10[0x40];
    BSFixedString sMenuName;          // 0x50
    unsigned int uiMenuFlags;         // 0x58
    char cData5c[0x8];
    unsigned char ucDepthPriority;    // 0x64
};

extern BSReadWriteLock MenuStackRWLock;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: MenuStack at 0x190)
class UI
{
public:
    void OnMenuStackChanged();

    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
};

// Tells the open menus the stack changed: the topmost menu that uses the cursor, and which menus are at or above it.
// src: PC_PDB_2019 0x1420447e0
void UI::OnMenuStackChanged()
{
    Scaleform::Ptr<IMenu> spCursorMenu;
    {
        BSAutoReadLock kLock(&MenuStackRWLock);
        bool bTopFound = false;
        for (BSTArrayReverseIterator<Scaleform::Ptr<IMenu> > it = MenuStack.rbegin(); it != MenuStack.rend(); ++it)
        {
            IMenu* pMenu = (*it).GetPtr();
            if (!spCursorMenu.GetPtr() && (pMenu->uiMenuFlags & IMenu::kUsesCursor) > 0)
                spCursorMenu = *it;
            if ((pMenu->uiMenuFlags & IMenu::kTopmostRenderedMenu) > 0 && pMenu->ucDepthPriority < 16)
            {
                if (!bTopFound)
                {
                    bTopFound = true;
                    pMenu->SetIsTopButtonBar(bTopFound);
                }
                else
                    pMenu->SetIsTopButtonBar(false);
            }
        }
    }
    bool bPassed = !spCursorMenu.GetPtr();
    const BSFixedString& sTopMenuName = spCursorMenu.GetPtr() ? spCursorMenu->sMenuName : QEmptyString();
    {
        BSAutoReadLock kLock(&MenuStackRWLock);
        for (BSTArray<Scaleform::Ptr<IMenu> >::const_iterator it = MenuStack.begin(), itEnd = MenuStack.end(); it != itEnd; ++it)
        {
            Scaleform::Ptr<IMenu> spMenu = *it;
            if (spMenu->sMenuName == sTopMenuName)
                bPassed = true;
            spMenu->OnMenuStackChanged(sTopMenuName, bPassed);
        }
    }
}
}   // namespace ns_UI_OnMenuStackChanged

// @f4 0x1420449c0  bsmenu/UI.cpp:711
namespace ns_UI_PerformInputProcessing {

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
private:
    long RefCount;
};

template <class C>
class Ptr {
public:
    C* operator->() const { return pObject; }
private:
    C* pObject;
};

namespace GFx {
class Value {
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    enum ValueType : int;
    ValueType Type;
    union ValueUnion { void* pData; } mValue;
    uint64_t DataAux;
};
class Movie;
}
}


class InputEvent {
public:
    enum HANDLED_RESULT { kHandledStop = 2 };   // enumerator name is a guess

    virtual ~InputEvent();
    int eDevice;                // INPUT_DEVICE
    int _DeviceID;
    int eEventType;             // INPUT_EVENT_TYPE
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;   // guess: mutable, since the queue is passed as const and this is written
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    void HandleInputEvent(const InputEvent* apEvent);
private:
    bool bUnknown08;    // meaning unknown
};

// Flag name is a guess: a menu with it set stops the event from reaching the menus below it.
enum {
    kBlocksFurtherInput = 0x10
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator--() { --pEntry; return *this; }
    T& operator*() const { return *pEntry; }
    T* operator->() const { return pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator rbegin() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + (size - 1)); }
    iterator rend() { return iterator(size == 0 ? 0 : static_cast<T*>(data) - 1); }
};


extern BSReadWriteLock MenuStackRWLock;   // MenuStackRWLock
extern BSSpinLock GFxStateChangeLock;        // GFxStateChangeLock


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};




class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent> {
public:
    void BeginMenuStateChange();
protected:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);

    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
};

// src: PC_PDB_2019 0x1420449c0
void UI::PerformInputProcessing(const InputEvent* apQueueHead)
{
    BSTArray<Scaleform::Ptr<IMenu> >::iterator iter(0);
    MenuStackRWLock.LockForRead();
    for (; apQueueHead; apQueueHead = apQueueHead->pNext) {
        for (iter = MenuStack.rbegin(); apQueueHead->eHandled != InputEvent::kHandledStop && iter != MenuStack.rend(); --iter) {
            BeginMenuStateChange();
            (*iter)->HandleInputEvent(apQueueHead);
            GFxStateChangeLock.Unlock();
            if (((*iter)->uiMenuFlags & kBlocksFurtherInput) > 0)
                apQueueHead->eHandled = InputEvent::kHandledStop;
        }
    }
    MenuStackRWLock.UnlockRead();
}
}   // namespace ns_UI_PerformInputProcessing

// @f4 0x142044c80  bsmenu/UI.cpp:806
namespace ns_UI_RemoveMoviesQueuedForRemoval {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char str_empty[];
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();

// Q14: the function-local static "empty" of the engine's empty-string accessor written out by hand, because the
// shared symbol map has no name for its guard yet
inline const BSFixedString& EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed);
}


class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock MenuMapRWLock;
extern BSSpinLock GFxStateChangeLock;

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    int RefCount;
};

template <class T>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    Ptr& operator=(T* pOther)
    {
        if (pOther)
            pOther->AddRef();
        if (pObject)
            pObject->Release();
        pObject = pOther;
        return *this;
    }
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != 0; }

    T* pObject;
};
}

class IMenu : public Scaleform::RefCountVImpl {
public:
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText(int aeContext, const BSFixedString& arCondition) const;

    void SetCaptureThreadID();
    void DisplayMenu(bool abDisplay);
    void ShutdownRendering();
    bool IsShutdownRenderingComplete();
};

// Q14: stand-in for the array iterator. Its user-written copy constructor matters: the engine passes this class to
// BSTArray::RemoveAt through memory, and with it the compiler keeps a by-value iterator parameter on the stack
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    bool QEmpty() const { return size == 0; }
    iterator begin() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data) + size); }
    __forceinline void Clear()
    {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            for (unsigned __int64 uiCount = size; uiCount; --uiCount, ++pItem)
                pItem->~T();
            size = 0;
        }
    }
    __forceinline void Remove(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        if (size == auiCount) {
            Clear();
        } else {
            T* pItem = static_cast<T*>(this->data) + auiIndex;
            for (unsigned __int64 uiCount = auiCount; uiCount; --uiCount, ++pItem)
                pItem->~T();
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    // Removes the item the iterator is at and returns an iterator at the item that follows it
    __forceinline iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pItem - static_cast<T*>(this->data));
        Remove(uiIndex);
        if (QEmpty())
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + uiIndex);
    }
};

class UIMenuEntry {
public:
    UIMenuEntry() : pCreate(0), pStaticUpdate(0) {}

    Scaleform::Ptr<IMenu> spMenu;
    void* pCreate;
    void* pStaticUpdate;
};

// Q14: stand-in for BSTHashMap<BSFixedString, UIMenuEntry>, with only the lookup this function has inline
class MenuHashMap {
public:
    struct Entry {
        BSFixedString kKey;
        UIMenuEntry kValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const BSFixedString& arKey, UIMenuEntry& arValue) const
    {
        Entry* pEntry = Find(arKey);
        if (pEntry) {
            arValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    void* unk20;
    Entry* pEntries;
};

struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

class UI {
public:
    void RemoveMoviesQueuedForRemoval();
    void BeginMenuStateChange();
    void EndMenuStateChange() { GFxStateChangeLock.Unlock(); }
    void RemoveMenuEntry(const BSFixedString& arName);
    // Q14: the loop of RemoveMoviesQueuedForRemoval. Its original name and exact form are not known; the code only
    // comes out the same when the loop's iterator is a by-value parameter of an inline function like this one
    __forceinline void RemoveQueuedMovies(BSTArrayIterator<BSFixedString> aIter)
    {
        while (aIter != ReleasedMoviesA.end()) {
            Scaleform::Ptr<IMenu> spMenu;
            UIMenuEntry menuEntry;
            {
                BSAutoReadLock lock(MenuMapRWLock);
                MenuMap.GetAt(*aIter, menuEntry);
            }
            if (menuEntry.spMenu) {
                BeginMenuStateChange();
                spMenu = menuEntry.spMenu;
                spMenu->ShutdownRendering();
                if (spMenu->PassesRenderConditionText(0, EmptyString()))
                    spMenu->DisplayMenu(false);
                if (spMenu->IsShutdownRenderingComplete()) {
                    spMenu->SetCaptureThreadID();
                    RemoveMenuEntry(*aIter);
                    spMenu = 0;
                    aIter = ReleasedMoviesA.RemoveAt(aIter);
                } else {
                    ++aIter;
                }
                EndMenuStateChange();
            } else {
                aIter = ReleasedMoviesA.RemoveAt(aIter);
            }
        }
    }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    void* pPendingRegistersA_pBuffer;
    void* unk148;
    void* unk150;
    void* pPendingUnregistersA_pBuffer;
    void* unk160;
    void* unk168;
    void* unk170;
    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
    MenuHashMap MenuMap;
};

// src: PC_PDB_2019 0x142044c80
void UI::RemoveMoviesQueuedForRemoval()
{
    RemoveQueuedMovies(ReleasedMoviesA.begin());
}
}   // namespace ns_UI_RemoveMoviesQueuedForRemoval

// @f4 0x142045010  bsmenu/UI.cpp:736
namespace ns_UI_GetMenuOpen_BSTArrayIterator {

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
    bool empty() const { return size == 0; }
};


namespace Scaleform
{
    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        bool operator==(const T* apObject) const { return pObject == apObject; }

        T* pObject;
    };
}

extern BSReadWriteLock MenuStackRWLock;   // UI::menuStackLock

// src: PC_PDB_2019 (UI: the open menus at 0x190)
class UI
{
protected:
    bool GetMenuOpen(IMenu* apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> >& arIter);

public:
    char cData[0x190];
    BSTArray<Scaleform::Ptr<IMenu> > menuStack;
};

// Whether the menu is open; if it is, the iterator is set to it.
// src: PC_PDB_2019 0x142045010
bool UI::GetMenuOpen(IMenu* apMenu, BSTArrayIterator<Scaleform::Ptr<IMenu> >& arIter)
{
    BSAutoReadLock kLock(&MenuStackRWLock);
    bool bFound = false;
    for (BSTArrayIterator<Scaleform::Ptr<IMenu> > it = menuStack.begin(); !bFound && !menuStack.empty() && it != menuStack.end(); ++it)
    {
        if (*it == apMenu)
        {
            arIter = it;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_UI_GetMenuOpen_BSTArrayIterator

// @f4 0x1420458d0  bscore/BSTArray.inl:121
namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// Scaleform::RefCountVImpl::AddRef.  src: PC_PDB_2019 0x14210ebf0
void Scaleform_RefCountImpl_AddRef(IMenu* apMenu);

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

namespace Scaleform {
// A counted reference to a menu.  src: PC_PDB_2019 (Scaleform::Ptr)
template <class C>
class Ptr {
public:
    Ptr(const Ptr& aSrc)
    {
        if (aSrc.pObject) {
            Scaleform_RefCountImpl_AddRef(aSrc.pObject);
        }
        pObject = aSrc.pObject;
    }

    C* pObject;
};
}

typedef Scaleform::Ptr<IMenu> Unknown_MenuPtr;

// A position in a BSTArray of menus.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_MenuPtr* item) : item(item) {}
    const Unknown_MenuPtr*& Get() { return item; }
    const Unknown_MenuPtr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_MenuPtr* item;
};

// A BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>.
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_MenuPtr* first = nullptr;
        if (size) {
            first = static_cast<const Unknown_MenuPtr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_MenuPtr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_MenuPtr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A BSTArray<Scaleform::Ptr<IMenu>, BSScrapArrayAllocator>.  src: PC_PDB_2019 (layout)
class Unknown_ScrapArray : public BSScrapArrayAllocator {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(Unknown_MenuPtr));
    }

    void Add(const Unknown_MenuPtr& arItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown_MenuPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_MenuPtr*>(pBuffer) + index) Unknown_MenuPtr(arItem);
        }
    }

    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x1420458d0 (converting constructor)
    Unknown_ScrapArray* BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor(const Unknown_HeapArray& aCopy);

    BSTArrayBase base;
};

Unknown_ScrapArray* Unknown_ScrapArray::BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor(const Unknown_HeapArray& aCopy)
{
    pScrapHeap = nullptr;
    pBuffer = nullptr;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_Scaleform_Ptr_IMenu_BSScrapArrayAllocator_ctor

// @f4 0x142045a10  bscore/BSTArray.h:648
namespace ns_BSTArray_ConditionalRemove_Scaleform {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast);
};

namespace Scaleform
{
    // src: Scaleform (RefCountVImpl: the reference count of virtual Scaleform objects)
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        int iRefCount;
    };

    // src: Scaleform (Ptr: a counted pointer)
    template <class T>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        T* operator->() const { return pObject; }

        T* pObject;
    };
}

// src: PC_PDB_2019 (IMenu)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void unresolved_vfunc_1();    // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();    // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();    // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();    // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();    // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();    // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();    // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();    // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();    // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
};

// The lambda that calls a virtual of every menu and removes it.
class lambda_9442a515b248f98a0933759081dda7a4
{
public:
    BSContainer::ForEachResult operator()(const Scaleform::Ptr<IMenu>& arspMenu, bool& rbRemove) const
    {
        arspMenu->unresolved_vfunc_12();
        rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x142045a10
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<Scaleform::Ptr<IMenu> >::ConditionalRemove<lambda_9442a515b248f98a0933759081dda7a4>(
    lambda_9442a515b248f98a0933759081dda7a4& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_Scaleform

// @f4 0x142045ba0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Scaleform {
namespace Scaleform
{
	class RefCountVImpl
	{
	public:
		virtual ~RefCountVImpl();

		// RefCountVImpl::AddRef (src: PC_PDB_2019); not in the shared symbol map yet, so called by its address name.
		void Scaleform_RefCountImpl_AddRef();

		volatile int RefCount;
	};

	template <class C>
	class Ptr
	{
	public:
		Ptr(const Ptr& arSource)
		{
			if (arSource.pObject)
			{
				arSource.pObject->Scaleform_RefCountImpl_AddRef();
			}
			pObject = arSource.pObject;
		}

		C* pObject;
	};
}

class IMenu : public Scaleform::RefCountVImpl
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
	template <class A0>
	void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

// src: PC_PDB_2019 0x142045ba0
template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
	T* item = static_cast<T*>(this->data) + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i, ++item)
	{
		new (item) T(aP0);
	}
}

template void BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator>::ConstructItems<const Scaleform::Ptr<IMenu>&>(unsigned int aiStartIndex, unsigned int aiCount, const Scaleform::Ptr<IMenu>& aP0);
}   // namespace ns_BSTArray_ConstructItems_Scaleform

// @f4 0x142045cc0  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_608bdc14 {

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// Stand-ins for the unnamed BSFixedString::QEmptyString() static (0x1458d4170, guard 0x1458d4178, atexit stub 0x142b57d10).
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern const char str_empty[];
void BSFixedString_ctor_char(BSFixedString* apString, const char* apText);   // BSFixedString::BSFixedString(const char*)

static inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void AddRef();
        void Release();

        volatile int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(const Ptr& aSrc)
        {
            if (aSrc.pObject)
                aSrc.pObject->AddRef();
            pObject = aSrc.pObject;
        }
        ~Ptr() { if (pObject) pObject->Release(); }
        C* operator->() const { return pObject; }

        C* pObject;
    };
}

class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void vf20();
    virtual void AdvanceMovie();                                                   // 28
    virtual void PostDisplay();
    virtual bool CanProcess(int aeType, const BSFixedString& arName);              // 38
    bool IsMenuDisplayEnabled() const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator {
    public:
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
        bool operator==(const iterator& o) const { return p == o.p; }
        T* p;
    };
    uint32_t QSize() const { return size; }
    bool IsEmpty() const { return size == 0; }
    iterator begin() { return iterator(IsEmpty() ? 0 : (T*)this->data); }
    iterator end() { return iterator(IsEmpty() ? 0 : (T*)this->data + QSize()); }
};

class UI
{
public:
    void EnumerateMenuStack(const struct RenderFunc& apfRenderFunc);

    char                                   pad000[0x190];
    BSTArray<Scaleform::Ptr<IMenu> >       MenuStack;   // 190
};

extern BSReadWriteLock MenuStackRWLock;   // UI menu stack lock

struct RenderFunc
{
    void operator()(const Scaleform::Ptr<IMenu>& aspMenu) const
    {
        if (aspMenu->CanProcess(1, QEmptyString()) && aspMenu->IsMenuDisplayEnabled())
            aspMenu->AdvanceMovie();
    }
};

// src: PC_PDB_2019 0x142045cc0
// UI::EnumerateMenuStack<<lambda_608bdc143fd963e60def85fc296b0e34> >
void UI::EnumerateMenuStack(const RenderFunc& apfRenderFunc)
{
    BSAutoReadLock kLock(&MenuStackRWLock);
    for (Scaleform::Ptr<IMenu> spMenu : MenuStack)
        apfRenderFunc(spMenu);
}
}   // namespace ns_UI_EnumerateMenuStack_lambda_608bdc14

// @f4 0x142045db0  bsmenu/UI.cpp:883
namespace ns_UI_EnumerateMenuStack_lambda_714bde53 {
namespace Scaleform
{
// src: PC_PDB_2019 (Scaleform::RefCountImplCore: vtable, then the count)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    int RefCount;   // 0x08
};

// src: PC_PDB_2019 (Scaleform::RefCountVImpl; AddRef 0x14210ebf0, Release 0x14210ec90)
class RefCountVImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Scaleform SDK (Ptr<C>: AddRef before the pointer is taken over, Release when it goes)
template <class C>
class Ptr
{
public:
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    C* operator->() const { return pObject; }

    C* pObject;
};
}

// src: PC_PDB_2019 (IMenu; only the menu name and the stack-change notice are used here)
class IMenu : public Scaleform::RefCountVImpl
{
public:
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    // src: reasoned name (slot 9; GameMenuBase::OnMenuStackChanged 0x14210f550 takes the same arguments)
    virtual void OnMenuStackChanged(const BSFixedString& arTopMenuName, bool abPassesTopMenuTest);

    void* unk10;                         // 0x10
    void* unk18;                         // 0x18
    void* MenuObj_pObjectInterface;                         // 0x20
    void* unk28;                         // 0x28
    void* MenuObj_mValue;                         // 0x30
    void* MenuObj_DataAux;                         // 0x38
    void* pUIMovie_pObject;                         // 0x40
    BSFixedString CustomRendererName;    // 0x48
    BSFixedString MenuName;              // 0x50
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};


class BSAutoReadLock   // src: reasoned (scoped read lock: LockForRead in the constructor, null-tested UnlockRead at the end)
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;   // 0x0
};

// the menu stack's lock (a static of the UI, no name in the map)
extern BSReadWriteLock MenuStackRWLock;







// src: PC_PDB_2019 (UI; only the menu stack is used here)
class UI : public BSInputEventReceiver, public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>, public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>, public BSTEventSource<MenuModeCounterChangedEvent>, public BSTEventSource<TutorialEvent>
{
public:
    template <class F>
    void EnumerateMenuStack(const F& apfRenderFunc)
    {
        BSAutoReadLock kLock(&MenuStackRWLock);
        for (BSTArray<Scaleform::Ptr<IMenu> >::iterator it = MenuStack.begin(), itEnd = MenuStack.end(); it != itEnd; ++it)
        {
            Scaleform::Ptr<IMenu> spMenu(*it);
            apfRenderFunc(spMenu);
        }
    }

    BSTArray<BSFixedString> ReleasedMoviesA;      // 0x178
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;   // 0x190
};

static_assert(offsetof(UI, MenuStack) == 0x190, "MenuStack");

// src: PC_PDB_2019 (<lambda_714bde5306120dbcdb8cf2ecc49cc075>, UI.cpp: tells each menu the stack changed)
struct lambda_714bde5306120dbcdb8cf2ecc49cc075
{
    const BSFixedString& TopMenuName;   // 0x00
    bool& bPassesTopMenuTest;           // 0x08

    void operator()(const Scaleform::Ptr<IMenu>& aspMenu) const
    {
        if (aspMenu->MenuName.pData == TopMenuName.pData)
            bPassesTopMenuTest = true;
        aspMenu->OnMenuStackChanged(TopMenuName, bPassesTopMenuTest);
    }
};

// src: PC_PDB_2019 0x142045db0
template void UI::EnumerateMenuStack<lambda_714bde5306120dbcdb8cf2ecc49cc075>(const lambda_714bde5306120dbcdb8cf2ecc49cc075& apfRenderFunc);
}   // namespace ns_UI_EnumerateMenuStack_lambda_714bde53

// @f4 0x142046a80  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor {
extern "C" {
void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_RefCountImpl_Release(void* obj);
}
class IMenu;
struct UIMenuEntry {
    IMenu* spMenu;
    uint64_t pfCreate;
    uint64_t pfStaticUpdate;
    __forceinline void Assign(const UIMenuEntry& o) {
        if (o.spMenu) { Scaleform_RefCountImpl_AddRef(o.spMenu); }
        if (spMenu) { Scaleform_RefCountImpl_Release(spMenu); }
        spMenu = o.spMenu;
        pfCreate = o.pfCreate;
        pfStaticUpdate = o.pfStaticUpdate;
    }
};
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_UIMenuEntry(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const UIMenuEntry* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_UIMenuEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    UIMenuEntry value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const UIMenuEntry& newValue) {
        BSTScatterTableKernel_ConstructEntry_UIMenuEntry(this, nextEntry, &newKey, &newValue);
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const UIMenuEntry* value);
};

// src: PC_PDB_2019 0x142046a80
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const UIMenuEntry* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_UIMenuEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_UIMenuEntry(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_UIMenuEntry(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_UIMenuEntry_NoOpPreviousValueFunctor

// @f4 0x1420486b0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_UIMenuEntry {

struct IMenu
{
    void* vtable;
    int32_t RefCount;

    void Scaleform_RefCountImpl_AddRef();
};

struct ObjectPointer
{
    IMenu* object;

    ObjectPointer(const ObjectPointer& other)
    {
        if (other.object)
            other.object->Scaleform_RefCountImpl_AddRef();
        object = other.object;
    }
};

struct UIMenuEntry
{
    ObjectPointer spMenu;
    uint64_t pfCreate;
    uint64_t pfStaticUpdate;
};

struct NamedValueEntry
{
    BSFixedString key;
    UIMenuEntry value;
    NamedValueEntry* next;

    NamedValueEntry(NamedValueEntry* nextEntry, const BSFixedString& name, const UIMenuEntry& entry)
        : key(name), value(entry), next(nextEntry)
    {
    }
};

// Constructs a scatter-table entry in place from its key, value and chain link.
void BSTScatterTableKernel_ConstructEntry_UIMenuEntry(NamedValueEntry* apEntry, NamedValueEntry* apNext, const BSFixedString& aKey, const UIMenuEntry& aValue)
{
    new (apEntry) NamedValueEntry(apNext, aKey, aValue);
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_UIMenuEntry
