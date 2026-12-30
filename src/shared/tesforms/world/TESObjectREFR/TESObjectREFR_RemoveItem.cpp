#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "SEX.h"
#include "enums/ITEM_REMOVE_REASON.h"

class Actor;
class ActorEquipManager;
class BGSDynamicPersistenceManager;
class BGSEquipSlot;
class BGSInventoryList;
class BGSModelMaterialSwap;
class BGSNote;
class ExtraDataList;
class PlayerCharacter;
class TESActorBase;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;
struct LOADED_REF_DATA;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* self);   // BSReadWriteLock::LockForWrite
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* self);   // BSReadWriteLock::UnlockWrite

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock() {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
    BSReadWriteLock* pLock;
};

template <class T> class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) {
        if (pPtr)
            pPtr->IncRef();
    }
    __forceinline ~BSTSmartPointer() {
        T* pold = pPtr;
        if (pold && pold->DecRef() == 0)
            delete pold;
    }
    BSTSmartPointer& operator=(T* apPtr) {
        if (pPtr != apPtr) {
            T* pold = pPtr;
            if (apPtr)
                apPtr->IncRef();
            pPtr = apPtr;
            if (pold && pold->DecRef() == 0)
                delete pold;
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther) { return *this = arOther.pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pold = m_pObject;
        if (pold != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    void reset() {
        if (m_pObject) {
            NiPointer<T> previous;
            previous.m_pObject = m_pObject;
            m_pObject = 0;
        }
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(const NiPointer& arOther) {
        if (m_pObject != arOther.m_pObject) {
            T* pold = m_pObject;
            if (arOther.m_pObject)
                arOther.m_pObject->IncRefCount();
            m_pObject = arOther.m_pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;
    static Handle CreateHandle(T* apPtr);
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // HandleManager::HandleEntries
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleInterface;

template <int N> class BSTSmallArrayHeapAllocator {
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeap;
        char Local[N];
    };
    void* GetBuffer() { return bLocal ? Local : pHeap; }
};

template <class T, unsigned int N> class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class BaseExtraList {
public:
    class BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};
extern bool BaseExtraList_RemoveExtra_uchar(BaseExtraList* self, unsigned char acType);   // BaseExtraList::RemoveExtra

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    ExtraDataList();
    ~ExtraDataList();
    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    ObjectRefHandle GetOriginalReferenceHandle() const;
    bool HasExtraData() const { return ExtraData.pHead != 0; }
    void RemoveExtra(unsigned char acType) {
        BSAutoWriteLock lock(ExtraRWLock);
        BaseExtraList_RemoveExtra_uchar(&ExtraData, acType);
    }
    BaseExtraList ExtraData;      // 0x8
    BSReadWriteLock ExtraRWLock;  // 0x20
};
extern void ExtraDataList_CopyList(ExtraDataList* self, const ExtraDataList* apCopy);   // ExtraDataList::CopyList
extern float ExtraDataList_GetScale(const ExtraDataList* self);   // ExtraDataList::GetScale
extern void ExtraDataList_ClearListFor(ExtraDataList* self, int aeFor);   // ExtraDataList::ClearListFor
extern void ExtraDataList_RemoveReferenceHandle(ExtraDataList* self);   // ExtraDataList::RemoveReferenceHandle
extern TESForm* ExtraDataList_GetStartingWorldOrCell(ExtraDataList* self);   // ExtraDataList::GetStartingWorldOrCell
extern void ExtraDataList_SetStartingWorldOrCellForRef(ExtraDataList* self, TESObjectREFR* apRef);   // ExtraDataList::SetStartingWorldOrCellForRef
extern void ExtraDataList_ClearFavorite(ExtraDataList* self);   // ExtraDataList::ClearFavorite
extern void ExtraDataList_RemoveLevelItemExtra(ExtraDataList* self);   // ExtraDataList::RemoveLevelItemExtra
extern TESActorBase* ExtraDataList_GetLevCreaOriginalBase(const ExtraDataList* self);   // ExtraDataList::GetLevCreaOriginalBase
extern void ExtraDataList_SetOwnership(ExtraDataList* self, TESForm* apOwner, bool abNoCrime);   // ExtraDataList::SetOwnership
extern TESForm* ExtraDataList_GetOwner(const ExtraDataList* self);   // ExtraDataList::GetOwner
extern void ExtraDataList_RemoveOwnership(ExtraDataList* self);   // ExtraDataList::RemoveOwnership
extern void ExtraDataList_GetUniqueID(const ExtraDataList* self, unsigned short& ausOutUniqueID, unsigned int& auiOutBaseID);   // ExtraDataList::GetUniqueID

class TESBoundObject : public TESForm {};
class TESActorBase : public TESBoundObject {};
class TESNPC : public TESActorBase {};
class TESContainer : public BaseFormComponent {};
class TESBipedModelForm : public BaseFormComponent {};
extern BaseFormComponent* TESForm_GetFormComponent_2(TESForm* self, unsigned int auiComponentType);   // TESForm::GetFormComponent
extern void TESForm_SetDisabled(TESForm* self, bool abDisabled);   // TESForm::SetDisabled
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID);   // TESForm::GetFormByNumericID
extern int TESActorBase_GetSex(const TESActorBase* self);   // TESActorBase::GetSex
extern BGSModelMaterialSwap* TESBipedModelForm_GetWorldTESModel_SEX(TESBipedModelForm* self, int aeSex);   // TESBipedModelForm::GetWorldTESModel
extern bool TESContainer_IsGold(const TESBoundObject* pObj);   // TESContainer::IsGold

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        bool IsEquipped() const { return (usFlags & 7) != 0; }
        bool IsTemporary() const { return (usFlags >> 5) & 1; }
        unsigned int uiRefCount;            // 0x8
        Stack* spNextStack;                 // 0x10
        BSTSmartPointer<ExtraDataList> spExtra;   // 0x18
        unsigned int uiCount;               // 0x20
        unsigned short usFlags;             // 0x24
    };
    template <class Functor> BSContainer::ForEachResult ForEachStack(Functor& arFunctor) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        for (Stack* pstack = spStackData; eresult == BSContainer::Continue && pstack; pstack = pstack->spNextStack)
            eresult = arFunctor(*pstack);
        return eresult;
    }
    TESBoundObject* pObject;   // 0x0
    Stack* spStackData;        // 0x8
};
extern unsigned int BGSInventoryItem_SumStackCounts(const BGSInventoryItem* self);   // BGSInventoryItem::SumStackCounts
extern const BGSInventoryItem::Stack* BGSInventoryItem_GetStackAt(const BGSInventoryItem* self, unsigned int auiIndex);   // BGSInventoryItem::GetStackAt
extern bool BGSInventoryItem_Stack_IsUIEqual(const BGSInventoryItem::Stack* self, const BGSInventoryItem::Stack* apOther);   // stack data equivalent
extern bool BGSInventoryItem_Stack_operator_eq(const BGSInventoryItem::Stack* self, const BGSInventoryItem::Stack* apOther);   // stack data compatible

class BGSInventoryList {
public:
    char EventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;   // 0x58
    float fCachedWeight;                // 0x70
    ObjectRefHandle hOwner;             // 0x74
    BSReadWriteLock RWLock;             // 0x78
};
extern unsigned int BGSInventoryList_FindItemIndex(const BGSInventoryList* self, const TESBoundObject* apObject);   // BGSInventoryList::FindItemIndex
extern unsigned int BGSInventoryList_RemoveFromItem(BGSInventoryList* self, TESBoundObject* apTargetObj, unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge);   // BGSInventoryList::RemoveFromItem

class ScopedHUDInventoryChangeMessageHelper {
public:
    ScopedHUDInventoryChangeMessageHelper(TESBoundObject* apBoundObject);
    ~ScopedHUDInventoryChangeMessageHelper();
    void HandleRemoveFromStack(const ExtraDataList& arExtra, unsigned int aNumRemoved);
    TESBoundObject* pBoundObject;   // 0x0
    char RemoveItemDataA[0x70];     // 0x8
};

// The primary table must include RemoveItem and the inventory dispatch slots.
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    __forceinline BGSInventoryItem* GetInventoryItem(TESBoundObject* apObject) {
        if (!pInventoryList)
            return 0;
        unsigned int uiindex = BGSInventoryList_FindItemIndex(pInventoryList, apObject);
        return uiindex < pInventoryList->DataA.size ? &pInventoryList->DataA[uiindex] : 0;
    }
    struct RemoveItemData {
        BSTSmallArray<unsigned int, 4> StackData;   // 0x0
        TESBoundObject* pObject;                    // 0x20
        int iNumber;                                // 0x28
        unsigned int eReason;                       // 0x2c
        TESObjectREFR* pOtherContainer;             // 0x30
        const NiPoint3* pDropLoc;                   // 0x38
        const NiPoint3* pRotate;                    // 0x40
    };
    // virtual slots 74 to 167; only the three this function needs are named
    virtual void ReferenceSlot74();
    virtual void ReferenceSlot75();
    virtual void ReferenceSlot76();
    virtual void ReferenceSlot77();
    virtual void ReferenceSlot78();
    virtual void ReferenceSlot79();
    virtual void ReferenceSlot80();
    virtual void ReferenceSlot81();
    virtual void ReferenceSlot82();
    virtual void ReferenceSlot83();
    virtual void ReferenceSlot84();
    virtual void ReferenceSlot85();
    virtual void ReferenceSlot86();
    virtual void ReferenceSlot87();
    virtual void ReferenceSlot88();
    virtual void ReferenceSlot89();
    virtual void ReferenceSlot90();
    virtual void ReferenceSlot91();
    virtual void ReferenceSlot92();
    virtual void ReferenceSlot93();
    virtual void ReferenceSlot94();
    virtual void ReferenceSlot95();
    virtual void ReferenceSlot96();
    virtual void ReferenceSlot97();
    virtual void ReferenceSlot98();
    virtual void ReferenceSlot99();
    virtual void ReferenceSlot100();
    virtual void ReferenceSlot101();
    virtual void ReferenceSlot102();
    virtual void ReferenceSlot103();
    virtual void ReferenceSlot104();
    virtual void ReferenceSlot105();
    virtual void ReferenceSlot106();
    virtual void ReferenceSlot107();
    virtual void ReferenceSlot108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);   // slot 109 (+0x368)
    virtual void ReferenceSlot110();
    virtual void ReferenceSlot111();
    virtual void ReferenceSlot112();
    virtual void ReferenceSlot113();
    virtual void ReferenceSlot114();
    virtual void ReferenceSlot115();
    virtual void ReferenceSlot116();
    virtual void ReferenceSlot117();
    virtual void ReferenceSlot118();
    virtual void ReferenceSlot119();
    virtual void ReferenceSlot120();
    virtual void ReferenceSlot121();
    virtual void AddObjectToContainer(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList> aspExtra, int aiNumber, TESObjectREFR* apOldContainer, unsigned int aeReason);   // slot 122 (+0x3d0)
    virtual void ReferenceSlot123();
    virtual void ReferenceSlot124();
    virtual void ReferenceSlot125();
    virtual void ReferenceSlot126();
    virtual void ReferenceSlot127();
    virtual void ReferenceSlot128();
    virtual void ReferenceSlot129();
    virtual void ReferenceSlot130();
    virtual void ReferenceSlot131();
    virtual void ReferenceSlot132();
    virtual void ReferenceSlot133();
    virtual void ReferenceSlot134();
    virtual void ReferenceSlot135();
    virtual void ReferenceSlot136();
    virtual void ReferenceSlot137();
    virtual void ReferenceSlot138();
    virtual void ReferenceSlot139();
    virtual void ReferenceSlot140();
    virtual void ReferenceSlot141();
    virtual void ReferenceSlot142();
    virtual void ReferenceSlot143();
    virtual void ReferenceSlot144();
    virtual void ReferenceSlot145();
    virtual void ReferenceSlot146();
    virtual void ReferenceSlot147();
    virtual void ReferenceSlot148();
    virtual void ReferenceSlot149();
    virtual void ReferenceSlot150();
    virtual void ReferenceSlot151();
    virtual void ReferenceSlot152();
    virtual void ReferenceSlot153();
    virtual void ReferenceSlot154();
    virtual void ReferenceSlot155();
    virtual void ReferenceSlot156();
    virtual void ReferenceSlot157();
    virtual void ReferenceSlot158();
    virtual void ReferenceSlot159();
    virtual void ReferenceSlot160();
    virtual void ReferenceSlot161();
    virtual void ReferenceSlot162();
    virtual void ReferenceSlot163();
    virtual void ReferenceSlot164();
    virtual void ReferenceSlot165();
    virtual void ReferenceSlot166();
    virtual void CreateInventoryList(const TESContainer* apContainer);   // slot 167 (+0x538)
    ObjectRefHandle DropItemIntoWorld(TESBoundObject* apObject, int ainumber, TESObjectREFR* apCreatedRef, const NiPoint3* apPoint, const NiPoint3* apRotate, ExtraDataList* apExtra);
    char EventSinksAndSources[0xb8 - 0x30];
    TESObjectCELL* pParentCell;                 // 0xb8
    OBJ_REFR data;                              // 0xc0
    LOADED_REF_DATA* pLoadedData;               // 0xf0
    BGSInventoryList* pInventoryList;           // 0xf8
    BSTSmartPointer<ExtraDataList> spExtraList; // 0x100
};
extern void TESObjectREFR_SetScale(TESObjectREFR* self, float afNewscale);   // TESObjectREFR::SetScale
extern bool TESObjectREFR_GetHasOwner(const TESObjectREFR* self);   // TESObjectREFR::GetHasOwner
extern void TESObjectREFR_SetOwner(TESObjectREFR* self, TESForm* apOwner);   // TESObjectREFR::SetOwner
extern TESForm* TESObjectREFR_GetOwner(const TESObjectREFR* self);   // TESObjectREFR::GetOwner
extern void TESObjectREFR_UniqueIDUpdate(const TESObjectREFR* self, TESObjectREFR* apDroppedRef, int aiNumberDropped);   // TESObjectREFR::UniqueIDUpdate
extern void TESObjectREFR_SendContainerChangedEvent_ExtraDataList(const TESObjectREFR* self, const ExtraDataList* apExtra, TESObjectREFR* apOldContainer, const TESObjectREFR* apNewContainer, TESBoundObject* apBaseObject, int aiCount);   // TESObjectREFR::SendContainerChangedEvent
extern TESForm* TESObjectCELL_GetOwner(const TESObjectCELL* self);   // TESObjectCELL::GetOwner
extern bool TESObjectCELL_IsActorCellOwner(TESObjectCELL* self, TESObjectREFR* apActor);   // TESObjectCELL::IsActorCellOwner
extern bool BGSDynamicPersistenceManager_DemoteReference(BGSDynamicPersistenceManager* self, TESObjectREFR* apRef, TESForm* apOwner, bool abAllowActors);   // BGSDynamicPersistenceManager::DemoteReference
extern bool ActorEquipManager_UnequipObject(ActorEquipManager* self, Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);   // ActorEquipManager::UnequipObject
extern void TESObjectREFR_Events_SendSellEvent(const NiPointer<TESObjectREFR>& apSellerActor, unsigned int auiBuyerContainerID, unsigned short ausUniqueID);   // TESObjectREFR_Events::SendSellEvent
extern void TESObjectREFR_Events_SendUniqueIDChange(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID, unsigned int auiNewBaseID, unsigned int auiObjectID);   // TESObjectREFR_Events::SendUniqueIDChange
extern void SendUIMessage_SendInventoryUpdateMessage(const ObjectRefHandle& ahInventoryRef, const TESBoundObject* apUpdateObj);   // SendUIMessage::SendInventoryUpdateMessage

// The actor check keeps the same reference address through the primary base.
class Actor : public TESObjectREFR {};
extern TESNPC* Actor_GetNPC(const Actor* self);   // Actor::GetNPC

class PlayerCharacter : public Actor {
public:
    void StopHolotape(BGSNote* apHolotape);
    void OnInventoryItemRemoved(TESObjectREFR::RemoveItemData& arData);
    char ActorAndPlayerData[0xa40 - 0x110];
    BGSNote* pCurrHolotape;   // 0xa40
};

extern PlayerCharacter* pPlayer_2;                    // the player singleton
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;                      // the player reference
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;                  // ActorEquipManager singleton
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;       // BGSDynamicPersistenceManager singleton
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;               // the null reference handle

static inline bool IsDynamicallyPersistent(const TESForm* apForm) { return (apForm->sInGameFormFlags >> 3) & 1; }

static __forceinline ObjectRefHandle GetHandle(TESObjectREFR* apRef) {
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return ObjectRefHandleInterface::CreateHandle(apRef);
}

static __forceinline bool IsFemaleWithDistinctModel(TESObjectREFR* apOwner, TESObjectREFR* apDroppedRef) {
    TESBoundObject* pbase = apOwner->data.pObjectReference;
    if (pbase->cFormType == 0x2d && TESActorBase_GetSex(static_cast<TESNPC*>(pbase)) == 1) {
        TESBipedModelForm* pbiped = dynamic_cast<TESBipedModelForm*>(apDroppedRef->data.pObjectReference);
        if (pbiped && TESBipedModelForm_GetWorldTESModel_SEX(pbiped, SEX_FEMALE) != TESBipedModelForm_GetWorldTESModel_SEX(pbiped, SEX_MALE))
            return true;
    }
    return false;
}

// Both handle lookups take the handle and output pointer directly, with no receiver.
// The first also clears the handle if its entry no longer identifies this reference.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.m_pObject != 0;
}

static __forceinline NiPointer<TESObjectREFR> GetSmartPointer(ObjectRefHandle& ahRef) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, spref);
    return spref;
}

static __forceinline NiPointer<TESObjectREFR> GetSmartPointer(const ObjectRefHandle& ahRef) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahRef, spref);
    return spref;
}

struct IsOnlyEquippedStack {
    IsOnlyEquippedStack(const BGSInventoryItem::Stack*& arStack, bool& arResult) : pStack(arStack), bResult(arResult) {}
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) {
        if (pStack != &arStack && arStack.uiCount != 0) {
            if (BGSInventoryItem_Stack_IsUIEqual(pStack, &arStack))
                bResult = false;
        }
        return bResult ? BSContainer::Continue : BSContainer::Stop;
    }
    const BGSInventoryItem::Stack*& pStack;
    bool& bResult;
};

struct FindCompatibleStackID {
    FindCompatibleStackID(const BGSInventoryItem::Stack*& arStack, unsigned int& aruiStackID) : pStack(arStack), uiStackID(aruiStackID) {}
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) {
        if (BGSInventoryItem_Stack_operator_eq(&arStack, pStack))
            return BSContainer::Stop;
        ++uiStackID;
        return BSContainer::Continue;
    }
    const BGSInventoryItem::Stack*& pStack;
    unsigned int& uiStackID;
};

// src: PC_PDB_2019 0x1403f9830
ObjectRefHandle TESObjectREFR::RemoveItem(RemoveItemData& arData) {
    ObjectRefHandle hresult;
    NiPointer<TESObjectREFR> spdroppedRef;
    if (arData.pObject) {
        if (!pInventoryList && data.pObjectReference) {
            TESContainer* pcontainer = static_cast<TESContainer*>(TESForm_GetFormComponent_2(data.pObjectReference, 'TNCC'));
            if (pcontainer)
                CreateInventoryList(pcontainer);
        }
        if (pInventoryList) {
            bool bplayer = this == TESObjectREFR_pPlayerRefr;
            if (bplayer) {
                if (arData.pObject == reinterpret_cast<TESBoundObject*>(pPlayer_2->pCurrHolotape)) {
                    pPlayer_2->StopHolotape(0);
                    pPlayer_2->pCurrHolotape = 0;
                }
                pPlayer_2->OnInventoryItemRemoved(arData);
            }
            BSAutoWriteLock lock(pInventoryList->RWLock);
            BGSInventoryItem* pitem = GetInventoryItem(arData.pObject);
            unsigned int uiindex = 0;
            if (pitem) {
                ScopedHUDInventoryChangeMessageHelper scopedHUDMessageHelper(arData.pObject);
                bool bunequip = false;
                int icount = BGSInventoryItem_SumStackCounts(pitem);
                arData.iNumber = arData.iNumber < icount ? arData.iNumber : icount;
                while (arData.iNumber > 0) {
                    if (arData.StackData.size && uiindex >= arData.StackData.size)
                        break;
                    unsigned int uistackID = uiindex < arData.StackData.size ? arData.StackData[uiindex] : 0;
                    const BGSInventoryItem::Stack* pstack = BGSInventoryItem_GetStackAt(pitem, uistackID);
                    if (!pstack)
                        break;
                    BSTSmartPointer<ExtraDataList> spextra;
                    unsigned int uinumber = pstack->uiCount < static_cast<unsigned int>(arData.iNumber) ? pstack->uiCount : arData.iNumber;
                    bool bwholeStack = uinumber == pstack->uiCount;
                    if (bwholeStack) {
                        spextra = pstack->spExtra;
                    } else {
                        spextra = new ExtraDataList;
                        ExtraDataList_CopyList(spextra, pstack->spExtra);
                    }
                    if (bplayer)
                        scopedHUDMessageHelper.HandleRemoveFromStack(*pstack->spExtra, uinumber);
                    AddChange(0x20);
                    if (arData.pOtherContainer)
                        arData.pOtherContainer->AddChange(0x20);
                    bunequip |= pstack->IsEquipped();
                    if (bunequip && bwholeStack) {
                        bool bonlyStack = true;
                        IsOnlyEquippedStack onlyFunctor(pstack, bonlyStack);
                        pitem->ForEachStack(onlyFunctor);
                        if (bonlyStack) {
                            Actor* pactor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
                            if (pactor) {
                                {
                                    BGSObjectInstance instance(arData.pObject, 0);
                                    ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, pactor, instance, pstack->uiCount, 0, uistackID, false, false, true, false, 0);
                                }
                                bunequip = false;
                                uistackID = 0;
                                FindCompatibleStackID findFunctor(pstack, uistackID);
                                pitem->ForEachStack(findFunctor);
                            }
                        }
                    }
                    if (arData.eReason == IRR_DROPPING) {
                        ObjectRefHandle hstoredRef = spextra->GetOriginalReferenceHandle();
                        NiPointer<TESObjectREFR> spstoredRef = GetSmartPointer(hstoredRef);
                        if (spstoredRef) {
                            spstoredRef->SetDelete(false);
                            TESForm_SetDisabled(spstoredRef, false);
                        }
                        float fscale = ExtraDataList_GetScale(spextra);
                        ExtraDataList_ClearListFor(spextra, 1);
                        hresult = DropItemIntoWorld(arData.pObject, uinumber, spstoredRef, arData.pDropLoc, arData.pRotate, spextra);
                        if (spstoredRef && IsDynamicallyPersistent(spstoredRef))
                            BGSDynamicPersistenceManager_DemoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, spstoredRef, TESForm_GetFormByNumericID(0x28b), false);
                        spdroppedRef = GetSmartPointer(hresult);
                        if (spdroppedRef) {
                            spdroppedRef->AddChange(0x400);
                            if (spextra->HasExtraData()) {
                                spdroppedRef->SetDelete(false);
                                TESObjectREFR_SetScale(spdroppedRef, fscale);
                                ExtraDataList_RemoveReferenceHandle(spextra);
                                if (!ExtraDataList_GetStartingWorldOrCell(spextra))
                                    ExtraDataList_SetStartingWorldOrCellForRef(spextra, spdroppedRef);
                            }
                            TESObjectCELL* pcell = pParentCell;
                            Actor* pactor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
                            if ((!TESObjectREFR_GetHasOwner(spdroppedRef) && pcell && TESObjectCELL_GetOwner(pcell) && (bplayer || (pactor && !TESObjectCELL_IsActorCellOwner(pcell, pactor)))) ||
                                IsFemaleWithDistinctModel(this, spdroppedRef))
                                TESObjectREFR_SetOwner(spdroppedRef, data.pObjectReference);
                            TESObjectREFR_UniqueIDUpdate(this, spdroppedRef, uinumber);
                        }
                    } else if (arData.pOtherContainer) {
                        ExtraDataList_ClearFavorite(spextra);
                        if (arData.pOtherContainer == TESObjectREFR_pPlayerRefr)
                            ExtraDataList_RemoveLevelItemExtra(spextra);
                        spextra->RemoveExtra(0x95);
                        if (arData.eReason == IRR_STEALING && !TESContainer_IsGold(arData.pObject)) {
                            TESForm* powner;
                            Actor* pactor = cFormType == 0x41 ? static_cast<Actor*>(this) : 0;
                            if (pactor) {
                                powner = ExtraDataList_GetLevCreaOriginalBase(spExtraList);
                                if (!powner)
                                    powner = data.pObjectReference;
                            } else {
                                powner = TESObjectREFR_GetOwner(this);
                            }
                            ExtraDataList_SetOwnership(spextra, powner, false);
                        } else if (bplayer && arData.eReason == IRR_STORE_IN_TEAMMATE && !ExtraDataList_GetOwner(spextra)) {
                            ExtraDataList_SetOwnership(spextra, Actor_GetNPC(pPlayer_2), false);
                        } else if (arData.eReason == IRR_SELLING) {
                            ExtraDataList_RemoveOwnership(spextra);
                            unsigned int uicontainerID = 0;
                            unsigned short usuniqueID = 0;
                            ExtraDataList_GetUniqueID(spextra, usuniqueID, uicontainerID);
                            if (usuniqueID) {
                                TESObjectREFR_Events_SendSellEvent(GetSmartPointer(GetHandle(pPlayer_2)), uicontainerID, usuniqueID);
                            }
                        }
                        arData.pOtherContainer->AddObjectToContainer(arData.pObject, spextra, uinumber, this, arData.eReason);
                    }
                    if (!spdroppedRef && !arData.pOtherContainer && !pstack->IsTemporary()) {
                        TESObjectREFR_SendContainerChangedEvent_ExtraDataList(this, spextra, this, 0, arData.pObject, pstack->uiCount < uinumber ? pstack->uiCount : uinumber);
                        unsigned short uniqueID = 0;
                        unsigned int baseID = 0;
                        ExtraDataList_GetUniqueID(spextra, uniqueID, baseID);
                        if (uniqueID)
                            TESObjectREFR_Events_SendUniqueIDChange(uniqueID, baseID, 0, 0, arData.pObject->iFormID);
                    }
                    bool bmanualMerge = arData.StackData.size && ++uiindex < arData.StackData.size && static_cast<unsigned int>(arData.iNumber) > pstack->uiCount;
                    arData.iNumber -= BGSInventoryList_RemoveFromItem(pInventoryList, arData.pObject, uistackID, uinumber, bmanualMerge);
                }
                SendUIMessage_SendInventoryUpdateMessage(GetHandle(this), arData.pObject);
            }
        }
    }
    return hresult;
}
