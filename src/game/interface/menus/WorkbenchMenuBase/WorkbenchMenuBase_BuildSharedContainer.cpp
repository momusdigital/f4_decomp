#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <new>
#include "types/BGSKeyword.h"
#include "types/TESContainer.h"

class BGSLocation;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct InventoryItems : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSInventoryList {
  public:
    char eventSource[0x58];
    InventoryItems items;
};
// GetHandle returns the handle through a caller-owned buffer after the object pointer.
extern RefHandle &TESObjectREFR_GetHandle(TESObjectREFR *self, RefHandle &result);
// The constructor returns the allocated reference for the pointer assignment.
extern TESObjectREFR *TESObjectREFR_ctor(TESObjectREFR *self);

struct ReferenceMethods {
    void (*preceding[170])();
    void (*SetObjectReference)(TESObjectREFR *, TESBoundObject *);
};

static inline void SetObjectReference(TESObjectREFR *ref, TESBoundObject *object) {
    (*reinterpret_cast<const ReferenceMethods *const *>(ref))->SetObjectReference(ref, object);
}

static inline TESObjectREFR *CreateReference() {
    TESObjectREFR *ref =
        static_cast<TESObjectREFR *>(MemoryManager::Instance().Allocate(sizeof(TESObjectREFR), 16, true));
    return ref ? TESObjectREFR_ctor(ref) : 0;
}

class PlayerCharacter : public TESObjectREFR {};
template <class T> class NiPointer {
  public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T *rhs) {
        if (rhs)
            rhs->IncRefCount();
        m_pObject = rhs;
    }
    NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
        T *next = rhs.m_pObject;
        if (next)
            next->IncRefCount();
        m_pObject = next;
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *rhs) {
        if (m_pObject != rhs) {
            T *old = m_pObject;
            if (rhs)
                rhs->IncRefCount();
            m_pObject = rhs;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef NiPointer<TESObjectREFR> RefPtr;
struct RefIteratorBase {
    ~RefIteratorBase() {}
};
struct RefIterator : RefIteratorBase {
    RefPtr *pos;
    RefIterator(RefPtr *value) : pos(value) {}
    RefIterator(const RefIterator &rhs) : pos(rhs.pos) {}
    ~RefIterator() {}
    RefPtr &operator*() const { return *pos; }
    RefIterator &operator++() {
        ++pos;
        return *this;
    }
    bool operator!=(const RefIterator &rhs) const { return pos != rhs.pos; }
};
struct RefArray : BSTArrayHeapAllocator, BSTArrayBase {
    RefPtr *begin() const {
        RefPtr *first = 0;
        if (size)
            first = (RefPtr *)data;
        return first;
    }
    RefPtr *end() const {
        RefPtr *last;
        if (!size)
            last = 0;
        else
            last = (RefPtr *)data + size;
        return last;
    }
    __forceinline void Clear() {
        if (data) {
            RefPtr *it = (RefPtr *)data;
            if (size) {
                size_t count = size;
                do {
                    it->~RefPtr();
                    ++it;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
    }
    void Push(const RefPtr &value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned pos = AddUninitialized(allocator, capacity, sizeof(RefPtr));
        if (pos != ~0u)
            new ((RefPtr *)data + pos) RefPtr(value);
    }
};
// Only the array base is constructed and destroyed out of line. The allocator is initialized inline.
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    ScrapArray() { BSTArrayBase_ctor(this); }
    ~ScrapArray() {
        if (data) {
            RefPtr *it = static_cast<RefPtr *>(data);
            if (size) {
                size_t count = size;
                do {
                    it->~RefPtr();
                    ++it;
                } while (--count);
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
namespace DeferredDeleter {
void Add(const RefHandle &ahRef);
}
extern void TESForm_SetTemporary(TESForm *);
namespace Workshop {
TESObjectREFR *GetWorkshop(TESObjectREFR &arRefr);
}
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *);
enum ITEM_REMOVE_REASON : int;
extern void TESObjectREFR_RemoveAllItems(TESObjectREFR *, TESObjectREFR *, ITEM_REMOVE_REASON);
extern TESObjectREFR *TESObjectREFR_GetLinkedRef(const TESObjectREFR *, BGSKeyword *);
extern void TESObjectREFR_CopyInventoryList(const TESObjectREFR *, TESObjectREFR *, bool, bool);
extern unsigned BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add(RefArray *, const RefPtr &);
extern unsigned BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR(RefArray *, TESObjectREFR *);
extern unsigned BSTArray_Add_NiPointer_TESObjectREFR_PlayerCharacter(RefArray *, NiPointer<PlayerCharacter>);
namespace Workshop {
void GetWorkshopContainer(TESObjectREFR &arWorkshop, RefPtr &arspOutWorkshopCont);
}
extern BGSLocation *TESObjectREFR_GetCurrentLocation(const TESObjectREFR *);
extern BGSLocation *BGSLocation_FindLocationWithKeyword(BGSLocation *, const BGSKeyword *);
extern void Workshop_AddOtherContainers(ScrapArray &, const BGSLocation *, bool);
extern bool BSTArray_AppendTo_TESObjectREFR(const ScrapArray *, RefArray &);
struct InventoryComparator {};
extern unsigned ArrayPartitionRecursive_lambda_566394d5(InventoryItems *, const InventoryComparator &, unsigned, unsigned);
extern void ArrayQuickSortRecursive_lambda_566394d5(InventoryItems *, const InventoryComparator &, unsigned, unsigned);
extern BGSKeyword *LinkedWorkbenchContainer_DO_pForm;
extern BGSKeyword *Workshop_WorkshopLocationLinkKeyword_pForm;
extern PlayerCharacter *pPlayer_2;
class WorkbenchMenuBase {
    char menu[0xe0];
    RefPtr spSharedContainerRef, spWorkbenchContainerRef;
    RefArray SharedContainersA;
    char craftingState[0x2f8 - 0x108];
    RefPtr spWorkbenchRef;

  protected:
    void BuildSharedContainer();
};
// src: PC_PDB_2019 0x140beb430
void WorkbenchMenuBase::BuildSharedContainer() {
    if (spSharedContainerRef.m_pObject) {
        RefHandle handle;
        DeferredDeleter::Add(TESObjectREFR_GetHandle(spSharedContainerRef.m_pObject, handle));
    }
    spSharedContainerRef = 0;
    spSharedContainerRef = CreateReference();
    TESForm_SetTemporary(spSharedContainerRef.m_pObject);
    TESObjectREFR *workshop = spWorkbenchRef.m_pObject ? Workshop::GetWorkshop(*spWorkbenchRef.m_pObject) : 0;
    if (workshop)
        SetObjectReference(spSharedContainerRef.m_pObject, workshop->data.pObjectReference);
    else {
        TESObjectREFR *base = spWorkbenchRef.m_pObject && TESObjectREFR_HasContainer(spWorkbenchRef.m_pObject)
                                  ? spWorkbenchRef.m_pObject
                                  : pPlayer_2;
        SetObjectReference(spSharedContainerRef.m_pObject, base->data.pObjectReference);
    }
    TESObjectREFR_RemoveAllItems(spSharedContainerRef.m_pObject, 0, ITEM_REMOVE_REASON(0));
    TESObjectREFR *linked = 0;
    // Q14: Check the keyword inside the workbench guard before selecting the fallback.
    if (spWorkbenchRef.m_pObject)
        linked = LinkedWorkbenchContainer_DO_pForm ? TESObjectREFR_GetLinkedRef(spWorkbenchRef.m_pObject, LinkedWorkbenchContainer_DO_pForm) : 0;
    spWorkbenchContainerRef = linked ? linked : spWorkbenchRef.m_pObject;
    SharedContainersA.Clear();
    if (!workshop && linked)
        workshop = Workshop::GetWorkshop(*linked);
    if (workshop) {
        if (spWorkbenchRef.m_pObject)
            BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add(&SharedContainersA, spWorkbenchRef);
        RefPtr spcont;
        Workshop::GetWorkshopContainer(*workshop, spcont);
        if (spcont.m_pObject)
            SharedContainersA.Push(spcont);
        if (linked)
            BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR(&SharedContainersA, linked);
        BGSLocation *location =
            workshop && TESObjectREFR_GetCurrentLocation(workshop) ? BGSLocation_FindLocationWithKeyword(TESObjectREFR_GetCurrentLocation(workshop), Workshop_WorkshopLocationLinkKeyword_pForm) : 0;
        ScrapArray otherContainersA;
        Workshop_AddOtherContainers(otherContainersA, location, false);
        BSTArray_AppendTo_TESObjectREFR(&otherContainersA, SharedContainersA);
        RefIterator first(SharedContainersA.begin());
        RefIterator last(SharedContainersA.end());
        for (; first != last; ++first) {
            RefPtr ref = *first;
            TESObjectREFR_CopyInventoryList(ref.m_pObject, spSharedContainerRef.m_pObject, false, true);
        }
    } else {
        if (spWorkbenchRef.m_pObject) {
            TESObjectREFR_CopyInventoryList(spWorkbenchRef.m_pObject, spSharedContainerRef.m_pObject, false, true);
            BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add(&SharedContainersA, spWorkbenchRef);
        }
        if (linked) {
            TESObjectREFR_CopyInventoryList(linked, spSharedContainerRef.m_pObject, false, true);
            BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add_TESObjectREFR(&SharedContainersA, linked);
        }
        TESObjectREFR_CopyInventoryList(pPlayer_2, spSharedContainerRef.m_pObject, false, true);
        BSTArray_Add_NiPointer_TESObjectREFR_PlayerCharacter(&SharedContainersA, NiPointer<PlayerCharacter>(pPlayer_2));
    }
    InventoryItems &items = spSharedContainerRef.m_pObject->pInventoryList->items;
    InventoryComparator sortInvList;
    if (items.size > 1) {
        unsigned last = items.size - 1;
        if (last > 0) {
            unsigned pivot = ArrayPartitionRecursive_lambda_566394d5(&items, sortInvList, 0, last);
            if (pivot)
                ArrayQuickSortRecursive_lambda_566394d5(&items, sortInvList, 0, pivot - 1);
            if (pivot < items.size - 1)
                ArrayQuickSortRecursive_lambda_566394d5(&items, sortInvList, pivot + 1, last);
        }
    }
}
