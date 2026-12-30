#include "AIProcess.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSReadWriteLock.h"
#include "MemoryManager.h"
#include "shared/ProcessLists.h"
#include "types/BaseExtraList.h"
#include "types/TaskQueueInterface.h"
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *previous = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (previous)
        previous->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class ExtraDataList;
class Pathing;
class PlayerCharacter;
class TESFurniture;
extern bool BaseExtraList_HasExtra(BaseExtraList const *self, unsigned char acType);
extern void BGSLocation_SetRefMetaDataFlag(unsigned int auiRefID, int aeFlag, bool abVal);
extern void *ExtraDataList_GetWater(ExtraDataList const *self);
extern void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(void *self, bool abDisabled);
extern bool TESObjectREFR_IsFurniture(TESObjectREFR const *self);
extern bool TESFurniture_ShouldIgnoreNavmeshObstacleCutting(TESFurniture const *self);
extern bool BSPathingLocation_ResolveNavMeshLocation(BSPathingLocation *self);
extern void TaskQueueInterface_QueueSet3DNull(TaskQueueInterface *self, class TESObjectREFR *apRef);
extern bool TESObjectREFR_IsAshPile(class TESForm const &arForm);
extern void TESObjectREFR_ReleaseTriggers(TESObjectREFR *self);
extern void TESForm_SetDisabled(TESForm *self, bool abDisabled);
extern void TESObjectREFR_SetSceneDialogueActionsComplete(TESObjectREFR *self);
extern bool AIProcess_QPlayerActivationQueued(AIProcess const *self);
extern void DialogueMenuUtils_CloseMenu();
extern void Actor_DispelPermanentMagic(Actor *self, bool abActorBase, bool abRace, bool abEvery, bool abWorn, bool abNow);
extern void MagicTarget_Dispel_bool(MagicTarget *self, bool abDeleting);
extern void Actor_DoDeathStuff(Actor *self);
extern int Actor_GetCurrentProcessType(Actor const *self);
extern void ProcessLists_NullOutTargetRef(ProcessLists *self, class TESObjectREFR *apRef, bool abDeleted);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern void Actor_RemoveFarSkinObject(Actor *self);
extern void Actor_StopInteractingQuick(Actor *self, bool abInstant, bool abMoveActor, bool abUpdate3d);
extern void Actor_DeleteCurrentProcess(Actor *self);
extern void Actor_DestroyMovementController(Actor *self);
extern void Actor_ForceMovementControllerToNotHigh(Actor *self);
extern void PlayerCharacter_CheckForQuestTargetUpdate(PlayerCharacter *self, class TESObjectREFR *apMovingRef);
extern bool ExtraDataList_ShouldPopInWhenEnabledByParent(ExtraDataList *self);
extern void TESObjectREFR_Enable(TESObjectREFR *self, bool aResetInventory);
extern bool BSSimpleList_IsEmpty(void *self);
typedef BSSimpleList<RefHandle> RefList;
struct ReadGuard {
  BSReadWriteLock *lock;
  explicit ReadGuard(BSReadWriteLock *p) : lock(p) { p->LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class ExtraDataList {
public:
  unsigned __int64 refCount;
  BaseExtraList extraData;
  mutable BSReadWriteLock lock;
  bool HasExtra(unsigned char type) const {
    ReadGuard guard(&lock);
    return BaseExtraList_HasExtra(&extraData, type);
  }
};
// The three handle getters receive storage after the object and return its address.
extern RefHandle *ExtraDataList_GetAshPileRef(ExtraDataList *, RefHandle *);
extern ActorHandle *Actor_GetActorHandle(Actor *, ActorHandle *);
extern RefHandle *AIProcess_GetOccupiedFurniture(const AIProcess *, RefHandle *);
// Pathing supplies a location through the second argument and the caller destroys it after update.
extern void Pathing_MakePathingLocation_TESObjectREFR(Pathing *, BSPathingLocation *, const TESObjectREFR *);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct IStaticAvoidNodeManager {
  virtual ~IStaticAvoidNodeManager();
  virtual void destroy();
  virtual void update(BSPathingLocation const &, float, unsigned);
};
struct FormMethods {
  void *formAndReferenceMethods[136];
  void (*set3D)(TESObjectREFR *, void *, bool);
  void *refrState[39];
  void (*disable)(TESObjectREFR *);
  void *actorAccessors[69];
  void (*endDialogue)(Actor *);
  void *combatAccessors[9];
  void (*stopCombat)(Actor *);
};
static inline FormMethods *methods(TESObjectREFR *ref) { return *reinterpret_cast<FormMethods **>(ref); }
class PlayerCharacter : public Actor {};
struct DialogueState {
  char manager[0x14];
  unsigned handle;
  char state[0x34];
  bool queued;
};
extern PlayerCharacter *pPlayer_2;
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern IStaticAvoidNodeManager *BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern DialogueState *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
// RemoveReference receives the address of its by-value actor handle.
extern void ProcessLists_RemoveReference(ProcessLists *, const ActorHandle &, int);
extern RefList *TESObjectREFR_GetEnableStateChildList(TESObjectREFR *);
extern RefList *ExtraDataList_GetDroppedItemList(ExtraDataList *);
// The caller tests a Boolean result and passes only the child.
extern bool TESObjectREFR_GetEnableStateInverse(TESObjectREFR *);
// SetItemDropper receives the address of its by-value handle.
extern void ExtraDataList_SetItemDropper(ExtraDataList *, const RefHandle &);
static __forceinline void removeHead(RefList *node) {
  RefList *next = node->m_pkNext;
  if (next) {
    node->m_pkNext = next->m_pkNext;
    node->m_item = next->m_item;
    next->m_pkNext = 0;
    next->RemoveAll(0, 0);
    MemoryManager::Instance().Deallocate(next, false);
  } else
    node->m_item.iBits = 0;
}
static inline bool GetFlag(TESObjectREFR *self, unsigned bit) { return (self->iFormFlags >> bit) & 1; }
// TESObjectREFR::Disable takes only the object. The shared class omits this virtual slot.
// src: PC_PDB_2019 0x14040e0b0
void Disable(TESObjectREFR *self) {
  if (GetFlag(self, 11) || self == pPlayer_2)
    return;
  bool hasParent = self->spExtraList.pPtr->HasExtra(0x36);
  if (!hasParent && !(self->sInGameFormFlags & 1))
    BGSLocation_SetRefMetaDataFlag(self->iFormID, 1, true);
  if (self->IsWater()) {
    void *water = ExtraDataList_GetWater(self->spExtraList.pPtr);
    if (water)
      BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(water, true);
  }
  if (TESObjectREFR_IsFurniture(self) && self->data.pObjectReference &&
      reinterpret_cast<TESForm *>(self->data.pObjectReference)->cFormType == 0x2a &&
      TESFurniture_ShouldIgnoreNavmeshObstacleCutting(reinterpret_cast<TESFurniture *>(self->data.pObjectReference))) {
    BSPathingLocation location;
    Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, &location, self);
    BSPathingLocation_ResolveNavMeshLocation(&location);
    BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS->update(location, 0, 1);
    BSPathingLocation_dtor(&location);
  }
  TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, self);
  RefHandle ashHandle;
  const RefHandle &ashKey = *ExtraDataList_GetAshPileRef(self->spExtraList.pPtr, &ashHandle);
  NiPointer<TESObjectREFR> spashpileref;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ashKey, spashpileref);
  TESObjectREFR *ash = spashpileref.m_pObject;
  if (ash && TESObjectREFR_IsAshPile(*ash))
    methods(ash)->disable(ash);
  TESObjectREFR_ReleaseTriggers(self);
  self->SetAltered(true);
  TESForm_SetDisabled(self, true);
  TESObjectREFR_SetSceneDialogueActionsComplete(self);
  Actor *actor = self->cFormType == 0x41 ? static_cast<Actor *>(self) : 0;
  if (actor && actor->pCurrentProcess) {
    actor->uiMoreFlags &= ~0x400;
    if (AIProcess_QPlayerActivationQueued(actor->pCurrentProcess) && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->queued &&
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->handle == BSUntypedPointerHandle_21_5_hNull) {
      DialogueMenuUtils_CloseMenu();
      BSTSingletonSDMBase_pinstanceS_MenuTopicManager->queued = false;
    }
    Actor_DispelPermanentMagic(actor, true, true, true, true, true);
    MagicTarget_Dispel_bool(actor, false);
    methods(actor)->stopCombat(actor);
    if (actor->nLifeState == 1)
      Actor_DoDeathStuff(actor);
    ProcessLists *processLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    int type = Actor_GetCurrentProcessType(actor);
    ActorHandle actorHandle;
    ProcessLists_RemoveReference(processLists, *Actor_GetActorHandle(actor, &actorHandle), type);
    if (self->iFormFlags & 0x40000)
      ProcessLists_NullOutTargetRef(BSTSingletonSDMBase_pinstanceS_ProcessLists, self, false);
    if (actor->pCurrentProcess && actor->pCurrentProcess->CurrentPackage.pPackage) {
      methods(actor)->endDialogue(actor);
      Actor_EndInterruptPackage(actor, false);
    }
    self->RemoveChange(0x100000);
    self->RemoveChange(0x200000);
    if (actor->pCurrentProcess) {
      Actor_RemoveFarSkinObject(actor);
      RefHandle interaction;
      if (AIProcess_GetOccupiedFurniture(actor->pCurrentProcess, &interaction)->iBits != BSUntypedPointerHandle_21_5_hNull)
        Actor_StopInteractingQuick(actor, true, true, true);
      Actor_DeleteCurrentProcess(actor);
    }
    Actor_DestroyMovementController(actor);
    Actor_ForceMovementControllerToNotHigh(actor);
  }
  PlayerCharacter_CheckForQuestTargetUpdate(pPlayer_2, self);
  RefList *child = TESObjectREFR_GetEnableStateChildList(self);
  while (child) {
    RefList *next = child->m_pkNext;
    if (!next && !child->m_item.iBits)
      break;
    NiPointer<TESObjectREFR> spchild;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(child->m_item, spchild);
    if (TESObjectREFR *ref = spchild.m_pObject) {
      if (TESObjectREFR_GetEnableStateInverse(ref)) {
        if (ExtraDataList_ShouldPopInWhenEnabledByParent(ref->spExtraList.pPtr))
          ref->iFormFlags |= 0x8000000;
        TESObjectREFR_Enable(ref, true);
      } else
        methods(ref)->disable(ref);
      child = next;

    } else
      removeHead(child);
  }
  RefList *dropped = ExtraDataList_GetDroppedItemList(self->spExtraList.pPtr);
  while (dropped && !BSSimpleList_IsEmpty(dropped)) {
    NiPointer<TESObjectREFR> spdropref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(dropped->m_item, spdropref);
    // Q14: Bind the resolved pointer by reference through the dropper reset.
    TESObjectREFR *const &ref = spdropref.m_pObject;
    if (ref) {
      RefHandle dropper;
      dropper.iBits = 0;
      ExtraDataList_SetItemDropper(ref->spExtraList.pPtr, dropper);
      ref->SetDelete(true);
      ref->SetAltered(true);
      methods(ref)->set3D(ref, 0, true);
    }
    removeHead(dropped);
  }
}
