#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "ENUM_FORM_ID.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSTArray_inst.h"
#include "types/TESFaction.h"
#include "types/TESContainer.h"

class TESActorBase;
class BGSInventoryItem;
class TESObjectREFR;

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

enum PACKAGE_OBJECT_TYPE {};

// The game's memory context (TLS), set for the scope of the call.
extern __declspec(thread) int etMemContextS;
enum MEM_CONTEXT {};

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

// The game's heap delete (MemoryManager), inline as in its callers.
inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
        {
            ExtraDataList* pObj = const_cast<ExtraDataList*>(pPtr);
            pObj->~ExtraDataList();
            ::operator delete(pObj);
        }
    }
    const BSTSmartPointer& operator=(T* apObject);
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    TESActorBase* GetLevCreaOriginalBase() const;
    short GetCount() const;

    mutable long uiRefCount;   // 0x0
};



class TESBoundObject : public TESForm
{
};

// form type 0x1e
class TESObjectBOOK : public TESBoundObject
{
public:
    unsigned char pad_0020[0x150];
    unsigned char cBookFlags;   // 0x170; flag 2: cannot be taken (reasoned name)
};

// form type 0x22
class TESObjectLIGH : public TESBoundObject
{
public:
    unsigned char pad_0020[0x134];
    unsigned int iLightFlags;   // 0x154 (reasoned name)

    bool CanBeCarried() const { return (iLightFlags >> 1) & 1; }   // guess: name (light flag 2)
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSTArrayPrivate
{
    template <class T, class Allocator>
    class BSTArray : public Allocator, public BSTArrayBase
    {
    public:
        struct Iter {
            T* ptr;
            Iter(T* p) : ptr(p) {}
            bool operator!=(const Iter& o) const { return ptr != o.ptr; }
            Iter& operator++() { ++ptr; return *this; }
            T& operator*() const { return *ptr; }
        };
        bool empty() const { return size == 0; }
        Iter begin() { T* first = 0; if (!empty()) first = static_cast<T*>(data); return Iter(first); }
        Iter end() { T* last; if (empty()) last = 0; else last = static_cast<T*>(data) + size; return Iter(last); }
    };
}

class BGSInventoryList
{
public:
    unsigned char pad_0000[0x58];
    BSTArrayPrivate::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;   // 0x58
    unsigned char pad_0070[0x8];
    BSReadWriteLock kRWLock;                    // 0x78
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle GetHandle();
    TESForm* GetSpace() const;
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }   // guess: name (form flag 0x4000)
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    unsigned char pad_0030[0xb0];
    TESBoundObject* pObjectReference;           // 0xe0 (data.pObjectReference)
    unsigned char pad_00e8[0x10];
    BGSInventoryList* pInventoryList;           // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList; // 0x100
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;   // the null reference handle

inline ObjectRefHandle TESObjectREFR::GetHandle()
{
    if (this && !(m_uiRefCount & 0x3ff))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
}

class Actor : public TESObjectREFR
{
public:
    // Placeholder slots: they only place IsInFaction at its real vtable offset.
    virtual void UnknownVirtual250(); virtual void UnknownVirtual258(); virtual void UnknownVirtual260(); virtual void UnknownVirtual268(); virtual void UnknownVirtual270(); virtual void UnknownVirtual278();
    virtual void UnknownVirtual280(); virtual void UnknownVirtual288(); virtual void UnknownVirtual290(); virtual void UnknownVirtual298(); virtual void UnknownVirtual2a0(); virtual void UnknownVirtual2a8();
    virtual void UnknownVirtual2b0(); virtual void UnknownVirtual2b8(); virtual void UnknownVirtual2c0(); virtual void UnknownVirtual2c8(); virtual void UnknownVirtual2d0(); virtual void UnknownVirtual2d8();
    virtual void UnknownVirtual2e0(); virtual void UnknownVirtual2e8(); virtual void UnknownVirtual2f0(); virtual void UnknownVirtual2f8(); virtual void UnknownVirtual300(); virtual void UnknownVirtual308();
    virtual void UnknownVirtual310(); virtual void UnknownVirtual318(); virtual void UnknownVirtual320(); virtual void UnknownVirtual328(); virtual void UnknownVirtual330(); virtual void UnknownVirtual338();
    virtual void UnknownVirtual340(); virtual void UnknownVirtual348(); virtual void UnknownVirtual350(); virtual void UnknownVirtual358(); virtual void UnknownVirtual360(); virtual void UnknownVirtual368();
    virtual void UnknownVirtual370(); virtual void UnknownVirtual378(); virtual void UnknownVirtual380(); virtual void UnknownVirtual388(); virtual void UnknownVirtual390(); virtual void UnknownVirtual398();
    virtual void UnknownVirtual3a0(); virtual void UnknownVirtual3a8(); virtual void UnknownVirtual3b0(); virtual void UnknownVirtual3b8(); virtual void UnknownVirtual3c0(); virtual void UnknownVirtual3c8();
    virtual void UnknownVirtual3d0(); virtual void UnknownVirtual3d8(); virtual void UnknownVirtual3e0(); virtual void UnknownVirtual3e8(); virtual void UnknownVirtual3f0(); virtual void UnknownVirtual3f8();
    virtual void UnknownVirtual400(); virtual void UnknownVirtual408(); virtual void UnknownVirtual410(); virtual void UnknownVirtual418(); virtual void UnknownVirtual420(); virtual void UnknownVirtual428();
    virtual void UnknownVirtual430(); virtual void UnknownVirtual438(); virtual void UnknownVirtual440(); virtual void UnknownVirtual448(); virtual void UnknownVirtual450(); virtual void UnknownVirtual458();
    virtual void UnknownVirtual460(); virtual void UnknownVirtual468(); virtual void UnknownVirtual470(); virtual void UnknownVirtual478(); virtual void UnknownVirtual480(); virtual void UnknownVirtual488();
    virtual void UnknownVirtual490(); virtual void UnknownVirtual498(); virtual void UnknownVirtual4a0(); virtual void UnknownVirtual4a8(); virtual void UnknownVirtual4b0(); virtual void UnknownVirtual4b8();
    virtual void UnknownVirtual4c0(); virtual void UnknownVirtual4c8(); virtual void UnknownVirtual4d0(); virtual void UnknownVirtual4d8(); virtual void UnknownVirtual4e0(); virtual void UnknownVirtual4e8();
    virtual void UnknownVirtual4f0(); virtual void UnknownVirtual4f8(); virtual void UnknownVirtual500(); virtual void UnknownVirtual508(); virtual void UnknownVirtual510(); virtual void UnknownVirtual518();
    virtual void UnknownVirtual520(); virtual void UnknownVirtual528(); virtual void UnknownVirtual530(); virtual void UnknownVirtual538(); virtual void UnknownVirtual540(); virtual void UnknownVirtual548();
    virtual void UnknownVirtual550(); virtual void UnknownVirtual558(); virtual void UnknownVirtual560(); virtual void UnknownVirtual568(); virtual void UnknownVirtual570(); virtual void UnknownVirtual578();
    virtual void UnknownVirtual580(); virtual void UnknownVirtual588(); virtual void UnknownVirtual590(); virtual void UnknownVirtual598(); virtual void UnknownVirtual5a0(); virtual void UnknownVirtual5a8();
    virtual void UnknownVirtual5b0(); virtual void UnknownVirtual5b8(); virtual void UnknownVirtual5c0(); virtual void UnknownVirtual5c8(); virtual void UnknownVirtual5d0(); virtual void UnknownVirtual5d8();
    virtual void UnknownVirtual5e0(); virtual void UnknownVirtual5e8(); virtual void UnknownVirtual5f0(); virtual void UnknownVirtual5f8(); virtual void UnknownVirtual600(); virtual void UnknownVirtual608();
    virtual void UnknownVirtual610(); virtual void UnknownVirtual618(); virtual void UnknownVirtual620(); virtual void UnknownVirtual628(); virtual void UnknownVirtual630(); virtual void UnknownVirtual638();
    virtual void UnknownVirtual640(); virtual void UnknownVirtual648(); virtual void UnknownVirtual650(); virtual void UnknownVirtual658(); virtual void UnknownVirtual660(); virtual void UnknownVirtual668();
    virtual void UnknownVirtual670(); virtual void UnknownVirtual678(); virtual void UnknownVirtual680(); virtual void UnknownVirtual688(); virtual void UnknownVirtual690(); virtual void UnknownVirtual698();
    virtual void UnknownVirtual6a0(); virtual void UnknownVirtual6a8(); virtual void UnknownVirtual6b0(); virtual void UnknownVirtual6b8(); virtual void UnknownVirtual6c0(); virtual void UnknownVirtual6c8();
    virtual void UnknownVirtual6d0(); virtual void UnknownVirtual6d8(); virtual void UnknownVirtual6e0(); virtual void UnknownVirtual6e8(); virtual void UnknownVirtual6f0(); virtual void UnknownVirtual6f8();
    virtual void UnknownVirtual700(); virtual void UnknownVirtual708(); virtual void UnknownVirtual710(); virtual void UnknownVirtual718(); virtual void UnknownVirtual720(); virtual void UnknownVirtual728();
    virtual void UnknownVirtual730(); virtual void UnknownVirtual738(); virtual void UnknownVirtual740(); virtual void UnknownVirtual748(); virtual void UnknownVirtual750(); virtual void UnknownVirtual758();
    virtual void UnknownVirtual760(); virtual void UnknownVirtual768(); virtual void UnknownVirtual770(); virtual void UnknownVirtual778(); virtual void UnknownVirtual780(); virtual void UnknownVirtual788();
    virtual void UnknownVirtual790(); virtual void UnknownVirtual798(); virtual void UnknownVirtual7a0(); virtual void UnknownVirtual7a8(); virtual void UnknownVirtual7b0(); virtual void UnknownVirtual7b8();
    virtual void UnknownVirtual7c0(); virtual void UnknownVirtual7c8(); virtual void UnknownVirtual7d0(); virtual void UnknownVirtual7d8(); virtual void UnknownVirtual7e0(); virtual void UnknownVirtual7e8();
    virtual void UnknownVirtual7f0(); virtual void UnknownVirtual7f8(); virtual void UnknownVirtual800(); virtual void UnknownVirtual808(); virtual void UnknownVirtual810(); virtual void UnknownVirtual818();
    virtual void UnknownVirtual820(); virtual void UnknownVirtual828(); virtual void UnknownVirtual830(); virtual void UnknownVirtual838(); virtual void UnknownVirtual840(); virtual void UnknownVirtual848();
    virtual bool IsInFaction(const TESFaction* apFaction) const;   // slot 266 (+0x850)
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* apForm, PACKAGE_OBJECT_TYPE aeType);
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;                 // 0x0
    TESBoundObject* pObject;                             // 0x8
    int iCount;                                          // 0x10
    int iMaxCount;                                       // 0x14
    BSTSmartPointer<const ExtraDataList> spExtraList;    // 0x18
    int iPriority;                                       // 0x20
    unsigned short usFlags;
    __forceinline ~ObjectstoAcquire() {}

};


template <>
class BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const ObjectstoAcquire& arItem);
};

// The search data passed as aiFilterData (field names are reasoned).
struct AcquireFilterData
{
    TESObjectREFR* pAcquirer;                                   // 0x0
    void* pSearch;                                              // 0x8
    PACKAGE_OBJECT_TYPE eObjectType;                            // 0x10
    TESForm* pTargetForm;                                       // 0x18
    TESFaction* pFaction;                                       // 0x20
    BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> Objects;  // 0x28
};

namespace AIProcessPriv
{
    class AddIfHelper
    {
    public:
        AddIfHelper(AcquireFilterData* apF, const ObjectRefHandle& arH) : pFilter(apF), hRef(arH) {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        AcquireFilterData* pFilter;
        ObjectRefHandle hRef;
    };

    bool EvaluateReferenceforAcquire(TESObjectREFR* apRef, __int64 aiFilterData);
}

struct lambda_f96015946e0dd7991d09fa2a37e264de
{
    lambda_f96015946e0dd7991d09fa2a37e264de(BGSInventoryItem& arItem, AIProcessPriv::AddIfHelper& arAddIf) : rItem(arItem), rAddIf(arAddIf) {}

    BGSInventoryItem& rItem;
    AIProcessPriv::AddIfHelper& rAddIf;
};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer
BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_f9601594(TESContainer* apContainer, const lambda_f96015946e0dd7991d09fa2a37e264de& arFunc);

// src: PC_PDB_2019 0x140e31650
bool AIProcessPriv::EvaluateReferenceforAcquire(TESObjectREFR* apRef, __int64 aiFilterData)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6f), false, 0, 0);
    AcquireFilterData* pFilter = reinterpret_cast<AcquireFilterData*>(aiFilterData);

    if (!apRef || apRef == pFilter->pAcquirer || apRef->IsDeleted() || apRef->IsTemporary() || apRef->IsDisabled())
        return false;
    if (!pFilter->pAcquirer)
        return true;

    TESBoundObject* pBase = apRef->pObjectReference;
    ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(pBase->cFormType);
    bool bMatches = false;
    bool bIsActor = (apRef->cFormType == 0x41 ? apRef : 0) != 0;
    if (!pFilter->pSearch)
        return true;
    {
        if (pFilter->eObjectType && TESPackage::FormMatchesPackageObjectType(pBase, pFilter->eObjectType))
        {
            Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
            if (pFilter->pFaction && pActor)
                bMatches = pActor->IsInFaction(pFilter->pFaction);
            else
                bMatches = true;
        }
        else if (pFilter->pTargetForm)
        {
            if (pFilter->pTargetForm == pBase)
                bMatches = true;
            else if (bIsActor && reinterpret_cast<TESForm*>(apRef->spExtraList->GetLevCreaOriginalBase()) == pFilter->pTargetForm)
                bMatches = true;
        }
        else if (!pFilter->eObjectType)
            bMatches = true;
    }

    switch (eFormType)
    {
    case 0x1e:
        if (static_cast<TESObjectBOOK*>(pBase)->cBookFlags & 2)
            bMatches = false;
        break;
    case 0x22:
        if (!static_cast<TESObjectLIGH*>(pBase)->CanBeCarried())
            bMatches = false;
        break;
    }

    if (bMatches)
    {
        ObjectstoAcquire objectToAcquire;
        objectToAcquire.usFlags = 0;
        objectToAcquire.pObject = apRef->pObjectReference;
        objectToAcquire.iMaxCount = 0x7fffffff;
        objectToAcquire.hRef = apRef->GetHandle();
        objectToAcquire.iCount = apRef->spExtraList->GetCount();
        objectToAcquire.iPriority = 1;
        objectToAcquire.spExtraList = apRef->spExtraList;
        pFilter->Objects.Add(objectToAcquire);
    }

    switch (pFilter->eObjectType)
    {
    case 0: case 2: case 3: case 6: case 7: case 8: case 9: case 11: case 12: case 13: case 14: case 15: case 16:
    case 17: case 19: case 20:
        if (bIsActor && apRef != TESObjectREFR_pPlayerRefr)
            break;
        // fall through
    default:
        if (eFormType != 0x1f)
            return false;
        break;
    }

    if (apRef->GetSpace() != pFilter->pAcquirer->GetSpace())
        return false;

    AddIfHelper addIf(pFilter, BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef));
    BGSInventoryList* pList = apRef->pInventoryList;
    if (pList)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->kRWLock);
        BSTArrayPrivate::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Iter pItem = pList->data.begin();
        BSTArrayPrivate::BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Iter pEnd = pList->data.end();
        for (; pItem != pEnd; ++pItem)
        {
            if (addIf(*pItem) != BSContainer::kContinue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(apRef);
        if (pContainer)
            TESContainer_ForEachContainerObject_lambda_f9601594(pContainer, lambda_f96015946e0dd7991d09fa2a37e264de(BGSInventoryItem::GetScratchItem(), addIf));
    }
    return false;
}
