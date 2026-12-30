#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSExtraData.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTArray_inst.h"
#include "types/BaseExtraList.h"
#include "types/ExtraDataList.h"
#include "shared/BSAutoLockReadLockPolicy.h"

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class RefrInteraction;




void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

template <>
struct BSAutoLockReadLockPolicy<BSReadWriteLock>
{
    static void Lock(BSReadWriteLock& lock) throw() { BSReadWriteLock_LockForRead(&lock); }
    static void Unlock(BSReadWriteLock& lock) throw() { BSReadWriteLock_UnlockRead(&lock); }
};

namespace BSConnectPoint
{
    class Parent
    {
    public:
        uint32_t uiRefCount;
        BSFixedString ParentName;
        BSFixedString Name;
    };
}

typedef BSTSmartPointer<BSConnectPoint::Parent, ::BSTSmartPointerIntrusiveRefCount> ConnectPointParentPointer;

typedef BSTArray<ConnectPointParentPointer, BSTArrayHeapAllocator> ConnectPointParentArray;

struct RefrInteractionPointer
{
    RefrInteraction* pPtr;
};

class RefrInteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class ExtraRefrInteraction : public BSExtraData
{
public:
    RefrInteractionArray interactions;
};

struct FindOccupiedSeat
{
    TESForm**& ppFurniture;
};

TESForm* TESForm_GetFormByEditorID_BSFixedString(const BSFixedString& editorID) throw();
BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* list, uint8_t type) throw();
BSContainer::ForEachResult BSTArray_ForEach_lambda_6b1d99af(RefrInteractionArray* array, const FindOccupiedSeat& functor) throw();

extern BSSpinLock ExtraInteraction_Lock;

struct FindFurnitureForParent
{
    TESForm** ppFurniture;
    TESObjectREFR* pRef;

    __forceinline BSContainer::ForEachResult operator()(const ConnectPointParentPointer& spParent) const throw()
    {
        BSContainer::ForEachResult result = BSContainer::FER_CONTINUE;
        TESForm* form = spParent.pPtr ? TESForm_GetFormByEditorID_BSFixedString(spParent.pPtr->Name) : 0;
        *ppFurniture = form ? (form->cFormType == 4 ? form : 0) : 0;
        if (*ppFurniture)
        {
            TESForm** ppSeatFurniture = ppFurniture;
            ExtraDataList* extraList = pRef->spExtraList.pPtr;
            BSExtraData* extra;
            {
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(extraList->ExtraRWLock);
                extra = BaseExtraList_GetExtraData(&extraList->ExtraData, 0xa9);
            }
            if (extra)
            {
                FindOccupiedSeat findSeat = { ppSeatFurniture };
                BSAutoLock<BSSpinLock> lock(ExtraInteraction_Lock);
                BSTArray_ForEach_lambda_6b1d99af(&static_cast<ExtraRefrInteraction*>(extra)->interactions, findSeat);
            }
            if (*ppFurniture)
                result = BSContainer::FER_STOP;
        }
        return result;
    }
};

template <class T>
struct ArrayConstIter
{
    const T* pCurrent;
    ArrayConstIter() : pCurrent(0) {}
    ArrayConstIter(const T* p) : pCurrent(p) {}
    bool operator!=(const ArrayConstIter& o) const { return pCurrent != o.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    ArrayConstIter& operator++() { ++pCurrent; return *this; }
};

typedef ArrayConstIter<ConnectPointParentPointer> ParentIter;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent>>::ForEach with the furniture lookup lambda inlined
// src: PC_PDB_2019 0x1409c7540
BSContainer::ForEachResult BSTArray_ForEach_lambda_e3bec4de(const ConnectPointParentArray* array, const FindFurnitureForParent& functor) throw()
{
    BSContainer::ForEachResult result = BSContainer::FER_CONTINUE;
    ParentIter it(array->size == 0 ? 0 : static_cast<const ConnectPointParentPointer*>(array->QBuffer()));
    ParentIter end(array->size == 0 ? 0 : static_cast<const ConnectPointParentPointer*>(array->QBuffer()) + array->size);
    for (; it != end; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::FER_CONTINUE)
            break;
    }
    return result;
}
