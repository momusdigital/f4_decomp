#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "Scaleform_GFx_Value.h"
#include "BSTSingletonSDM.h"
#include "shared/BSInputEventUser.h"
#include "enums/UI_MESSAGE_TYPE.h"

namespace BSCRC32 {
void GenerateCRC(unsigned int& ruiCRC, unsigned __int64 uiValue, unsigned int uiStart);
}

namespace Scaleform {
class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
private:
    long uiUnknown08;  // meaning unknown
};

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* pObject;
};
}

class SWFToCodeFunctionHandler : public Scaleform::RefCountVImpl {
};


class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;
    BSFixedString CustomRendererName;
    BSFixedString MenuName;
    unsigned int uiMenuFlags;
    unsigned int AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    unsigned char ucDepthPriority;
};

class UIMessage;

struct UIMenuEntry {
    Scaleform::Ptr<IMenu> spUnknown00;  // meaning unknown
    IMenu* (*pUnknown08)(const UIMessage&);  // meaning unknown
    void (*pUnknown10)();  // meaning unknown
};

template <class T>
class BSTArrayConstIterator {
protected:
    explicit BSTArrayConstIterator(const T* apEntry) : pUnknown00(apEntry) {}

    const T* pUnknown00;  // meaning unknown
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* apEntry) : BSTArrayConstIterator<T>(apEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arOther) const { return this->pUnknown00 != arOther.pUnknown00; }
    BSTArrayIterator& operator--() { --this->pUnknown00; return *this; }
    T& operator*() const { return *const_cast<T*>(this->pUnknown00); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator rbegin() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + (size - 1)); }
    iterator rend() { return iterator(size == 0 ? 0 : static_cast<T*>(data) - 1); }
};


extern BSReadWriteLock MenuStackRWLock;   // MenuStackRWLock
extern BSReadWriteLock MenuMapRWLock;   // MenuMapRWLock

template <class K, class V>
struct BSTScatterTableDefaultKVStorage {
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : public S<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& key) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(key.pData), 0);
        return uiCRC;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef K key_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arKey.pData) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V2>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V2& arValue) const
    {
        const entry_type* pFound = GetAt(apTable, auiHashValue, arKey);
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
protected:
    template <class V2>
    bool GetAtImpl(const typename Traits::key_type& arKey, V2& arValue) const
    {
        return this->GetAt(pTable, (*this)(arKey), arKey, arValue);
    }

    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template <class K, class V, class Table>
struct BSTHashMapTraits {
    typedef K key_type;
    typedef V value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {
public:
    bool GetAt(const typename Traits::key_type& arKey, typename Traits::value_type& arValue) const
    {
        return this->GetAtImpl(arKey, arValue);
    }
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, Table<K, V> > > {
};

class BSInputEventReceiver {
public:
    virtual void UnknownVirtual00() = 0;
private:
    unsigned int uiUnknown08;       // meaning unknown
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
private:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct MenuModeCounterChangedEvent;
struct TutorialEvent;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace InterfaceStrings {
const BSFixedString& QCursorMenu();
}


class BSUIMessageData {
public:
    static void SendUIStringUIntMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType,
                                        const BSFixedString& arString, unsigned int auiValue);
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType);
    bool HasMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType) const;
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // UIMessageQueue::pinstanceS

class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent> {
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
    void RefreshCursor();
protected:
    BSTArray<BSFixedString> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu> > MenuStack;
    BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable> MenuMap;
};

// src: PC_PDB_2019 0x1420443b0
void UI::RefreshCursor()
{
    AutoMemContext memContext(static_cast<MEM_CONTEXT>(66), false, 0, 0);

    Scaleform::Ptr<IMenu> spTopMenu;
    UIMenuEntry cursorEntry;
    MenuMapRWLock.LockForRead();
    MenuMap.GetAt(InterfaceStrings::QCursorMenu(), cursorEntry);
    MenuMapRWLock.UnlockRead();

    MenuStackRWLock.LockForRead();
    typedef BSTArray<Scaleform::Ptr<IMenu> >::iterator MenuIterator;
    for (MenuIterator it = MenuStack.rbegin(); !spTopMenu.pObject && it != MenuStack.rend(); --it) {
        IMenu* pMenu = (*it).pObject;
        if (pMenu->ucDepthPriority < 20 && !((pMenu->uiMenuFlags & 0x4000u) > 0))
            spTopMenu = *it;
    }
    MenuStackRWLock.UnlockRead();

    IMenu* pTopMenu = spTopMenu.pObject;
    IMenu* pCursorMenu = cursorEntry.spUnknown00.pObject;
    if (pTopMenu && (pTopMenu->uiMenuFlags & 4u) > 0
        && (!pCursorMenu || !((pCursorMenu->uiMenuFlags & 0x40u) > 0))) {
        BSUIMessageData::SendUIStringUIntMessage(InterfaceStrings::QCursorMenu(), UIMT_SHOW,
                                                 pTopMenu->CustomRendererName, pTopMenu->uiMenuFlags);
    } else {
        bool bCursorOpen = GetMenuOpen(InterfaceStrings::QCursorMenu());
        if (!bCursorOpen) {
            UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            bCursorOpen = pQueue->HasMessage(InterfaceStrings::QCursorMenu(), UIMT_SHOW);
        }
        if (!bCursorOpen)
            return;
        if (!pTopMenu || pTopMenu != pCursorMenu) {
            if (pTopMenu && (pTopMenu->uiMenuFlags & 4u) > 0) {
                BSUIMessageData::SendUIStringUIntMessage(InterfaceStrings::QCursorMenu(), UIMT_UPDATE,
                                                         pTopMenu->CustomRendererName, pTopMenu->uiMenuFlags);
            } else {
                UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                pQueue->AddMessage(InterfaceStrings::QCursorMenu(), UIMT_HIDE);
            }
        }
    }
}
