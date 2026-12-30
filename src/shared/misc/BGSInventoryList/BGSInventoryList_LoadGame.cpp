#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BGSSaveLoadScrapBuffer.h"
#include "types/ExtraDataList.h"
#include "types/BGSLoadGameBuffer.h"

class TESBoundObject;


class BGSLoadFormBuffer;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// Each event takes a separate by-value copy of the owner handle.
struct EventOwner : ObjectRefHandle {
    EventOwner(const ObjectRefHandle& owner) { iBits = owner.iBits; }
};

class BGSInventoryItem {
public:
    class Stack;

    struct StackPtr {
        Stack* pPtr;

        StackPtr() : pPtr(0) {}
        operator Stack*() const { return pPtr; }
        Stack* operator->() const { return pPtr; }
        Stack* get() const { return pPtr; }

        StackPtr& operator=(Stack* apPointer)
        {
            Stack* pOld = pPtr;
            if (apPointer != pOld) {
                if (apPointer) {
                    _InterlockedIncrement(reinterpret_cast<long*>(&apPointer->uiRefCount));
                }
                pPtr = apPointer;
                if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0) {
                    delete pOld;
                }
            }
            return *this;
        }
    };

    // A count of identical objects that share one extra data list.
    class Stack : public BSIntrusiveRefCounted {
    public:
        Stack(const Stack& arOther);
        virtual ~Stack();

        // The allocation can return null before construction.
        void* operator new(size_t aSize) throw() { return MemoryManager::Instance().Allocate(aSize, 0, false); }
        void operator delete(void*) throw();

        StackPtr spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(false), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack) = 0;
        void WriteData(TESBoundObject& arBaseObj, Stack& arStack);

        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    class ModCountFunctor : public StackDataWriteFunctor {
    public:
        ModCountFunctor(int aiDelta) : iDelta(aiDelta) {}
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack);

        int iDelta;
    };

    BGSInventoryItem() : pObject(0) {}
    ~BGSInventoryItem();

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned int SumStackCounts() const;

    template <class Visitor>
    __forceinline void ForEachStack(Visitor& visit)
    {
        bool keepGoing = true;
        for (Stack* pStack = spStackData; keepGoing && pStack; pStack = pStack->spNextStack) {
            keepGoing = visit(*pStack);
        }
    }

    TESBoundObject* pObject;
    StackPtr spStackData;
};

// IsUIEqual receives the current stack and the stack being added.
extern bool BGSInventoryItem_Stack_operator_eq(const BGSInventoryItem::Stack* self, const BGSInventoryItem::Stack& arCompStack);

namespace BGSInventoryListEvent {
    struct Event {
        Event(unsigned short aChangeType, EventOwner ahOwner, TESBoundObject* apObjAffected, unsigned int auiCount,
              unsigned int auiStackId)
            : ChangeType(aChangeType), hOwner(ahOwner), pObjAffected(apObjAffected), uiCount(auiCount),
              uiStackId(auiStackId)
        {
        }

        unsigned short ChangeType;
        ObjectRefHandle hOwner;
        TESBoundObject* pObjAffected;
        unsigned int uiCount;
        unsigned int uiStackId;
    };
}

// Notify takes the event source and a reference to the event.
extern void BSTEventSource_BGSInventoryListEvent_Event_Notify(BSTEventSource<BGSInventoryListEvent::Event>* self, const BGSInventoryListEvent::Event& arEvent);

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);
extern CRITICAL_SECTION BGSInventoryItem_InventoryCS;

class BSCriticalSectionLock {
public:
    explicit BSCriticalSectionLock(CRITICAL_SECTION& arSection) : pSection(&arSection)
    {
        EnterCriticalSection(pSection);
    }
    ~BSCriticalSectionLock() { LeaveCriticalSection(pSection); }

    CRITICAL_SECTION* pSection;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* apForm);
};

// The change bits of a saved form.
class BGSChangeFlags {
public:
    int iFlags;
};

class BGSLoadFormData {
public:
    TESForm* GetForm();
    unsigned int GetFormID() const { return iFormID; }
    void SetFormID(unsigned int aiFormID) { iFormID = aiFormID; }

    unsigned int iFormID;
    unsigned int uiDataSize;
    unsigned int uiUncompressedSize;
    TESForm* pForm;
    BGSChangeFlags iChangeFlags;
    BGSChangeFlags iOldChangeFlags;
    unsigned short usFlags;
    unsigned char FormInfo;
    unsigned char cVersion;
};



class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

typedef BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> ItemArray;

static inline BGSInventoryItem& ItemAt(ItemArray& items, unsigned int i)
{
    return static_cast<BGSInventoryItem*>(items.data)[i];
}

// Array insertion passes a copy of the stack by value.
extern unsigned int BSTArray_Add_BGSInventoryList(ItemArray* self, TESBoundObject* object, BGSInventoryItem::Stack stack);

extern ObjectRefHandle hPlayer_2;
extern float BGSInventoryList_fPreviousPlayerInventoryWeight;
extern const float real_bf800000;

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    void AddItem(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack, unsigned int* apOldCount,
                 unsigned int* apNewCount);
    void AddItem_PostLock(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack, unsigned int* apOldCount,
                          unsigned int* apNewCount);
    void SetCachedWeightDirty();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    ItemArray DataA;
    float fCachedWeight;
    ObjectRefHandle hOwner;
    BSReadWriteLock RWLock;
};

__forceinline void BGSInventoryList::SetCachedWeightDirty()
{
    if (hOwner == hPlayer_2) {
        if (fCachedWeight != real_bf800000) {
            BGSInventoryList_fPreviousPlayerInventoryWeight = fCachedWeight;
        }
    }
    fCachedWeight = -1.0f;
}

__forceinline void BGSInventoryList::AddItem_PostLock(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack,
                                                      unsigned int* apOldCount, unsigned int* apNewCount)
{
    bool bDone = false;
    char cQuickkey = -2;
    if (apOldCount) {
        *apOldCount = 0;
    }
    if (apNewCount) {
        *apNewCount = 0;
    }
    for (unsigned int i = 0; !bDone && i < DataA.size; ++i) {
        if (apObject == ItemAt(DataA, i).pObject) {
            BGSInventoryItem::Stack* pStack = 0;
            unsigned int uiStackId = 0;
            do {
                pStack = pStack ? pStack->spNextStack.get() : ItemAt(DataA, i).spStackData.get();
                if (BGSInventoryItem_Stack_operator_eq(pStack, arStack)) {
                    if (apOldCount) {
                        *apOldCount = pStack->uiCount;
                    }
                    BGSInventoryItem::ModCountFunctor functor(arStack.uiCount);
                    functor.WriteData(*apObject, *pStack);
                    if (apNewCount) {
                        *apNewCount = pStack->uiCount;
                    }
                    bDone = true;
                    BSTEventSource_BGSInventoryListEvent_Event_Notify(this, BGSInventoryListEvent::Event(1, hOwner, apObject, pStack->uiCount, uiStackId));
                } else if (cQuickkey == -2 && !pStack->spExtra.pPtr->CompareListForUI(*arStack.spExtra.pPtr)) {
                    cQuickkey = pStack->spExtra.pPtr->GetQuickkeyIndex();
                }
                ++uiStackId;
            } while (!bDone && pStack->spNextStack);
            if (!bDone) {
                BSCriticalSectionLock lock(BGSInventoryItem_InventoryCS);
                pStack->spNextStack = new BGSInventoryItem::Stack(arStack);
                if (pStack->spNextStack && cQuickkey != -2) {
                    pStack->spNextStack->spExtra.pPtr->SetFavorite(cQuickkey);
                }
                if (apNewCount) {
                    *apNewCount = arStack.uiCount;
                }
                bDone = true;
                BSTEventSource_BGSInventoryListEvent_Event_Notify(this, BGSInventoryListEvent::Event(0, hOwner, apObject, 0, uiStackId));
            }
        }
    }
    if (!bDone) {
        BSCriticalSectionLock lock(BGSInventoryItem_InventoryCS);
        const unsigned int uiIndex = BSTArray_Add_BGSInventoryList(&DataA, apObject, arStack);
        if (apNewCount && uiIndex < DataA.size) {
            *apNewCount = ItemAt(DataA, uiIndex).SumStackCounts();
        }
        BSTEventSource_BGSInventoryListEvent_Event_Notify(this, BGSInventoryListEvent::Event(2, hOwner, apObject, 0, 0));
    }
    SetCachedWeightDirty();
}

__forceinline void BGSInventoryList::AddItem(TESBoundObject* apObject, const BGSInventoryItem::Stack& arStack,
                                             unsigned int* apOldCount, unsigned int* apNewCount)
{
    if (RWLock.IsWritingThread()) {
        AddItem_PostLock(apObject, arStack, apOldCount, apNewCount);
    } else {
        BSAutoWriteLock lock(RWLock);
        AddItem_PostLock(apObject, arStack, apOldCount, apNewCount);
    }
}

// src: PC_PDB_2019 0x1401acc00
void BGSInventoryList::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    struct AddStack {
        BGSInventoryList* list;
        BGSInventoryItem& item;
        __forceinline bool operator()(BGSInventoryItem::Stack& stack) const {
            list->AddItem(item.pObject, stack, 0, 0);
            return true;
        }
    };

    TESForm* pSavedForm = apLoadGameBuffer->GetForm();
    const BGSChangeFlags SavedChangeFlags = apLoadGameBuffer->iChangeFlags;
    const BGSChangeFlags SavedOldChangeFlags = apLoadGameBuffer->iOldChangeFlags;
    const unsigned int iSavedFormID = apLoadGameBuffer->GetFormID();
    apLoadGameBuffer->pForm = 0;
    apLoadGameBuffer->SetFormID(0);
    apLoadGameBuffer->iChangeFlags.iFlags = 0x400;
    apLoadGameBuffer->iOldChangeFlags.iFlags = 0;

    unsigned int ilistSize = 0;
    apLoadGameBuffer->LoadDataEndian(&ilistSize, 4, 4);
    for (unsigned int i = 0; i < ilistSize; ++i) {
        BGSInventoryItem loadItem;
        loadItem.LoadGame(apLoadGameBuffer);
        if (loadItem.pObject && TESContainer::ContainerCanHoldForm(reinterpret_cast<TESForm*>(loadItem.pObject))) {
            AddStack add = {this, loadItem};
            loadItem.ForEachStack(add);
        }
    }

    apLoadGameBuffer->iChangeFlags = SavedChangeFlags;
    apLoadGameBuffer->iOldChangeFlags = SavedOldChangeFlags;
    apLoadGameBuffer->pForm = pSavedForm;
    apLoadGameBuffer->SetFormID(iSavedFormID);
}
