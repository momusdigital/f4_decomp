#define BSSPINLOCK_INLINE_LOCK
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include <intrin.h>
#include <new>
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/MenuModeCounterChangedEvent.h"
#include "types/IMenu.h"
#include "types/BSInputEventReceiver.h"
#include "types/HUDModeType.h"
#include "types/MenuModeChangeEvent.h"

enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42   // Q14: statement order, temporaries and loop/condition forms in this function were chosen to reproduce the original code.
// src: reasoned (the UI system's allocations)
};

extern __declspec(thread) MEM_CONTEXT etMemContextS;   // the thread's memory context

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0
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


// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>: pString, sLen, sMaxLen)
template <class CharType, int Capacity, class MemoryPolicy>
class BSStringT
{
public:
    BSStringT(const CharType* apString) : pString(0), sLen(0), sMaxLen(0)
    {
        Set(apString, 0);
    }
    BSStringT(const BSStringT& arOther) : pString(0), sLen(0), sMaxLen(0)
    {
        Set(arOther.pString ? arOther.pString : "", 0);
    }
    ~BSStringT()
    {
        CharType* pOldString = pString;
        if (pOldString)
        {
            MemoryManager::Instance().Deallocate(pOldString, false);
            pString = 0;
        }
    }
    bool Set(const CharType* apString, uint64_t auiLength);   // 0x140044040

    CharType* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class IMultiActivateUser;
class MultiActivateManager;
struct PickRefUpdateEvent;
struct BSTSmartPointerIntrusiveRefCount;

template <class TPointerTarget, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr)
    {
        if (aRhs.pPtr)
            Policy::Acquire(aRhs.pPtr);
    }
    ~BSTSmartPointer()
    {
        Policy::Release(pPtr);
    }
    TPointerTarget* operator->() const { return pPtr; }
    TPointerTarget* pPtr;
};

template <class T>
class BSTEventSource;
class TESObjectREFR;

struct PickRefUpdateEvent
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
    bool HasChanged;
    bool ActivateDistChange;
    bool ConnectionTypeChange;
};


template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() : pItem(0) {}
    BSTArrayIterator(T* item) : pItem(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pItem(other.pItem) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& other) { if (this != &other) pItem = other.pItem; return *this; }
    ~BSTArrayIterator() {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }
private:
    T* pItem;
};

// src: PC_PDB_2019 (class BSTSmallArrayHeapAllocatorCore, 16 bytes)
class BSTSmallArrayHeapAllocatorCore
{
public:
    uint32_t QAllocSize() const { return uiAllocSize; }
    void Deallocate();   // 0x141b11be0
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <uint32_t Capacity>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator()
    {
        ExtendedBuffer.Core.uiAllocSize = 0;
        ExtendedBuffer.Core.uiUsingInternalBuffer = 1;
    }
    uint32_t QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[Capacity + 8];
    } ExtendedBuffer;
};

template <class T, class ArrayAllocator>
class BSTArray : public ArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }
    template <class U>
    void ConstructItems(uint32_t fromIndex, uint32_t count, const U& value)
    {
        T* items = static_cast<T*>(ArrayAllocator::QBuffer()) + fromIndex;
        for (uint32_t i = 0; i < count; ++i)
            new (items + i) T(value);
    }
    void DestructItems(uint32_t fromIndex, uint32_t count)
    {
        T* items = static_cast<T*>(ArrayAllocator::QBuffer()) + fromIndex;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    void Clear(bool freeMemory)
    {
        if (ArrayAllocator::QBuffer())
        {
            DestructItems(0, BSTArrayBase::size);
            if (freeMemory)
                ArrayAllocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
    uint32_t QSize() const { return BSTArrayBase::size; }
    BSTArrayIterator<T> begin()
    {
        T* items;
        if (BSTArrayBase::size == 0)
            items = 0;
        else
            items = static_cast<T*>(ArrayAllocator::QBuffer());
        return BSTArrayIterator<T>(items);
    }
    BSTArrayIterator<T> end()
    {
        T* items;
        if (BSTArrayBase::size == 0)
            items = 0;
        else
            items = static_cast<T*>(ArrayAllocator::QBuffer()) + BSTArrayBase::size;
        return BSTArrayIterator<T>(items);
    }
    uint32_t Add(const T& value)
    {
        uint32_t index = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<ArrayAllocator>(this), ArrayAllocator::QAllocSize(), sizeof(T));
        if (index != 0xffffffff)
            ConstructItems(index, 1, value);
        return index;
    }
    template <class TargetT, class TargetAllocator>
    bool CopyTo(BSTArray<TargetT, TargetAllocator>& targetArray) const;
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<Count * sizeof(T)> >
{
};

class MultiActivateUseRolloverEvent
{
public:
    enum ValueType
    {
        kSingle = 0,
        kPair = 1
    };
};

template <class T>
struct BSTOptional
{
    void Set(const T& arVal)
    {
        if (hasValue)
            value = arVal;
        else
        {
            value = arVal;
            hasValue = true;
        }
    }
    void Clear()
    {
        if (hasValue)
            hasValue = false;
    }
    T value;
    bool hasValue;
};

template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();
    void SetValue(int val)
    {
        BSAutoLock<BSSpinLock> autoLock(lock);
        data.Set(val);
        BroadcastEvent();
    }
    void ClearValue()
    {
        BSAutoLock<BSSpinLock> autoLock(lock);
        data.Clear();
        BroadcastEvent();
    }
    BSTOptional<int> data;
    BSSpinLock lock;
};

enum BSEventNotifyControl
{
    kContinue = 0
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& event, BSTEventSource<T>* eventSource);
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_SHOW = 1,   // src: reasoned
    UI_MESSAGE_HIDE = 3    // src: reasoned
};

struct TutorialEvent;
namespace Scaleform { template <class C> class Ptr; }
struct BSTDefaultScatterTable;
struct UIMenuEntry;

template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};


template <class Key, class Value, class Table>
class BSTHashMap
{
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
};

// src: PC_PDB_2019 (class UI, fields up to uiMenuMode)
class UI : public BSInputEventReceiver,
           public BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>,
           public BSTEventSource<MenuOpenCloseEvent>,
           public BSTEventSource<MenuModeChangeEvent>,
           public BSTEventSource<MenuModeCounterChangedEvent>,
           public BSTEventSource<TutorialEvent>
{
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);   // 0x142042160

    BSTArray<BSFixedString, BSTArrayHeapAllocator> ReleasedMoviesA;
    BSTArray<Scaleform::Ptr<IMenu>, BSTArrayHeapAllocator> MenuStack;
    BSTHashMap<BSFixedString, UIMenuEntry, BSTDefaultScatterTable> MenuMap;
    BSSpinLock ProcessMessagesLock;
    unsigned int uiMenuMode;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;   // BSTSingletonSDM<UI>::pinstanceS

inline UI& QUIInstance()
{
    return *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}

class UIMessageQueue;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;   // BSTSingletonSDM<UIMessageQueue>::pinstanceS

class UIMessageQueue : public BSTSingletonSDM<UIMessageQueue, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);   // 0x14204cb90
    static UIMessageQueue& QInstance() { return *BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }
};

namespace InterfaceStrings
{
    const BSFixedString& QMultiActivateMenu();
    const BSFixedString& QDialogueMenu();
    const BSFixedString& QVATSMenu();
}
namespace HUDMode
{
    const HUDModeType& QDialogueMode();
}
namespace SendHUDMessage
{
    void SetHUDMode(const HUDModeType& mode, bool enable);
}
namespace UIUtils
{
    template <class TFirstArray, class TSecondArray>
    bool ArraysEqual(const TFirstArray& firstArray, const TSecondArray& secondArray);
}

extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;   // BSUntypedPointerHandle<21,5>::hNull

class MultiActivateManager : public BSTEventSink<MenuOpenCloseEvent>,
                             public BSTEventSink<PickRefUpdateEvent>,
                             public BSTSingletonSDM<MultiActivateManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    enum BUTTON_INDEX
    {
        kUnknown0 = 0
    };
    // src: PC_PDB_2019 (struct MultiActivateManager::ButtonInfo, 32 bytes)
    struct ButtonInfo
    {
        ButtonInfo(BUTTON_INDEX aeButtonIndex) : TextStr(""), eButtonIndex(aeButtonIndex), IsEnabled(true)   // 0x140b7b5b0
        {
        }
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;
        BUTTON_INDEX eButtonIndex;
        bool IsEnabled;
    };
    virtual BSEventNotifyControl ProcessEvent(const PickRefUpdateEvent& arEvent, BSTEventSource<PickRefUpdateEvent>*);
private:
    void ClearButtons();   // 0x140b7b6e0
    bool UpdateButtons(const BSTSmallArray<ButtonInfo, 4>& nextButtonsDataA)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(RWLock);
        if (!UIUtils::ArraysEqual(ButtonsDataA, nextButtonsDataA))
        {
            nextButtonsDataA.CopyTo(ButtonsDataA);
            return true;
        }
        return false;
    }
    BSReadWriteLock RWLock;
    BSTArray<BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> UsersList;
    BSTSmallArray<ButtonInfo, 4> ButtonsDataA;
    BSTValueEventSource<MultiActivateUseRolloverEvent> UseRollover;
    bool ButtonsActive;
    bool ButtonsDirty;
};

class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
    virtual void UpdatePickRef(const PickRefUpdateEvent& arEvent);
    virtual void PopulateData(MultiActivateManager::BUTTON_INDEX eButtonIndex, MultiActivateManager::ButtonInfo& buttonInfo);
};

struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(IMultiActivateUser* pObject)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
    }
    static void Release(IMultiActivateUser* pObject)
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }
};

static bool CanShowMultiActivate()
{
    return !QUIInstance().GetMenuOpen(InterfaceStrings::QDialogueMenu()) &&
           !QUIInstance().GetMenuOpen(InterfaceStrings::QVATSMenu()) &&
           !(QUIInstance().uiMenuMode > 0);
}

// src: PC_PDB_2019 0x140b7ac70
BSEventNotifyControl MultiActivateManager::ProcessEvent(const PickRefUpdateEvent& arEvent, BSTEventSource<PickRefUpdateEvent>*)
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, 0, 0);
    const bool bMenuOpen = QUIInstance().GetMenuOpen(InterfaceStrings::QMultiActivateMenu());
    if (!CanShowMultiActivate() ||
        (arEvent.Handle == BSUntypedPointerHandle_21_5_hNull && !ButtonsActive))
    {
        ClearButtons();
        if (bMenuOpen)
            UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QMultiActivateMenu(), UI_MESSAGE_HIDE);
    }
    else
    {
        ButtonsActive = false;
        ButtonsDirty = false;
        BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> > userIter;
        for (userIter = UsersList.begin(); userIter != UsersList.end(); ++userIter)
            (*userIter)->UpdatePickRef(arEvent);
        BSTSmallArray<ButtonInfo, 4> nextButtonsDataA;
        for (int i = 0; i < 4; ++i)
        {
            ButtonInfo nextButton(static_cast<BUTTON_INDEX>(i));
            BSTArrayIterator<BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> > userIter;
            for (userIter = UsersList.begin(); !nextButton.spCallbackObj.pPtr && userIter != UsersList.end(); ++userIter)
                (*userIter)->PopulateData(nextButton.eButtonIndex, nextButton);
            if (nextButton.spCallbackObj.pPtr)
                nextButtonsDataA.Add(nextButton);
        }
        ButtonsActive = nextButtonsDataA.QSize() != 0;
        ButtonsDirty = UpdateButtons(nextButtonsDataA);
        if (ButtonsDirty)
        {
            if (nextButtonsDataA.QSize() == 4)
            {
                UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QMultiActivateMenu(), UI_MESSAGE_SHOW);
            }
            else if (bMenuOpen)
            {
                UIMessageQueue::QInstance().AddMessage(InterfaceStrings::QMultiActivateMenu(), UI_MESSAGE_HIDE);
            }
            if (nextButtonsDataA.QSize() == 1)
            {
                UseRollover.SetValue(0);
            }
            else if (nextButtonsDataA.QSize() == 2)
            {
                UseRollover.SetValue(1);
            }
            else
            {
                UseRollover.ClearValue();
            }
            SendHUDMessage::SetHUDMode(HUDMode::QDialogueMode(), nextButtonsDataA.QSize() == 4);
        }
    }
    return kContinue;
}
