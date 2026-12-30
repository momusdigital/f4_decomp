// Functions of game/interface/PipboyStatusData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "shared/PipboyDataGroup.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/UserEventEnabledEvent.h"
#include "BSReadWriteLock.h"

// @f4 0x140c44370  game/interface/PipboyStatusData.cpp:52
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

// Pipboy value base (constructor not named in the symbols).
class PipboyValue_ctor_ {
public:
    PipboyValue_ctor_(PipboyObject* parent);
    virtual ~PipboyValue_ctor_();
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    uint32_t id;
    uint16_t flags;
    PipboyObject* parentObject;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue_ctor_ {
public:
    PipboyPrimitiveValue(PipboyObject* parent, T initial) : PipboyValue_ctor_(parent), value(initial) {}
    virtual ~PipboyPrimitiveValue();
    T value;
};

// Pipboy array (constructor not named in the symbols).
class PipboyArray {
public:
    PipboyArray(PipboyObject* parent);
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    char data[0x80];
};
void PipboyArray_CreateElement_float(PipboyArray* array, float value);
void PipboyObject_AddMember(PipboyObject* object, const BSFixedString& name, void* value);


struct PlayerLifeStateChanged { struct Event; };
struct PlayerInDialogueChanged { struct Event; };
struct BGSInventoryListEvent { struct Event; };
struct LoadingStatusChanged { struct Event; };
struct VATSEvents { struct ModeChange; };

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC, PipboyStatusData_IsPlayerDeadKeySC, PipboyStatusData_IsPlayerInDialogueKeySC, PipboyStatusData_IsMenuOpenKeySC, PipboyStatusData_IsPipboyNotEquippedKeySC, PipboyStatusData_IsLoadingKeySC,
    PipboyStatusData_IsInAnimationKeySC, PipboyStatusData_IsInVatsKeySC, PipboyStatusData_IsInVatsPlaybackKeySC, PipboyStatusData_IsInAutoVanityKeySC, PipboyStatusData_IsPlayerMovementLockedSC, PipboyStatusData_IsPlayerPipboyLockedSC, PipboyStatusData_PipboyEffectColorKeySC;
extern float fPipboyEffectColorR_uValue_str, fPipboyEffectColorG_uValue_str, fPipboyEffectColorB_uValue_str;

// src: RTTI (PipboyStatusData and its event sink vtables)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
public:
    PipboyStatusData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyStatusData();
    PipboyObject* statusObject;
    PipboyArray* colorArray;
};

PipboyStatusData::PipboyStatusData(PipboyDataGroupArg_PipboyDataGroup_ctor* arThrottleManager, PipboyObject* arStatusObject)
    : PipboyDataGroup(arThrottleManager, arStatusObject), statusObject(arStatusObject)
{
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsDataUnavailableKeySC, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerDeadKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerInDialogueKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsMenuOpenKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPipboyNotEquippedKeySC, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsLoadingKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInAnimationKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInVatsKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInVatsPlaybackKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInAutoVanityKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerMovementLockedSC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerPipboyLockedSC, new PipboyPrimitiveValue<bool>(object, false));
    }
    PipboyObject* object = statusObject;
    PipboyArray* color = new PipboyArray(object);
    PipboyObject_AddMember(object, PipboyStatusData_PipboyEffectColorKeySC, color);
    colorArray = color;
    PipboyArray_CreateElement_float(colorArray, fPipboyEffectColorR_uValue_str);
    PipboyArray_CreateElement_float(colorArray, fPipboyEffectColorG_uValue_str);
    PipboyArray_CreateElement_float(colorArray, fPipboyEffectColorB_uValue_str);
}

// @f4 0x140c468c0  shared/tesforms/world/TESObjectREFR.h:1031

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
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_95757d19(Manager* manager, Pair* pair);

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
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(&owner->DataA, arFunctor);
    } else if (!abSkipIfOriginalContainer) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arFunctor;
            TESContainer_ForEachContainerObject_lambda_95757d19(manager, &pair);
        }
    }
}
