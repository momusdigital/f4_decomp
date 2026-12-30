#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "Actor.h"
#include <intrin.h>
#include "shared/ProcessLists.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSKeyword.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/EXTRA_FLAGS_ENUM.h"
#include "enums/OBJECT_ACTION.h"
class ExtraDataList;
class TESObjectCELL;
class TESNPC : public TESForm {};
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class WeaponInstanceData : public TBO_InstanceData {
public:
    char tuning[0x110 - sizeof(TBO_InstanceData)];
    unsigned flags;
};
class TESObjectWEAP : public TESBoundObject {
public:
    char settings[0x2a8 - sizeof(TESBoundObject)];
    unsigned flags;
};
inline bool TestFlag(unsigned flags, unsigned bit) {
    return ((unsigned char)(flags >> bit) & 1) != 0;
}
inline bool CanPickUpAmmo(unsigned char flags) {
    return ((unsigned char)~(flags >> 1) & 1) != 0;
}
class TESAmmo : public TESBoundObject {
public:
    char settings[0x16c - sizeof(TESBoundObject)];
    unsigned char flags;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm *, TBO_InstanceData *);
    ~BGSObjectInstance() {
        TBO_InstanceData *old = spInstanceData;
        if (old && !_InterlockedDecrement(&old->refCount))
            delete old;
    }
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
};
// The reference and actor share the primary table. Only the two dispatch slots used here are named.
struct ReferenceMethods {
    void *beforeProjectile[182];
    void *(*IsProjectile)(TESObjectREFR *);
    void *beforeSound[15];
    void (*PlayPickUpSound)(Actor *, TESBoundObject *, bool, bool);
};
static inline const ReferenceMethods *Methods(const TESObjectREFR *ref) {
    return *reinterpret_cast<const ReferenceMethods *const *>(ref);
}
struct KeywordMethods {
    void *destructor;
    bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, const void *);
};
static inline bool HasKeyword(const IKeywordFormBase *base, const BGSKeyword *keyword) {
    return (*reinterpret_cast<const KeywordMethods *const *>(base))->HasKeyword(base, keyword, 0);
}
class PlayerCharacter : public Actor {
public:
    virtual void PickUpObject(TESObjectREFR *, int, bool);
};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() : ptr(0) {}
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> ObjectHandle;
    explicit NiPointer(const ObjectHandle &handle);
    NiPointer &operator=(const NiPointer &other) { return *this = other.ptr; }
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer &operator=(T *p) {
        if (ptr != p) {
            T *old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T, class H>
static __forceinline bool ResolveHandle(const H &handle, NiPointer<T> &out, unsigned *mutableBits) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<T *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out.ptr->m_uiRefCount >> 11) != index) {
            if (mutableBits)
                *mutableBits = 0;
            out = 0;
        }
    } else
        out.reset();
    return out.ptr != 0;
}
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out, 0);
}
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &handle, NiPointer<Actor> &out) {
    return ResolveHandle(handle, out, &handle.iBits);
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &handle, NiPointer<TESObjectREFR> &out) {
    return ResolveHandle(handle, out, 0);
}

template <> inline NiPointer<Actor>::NiPointer(const ActorHandle &handle) : ptr(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, *this);
}
template <> inline NiPointer<TESObjectREFR>::NiPointer(const Handle &handle) : ptr(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
}
typedef NiPointer<TESObjectREFR> RefPointer;
// Each getter writes the handle to a caller-owned buffer in the second parameter.
extern Handle *Actor_GetCurrentPackageTarget(Actor *self, Handle *out);
// The seller lookup takes its reference after the handle buffer.
extern ActorHandle *ProcessLists_FindOwnerSellsObject(ProcessLists *self, ActorHandle *out, TESObjectREFR *ref);
// The inventory update uses the handle buffer returned by the reference getter.
extern Handle *TESObjectREFR_GetHandle(TESObjectREFR *self, Handle *out);
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
enum AQUIRE_TYPE { kSteal = 1, kPickup = 4 };
namespace ItemSteal {
struct Event {
    int count;
};
} // namespace ItemSteal
class BGSLocation;
class BGSAddToPlayerInventoryEvent {
public:
    BGSAddToPlayerInventoryEvent(TESObjectREFR *, BGSLocation *, TESObjectREFR *, TESForm *, AQUIRE_TYPE, unsigned);
    unsigned ownerHandle, containerHandle;
    BGSLocation *location;
    TESForm *object;
    AQUIRE_TYPE acquireType;
    unsigned value;
};
class TaskQueueInterface;
extern void TaskQueueInterface_QueuePickedUpObjectRemoval(TaskQueueInterface *, TESObjectREFR *, bool);
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern __declspec(thread) unsigned PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter;
extern class BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned BGSAddToPlayerInventoryEvent_uiIndex;
extern BGSKeyword *FeaturedItem_DO_pForm;
extern PlayerCharacter *pPlayer_2;
extern NiPointer<Actor> spContainerOwner;
struct ScopedPickup {
    ScopedPickup() { ++PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter; }
    ~ScopedPickup() { --PlayerCharacter_ScopedInventoryChangeMessageContext_SuppressMessageCounter; }
};
extern class TBO_InstanceData *ExtraDataList_GetInstanceData(ExtraDataList const *self);
extern class TESForm *TESForm_GetFormByNumericID(unsigned int aiSearchID);
extern bool BGSDynamicPersistenceManager_PromoteReference(BGSDynamicPersistenceManager *self, class TESObjectREFR *apRef, class TESForm *apOwner);
extern void Workshop_UnstackItem(class TESObjectREFR &arChild);
extern void ProcessLists_GetActorTargetinganObject(ProcessLists *self, unsigned int aId, class TESObjectREFR *apTarget,
                          BSScrapArray<ActorHandle> &arOutArray);
extern void Actor_SetCurrentTarget(Actor *self, class TESObjectREFR *apRef);
extern class TESFile *TESForm_GetFile(TESForm const *self, int aiIndex);
extern class TESForm *TESObjectREFR_GetOwner(TESObjectREFR const *self);
extern class TESForm *TESObjectCELL_GetOwner(TESObjectCELL const *self);
extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const *self, class Actor const *apTestOwner, bool abUseFaction,
                          bool abRequiresOwner);
extern bool ExtraDataList_GetOwnedNoCrime(ExtraDataList const *self);
extern bool TESObjectREFR_GetAction(TESObjectREFR const *self, OBJECT_ACTION type);
extern void Actor_StealAlarm(Actor *self, class TESObjectREFR *apRef, class BGSObjectInstance *apObj, int ainumb,
                          int aiTotal, class TESForm *apowner, bool abAllowWarning);
extern void ExtraDataList_SetOwnership(ExtraDataList *self, class TESForm *apOwner, bool abNoCrime);
extern void PlayerCharacter_AddPlayerAddItemEvent(PlayerCharacter *self, class TESObject *pObject, class TESForm *apOwner,
                          class TESObjectREFR *apContainer, AQUIRE_TYPE aeType);
extern BSTEventSource<ItemSteal::Event> &ItemSteal_QEventSource();
extern void BSTEventSource_ItemSteal_Event_Notify(BSTEventSource<ItemSteal::Event> *self, const ItemSteal::Event &arEvent);
extern void ExtraDataList_RemoveOwnership(ExtraDataList *self);
extern int TESValueForm_GetFormValue(class TESForm const *apForm, class TBO_InstanceData const *apData);
extern class BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self);
extern class BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned int BGSStoryEventManager_AddEvent(BGSStoryEventManager *self, unsigned int auiIndex, void const *apEvent);
extern bool ExtraDataList_GetExtraFlag(ExtraDataList const *self, EXTRA_FLAGS_ENUM aeFlag);
extern class TESNPC *Actor_GetNPC(Actor const *self);
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess *self, class Actor *apActor, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype,
                          class TESObjectREFR *apTarget, class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *self);
extern void TESObjectREFR_AddReferenceItem(TESObjectREFR *self, class TESObjectREFR *apObject, int aiNumber);
extern bool Actor_EquipAmmo(Actor *self, class BGSEquipIndex aEquipIndex);
extern void SendUIMessage_SendInventoryUpdateMessage(const Handle &ahInventoryRef, class TESBoundObject const *apUpdateObj);
// src: PC_PDB_2019 0x140ea6bb0
void PlayerCharacter::PickUpObject(TESObjectREFR *apObjREFR, int aiCount, bool abPlayPickUpSounds) {
    ScopedPickup scope;
    if (apObjREFR) {
        TESBoundObject *object = apObjREFR->data.pObjectReference;
        BGSObjectInstance objInstance(object, ExtraDataList_GetInstanceData(apObjREFR->spExtraList.pPtr));
        switch (object->cFormType) {
            case 43: {
                WeaponInstanceData *data =
                    static_cast<WeaponInstanceData *>(ExtraDataList_GetInstanceData(apObjREFR->spExtraList.pPtr));
                bool blocked =
                    data ? TestFlag(data->flags, 20) : TestFlag(static_cast<TESObjectWEAP *>(object)->flags, 20);
                if (blocked)
                    return;
                break;
            }
            case 44:
                if (!CanPickUpAmmo(static_cast<TESAmmo *>(object)->flags))
                    return;
                break;
        }
        if (TestFlag(apObjREFR->sInGameFormFlags, 3))
            BGSDynamicPersistenceManager_PromoteReference(BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, apObjREFR, TESForm_GetFormByNumericID(0x28b));
        if (abPlayPickUpSounds)
            Methods(this)->PlayPickUpSound(this, object, true, false);
        Workshop_UnstackItem(*apObjREFR);
        BSScrapArray<ActorHandle> targetingObjectA;
        ProcessLists_GetActorTargetinganObject(BSTSingletonSDMBase_pinstanceS_ProcessLists, apObjREFR->iFormID, this, targetingObjectA);
        for (unsigned i = 0, count = targetingObjectA.size; i < count; ++i) {
            NiPointer<Actor> spactor;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(static_cast<ActorHandle *>(targetingObjectA.data)[i], spactor);
            if (spactor.ptr) {
                Handle packageTarget;
                bool target = RefPointer(*Actor_GetCurrentPackageTarget(spactor.ptr, &packageTarget)).ptr == apObjREFR;
                if (target) {
                    Actor_SetCurrentTarget(spactor.ptr, this);
                } else {
                    Actor_SetCurrentTarget(spactor.ptr, 0);
                }
            }
        }
        TESFile *file = TESForm_GetFile(apObjREFR, -1);
        TESForm *owner = TESObjectREFR_GetOwner(apObjREFR);
        if (!owner && apObjREFR->pParentCell)
            owner = TESObjectCELL_GetOwner(apObjREFR->pParentCell);
        if (owner && !TESObjectREFR_IsAnOwner(apObjREFR, this, true, false) && !ExtraDataList_GetOwnedNoCrime(apObjREFR->spExtraList.pPtr)) {
            {
                ActorHandle seller;
                spContainerOwner = NiPointer<Actor>(*ProcessLists_FindOwnerSellsObject(BSTSingletonSDMBase_pinstanceS_ProcessLists, &seller, apObjREFR));
            }
            if ((apObjREFR->iFormFlags & 1) || file || TESObjectREFR_GetAction(apObjREFR, OBJECT_ACTION_ACTIVATE))
                Actor_StealAlarm(this, apObjREFR, &objInstance, aiCount, 0, owner, true);
            else if (spContainerOwner.ptr)
                Actor_StealAlarm(this, spContainerOwner.ptr, &objInstance, aiCount, 0, owner, true);
            ExtraDataList_SetOwnership(apObjREFR->spExtraList.pPtr, owner, false);
            PlayerCharacter_AddPlayerAddItemEvent(this, object, owner, 0, kSteal);
            ItemSteal::Event event = {aiCount};
            BSTEventSource_ItemSteal_Event_Notify(&ItemSteal_QEventSource(), event);
        } else {
            ExtraDataList_RemoveOwnership(apObjREFR->spExtraList.pPtr);
            unsigned value = TESValueForm_GetFormValue(object, 0);
            BGSAddToPlayerInventoryEvent event(0, TESObjectREFR_GetCurrentLocation(this), 0, object, kPickup, value);
            BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSAddToPlayerInventoryEvent_uiIndex, &event);
        }
        bool hasKeyword = HasKeyword(apObjREFR, FeaturedItem_DO_pForm);
        bool flagged =
            hasKeyword && ExtraDataList_GetExtraFlag(apObjREFR->spExtraList.pPtr, EXTRA_FLAG_PLAYER_HAS_TAKEN);
        if (hasKeyword && !flagged && TESObjectREFR_GetOwner(apObjREFR) != Actor_GetNPC(pPlayer_2)) {
            AIProcess_ProcessGreet_DIALOGUE_TYPE(pCurrentProcess, pPlayer_2, DT_MISCELLANEOUS,
                          DST_MISC_PLAYER_AQUIRE_FEATURED_ITEM, apObjREFR, 0, false, false, false, false);
            ExtraDataList *extra = apObjREFR->spExtraList.pPtr;
            ExtraDataList_SetOwnership(extra, Actor_GetNPC(pPlayer_2), false);
        }
        bool remove = false;
        if (!(apObjREFR->iFormFlags & 1) && !file && !TESObjectREFR_GetRefPersists(apObjREFR) &&
            !TESObjectREFR_GetAction(apObjREFR, OBJECT_ACTION_ACTIVATE) &&
            !Methods(apObjREFR)->IsProjectile(apObjREFR)) {
            TESObjectREFR_AddReferenceItem(this, apObjREFR, aiCount);
            remove = true;
        } else {
            TESObjectREFR_AddReferenceItem(this, apObjREFR, aiCount);
        }
        if (apObjREFR->data.pObjectReference->cFormType == 44)
            Actor_EquipAmmo(this, BGSEquipIndex_DEFAULT);
        apObjREFR->SetDelete(true);
        TaskQueueInterface_QueuePickedUpObjectRemoval(TaskQueueInterface_pInstance, apObjREFR, remove);
        Handle inventory;
        SendUIMessage_SendInventoryUpdateMessage(*TESObjectREFR_GetHandle(this, &inventory), object);
    }
}
