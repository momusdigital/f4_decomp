#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/TESObjectWEAP.h"
#include "shared/ProcessLists.h"
#include "types/BGSEquipSlot.h"
#include "types/CombatController.h"
#include "enums/OBJECT_ACTION.h"

class TESBoundObject : public TESForm {};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance {
public:
    BGSObjectInstance() {}
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && !_InterlockedDecrement(reinterpret_cast<long*>(&instance->uiRefCount)))
            delete instance;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
class TargetingActors : public BSTArray<ActorHandle, BSScrapArrayAllocator> {
public:
    ~TargetingActors() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class BGSDynamicPersistenceManager;
class ActorEquipManager;
class TaskQueueInterface;
class EquippedItem;
class Projectile;
typedef BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;

struct PickUpVisitor {
    TESObjectREFR** object;
    Actor* actor;
};
struct ItemFilter {
    unsigned char* type;
    PickUpVisitor** visitor;
};

struct ActorCalls {
    void* formMethods[182];
    Projectile* (*IsProjectile)(TESObjectREFR*);
    void* referenceMethods[15];
    void (*PlayPickUpSound)(Actor*, TESBoundObject*, bool, bool);
    void* actorMethods[55];
    bool (*IsInCombat)(Actor*);
};
static inline const ActorCalls* Calls(TESObjectREFR* ref) {
    return *reinterpret_cast<const ActorCalls**>(ref);
}

extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern Actor* pPlayer_2;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern void Workshop_UnstackItem(class TESObjectREFR & arChild);
extern class TESForm * TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern bool BGSDynamicPersistenceManager_PromoteReference(BGSDynamicPersistenceManager *self, class TESObjectREFR * apRef, class TESForm * apOwner);
// The calls below pass enum values in 32-bit argument slots.
extern void AIProcess_SetActivationHeight(AIProcess *self, float afHeight);
extern bool AIProcess_FindSpecialIdletoPlay(AIProcess *self, class Actor & arActor, int aeDefaultAction, class TESBoundObject * apObject, class TESObjectREFR * apRef);
extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const *self, class Actor const * apTestOwner, bool abUseFaction, bool abRequiresOwner);
extern bool ExtraDataList_GetOwnedNoCrime(ExtraDataList const *self);
extern class TBO_InstanceData * ExtraDataList_GetInstanceData(ExtraDataList const *self);
extern class TESForm * TESObjectREFR_GetOwner(TESObjectREFR const *self);
extern void Actor_StealAlarm(Actor *self, class TESObjectREFR * apRef, class BGSObjectInstance * apObj, int ainumb, int aiTotal, class TESForm * apowner, bool abAllowWarning);
extern void ExtraDataList_RemoveOwnership(ExtraDataList *self);
extern class TESFile * TESForm_GetFile(TESForm const *self, int aiIndex);
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *self);
extern bool TESObjectREFR_GetAction(TESObjectREFR const *self, int type);
extern void TESObjectREFR_AddReferenceItem(TESObjectREFR *self, class TESObjectREFR * apObject, int aiNumber);
extern unsigned int TESObjectREFR_GetInventoryItemStack(TESObjectREFR const *self, class BGSObjectInstance const & arObject);
// The out array uses a scrap allocator followed by the array count.
extern void ProcessLists_GetActorTargetinganObject(ProcessLists*, unsigned, TESObjectREFR*, TargetingActors&);
// The caller passes the result address first and passes the next handle indirectly.
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(RefHandle*, TESObjectREFR*);
extern void AIProcess_SetTarget(AIProcess*, Actor*, const RefHandle&);
// The output occupies one pointer slot. The caller releases the resolved actor below.
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle&, Actor**);
// This accessor returns the lock passed to Lock. The following accessor returns the array.
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*);
extern const EquippedItems* AIProcess_GetEquippedItemArray(const AIProcess*);
// The array walk takes a closure with references to the type and visitor.
extern void BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(const EquippedItems*, ItemFilter&);
// The receiver precedes the result buffer in the member call.
extern void TESObjectREFR_GetBestWeapon(const TESObjectREFR*, WeaponInstance*, int, int, bool, float*);
extern bool Actor_CanUseWeapon(const Actor*, const WeaponInstance&, bool);
extern bool ActorEquipManager_EquipObject(ActorEquipManager*, Actor*, const BGSObjectInstance&, unsigned, unsigned,
                          const BGSEquipSlot*, bool, bool, bool, bool, bool);
extern void TaskQueueInterface_QueuePickedUpObjectRemoval(TaskQueueInterface*, TESObjectREFR* __restrict, bool);

static inline ExtraDataList* Extra(const TESObjectREFR* ref) { return ref->spExtraList.pPtr; }
static inline TESBoundObject* Object(const TESObjectREFR* ref) { return ref->data.pObjectReference; }
static inline bool HasGameFlag(const TESForm* form, unsigned bit) {
    return (static_cast<unsigned char>(form->sInGameFormFlags >> bit) & 1) != 0;
}
static inline void CreateHandle(RefHandle& handle, TESObjectREFR* ref) {
    if (ref && !(ref->m_uiRefCount & 0x3ff))
        handle = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
}
static inline int GetProcessLevel(const AIProcess* process) {
    return process ? process->ucProcessLevel : -1;
}
static inline bool IsHighProcess(AIProcess* process) {
    return GetProcessLevel(process) == 0;
}

// Actor lacks this declaration. The receiver arrives first, followed by the reference, count and sound flag.
// src: PC_PDB_2019 0x140d8f620
void Actor_PickUpObject(Actor* self, TESObjectREFR* apObjREFR, int aiCount, bool abPlayPickUpSounds)
{
    Workshop_UnstackItem(*apObjREFR);
    if (HasGameFlag(apObjREFR, 3))
        BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, apObjREFR, TESForm_GetFormByNumericID(0x28b));
    if (IsHighProcess(self->pCurrentProcess) &&
        (!self->pCombatController || self->pCombatController->bInactive || self->pCombatController->bPaused)) {
        AIProcess_SetActivationHeight(self->pCurrentProcess, apObjREFR->data.Location.z - self->data.Location.z);
        AIProcess_FindSpecialIdletoPlay(self->pCurrentProcess, *self, 43, Object(apObjREFR), apObjREFR);
    }
    apObjREFR->RemoveChange(0);
    TESBoundObject* base = Object(apObjREFR);
    int type = base ? base->cFormType : 0;
    TargetingActors targetingObjectA;
    ProcessLists_GetActorTargetinganObject(BSTSingletonSDMBase_pinstanceS_ProcessLists, apObjREFR->GetFormID(), self, targetingObjectA);
    if (abPlayPickUpSounds)
        Calls(self)->PlayPickUpSound(self, base, true, false);

    RefHandle sprefhandle;
    CreateHandle(sprefhandle, apObjREFR);
    unsigned count = targetingObjectA.size;
    for (unsigned i = 0; i < count; ++i) {
        Actor* resolved = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(static_cast<ActorHandle*>(targetingObjectA.data)[i], &resolved);
        Actor* spactor = resolved;
        if (spactor) {
            AIProcess* process = spactor->pCurrentProcess;
            RefHandle target = BSUntypedPointerHandle_21_5_hNull;
            if (process)
                target = process->CurrentPackage.hTarget;
            Actor* next = target == sprefhandle ? self : 0;
            if (process) {
                RefHandle handle;
                CreateHandle(handle, next);
                AIProcess_SetTarget(spactor->pCurrentProcess, spactor, handle);
            }
            spactor->DecRefCount();
        }
    }

    if (!TESObjectREFR_IsAnOwner(apObjREFR, self, true, false) && IsHighProcess(self->pCurrentProcess)
        && !ExtraDataList_GetOwnedNoCrime(Extra(apObjREFR))) {
        ExtraDataList* extra = Extra(apObjREFR);
        TESBoundObject* object = Object(apObjREFR);
        BGSObjectInstance objInstance(object, ExtraDataList_GetInstanceData(extra));
        Actor_StealAlarm(self, apObjREFR, &objInstance, aiCount, 0, TESObjectREFR_GetOwner(apObjREFR), true);
        if (Calls(self)->IsInCombat(self) && self != pPlayer_2)
            ExtraDataList_RemoveOwnership(Extra(apObjREFR));
    } else {
        ExtraDataList_RemoveOwnership(Extra(apObjREFR));
    }

    bool remove = false;
    if (!(apObjREFR->iFormFlags & 1) && !TESForm_GetFile(apObjREFR, -1) && !TESObjectREFR_GetRefPersists(apObjREFR)) {
        if (!TESObjectREFR_GetAction(apObjREFR, OBJECT_ACTION_ACTIVATE) && !Calls(apObjREFR)->IsProjectile(apObjREFR)) {
            TESObjectREFR_AddReferenceItem(self, apObjREFR, aiCount);
            remove = true;
        } else {
            TESObjectREFR_AddReferenceItem(self, apObjREFR, aiCount);
        }
    } else {
        TESObjectREFR_AddReferenceItem(self, apObjREFR, aiCount);
    }

    if (Object(apObjREFR)->cFormType == 44) {
        PickUpVisitor visit = { &apObjREFR, self };
        PickUpVisitor* visitor = &visit;
        unsigned char filterType = 43;
        AIProcess* process = self->pCurrentProcess;
        BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(process));
        if (const EquippedItems* items = AIProcess_GetEquippedItemArray(process)) {
            ItemFilter filter = { &filterType, &visitor };
            BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1bb1f159(items, filter);
        }
    }
    if (!Calls(self)->IsInCombat(self) && type == 43) {
        WeaponInstance best;
        TESObjectREFR_GetBestWeapon(self, &best, 7, -1, false, 0);
        if (Actor_CanUseWeapon(self, best, true)) {
            ActorEquipManager* manager = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
            ActorEquipManager_EquipObject(manager, self, best, TESObjectREFR_GetInventoryItemStack(self, best), 1, 0, false, false, true, false, false);
        }
    }
    apObjREFR->SetDelete(true);
    TaskQueueInterface_QueuePickedUpObjectRemoval(TaskQueueInterface_pInstance, apObjREFR, remove);
}
