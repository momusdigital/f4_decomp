// Functions of game/ai/ActorEquipManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <new>
#include "ENUM_FORM_ID.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTIteratorBase.h"
#include "Actor.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"
#include "types/BGSInventoryItem.h"

// @f4 0x140e1c0b0  game/ai/ActorEquipManager.cpp:315
namespace ns_ActorEquipManager_UnequipObject {
class Actor;
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance&);
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
};

class Actor {
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
};

struct ObjectEquipParams {
    unsigned uiStackID;
    unsigned uiNumber;
    const BGSEquipSlot* pEquipSlot;
    const BGSEquipSlot* pSlotBeingReplaced;
    bool bQueueEquip;
    bool bForceEquip;
    bool bPlayEquipSounds;
    bool bApplyNow;
    bool bLocked;
    bool bExtraWasDeleted;

};

namespace ActorEquipManagerEvent {
struct Event {
    unsigned short changeType;
    const BGSObjectInstance* pItem;
    Actor* pActor;
    unsigned uiStackID;
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);
    char pad[0x58];
};

template <class T, class S>
class BSTSingletonSDM {
public:
    char pad[8];
};
struct BSTSingletonSDMOpStaticBuffer;

extern BSSpinLock EquipLock;
extern __declspec(thread) const BGSEquipSlot* pSlotCurrentlyBeingReplaced;

class ActorEquipManager : public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
                          public BSTEventSource<ActorEquipManagerEvent::Event> {
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned auiNumber, const BGSEquipSlot* apSlot,
                       unsigned auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apEquipper, const BGSObjectInstance& arItem);
    template <class T, class P>
    void Unequip(Actor* apEquipper, T apEquipItem, P& arParams);
};

// src: PC_PDB_2019 0x140e1c0b0
bool ActorEquipManager::UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned auiNumber,
                                      const BGSEquipSlot* apSlot, unsigned auiStackID, bool abQueueEquip,
                                      bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                                      const BGSEquipSlot* apSlotBeingReplaced)
{
    bool bResult = false;
    if (apActor && arObject.object) {
        BSAutoLock<BSSpinLock> lock(EquipLock);
        if (!apSlot)
            apSlot = GetDesiredUnequipSlot(apActor, arObject);
        bool bQueue = abQueueEquip && apActor->ShouldQueueEquipObject(arObject.object);
        ObjectEquipParams params = {auiStackID, auiNumber, apSlot, 0, bQueue, abForceEquip, abPlaySounds, abApplyNow, false, false};
        const BGSEquipSlot* pOldSlot = pSlotCurrentlyBeingReplaced;
        if (apSlotBeingReplaced)
            pSlotCurrentlyBeingReplaced = apSlotBeingReplaced;
        Unequip(apActor, BGSObjectInstanceT<TESBoundObject>(arObject), params);
        ActorEquipManagerEvent::Event event;
        event.changeType = 1;
        event.pItem = &arObject;
        event.pActor = apActor;
        event.uiStackID = 0;
        Notify(event);
        pSlotCurrentlyBeingReplaced = pOldSlot;
        bResult = params.bExtraWasDeleted;
    }
    return bResult;

}
}   // namespace ns_ActorEquipManager_UnequipObject

// @f4 0x140e1c270  game/ai/ActorEquipManager.cpp:347
namespace ns_ActorEquipManager_UnequipSpell_BGSEquipSlot {

class SpellItem : public TESForm
{
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long iRefCount;   // BSIntrusiveRefCounted
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct MagicEquipParams {
    MagicEquipParams(const BGSEquipSlot* apSlot) : pEquipSlot(apSlot), bQueueEquip(false), bPlayEquipSounds(false) {}

    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bPlayEquipSounds;
};

class ActorEquipManager {
public:
    void UnequipSpell(Actor* apActor, SpellItem* apSpell, const BGSEquipSlot* apSlot);

protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apActor, const BGSObjectInstance& arObject);
    template <class T, class P>
    void Unequip(Actor* apActor, T aItem, P& arParams);
};

// src: PC_PDB_2019 0x140e1c270
void ActorEquipManager::UnequipSpell(Actor* apActor, SpellItem* apSpell, const BGSEquipSlot* apSlot)
{
    if (apActor && apSpell) {
        const BGSEquipSlot* pSlot =
            apSlot ? apSlot : GetDesiredUnequipSlot(apActor, apSpell);
        MagicEquipParams params(pSlot);
        Unequip<SpellItem*, MagicEquipParams>(apActor, apSpell, params);
    }
}
}   // namespace ns_ActorEquipManager_UnequipSpell_BGSEquipSlot

// @f4 0x140e1c390  game/ai/ActorEquipManager.cpp:376
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorEquipManager_UnequipSlot {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class SpellItem : public TESForm {
public:
    enum { FormType = 0x19 };
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;
};
template<class T> class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() {
        T* instance = ptr;
        if (instance && _InterlockedExchangeAdd(&instance->uiRefCount, -1) - 1 == 0)
            delete instance;
    }
};
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    NiPointer<EquippedItemData> spData;
};
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
template<class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    T* current;
    BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};
template<class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() {
        T* first = static_cast<T*>(data);
        if (!size) first = 0;
        return first;
    }
    BSTArrayIterator<T> end() { return size ? static_cast<T*>(data) + size : 0; }
    template<class Functor> BSContainer::ForEachResult ForEach(const Functor& functor) {
        if (size) {
            for (auto it = begin(), last = end(); it != last; ++it) {
                BSContainer::ForEachResult result = functor(*it);
                if (result != BSContainer::Continue) return result;
            }
        }
        return BSContainer::Continue;
    }
    void DestructItems(unsigned startIndex, unsigned count) {
        T* item = static_cast<T*>(data) + startIndex;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
    ~BSScrapArray() {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
    }
};
class AIProcess {
public:
    void GetItemsInSlot(const BGSEquipSlot*, BSScrapArray<EquippedItem>&) const;
};
class TESObjectREFR : public TESForm {
public:
    bool CanUnequipObject(const BGSObjectInstance&, const BGSEquipSlot*) const;
};
class Actor : public TESObjectREFR {
public:
    char referenceAndActorData[0x2e0];
    AIProcess* pCurrentProcess;
};
class ActorEquipManager {
public:
    bool UnequipSlot(Actor*, const BGSEquipSlot*, bool, bool);
    void UnequipSpell(Actor*, SpellItem*, const BGSEquipSlot*);
    bool UnequipObject(Actor*, const BGSObjectInstance&, unsigned, const BGSEquipSlot*, unsigned, bool, bool, bool, bool, const BGSEquipSlot*);
};

// src: PC_PDB_2019 0x140e1c390
bool ActorEquipManager::UnequipSlot(Actor* apActor, const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip) {
    if (!apActor || !apSlot) return true;
    AIProcess* process = apActor->pCurrentProcess;
    if (process) {
        BSScrapArray<EquippedItem> unequippedItems;
        process->GetItemsInSlot(apSlot, unequippedItems);
        bool canUnequip = abForceEquip || unequippedItems.ForEach([&](const EquippedItem& item) {
            return apActor->CanUnequipObject(item.Item, item.pEquipSlot) ? BSContainer::Continue : BSContainer::Stop;
        }) == BSContainer::Continue;
        if (canUnequip) {
            EquippedItem* it = unequippedItems.begin().current;
            EquippedItem* last;
            if (!unequippedItems.size)
                last = nullptr;
            else
                last = static_cast<EquippedItem*>(unequippedItems.data) + unequippedItems.size;
            for (; it != last; ++it) {
                const auto& item = *it;
                if (item.Item.pObject->cFormType == SpellItem::FormType)
                    UnequipSpell(apActor, static_cast<SpellItem*>(item.Item.pObject), item.pEquipSlot);
                else
                    UnequipObject(apActor, item.Item, ~0u, item.pEquipSlot, ~0u, abQueueEquip, true, false, false, 0);
            }
        }
        return canUnequip;
    }
    return true;
}
}   // namespace ns_ActorEquipManager_UnequipSlot
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e1c690  game/ai/ActorEquipManager.cpp:451
namespace ns_ActorEquipManager_UnequipFormType {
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

class TESBoundObject;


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

// src: PC_PDB_2019 (TESObjectREFR::inventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* inventoryList;
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

struct UnequipFormTypeFunctor
{
    UnequipFormTypeFunctor(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple)
        : rActor(arActor), eFormType(aeFormType), bMultiple(abMultiple)
    {
    }
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    Actor& rActor;
    ENUM_FORM_ID eFormType;
    bool bMultiple;
};

class ActorEquipManager
{
public:
    void UnequipFormType(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple);
};

// Unequips the items of one form type (all of them, or the first).
// src: PC_PDB_2019 0x140e1c690
void ActorEquipManager::UnequipFormType(Actor& arActor, ENUM_FORM_ID aeFormType, bool abMultiple)
{
    UnequipFormTypeFunctor unequipFormTypes(arActor, aeFormType, abMultiple);
    BGSInventoryList* pList = arActor.inventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            const BGSInventoryItem* pItem = &*it;
            if (HasIndexedStackActivity(pItem, 0) && unequipFormTypes(*pItem) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace ns_ActorEquipManager_UnequipFormType

// @f4 0x140e1c750  game/ai/ActorEquipManager.cpp:467
namespace ns_ActorEquipManager_ToggleEquipItem {
class Actor;
struct BGSInventoryInterface;
class ActorEquipManager;
class InventoryInterface { public: class Handle { public: unsigned id; }; };
class TESForm { public: char formHeader[0x1a]; unsigned char formType; };
class TESBoundObject : public TESForm {};
struct RefCounted {
    virtual ~RefCounted();
    mutable long refs;
    void release() const { if (!_InterlockedDecrement(&refs)) delete this; }
};
class TBO_InstanceData : public RefCounted {};
class BGSObjectInstance { public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() { TBO_InstanceData* data = instanceData; if (data && !_InterlockedDecrement(&data->refs)) delete data; }
};
struct EquippedItemData {
    BGSObjectInstance item;
    unsigned count;
    unsigned slots[1];
    bool equipped, locked;
    EquippedItemData() : item(0,0), count(0), equipped(false), locked(false) { slots[0] = 0; }
};
class BGSInventoryItem { public:
    class Stack : public RefCounted { public:
        Stack* nextStack;
    };
    TESBoundObject* object;
    Stack* stackData;
    template<class Visitor> void ForEachStack(const Visitor& visit) const {
        bool keepGoing = true;
        for (Stack* current = stackData; keepGoing && current; current = current->nextStack)
            keepGoing = visit(*current);
    }
    const Stack* GetStackAt(unsigned) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
struct BGSInventoryInterface {
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
    bool ForceMergeStacks(const unsigned&);
    void GetEquippedItemData(const unsigned&, unsigned, EquippedItemData&);
};
class Actor { public: bool ShouldQueueEquipObject(TESBoundObject*) const; };
extern BGSEquipSlot* BGSEquipType_GetEquipSlotForForm(TESBoundObject*,const TBO_InstanceData*);
extern void SendHUDMessage_ShowHUDMessage(const char*,const char*,bool,bool);
extern const char str_UIMenuCancel[];
extern const char *sCantEquipGeneric_uValue_str,*sCantUnequipGeneric_uValue_str,*sCantEquipBrokenItem_uValue_str,*sCantEquipNonPA_uValue_str,*sCantEquipPA_uValue_str,*sCantEquipMods_uValue_str;
struct UnequipSlots {
    ActorEquipManager* manager;
    Actor*& actor;
    EquippedItemData& data;
    unsigned& amount;
    BGSEquipSlot*& slot;
    bool& queue;
};
extern void BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d(unsigned&, const UnequipSlots&);
extern bool BGSInventoryItem_Stack_operator_eq(const BGSInventoryItem::Stack*, const BGSInventoryItem::Stack&);
struct FindStack {
    const BGSInventoryItem::Stack* stack;
    unsigned& newStackID;
    bool operator()(const BGSInventoryItem::Stack& current) const {
        bool same = BGSInventoryItem_Stack_operator_eq(&current,*stack);
        if (!same) ++newStackID;
        return !same;
    }
};
class ActorEquipManager {
public:
    int CanEquip(Actor&,const InventoryInterface::Handle&,unsigned);
    bool EquipObject(Actor*,const BGSObjectInstance&,unsigned,unsigned,const BGSEquipSlot*,bool,bool,bool,bool,bool);
    bool UnequipObject(Actor*,const BGSObjectInstance&,unsigned,const BGSEquipSlot*,unsigned,bool,bool,bool,bool,const BGSEquipSlot*);
    bool ToggleEquipItem(Actor*,const InventoryInterface::Handle&,unsigned,const BGSEquipSlot*,bool,bool);
};

// src: PC_PDB_2019 0x140e1c750
bool ActorEquipManager::ToggleEquipItem(Actor* apActor, const InventoryInterface::Handle& arhItem, unsigned auiStackID, const BGSEquipSlot* apSlot, bool abAllowUnequip, bool abForceEquip)
{
    bool success = false;
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arhItem.id);
    if (item) {
        const BGSInventoryItem::Stack* stack = item->GetStackAt(auiStackID);
        if (stack) {
            _InterlockedIncrement(&stack->refs);
            if (BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->ForceMergeStacks(arhItem.id)) {
                unsigned newStackID = 0;
                FindStack find = {stack,newStackID};
                item->ForEachStack(find);
                auiStackID = newStackID;
            }
            stack->release();
        }
    }
    EquippedItemData equippedItemData;
    BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->GetEquippedItemData(arhItem.id,auiStackID,equippedItemData);
    if (apActor && equippedItemData.item.object) {
        unsigned iamount = equippedItemData.item.object->formType == 44 ? equippedItemData.count : 1;
        BGSEquipSlot* pitemEquipSlot = BGSEquipType_GetEquipSlotForForm(equippedItemData.item.object,equippedItemData.item.instanceData);
        unsigned slotCount = pitemEquipSlot ? pitemEquipSlot->GetSlotCount() : 1;
        unsigned equippedCount = 0;
        for (unsigned bits=equippedItemData.slots[0]; bits; bits &= bits-1) ++equippedCount;
        bool shouldQueueEquip = apActor && apActor->ShouldQueueEquipObject(equippedItemData.item.object);
        int result = CanEquip(*apActor,arhItem,auiStackID);
        if (!result || (result == 5 && abForceEquip)) {
            success = true;
            if (slotCount > 1 && slotCount == equippedCount) {
                if (abAllowUnequip) {
                    if (!apSlot) {
                        UnequipSlots each = {this, apActor, equippedItemData, iamount, pitemEquipSlot, shouldQueueEquip};
                        BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d(equippedItemData.slots[0],each);
                    } else UnequipObject(apActor,equippedItemData.item,iamount,apSlot,~0u,shouldQueueEquip,false,true,false,0);
                } else success = false;
            } else if (equippedCount) {
                unsigned firstSlot = ~0u;
                for (unsigned i=0; i<3 && firstSlot>3; ++i)
                    firstSlot = (equippedItemData.slots[0] & (1u << (i))) ? i : ~0u;
                const BGSEquipSlot* oldSlot = pitemEquipSlot ? pitemEquipSlot->GetBaseSlot(firstSlot) : 0;
                bool changeSlot = apSlot && apSlot != oldSlot && slotCount>1;
                if (equippedItemData.count>equippedCount && changeSlot)
                    EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
                else if (abAllowUnequip) {
                    UnequipObject(apActor,equippedItemData.item,iamount,oldSlot,~0u,shouldQueueEquip,abForceEquip,true,false,0);
                    if (changeSlot)
                        EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
                } else success = false;
            } else EquipObject(apActor,equippedItemData.item,auiStackID,iamount,apSlot,shouldQueueEquip,abForceEquip,true,false,abForceEquip);
        } else {
            success = false;
            switch (result) {
            case 2: SendHUDMessage_ShowHUDMessage(sCantEquipMods_uValue_str,str_UIMenuCancel,true,true); break;
            case 3: SendHUDMessage_ShowHUDMessage(sCantEquipPA_uValue_str,str_UIMenuCancel,true,true); break;
            case 4: SendHUDMessage_ShowHUDMessage(sCantEquipNonPA_uValue_str,str_UIMenuCancel,true,true); break;
            case 6: SendHUDMessage_ShowHUDMessage(sCantEquipBrokenItem_uValue_str,str_UIMenuCancel,true,true); break;
            default: SendHUDMessage_ShowHUDMessage(equippedCount ? sCantUnequipGeneric_uValue_str : sCantEquipGeneric_uValue_str,str_UIMenuCancel,true,true); break;
            }
        }
    }
    return success;
}
}   // namespace ns_ActorEquipManager_ToggleEquipItem

// @f4 0x140e1d780  game/ai/ActorEquipManager.cpp:1067
namespace ns_ActorEquipManager_DoUnequip {
struct TESBoundObject
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long refCount;  // 08
};

struct InstanceDataPointer
{
    TBO_InstanceData* object;

    ~InstanceDataPointer()
    {
        TBO_InstanceData* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct BGSObjectInstance
{
    TESBoundObject* object;            // 00
    InstanceDataPointer instanceData;  // 08
};

struct ObjectEquipParams
{
    void* unk00;          // 00
    BGSEquipSlot* ammo;           // 08
    void* source;         // 10
    bool queueEquip;      // 18
};

class ActorHandleResult
{
public:
    ActorHandleResult();
    void SendUIMessage_SendInventoryUpdateMessage(TESBoundObject* object);

    uint32_t value;
};

class Actor
{
public:
    ActorHandleResult TESObjectREFR_GetHandle();
};

extern __declspec(thread) void* pSlotCurrentlyBeingReplaced;

void Actor_QueueUnequipObject(Actor* equipper, TESBoundObject* object, ObjectEquipParams& params);
void Actor_UnequipObject(Actor* equipper, TESBoundObject* object, ObjectEquipParams& params);
uint32_t Actor_GetMagicCastingSource_BGSEquipSlot(Actor* equipper, void* ammo);
void Actor_SetSelectedSpell(Actor* equipper, uint32_t count, void* extra);

class ActorEquipManager
{
public:
    void DoUnequip(Actor* equipper, BGSObjectInstance object, ObjectEquipParams& params) const;
};

// Unequips an object instance from the actor (the DoUnequip step for BGSObjectInstanceT<TESBoundObject>).
void ActorEquipManager::DoUnequip(Actor* apEquipper, BGSObjectInstance aObject, ObjectEquipParams& arParams) const
{
    if (arParams.queueEquip)
    {
        arParams.source = pSlotCurrentlyBeingReplaced;
        Actor_QueueUnequipObject(apEquipper, aObject.object, arParams);
    }
    else
        Actor_UnequipObject(apEquipper, aObject.object, arParams);
    if (aObject.object->formType == 0x1a && arParams.ammo)
        Actor_SetSelectedSpell(apEquipper, Actor_GetMagicCastingSource_BGSEquipSlot(apEquipper, arParams.ammo), 0);
    TESBoundObject* item = aObject.object;
    apEquipper->TESObjectREFR_GetHandle().SendUIMessage_SendInventoryUpdateMessage(item);
}
}   // namespace ns_ActorEquipManager_DoUnequip

// @f4 0x140e1fd50  game/ai/AIProcess.h:1423
namespace ns_AIProcess_ForEachEquippedItem_lambda_3891cba9 {
// AIProcess_ForEachEquippedItem_lambda_3891cba9: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_3891cba9(Owner* owner, Visitor& arFunctor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9(container, arFunctor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_3891cba9

// @f4 0x140e1fe90  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_cc268e97 {
struct Manager;
struct Inner {
    char pad_00[0x20];
};
struct BGSInventoryList {
    char pad_00[0x58];
    Inner DataA;
    BSReadWriteLock RWLock;
};
struct Pair {
    void* first;
    void* second;
};
struct TESObjectREFR {
    char pad_00[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* value, bool skip);
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_49ed00ed(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    BSReadWriteLock* lock;
    LockHold(BSReadWriteLock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer) {
    BGSInventoryList* owner = pInventoryList;
    if (owner) {
        LockHold hold(&owner->RWLock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_49ed00ed(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_cc268e97

// @f4 0x140e20060  game/ai/ActorEquipManager.cpp:848
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorEquipManager_Unequip_SpellItem_MagicEquipParams {
#define BSTARRAY_SPECIAL_MEMBERS

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }
    long uiRefCount;
};


template <class T>
class NiPointer
{
public:
    // stores the pointer, then again after the count goes up: the game's own BSTArray<EquippedItem>::Add copy
    // (0x140011500) has the same two stores
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    T* m_pObject;
};

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

enum ENUM_FORM_ID
{
    kWeapon = 43,   // TESObjectWEAP
    kAmmo = 44      // TESAmmo
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

};

class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class SpellItem : public MagicItem {};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs)
    {
        if (this != &aRhs)
            pEntry = aRhs.pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* operator->() const { return pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray() { Clear(true); }

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
};

class BGSEquipSlot : public TESForm
{
public:

    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;
    unsigned int uiFlags;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class EquippedItemData : public NiRefObject {};

// Field names are guesses.
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex equipIndex;
    NiPointer<EquippedItemData> spData;
};


class BGSEquipType : public BaseFormComponent
{
public:
    // slot 0x38 returns pEquipSlot; the base ignores the argument
    virtual const BGSEquipSlot* UnknownVirtual38(const TBO_InstanceData* apInstanceData) const;
    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);

    const BGSEquipSlot* pEquipSlot;
};

namespace MagicSystem { enum CastingSource { kLeftHand, kRightHand, kOther, kInstant }; }

class Actor;
class AIProcess
{
public:
    void ClearEquippedItem(Actor* apActor, TESForm* apItem, const BGSEquipSlot* apSlot);
};


class TESObjectREFR : public TESForm
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;

    uint64_t uiUnknown020, uiUnknown028, uiUnknown030, uiUnknown038, uiUnknown040, uiUnknown048;
    uint64_t uiUnknown050, uiUnknown058, uiUnknown060, uiUnknown068, uiUnknown070, uiUnknown078;
    uint64_t uiUnknown080, uiUnknown088, uiUnknown090, uiUnknown098, uiUnknown0A0, uiUnknown0A8;
    uint64_t uiUnknown0B0, uiUnknown0B8, uiUnknown0C0, uiUnknown0C8, uiUnknown0D0, uiUnknown0D8;
    uint64_t uiUnknown0E0, uiUnknown0E8, uiUnknown0F0, uiUnknown0F8, uiUnknown100, uiUnknown108;
};

class Actor : public TESObjectREFR
{
public:
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;
    void InterruptAttack();
    void HandleItemEquip(bool abEquip);
    void SetSelectedSpell(MagicSystem::CastingSource aeSource, MagicItem* apItem);
    void ResetDamagePerSecond(Actor* apActor);

    uint64_t uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128, uiUnknown130, uiUnknown138;
    uint64_t uiUnknown140, uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168;
    uint64_t uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188, uiUnknown190, uiUnknown198;
    uint64_t uiUnknown1A0, uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;
    uint64_t uiUnknown1D0, uiUnknown1D8, uiUnknown1E0, uiUnknown1E8, uiUnknown1F0, uiUnknown1F8;
    uint64_t uiUnknown200, uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220, uiUnknown228;
    uint64_t uiUnknown230, uiUnknown238, uiUnknown240, uiUnknown248, uiUnknown250, uiUnknown258;
    uint64_t uiUnknown260, uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280, uiUnknown288;
    uint64_t uiUnknown290, uiUnknown298, uiUnknown2A0, uiUnknown2A8, uiUnknown2B0, uiUnknown2B8;
    uint64_t uiUnknown2C0, uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0, uiUnknown2E8;
    uint64_t uiUnknown2F0, uiUnknown2F8;
    AIProcess* pCurrentProcess;   // +0x300
    class ActorMover* pActorMover;   // +0x308
    class BGSKeyword* pSpeakingAnimArchType;   // +0x310
    uint64_t uiUnknown318;
    class TESPackage* pInitialPackage;   // +0x320
    class CombatController* pCombatController;   // +0x328
    class TESFaction* pVendorFaction;   // +0x330
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint64_t uiUnknown368;
    class BGSDialogueBranch* pExclusiveBranch;   // +0x370
    uint32_t uiUnknown378;
    uint32_t uiUnknown37C;
    uint32_t uiUnknown380;
    uint32_t uiUnknown384;
    float fCheckMyDeadBodyTimer;   // +0x388
    float fVoiceTimer;   // +0x38C
    float fVoiceLengthTotal;   // +0x390
    float fUnderWaterTimer;   // +0x394
    int iThiefCrimeStamp;   // +0x398
    int iActionValue;   // +0x39C
    float fTimeronAction;   // +0x3A0
    uint32_t uiUnknown3A4;
    unsigned int iIntimidateBribeDayStamp;   // +0x3A8
    float fEquippedWeight;   // +0x3AC
    uint64_t uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;
    uint64_t uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0;
    uint64_t uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    class CastPowerItem* pCastPowerItems;   // +0x408
    class TESForm* pSelectedPower;   // +0x410
    class TESRace* pRace;   // +0x418
    class Perks* pPerks;   // +0x420
    uint64_t uiUnknown428;
    uint32_t uiUnknown430;
    uint32_t uiUnknown434;
    uint32_t uiUnknown438;
    unsigned int uiFlags;   // +0x43C
    unsigned int uiMoreFlags;   // +0x440
    uint32_t uiUnknown444;
    uint64_t uiUnknown448;
    uint64_t uiUnknown450;
    uint32_t uiUnknown458;
    uint32_t uiUnknown45C;
    uint64_t uiUnknown460;
    uint64_t uiUnknown468;
    uint32_t uiUnknown470;
    float fLastUpdate;   // +0x474
    unsigned int iLastSeenTime;   // +0x478
    float fArmorRating;   // +0x47C
    float fArmorBaseFactorSum;   // +0x480
    uint32_t uiUnknown484;
    uint8_t ucUnknown488;
    char cSoundCallBackSet;   // +0x489
    bool bTrespassing;   // +0x48A
    uint8_t ucUnknown48B;
    uint32_t uiUnknown48C;
};

class ScrapHeap;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class PlayerCharacter : public Actor
{
public:
    const EquippedItem& GetLastOneHandItem(uint32_t auiIndex) const;
    void ClearLastOneHandItems();

    // base subobjects (event sinks, movement filter, event sources) at +0x490..+0x628
    uint64_t uiUnknown490, uiUnknown498, uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8;
    uint64_t uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8, uiUnknown4E0, uiUnknown4E8;
    uint64_t uiUnknown4F0, uiUnknown4F8, uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518;
    uint64_t uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538, uiUnknown540, uiUnknown548;
    uint64_t uiUnknown550, uiUnknown558, uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578;
    uint64_t uiUnknown580, uiUnknown588, uiUnknown590, uiUnknown598, uiUnknown5A0, uiUnknown5A8;
    uint64_t uiUnknown5B0, uiUnknown5B8, uiUnknown5C0, uiUnknown5C8, uiUnknown5D0, uiUnknown5D8;
    uint64_t uiUnknown5E0, uiUnknown5E8, uiUnknown5F0, uiUnknown5F8, uiUnknown600, uiUnknown608;
    uint64_t uiUnknown610, uiUnknown618, uiUnknown620;
    BSSpinLock ActorToDisplayOnHUDLock;   // +0x628
    BSSpinLock QuestTargetLock;   // +0x630
    uint64_t uiUnknown638, uiUnknown640, uiUnknown648, uiUnknown650, uiUnknown658, uiUnknown660;
    uint64_t uiUnknown668, uiUnknown670, uiUnknown678, uiUnknown680, uiUnknown688, uiUnknown690;
    uint64_t uiUnknown698, uiUnknown6A0, uiUnknown6A8, uiUnknown6B0, uiUnknown6B8;
    uint32_t uiUnknown6C0;
    uint32_t uiUnknown6C4;
    uint64_t uiUnknown6C8, uiUnknown6D0, uiUnknown6D8, uiUnknown6E0, uiUnknown6E8, uiUnknown6F0;
    uint64_t uiUnknown6F8;
    uint64_t uiUnknown700, uiUnknown708;
    uint64_t uiUnknown710, uiUnknown718;
    NiPoint3 BulletAutoAim;   // +0x720
    NiPoint3 CachedVelocity;   // +0x72C
    uint64_t uiUnknown738, uiUnknown740, uiUnknown748;
    uint64_t uiUnknown750, uiUnknown758, uiUnknown760;
    uint64_t uiUnknown768, uiUnknown770, uiUnknown778;
    BSTArray<class TESImageSpaceModifier*> pAnimationImageSpaceModifierA;   // +0x780
    BSTArray<class ImageSpaceModifierInstanceForm*> pAnimationImageSpaceInstanceA;   // +0x798
    uint64_t uiUnknown7B0, uiUnknown7B8, uiUnknown7C0;
    BSSimpleList<class TESQuestStageItem*> listQuestLog;   // +0x7C8
    uint64_t uiUnknown7D8, uiUnknown7E0, uiUnknown7E8;
    uint64_t uiUnknown7F0, uiUnknown7F8, uiUnknown800, uiUnknown808, uiUnknown810, uiUnknown818;
    uint64_t uiUnknown820, uiUnknown828, uiUnknown830, uiUnknown838, uiUnknown840, uiUnknown848;
    uint64_t uiUnknown850, uiUnknown858, uiUnknown860, uiUnknown868, uiUnknown870, uiUnknown878;
    uint64_t uiUnknown880, uiUnknown888;
    uint64_t uiUnknown890, uiUnknown898, uiUnknown8A0, uiUnknown8A8;
    class TESWorldSpace* pCachedWorldspace;   // +0x8B0
    NiPoint3 ExteriorPosition;   // +0x8B8
    uint32_t uiUnknown8C4;
    uint64_t uiUnknown8C8, uiUnknown8D0, uiUnknown8D8, uiUnknown8E0;
    uint64_t uiUnknown8E8, uiUnknown8F0, uiUnknown8F8, uiUnknown900, uiUnknown908, uiUnknown910;
    uint64_t uiUnknown918, uiUnknown920, uiUnknown928, uiUnknown930, uiUnknown938, uiUnknown940;
    uint64_t uiUnknown948, uiUnknown950, uiUnknown958, uiUnknown960, uiUnknown968, uiUnknown970;
    uint64_t uiUnknown978, uiUnknown980, uiUnknown988, uiUnknown990, uiUnknown998, uiUnknown9A0;
    uint64_t uiUnknown9A8;
    uint64_t uiUnknown9B0, uiUnknown9B8;
    class BSPathingSolution* pFlightMountPathingSolution;   // +0x9C0
    const class TESObjectCELL* pFlightMountPreloadCell;   // +0x9C8
    uint64_t uiUnknown9D0;
    BSTArray<unsigned int> RumorTopicInfoList;   // +0x9D8
    unsigned int TestChallangeInfoID;   // +0x9F0
    uint32_t uiUnknown9F4;
    class DialoguePackage* pClosestConversation;   // +0x9F8
    class DialoguePackage* pAIConversationRunning;   // +0xA00
    int iNumberofStealWarnings;   // +0xA08
    float fStealWarningTimer;   // +0xA0C
    int iNumberofPickpocketWarnings;   // +0xA10
    float fPickPocketWarningTimer;   // +0xA14
    uint32_t uiUnknownA18;
    uint32_t uiUnknownA1C;
    uint64_t uiUnknownA20;
    class TESFaction* pCurrentPrisonFaction;   // +0xA28
    unsigned int iJailSentence;   // +0xA30
    uint32_t uiUnknownA34;
    uint64_t uiUnknownA38;
    class BGSNote* pCurrHolotape;   // +0xA40
    uint64_t uiUnknownA48;
    int iVampireFeedDetection;   // +0xA50
    unsigned int uiMapMarkerIterator;   // +0xA54
    uint32_t uiUnknownA58;
    uint32_t uiUnknownA5C;
    unsigned int uiDialogueCameraLastSceneID;   // +0xA60
    uint32_t uiUnknownA64;
    uint64_t uiUnknownA68, uiUnknownA70, uiUnknownA78, uiUnknownA80, uiUnknownA88, uiUnknownA90;
    uint64_t uiUnknownA98, uiUnknownAA0, uiUnknownAA8, uiUnknownAB0, uiUnknownAB8, uiUnknownAC0;
    uint64_t uiUnknownAC8, uiUnknownAD0, uiUnknownAD8, uiUnknownAE0, uiUnknownAE8, uiUnknownAF0;
    uint64_t uiUnknownAF8, uiUnknownB00, uiUnknownB08, uiUnknownB10;
    uint32_t uiUnknownB18;
    uint32_t uiUnknownB1C;
    uint64_t uiUnknownB20, uiUnknownB28, uiUnknownB30;
    uint64_t uiUnknownB38, uiUnknownB40, uiUnknownB48;
    NiPoint3 GrabUserRotation;   // +0xB50
    uint32_t uiUnknownB5C;
    float fGrabObjectWeight;   // +0xB60
    float fGrabDistance;   // +0xB64
    unsigned int uiSecondsToSleepPerUpdate;   // +0xB68
    unsigned int uiSleepSeconds;   // +0xB6C
    uint64_t uiUnknownB70;
    uint64_t uiUnknownB78;
    class NiAVObject* p1stPersonTorso;   // +0xB80
    class NiAVObject* p1stPersonEye;   // +0xB88
    float fEyeHeight;   // +0xB90
    float fGreetTimer;   // +0xB94
    float fEncumberedTimer;   // +0xB98
    float fPowerAttackTimer;   // +0xB9C
    float fAutoReloadTimer;   // +0xBA0
    float fPivotToFaceCamera;   // +0xBA4
    int ihourstosleep;   // +0xBA8
    int iAmountStolenSold;   // +0xBAC
    unsigned int uiValueStolen;   // +0xBB0
    uint32_t uiUnknownBB4;
    uint32_t uiUnknownBB8;
    float fSortActorDistanceTimer;   // +0xBBC
    float fSitHeadingDelta;   // +0xBC0
    uint32_t uiUnknownBC4;
    class TeleportPath* pPlayerMarkerPath;   // +0xBC8
    unsigned int uiSkillTrainingsThisLevel;   // +0xBD0
    uint32_t uiUnknownBD4;
    class TESClass* pDefaultClass;   // +0xBD8
    uint64_t uiUnknownBE0, uiUnknownBE8, uiUnknownBF0, uiUnknownBF8;
    class AlchemyItem* pPendingPoison;   // +0xC00
    uint64_t iLastPlayingTimeUpdate;   // +0xC08
    uint64_t iTotalPlayingTime;   // +0xC10
    unsigned int iCharacterSeed;   // +0xC18
    uint32_t uiUnknownC1C;
    class TESForm* pLastKnownGoodLocation;   // +0xC20
    uint64_t uiUnknownC28;
    uint64_t uiUnknownC30;
    uint64_t uiUnknownC38;
    uint64_t uiUnknownC40;
    float fDropAngleMod;   // +0xC48
    float fLastDropAngleMod;   // +0xC4C
    uint64_t uiUnknownC50, uiUnknownC58, uiUnknownC60;
    uint32_t uiUnknownC68;
    float fHomingTargetTimer;   // +0xC6C
    uint64_t uiUnknownC70;
    class CombatGroup* pCombatGroup;   // +0xC78
    uint64_t uiUnknownC80, uiUnknownC88, uiUnknownC90;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;   // +0xC98
};

namespace UIUtils { void PlayMenuSound(const char* apSoundName); }

MagicSystem::CastingSource Actor_GetMagicCastingSource_BGSEquipSlot(Actor* apActor, const BGSEquipSlot* apSlot);   // Actor::GetMagicCastingSource

extern Actor* TESObjectREFR_pPlayerRefr;             // the player as an actor
extern PlayerCharacter* pPlayer_2;   // the player character singleton
extern __declspec(thread) void* pSlotCurrentlyBeingReplaced;   // thread-local pointer, meaning unknown

struct MagicEquipParams
{
    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bForceEquip;
};

class ActorEquipManager
{
protected:
    template <class T, class Params>
    void Unequip(Actor* apEquipper, T apEquipItem, Params& arParams);
    void RestoreLastOneHandItem(Actor* apActor, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 0x140e20060
template <>
void ActorEquipManager::Unequip<SpellItem*, MagicEquipParams>(Actor* apEquipper, SpellItem* apEquipItem, MagicEquipParams& arParams)
{
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apEquipItem);
    const BGSEquipSlot* pSlot = pEquipType ? pEquipType->UnknownVirtual38(0) : 0;
    bool bRestoreOneHandItems = false;
    BGSEquipIndex equipIndex = apEquipper->GetEquipIndex(pSlot);

    if (!arParams.bQueueEquip && apEquipper->IsAttacking(equipIndex))
    {
        ENUM_FORM_ID eType = static_cast<ENUM_FORM_ID>(apEquipItem->cFormType);
        if (eType == kWeapon || eType == kAmmo)
            apEquipper->InterruptAttack();
    }

    if (pSlot)
    {
        if (arParams.pEquipSlot)
            pSlot = arParams.pEquipSlot;
        else
            arParams.pEquipSlot = pSlot;

        if (!arParams.bQueueEquip)
        {
            if (apEquipper->pCurrentProcess)
                apEquipper->pCurrentProcess->ClearEquippedItem(apEquipper, apEquipItem, pSlot);
            bool bUsesHandSlots = (pSlot->uiFlags & 4) != 0;
            if (bUsesHandSlots && !pSlotCurrentlyBeingReplaced)
            {
                apEquipper->HandleItemEquip(true);
                bRestoreOneHandItems = apEquipper == TESObjectREFR_pPlayerRefr && pSlot->ParentSlotA.size > 1;
            }
        }
    }

    if (apEquipper && arParams.pEquipSlot)
    {
        apEquipper->SetSelectedSpell(Actor_GetMagicCastingSource_BGSEquipSlot(apEquipper, arParams.pEquipSlot), 0);
        if (!pSlotCurrentlyBeingReplaced && apEquipper == TESObjectREFR_pPlayerRefr)
            UIUtils::PlayMenuSound("UIMagicUnselect");
    }

    if (!arParams.bQueueEquip)
    {
        if (bRestoreOneHandItems)
        {
            BSScrapArray<EquippedItem> lastOneHandItemsA;
            for (uint32_t i = 0; i < pPlayer_2->LastOneHandItemArray.size; ++i)
                lastOneHandItemsA.Add(pPlayer_2->GetLastOneHandItem(i));
            pPlayer_2->ClearLastOneHandItems();
            BSScrapArray<EquippedItem>::iterator it(0);
            it = lastOneHandItemsA.begin();
            BSScrapArray<EquippedItem>::iterator itEnd = lastOneHandItemsA.end();
            for (; it != itEnd; ++it)
                RestoreLastOneHandItem(apEquipper, it->item, it->pEquipSlot);
        }
        apEquipper->ResetDamagePerSecond(0);
    }
}
}   // namespace ns_ActorEquipManager_Unequip_SpellItem_MagicEquipParams
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e203a0  game/ai/ActorEquipManager.cpp:848
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorEquipManager_Unequip {
class BGSEquipSlot;
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class AIProcess;
class Actor;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the intrusive reference count)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Release; verified form, see 0x14000d7d0's users)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* pPtr;
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted, virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019 (ObjectEquipParams, 32 bytes)
struct ObjectEquipParams
{
    unsigned int uiStackID;                       // 0x00
    unsigned int uiNumber;                        // 0x04
    const class BGSEquipSlot* pEquipSlot;         // 0x08
    const class BGSEquipSlot* pSlotBeingReplaced; // 0x10
    bool bQueueEquip;                             // 0x18
    bool bForceEquip;                             // 0x19
    bool bPlayEquipSounds;                        // 0x1a
    bool bApplyNow;                               // 0x1b
    bool bLocked;                                 // 0x1c
    bool bExtraWasDeleted;                        // 0x1d
};


// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = (T*)this->QBuffer() + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : (T*)this->QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : (T*)this->QBuffer() + size); }
};

// src: PC_PDB_2019 (BGSEquipSlot, 0x48 bytes)
class BGSEquipSlot : public TESForm
{
public:
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;   // 0x20
    unsigned int uiFlags;                                         // 0x38: bit 2 is read here (an item slot)
};

// src: PC_PDB_2019 (BGSEquipType); the virtual functions before the one used here are numbered
class BGSEquipType
{
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);

    virtual ~BGSEquipType();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual const BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;   // slot 7 (+0x38)
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

// src: PC_PDB_2019 (Actor); only the current process is read here
class Actor : public TESObjectREFR
{
public:
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;
    void InterruptAttack();
    void HandleItemEquip(bool abCheckTwoHanded);
    void ResetDamagePerSecond(Actor* apTarget);

    char cPad00[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void ClearEquippedItem(Actor* apActor, TESForm* apItem, const BGSEquipSlot* apSlot);
};

class NiRefCountedData : public NiRefObject
{
};


// src: PC_PDB_2019 (EquippedItem, 0x28 bytes; as in the verified 0x140effa80 family)
class EquippedItem
{
public:
    BGSObjectInstance item;              // 0x00
    const BGSEquipSlot* pEquipSlot;      // 0x10
    BGSEquipIndex equipIndex;            // 0x18
    NiPointer<NiRefCountedData> spData;  // 0x20
};

// src: PC_PDB_2019 (PlayerCharacter); only the last one-hand item array is read here
class PlayerCharacter : public Actor
{
public:
    void ClearLastOneHandItems();
    const EquippedItem& GetLastOneHandItem(unsigned int auiIndex) const;

    char cPad308[0xc98 - 0x308];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;   // 0xc98
};

extern Actor* TESObjectREFR_pPlayerRefr;             // TESObjectREFR::pPlayerRefr (a private static in the map)
extern NiPointer<PlayerCharacter> pPlayer;   // src: PC_PDB_2019 0x145aa4388
extern __declspec(thread) const BGSEquipSlot* pSlotCurrentlyBeingReplaced;   // the thread's slot being replaced

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
protected:
    template <class T, class P>
    void Unequip(Actor* apEquipper, T apEquipItem, P& arParams);
    template <class T, class P>
    void DoUnequip(Actor* apEquipper, T apEquipItem, P& arParams) const;
    void RestoreLastOneHandItem(Actor* apEquipper, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 0x140e203a0
template <>
void ActorEquipManager::Unequip<BGSObjectInstanceT<TESBoundObject>, ObjectEquipParams>(
    Actor* apEquipper, BGSObjectInstanceT<TESBoundObject> apEquipItem, ObjectEquipParams& arParams)
{
    const BGSEquipSlot* pEquipSlot;
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apEquipItem.pObject);
    if (pEquipType)
    {
        const TBO_InstanceData* pInstanceData;
        {   // Q14: the instance copy in its own scope: the game reads its instance data from the copy and releases the
            // copy before the virtual call (a temporary in the call's argument would be released after it)
            BGSObjectInstance instance(apEquipItem);
            pInstanceData = instance.spInstanceData.pPtr;
        }
        pEquipSlot = pEquipType->GetEquipSlot(pInstanceData);
    }
    else
    {
        pEquipSlot = 0;
    }

    bool bRestoreOneHandItems = false;
    BGSEquipIndex equipIndex = apEquipper->GetEquipIndex(pEquipSlot);
    if (!arParams.bQueueEquip && apEquipper->IsAttacking(equipIndex))
    {
        int iFormType = apEquipItem.pObject->cFormType;
        if (iFormType == 43 || iFormType == 44)   // WEAP, AMMO
            apEquipper->InterruptAttack();
    }

    if (pEquipSlot)
    {
        if (arParams.pEquipSlot)
            pEquipSlot = arParams.pEquipSlot;
        else
            arParams.pEquipSlot = pEquipSlot;

        if (!arParams.bQueueEquip)
        {
            if (apEquipper->pCurrentProcess)
                apEquipper->pCurrentProcess->ClearEquippedItem(apEquipper, apEquipItem.pObject, pEquipSlot);
            bool bItemSlot = (pEquipSlot->uiFlags >> 2) & 1;
            if (bItemSlot && !pSlotCurrentlyBeingReplaced)
            {
                apEquipper->HandleItemEquip(true);
                bRestoreOneHandItems = apEquipper == TESObjectREFR_pPlayerRefr && pEquipSlot->ParentSlotA.size > 1;
            }
        }
    }

    DoUnequip(apEquipper, apEquipItem, arParams);

    if (!arParams.bQueueEquip)
    {
        if (bRestoreOneHandItems)
        {
            BSTArray<EquippedItem, BSScrapArrayAllocator> lastOneHandItemsA;
            for (unsigned int i = 0; i < pPlayer->LastOneHandItemArray.size; ++i)
            {
                const EquippedItem& rItem = pPlayer->GetLastOneHandItem(i);
                unsigned int uiIndex = lastOneHandItemsA.AddUninitialized(
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&lastOneHandItemsA), lastOneHandItemsA.QAllocSize(),
                    sizeof(EquippedItem));
                if (uiIndex != (unsigned int)-1)
                    new (&((EquippedItem*)lastOneHandItemsA.QBuffer())[uiIndex]) EquippedItem(rItem);
            }
            pPlayer->ClearLastOneHandItems();

            for (EquippedItem& rItem : lastOneHandItemsA)
                RestoreLastOneHandItem(apEquipper, rItem.item, rItem.pEquipSlot);
        }
        apEquipper->ResetDamagePerSecond(0);
    }
}
}   // namespace ns_ActorEquipManager_Unequip
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e20840  game/ai/ActorEquipManager.cpp:427
namespace ns_UnequipFormTypeFunctor_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
};
}


class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted, virtual destructor)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(const BGSObjectInstance& arInstance) : BGSObjectInstance(arInstance) {}
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            FLAG_3 = 3,   // src: reasoned (the flag value this functor passes; its PDB name is not known)
        };
    };

    bool IsAnyStackFlagged(Stack::Flag aeFlag) const;

    TESBoundObject* pObject;   // 0x00
    void* spStackData;         // 0x08
};


// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    bool ShouldQueueEquipObject(TESBoundObject* apObject) const;
};

// src: reasoned layout (the equip request ActorEquipManager::Unequip takes)
struct ObjectEquipParams
{
    unsigned int uiStackID;              // 0x00
    unsigned int uiCount;                // 0x04
    const BGSEquipSlot* pEquipSlot;      // 0x08
    const BGSEquipSlot* pSlotBeingReplaced;   // 0x10
    bool bQueueEquip;                    // 0x18
    bool bForceEquip;                    // 0x19
    bool bPlaySounds;                    // 0x1a
    bool bApplyNow;                      // 0x1b
    bool bLocked;                        // 0x1c
    bool bExtraWasDeleted;               // 0x1d
};

namespace ActorEquipManagerEvent
{
// src: reasoned layout (what ActorEquipManager sends when an object is equipped or unequipped)
struct Event
{
    unsigned short usChangeType;                // 0x00
    const BGSObjectInstance* pObjectInstance;   // 0x08
    Actor* pActor;                              // 0x10
    unsigned int uiStackID;                     // 0x18
};
}

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

extern BSSpinLock EquipLock;   // ActorEquipManager's equip lock
extern __declspec(thread) const BGSEquipSlot* pSlotCurrentlyBeingReplaced;   // the thread's slot being replaced

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
public:
    // src: PC_PDB_2019 0x140e1c0b0 (out of line in the game, where the functor's unit inlines it; defined in the class here
    // so that only the target is defined out of line)
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount, const BGSEquipSlot* apSlot,
                           unsigned int auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                           const BGSEquipSlot* apSlotBeingReplaced)
    {
        bool bResult = false;
        if (apActor && arObject.pObject)
        {
            BSAutoLock<BSSpinLock> kLock(EquipLock);
            if (!apSlot)
                apSlot = GetDesiredUnequipSlot(apActor, arObject);
            ObjectEquipParams kParams;
            kParams.uiStackID = auiStackID;
            kParams.uiCount = auiCount;
            kParams.pEquipSlot = apSlot;
            kParams.pSlotBeingReplaced = 0;
            kParams.bQueueEquip = abQueueEquip && apActor->ShouldQueueEquipObject(static_cast<TESBoundObject*>(arObject.pObject));
            kParams.bForceEquip = abForceEquip;
            kParams.bPlaySounds = abPlaySounds;
            kParams.bApplyNow = abApplyNow;
            kParams.bLocked = false;
            kParams.bExtraWasDeleted = false;
            const BGSEquipSlot* pPrevious = pSlotCurrentlyBeingReplaced;
            if (apSlotBeingReplaced)
                pSlotCurrentlyBeingReplaced = apSlotBeingReplaced;
            Unequip(apActor, BGSObjectInstanceT<TESBoundObject>(arObject), kParams);
            ActorEquipManagerEvent::Event kEvent;
            kEvent.usChangeType = 1;
            kEvent.pObjectInstance = &arObject;
            kEvent.pActor = apActor;
            kEvent.uiStackID = 0;
            kEventSource.Notify(kEvent);
            pSlotCurrentlyBeingReplaced = pPrevious;
            bResult = kParams.bExtraWasDeleted;
        }
        return bResult;
    }

protected:
    const BGSEquipSlot* GetDesiredUnequipSlot(Actor* apActor, const BGSObjectInstance& arObject);
    template <class T, class P>
    void Unequip(Actor* apActor, T aObject, P& arParams);

public:
    char cPad00[8];
    BSTEventSource<ActorEquipManagerEvent::Event> kEventSource;   // 0x08
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;   // the ActorEquipManager singleton

// src: PC_PDB_2019 (UnequipFormTypeFunctor, 16 bytes)
class UnequipFormTypeFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    Actor& rActor;            // 0x00
    ENUM_FORM_ID eFormType;   // 0x08
    bool bMultiple;           // 0x0c
};

// src: PC_PDB_2019 0x140e20840
BSContainer::ForEachResult UnequipFormTypeFunctor::operator()(const BGSInventoryItem& arItem)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (arItem.pObject && arItem.pObject->cFormType == eFormType && !arItem.IsAnyStackFlagged(BGSInventoryItem::Stack::FLAG_3))
    {
        {   // Q14: the instance in its own scope (released before the bMultiple test, as in the game)
            BGSObjectInstance kInstance(arItem.pObject, 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->UnequipObject(&rActor, kInstance, 1, 0, 0xffffffff, false, false, true, false, 0);
        }
        if (!bMultiple)
            eResult = BSContainer::Stop;
    }
    return eResult;
}
}   // namespace ns_UnequipFormTypeFunctor_operator_call
