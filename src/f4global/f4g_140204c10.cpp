// The lambda of TerminalUtils::EstablishTerminalLinks that checks a child reference against the
// terminal-link keyword and collects the linked children to unlink.
// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.

#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <string.h>
#include <new>

// src: PDB 1.10.155 0x140204c10 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

class HandleManager;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge; the shared header declares
// only the member)
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits; // 0x00
};

// src: PDB 1.10.155 (the member, the default and copy constructors, the destructor, the assignment from a
// pointer, the conversion, the dereference, getPtr, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject; // 0x00
};

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// src: PDB 1.10.155 (the base)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        Manager::GetSmartPointer(arHandle, *this);
    }
};

// src: PDB 1.10.155 (the class template and its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

        unsigned int iHandleEntryBits;               // 0x00
        NiPointer<BSHandleRefObject> spPointer;      // 0x08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<TESObjectREFR>& arSmartPointer)
    {
        if (!arHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = arHandle.QIndex();
            const unsigned int uiEntryAge = arHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            arSmartPointer = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || arSmartPointer->QHandleEntryIndex() != uiEntryIndex)
             {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class over the kit's allocator and base: operator[], AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    template <class TItem>
    unsigned int Add(TItem arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff)
        {
            TItem itemCopy(arItem); // Q14: a copy of the item, kept for the bytes (the PDB lists no such local); 192 B with it (the game's size), 184 B without
            new (&(*this)[uiIndex]) T(itemCopy);
        }
        return uiIndex;
    }
};

// src: PDB 1.10.155 (the base, size 0x20: the array and its own overhead)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (members)
template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                                   // 0x00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;     // 0x08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;   // 0x20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA; // 0x38
    unsigned char cNotifying;                                           // 0x50
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount; // 0x00
};

// src: PDB 1.10.155 (members)
class BaseExtraList
{
public:
    BSExtraData* pHead;    // 0x00
    BSExtraData** ppTail;  // 0x08
    unsigned char* pFlags; // 0x10
};

// src: PDB 1.10.155 (class, base, members)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BaseExtraList ExtraData;    // 0x08
    BSReadWriteLock ExtraRWLock; // 0x20
};

// src: PDB 1.10.155 (class, the bases up to 0xb8 in the PDB's order, the members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // src: PDB 1.10.155 (BSHandleRefObject::QHandleEntryIndex; the shared header declares no QHandleEntryIndex):
    // the bits from eleven up the count are the object's handle entry
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    uint8_t unknown0b8[0x48]; // 0xb8..0x100
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;          // 0x10b
    unsigned char unknown10c[0x4];
};

// src: PDB 1.10.155 (base; the size, 0x28)
class BGSKeyword : public TESForm
{
public:
    BSFixedString cFormEditorID; // 0x20
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueInfo;

// src: PDB 1.10.155 (base, the member at its offset)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t unknown000[0x370];
    ActorValueInfo* pRESOURCE_BED; // 0x370
};

// src: PDB 1.10.155 (base, the member and its accessor)
class BGSDefaultObject : public TESForm
{
public:
    TESForm* QForm() const { return pForm; }

    TESForm* pForm; // 0x20
};

namespace PowerUtils
{
    class PowerGrid;
}

namespace Workshop
{
    // src: PDB 1.10.155 (base, members)
    class ExtraData : public BSExtraData
    {
    public:
        PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& arRefr);

        PowerUtils::PowerGrid* pCurrentPowerGrid;                            // 0x18
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;  // 0x20
    };
}

// src: PDB 1.10.155 (the class's capture members, in the compiler's order)
class lambda_6a5107356313abfd0bb485140bf7f92a
{
public:
    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arhChild) const;

    Workshop::ExtraData*& pworkbenchExtra;        // 0x00
    PowerUtils::PowerGrid*& pterminalGrid;         // 0x08
    BSScrapArray<TESObjectREFR*>& terminalLinksA;  // 0x10
    BSScrapArray<TESObjectREFR*>& refsToUnlinkA;   // 0x18
};

extern const char* DAT_1436dbd68; // sTerminalLinkKeywordPrefix.uValue.str (src: PDB 1.10.155)
extern BGSDefaultObject DAT_1458dff20; // Workshop::WorkshopItemKeyword (src: PDB 1.10.155)
extern const TESForm* DAT_1458e0a20[12]; // Workshop::ppAssignmentCategoryActorValueFormsA (src: PDB 1.10.155)

BSContainer::ForEachResult lambda_6a5107356313abfd0bb485140bf7f92a::operator()(BGSKeyword* apKeyword,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > arhChild) const
{

    if (apKeyword)
    {
        const char* pPrefix = DAT_1436dbd68; // Q14: the keyword prefix string, kept for the bytes (the PDB lists no such local); 293 B with it, 318 B reading the stored prefix at each use
        if (_strnicmp(apKeyword->GetFormEditorID(), pPrefix, strlen(pPrefix)) != 0)
            return BSContainer::Continue;

        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spchild(arhChild);
        if (!spchild)
            return BSContainer::Continue;

        if (pworkbenchExtra->GetPowerGrid(*spchild) == pterminalGrid)
        {
            unsigned int uiFound = 0xffffffff;
            for (unsigned int i = 0; i < terminalLinksA.size && uiFound == 0xffffffff; ++i)
            {
                if (terminalLinksA[i] == spchild)
                    uiFound = i;
            }
            if (uiFound != 0xffffffff)
                return BSContainer::Continue;
        }
        refsToUnlinkA.Add(spchild);

        return BSContainer::Continue;
    }
    else
    {
        return BSContainer::Continue;
    }

}
