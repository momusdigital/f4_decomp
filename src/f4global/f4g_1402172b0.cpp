// The lambda of Workshop::GetAssignmentCategoryForActor that classifies a linked child: when the child is the
// workshop item keyword's reference and the actor owns it, the category is the first assignment category whose
// actor value the actor has.
// The lambda of this function, written out as the closure the compiler generates (its captures and its call
// operator), because the checker binds only placeholders.

#define _CRT_NONSTDC_NO_DEPRECATE
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"

// src: PDB 1.10.155 0x1402172b0 (the target)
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

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): the low ten bits
// of the count are the references, the bits from eleven up the object's handle entry; a private stand-in because the
// shared header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own
// copies of the reference instance (0x14001ee60, 0x14000a2c0, 0x14000a3b0, 0x14000a860, 0x14000b0e0) have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (the class template: its member, IsBitwiseNull, QIndex and QAge); the bodies as the game's own copies
// of the 21 / 5 instance (0x14000aec0, 0x14000aff0, 0x14000afb0) have them
template <int iIndexBits, int iAgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    unsigned int QIndex() const { return iBits & ((1 << iIndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << iAgeBits) - 1) << iIndexBits); }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the bodies as
// the game's own copies of the 21 / 5 instance (0x14000af40, 0x14000afc0, 0x14000aee0) have them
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

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer;  // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (base, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle& operator=(unsigned int aiBits)
    {
        this->iBits = aiBits;
        return *this;
    }
};

// src: PDB 1.10.155 (the base)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the body of the game's own copy of this instance (0x14000ac90): the handle's entry gives the object,
// kept only while the entry is in use, of the handle's age, and still names that entry
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            const unsigned int uiEntryIndex = aHandle.QIndex();
            const unsigned int uiEntryAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || spSmartPointerOut->QHandleEntryIndex() != uiEntryIndex)
            {
                aHandle = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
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

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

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
            *(&(*this)[uiIndex]) = NiPointer<TESObjectREFR>(arItem);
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

class Actor;

// src: PDB 1.10.155 (class, base, members)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    Actor* GetOwnerAsRef() const;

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
    uint8_t unknown0b8[0x48]; // 0xb8..0x100
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;          // 0x10b
    unsigned char unknown10c[0x4];
};

// src: PDB 1.10.155 (base; the size, 0x190)
class ActorValueInfo : public TESForm
{
public:
    uint8_t unknown020[0x170];
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (base; the size, 0x28)
class BGSKeyword : public TESForm
{
public:
    BSFixedString cFormEditorID; // 0x20
};

// src: PDB 1.10.155 (class template BSTSingletonImplicit and its QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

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

// src: PDB 1.10.155 (base, members)
class ExtraLinkedRefChildren : public BSExtraData
{
public:
    struct LinkedRefChild
    {
        BGSKeyword* pKeyword;  // 0x00
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hREFR; // 0x08
    };

    uint8_t unknown018[0x20]; // 0x18
};

namespace Workshop
{
    // src: PDB 1.10.155 (enumeration: the values the code uses)
    enum AssignmentCategory : char
    {
        UNASSIGNED = 0,
        FAMILY = 1,
        FOOD = 2,
        SAFETY = 3,
        PROVISIONER = 4,
        SCAVENGER = 5,
        VENDOR_GENERAL = 6,
        VENDOR_CLINIC = 7,
        VENDOR_CLOTHING = 8,
        VENDOR_ARMOR = 9,
        VENDOR_WEAPONS = 10,
        MISCELLANEOUS = 11,
        COUNT = 12
    };
}

// src: PDB 1.10.155 (the class's capture members, in the compiler's order)
class lambda_a51ed7bf7388483aa26c2292d1687327
{
public:
    BSContainer::ForEachResult operator()(ExtraLinkedRefChildren::LinkedRefChild& arChild) const;

    TESObjectREFR& arActor;                     // 0x00
    Workshop::AssignmentCategory& category;     // 0x08
};

extern BGSDefaultObject DAT_1458dff20;       // Workshop::WorkshopItemKeyword (src: PDB 1.10.155)
extern const TESForm* DAT_1458e0a20[12];     // Workshop::ppAssignmentCategoryActorValueFormsA (src: PDB 1.10.155)

BSContainer::ForEachResult lambda_a51ed7bf7388483aa26c2292d1687327::operator()(ExtraLinkedRefChildren::LinkedRefChild& arChild) const
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spitem(arChild.hREFR);
    if (spitem)
    {
        if (arChild.pKeyword == DAT_1458dff20.QForm())
        {
            ActorValue& rAV = ActorValue::QInstance(); // Q14: the ActorValue singleton reference, kept for the bytes (the PDB lists no such local)
            if (spitem->GetBaseActorValue(*rAV.pRESOURCE_BED) == 0.0f)
            {
                if (&arActor == spitem->spExtraList.pPtr->GetOwnerAsRef())
                {
                    unsigned int i = 0;
                    while ((category == Workshop::UNASSIGNED || category == Workshop::MISCELLANEOUS) && i < 12)
                    {
                        const TESForm* pForm = DAT_1458e0a20[i];
                        if (pForm)
                        {
                            const ActorValueInfo* pAVInfo = pForm->cFormType == 0x62 // AVIF_ID (src: PDB 1.10.155)
                                ? static_cast<const ActorValueInfo*>(pForm)
                                : static_cast<const ActorValueInfo*>(static_cast<const BGSDefaultObject*>(pForm)->QForm());
                            if (pAVInfo && spitem->GetBaseActorValue(*pAVInfo) > 0.0f)
                                category = static_cast<Workshop::AssignmentCategory>(i);
                        }
                        ++i;
                    }
                    if (category == Workshop::UNASSIGNED)
                        category = Workshop::MISCELLANEOUS;
                }
            }
        }
    }
    return (category == Workshop::UNASSIGNED || category == Workshop::MISCELLANEOUS) ? BSContainer::Continue : BSContainer::Stop;
}
