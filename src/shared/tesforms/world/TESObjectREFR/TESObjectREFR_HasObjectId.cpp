#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "types/TESContainer.h"

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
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
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};





// src: PC_PDB_2019 (TESBoundObject, a TESForm)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's next stack at 0x10, its extra data list at 0x18)
class BGSInventoryItem
{
public:
    struct Stack
    {
        void* pVTable;
        unsigned int iRefCount;
        unsigned int uiPad0C;
        Stack* pNextStack;
        ExtraDataList* spExtra;
    };

    static BGSInventoryItem& GetScratchItem();

    // Visits the stacks until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (Stack* pStack = pStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

enum
{
    FORM_COMPONENT_CONTAINER = 0x544e4343,   // the container component's type, 'CCNT'
};

TESContainer* TESForm_GetFormComponent_2(const TESBoundObject* apForm, unsigned int auiComponentType);   // TESForm::GetFormComponent
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRefr);   // BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer

// src: PC_PDB_2019 (TESObjectREFR, 272 bytes: its BSHandleRefObject at 0x20, data.objectReference at 0xe0, pInventoryList at 0xf8)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const;

    char cOBJ_REFR[0xb0];
    TESBoundObject* pObjectReference;
    char cOBJ_REFR2[0x10];
    BGSInventoryList* pInventoryList;
};

// The reference a handle names, kept alive while the pointer is held.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRefr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spRefr);
    return spRefr;
}

// Finds an inventory object by its form ID, or (unless told to skip it) an item stack that came from a reference with it.
struct ForEachContainerObjectFindFormID
{
    // Checks the original reference of one stack.
    struct StackVisitor
    {
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
        {
            NiPointer<TESObjectREFR> spRefr(GetSmartPointer(arStack.spExtra->GetOriginalReferenceHandle()));
            if (spRefr && spRefr->iFormID == rFind.uiFormID)
                rFind.bFound = true;
            return rFind.bFound ? BSContainer::Stop : BSContainer::Continue;
        }

        ForEachContainerObjectFindFormID& rFind;
    };

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (arItem.pObject->iFormID == uiFormID)
            bFound = true;
        else if (!bSkipRefHandleCheck)
        {
            StackVisitor kStackVisitor = { *this };
            arItem.ForEachStack(kStackVisitor);
        }
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    unsigned int uiFormID;
    bool bSkipRefHandleCheck;
    bool bFound;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    ForEachContainerObjectFindFormID& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_31b7cbe8(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// Whether the reference holds an object with the form ID (or a stack that came from a reference with it).
// src: PC_PDB_2019 0x1403fb1a0
bool TESObjectREFR::HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const
{
    ForEachContainerObjectFindFormID findFormID = { aId, abSkipRefHandleCheck, false };
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (it->pObject->iFormID == findFormID.uiFormID)
                findFormID.bFound = true;
            else if (!findFormID.bSkipRefHandleCheck)
            {
                ForEachContainerObjectFindFormID::StackVisitor kStackVisitor = { findFormID };
                BSContainer::ForEachResult eStackResult = BSContainer::Continue;
                for (const BGSInventoryItem::Stack* pStack = it->pStackData; eStackResult == BSContainer::Continue && pStack; pStack = pStack->pNextStack)
                    eStackResult = kStackVisitor(*pStack);
            }
            if (findFormID.bFound)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = pObjectReference ? TESForm_GetFormComponent_2(pObjectReference, FORM_COMPONENT_CONTAINER) : 0;
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), findFormID };
            TESContainer_ForEachContainerObject_lambda_31b7cbe8(pContainer, kVisitor);
        }
    }
    return findFormID.bFound;
}
