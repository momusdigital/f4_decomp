#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "TESForm.h"
#include "Actor.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BGSEquipSlot.h"
#include "types/BGSInventoryItem.h"
#include "types/ObjectEquipParams.h"

// src: PDB 1.10.155  TBO_InstanceData, a form instance's data (an intrusive refcount at 0x8)
class TBO_InstanceData;

struct TBO_InstanceDataVtbl
{
    void (__fastcall *dtr_TBO_InstanceData)(TBO_InstanceData *apInstance, int aiFlags);
};

class TBO_InstanceData
{
public:
    TBO_InstanceDataVtbl *__vftable;  // 0x0
    long uiRefCount;                  // 0x8
};

// src: PC_PDB_2019  BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>
template <> class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    TBO_InstanceData *pPtr;  // 0x0

    ~BSTSmartPointer()
    {
        TBO_InstanceData *pObject = pPtr;
        if (pObject != nullptr && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            pObject->__vftable->dtr_TBO_InstanceData(pObject, 1);
    }
};

// src: PDB 1.10.155  BGSEquipSlot

// src: PDB 1.10.155  BGSObjectInstance
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apData);  // 0x1402f7b50
    BGSObjectInstance(const BGSObjectInstance &arOther);             // 0x1402f7bf0

    TESForm *pObject;                  // 0x00
    BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;  // 0x08
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apData) : BGSObjectInstance(apObject, apData)
    {
    }
};


namespace BGSInventoryListEvent
{
    struct Event;
}

// src: PDB 1.10.155  BGSInventoryList
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event>
{
public:
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 0x58
    float fCachedWeight;                                      // 0x70
    unsigned int hOwner;                                      // 0x74
    BSReadWriteLock RWLock;                                   // 0x78
};

namespace ActorEquipManagerEvent
{
    // src: PDB 1.10.155  ActorEquipManagerEvent::Type
    enum Type : __int16
    {
        Equip = 0x0,
        Unequip = 0x1,
    };

    // src: PDB 1.10.155  ActorEquipManagerEvent::Event
    struct Event
    {
        Type ChangeType;                         // 0x00
        const BGSObjectInstance *pItemAffected;  // 0x08
        Actor *pActorAffected;                   // 0x10
        unsigned int uiStackID;                  // 0x18
    };
}


// src: PDB 1.10.155  the singleton base holds eight bytes of static buffer
struct BSTSingletonSDMOpStaticBuffer
{
    unsigned __int64 uiInstance;  // 0x0
};

// src: PDB 1.10.155  UI
class UI
{
public:
    static UI *GetSingleton();
    bool GetMenuOpen(const BSFixedString &arMenuName);  // 0x142042160
};

namespace InterfaceStrings
{
    const BSFixedString &QPipboyMenu();     // 0x14204bd30
    const BSFixedString &QFavoritesMenu();  // 0x14204b250
}

// src: PDB 1.10.155  ActorValueInfo
class ActorValueInfo;

// src: PDB 1.10.155  PlayerCharacter
class PlayerCharacter
{
public:
    void SetStimpakTarget(const ActorValueInfo *apValue);  // 0x140eb9fc0
};

// src: PDB 1.10.155  ActorEquipManager (a singleton buffer at 0, the equip event source at 8)
class ActorEquipManager
{
public:
    BSTSingletonSDMOpStaticBuffer singleton;                     // 0x00
    BSTEventSource<ActorEquipManagerEvent::Event> eventSource;   // 0x08

    bool EquipObject(Actor *apActor, const BGSObjectInstance &arObject, unsigned int auiStackID, unsigned int auiNumber,
        const BGSEquipSlot *apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
        bool abLocked);

protected:
    const BGSEquipSlot *GetDesiredEquipSlot(Actor *apActor, const BGSObjectInstance &arObject);
    bool UseObject(Actor *apActor, const BGSObjectInstanceT<TESBoundObject> &arObject, ObjectEquipParams &arParams);

    template <class TInstance, class TParams>
    bool Equip(Actor *apActor, TInstance object, TParams &arParams);
};

extern BSSpinLock EquipLock;        // EquipLock
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;               // UI::GetSingleton()
extern Actor *TESObjectREFR_pPlayerRefr;            // TESObjectREFR::pPlayerRefr
extern TESForm *SuperStimpakObject_pForm;          // StimpakObject.pForm
extern TESForm *StimpakObject_pForm;          // SuperStimpakObject.pForm
extern PlayerCharacter *pPlayer_2;  // PlayerCharacter::pPlayer

// src: PDB 1.10.155  UI::GetSingleton
inline UI *UI::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
}

// TESObjectREFR::GetInventoryItemInstanceData  // src: PDB 1.10.155
TBO_InstanceData *TESObjectREFR_GetInventoryItemInstanceData(Actor *apActor, TESBoundObject *apObject, unsigned int auiStackID);

// Actor::ShouldQueueEquipObject  // src: PDB 1.10.155
bool Actor_ShouldQueueEquipObject(const Actor *apActor, TESBoundObject *apObject);

// BSTEventSource<ActorEquipManagerEvent::Event>::Notify  // src: PDB 1.10.155
void BSTEventSource_ActorEquipManagerEvent_Event_Notify(BSTEventSource<ActorEquipManagerEvent::Event> *apSource, const ActorEquipManagerEvent::Event &arEvent);

// BSReadWriteLock::LockForRead  // src: PDB 1.10.155
void BSReadWriteLock_LockForRead(BSReadWriteLock *apLock);

// BSReadWriteLock::UnlockRead  // src: PDB 1.10.155
void BSReadWriteLock_UnlockRead(BSReadWriteLock *apLock);


// the closure of the lambda EquipObject hands to the inventory list's ForEach
struct lambda_cc268e977fe3c109bf528894bcc5ef68
{
    lambda_cc268e977fe3c109bf528894bcc5ef68(const BGSObjectInstance &arObject, Actor *&apActor, bool &abLocked)
        : arObject(arObject), apActor(apActor), abLocked(abLocked)
    {
    }

    bool operator()(BGSInventoryItem &arItem) const;

    const BGSObjectInstance &arObject;  // 0x00
    Actor *&apActor;                    // 0x08
    bool &abLocked;                     // 0x10
};

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<lambda>  // src: PC_PDB_2019 0x140e1f7d0
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> *apArray,
    lambda_cc268e977fe3c109bf528894bcc5ef68 &arFunctor);


// src: PC_PDB_2019 0x140e1bcd0
bool ActorEquipManager::EquipObject(Actor *apActor, const BGSObjectInstance &arObject, unsigned int auiStackID,
    unsigned int auiNumber, const BGSEquipSlot *apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds,
    bool abApplyNow, bool abLocked)
{
    bool bEquipped = true;
    if (apActor != nullptr && arObject.pObject != nullptr)
    {
        if (apActor == TESObjectREFR_pPlayerRefr && (arObject.pObject == SuperStimpakObject_pForm || arObject.pObject == StimpakObject_pForm))
        {
            // a stimpak used from the Pip-Boy or favorites menu clears the menus' stimpak target
            if (UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QPipboyMenu())
                || UI::GetSingleton()->GetMenuOpen(InterfaceStrings::QFavoritesMenu()))
                pPlayer_2->SetStimpakTarget(nullptr);
        }
        TBO_InstanceData *pInstanceData = arObject.spInstanceData.pPtr;
        if (pInstanceData == nullptr)
            pInstanceData = TESObjectREFR_GetInventoryItemInstanceData(apActor, reinterpret_cast<TESBoundObject *>(arObject.pObject), auiStackID);
        BGSObjectInstanceT<TESBoundObject> object(arObject.pObject, pInstanceData);
        const BGSEquipSlot *pSlot = apSlot;
        if (pSlot == nullptr)
            pSlot = GetDesiredEquipSlot(apActor, object);
        bool bQueueEquip = abQueueEquip && Actor_ShouldQueueEquipObject(apActor, reinterpret_cast<TESBoundObject *>(object.pObject));
        ObjectEquipParams params;
        params.uiStackID = auiStackID;
        params.uiNumber = auiNumber;
        params.pEquipSlot = pSlot;
        params.pSlotBeingReplaced = nullptr;
        params.bQueueEquip = bQueueEquip;
        params.bForceEquip = abForceEquip;
        params.bPlayEquipSounds = abPlaySounds;
        params.bApplyNow = abApplyNow;
        params.bLocked = abLocked;
        params.bExtraWasDeleted = false;
        if (abForceEquip || !UseObject(apActor, object, params))
        {
            EquipLock.Lock();
            bEquipped = Equip(apActor, object, params);
            EquipLock.Unlock();
            if (bEquipped && abLocked)
            {
                BGSInventoryList *pInventoryList = apActor->pInventoryList;
                if (pInventoryList != nullptr)
                {
                    lambda_cc268e977fe3c109bf528894bcc5ef68 functor(arObject, apActor, abLocked);
                    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pInventoryList->RWLock);
                    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(&pInventoryList->DataA, functor);
                }
            }
        }
        else
        {
            bEquipped = false;
        }
        ActorEquipManagerEvent::Event event;
        event.ChangeType = ActorEquipManagerEvent::Equip;
        event.pItemAffected = &arObject;
        event.uiStackID = auiStackID;
        event.pActorAffected = apActor;
        BSTEventSource_ActorEquipManagerEvent_Event_Notify(&eventSource, event);
    }
    return bEquipped;
}
