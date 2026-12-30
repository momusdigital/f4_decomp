#include <math.h>
#include "NiPoint3.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSTArray.h"
#include "shared/ProcessLists.h"
#include "types/DoorTeleportData.h"
#include "types/ExtraDataList.h"

class TESWorldSpace;
class TESNPC : public TESForm {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}


// The first argument points to the allocator base of the small array.
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SmallArrayFunctor {
  const void *const *vtable;
  void *allocator;
};

struct SmallAllocator16 {
  SmallAllocator16() {
    capacity = 0;
    local = 1;
  }
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[16];
  };
  void *GetData() { return local ? buffer : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
  SmallUIntArray() { BSTArrayBase_ctor(this); }
  ~SmallUIntArray() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const unsigned &item) {
    SmallArrayFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
    functor.allocator = this;
    unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 4);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffffu) {
      unsigned *slot = static_cast<unsigned *>(GetData()) + index;
      if (slot)
        *slot = item;
    }
  }
};

struct RemoveItemData {
  RemoveItemData(TESBoundObject *object, int count, unsigned reason, Actor *recipient)
      : object(object), count(count), reason(reason), recipient(recipient), dropPosition(0), dropRotation(0) {}
  SmallUIntArray stackData;
  TESBoundObject *object;
  int count;
  unsigned reason;
  Actor *recipient;
  void *dropPosition;
  void *dropRotation;
};

#define VF1(n) virtual void vf##n();
#define VF8(a) VF1(a##0) VF1(a##1) VF1(a##2) VF1(a##3) VF1(a##4) VF1(a##5) VF1(a##6) VF1(a##7)

class TESPackage {
public:
  VF8(a0) VF8(a1) VF8(a2) VF8(a3) VF8(a4) VF8(a5) VF8(a6) VF8(a7)
  VF8(b0) VF1(g0) VF1(g1) VF1(g2) VF1(g3)
  virtual bool IsAtTarget(Actor *apActor, bool abArg);
};

#undef VF8
#undef VF1

extern bool Actor_IsPathingComplete(Actor const *self);
extern bool Actor_DidPathingFail(Actor const *self);
extern const NiPoint3 &TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR *self);

// GetActorRefInHigh passes a result address and returns the same pointer.
extern ActorHandle *ProcessLists_GetActorRefInHigh_TESNPC(ProcessLists *, ActorHandle *, TESNPC *, bool);
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut);
extern void TESObjectREFR_Events_SendSellEvent(const NiPointer<TESObjectREFR> &apSellerActor, unsigned auiBuyerContainerID,
                          unsigned short ausUniqueID);
extern int TESValueForm_GetFormValue(const TESForm *apForm, const TBO_InstanceData *apData);
extern const float real_43000000;

struct ObjectstoAcquire {
  ObjectHandle handle;
  TESBoundObject *item;
  int count;
  ExtraDataList *extra;
};
extern void *ObjectstoAcquire_scalar_deleting_dtor(ObjectstoAcquire *self, unsigned deleteFlags);

// RemoveItem writes a returned handle through the second argument.
struct ReferenceVTable {
  void *beforeRemoveItem[109];
  void (*RemoveItem)(TESObjectREFR *, ObjectHandle *, RemoveItemData &);
};
extern bool AIProcess_SetTargetForPackage(AIProcess *, Actor *);
// SetTarget takes the address of the by-value handle copy.
extern void AIProcess_SetTarget(AIProcess *, Actor *, ObjectHandle *);
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);
extern bool AIProcess_SetupPathFinding(AIProcess *, Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *);
extern TESForm *TESObjectREFR_GetOwner(const TESObjectREFR *);
extern bool TESObjectREFR_ActivateRef(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
extern void TESObjectREFR_PayGoldToContainer(TESObjectREFR *, TESObjectREFR *, int);
extern void AIProcess_ClearTarget(AIProcess *);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *, Actor *, int);
// The returned handle uses a caller-owned result slot.
extern ObjectHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ObjectHandle *);

static inline bool HasFlag(const TESForm *form, unsigned bit) {
  return (form->iFormFlags >> bit) & 1;
}

static inline Actor *AsActor(TESObjectREFR *ref) {
  if (!ref)
    return 0;
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}

// AIProcess passes its fields through the first parameter. Its shared layout has no methods.
// src: PC_PDB_2019 0x140e82bc0
void ProcessBuyObject_MiddleHigh(AIProcess *self, Actor *apActor) {
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
  if (!sptarget) {
    AIProcess_SetTargetForPackage(self, apActor);
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
  }
  if (!sptarget || HasFlag(sptarget, 5) || HasFlag(sptarget, 11)) {
    AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
    return;
  }

  if (self->pAcquireObject) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pAcquireObject->handle, spref);
    if (spref && self->pAcquireObject->item == spref->data.pObjectReference) {
      ObjectHandle copy = self->pAcquireObject->handle;
      AIProcess_SetTarget(self, apActor, &copy);
    } else {
      DoorTeleportData *teleport = TESObjectREFR_GetTeleport(sptarget);
      bool atTarget = false;
      if (teleport) {
        const NiPoint3 &door = TESObjectREFR_GetLinkedDoorTeleportPosition(sptarget);
        float dy = door.y;
        float dx = door.x;
        float dz = door.z;
        dx -= apActor->data.Location.x;
        dy -= apActor->data.Location.y;
        dz -= apActor->data.Location.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) <= real_43000000)
          atTarget = true;
      } else if (self->CurrentPackage.pPackage->IsAtTarget(apActor, false))
        atTarget = true;
      if (!atTarget && !Actor_DidPathingFail(apActor)) {
        if (Actor_IsPathingComplete(apActor)) {
          if (!teleport) {
            TESObjectCELL *cell = sptarget->pParentCell;
            AIProcess_SetupPathFinding(self, apActor, sptarget->data.Location, cell, TESObjectREFR_GetWorldSpace(sptarget));
          } else {
            TESObjectCELL *cell = sptarget->pParentCell;
            AIProcess_SetupPathFinding(self, apActor, TESObjectREFR_GetLinkedDoorTeleportPosition(sptarget), cell, TESObjectREFR_GetWorldSpace(sptarget));
          }
        }
        return;
      }
      Actor_IsPathingComplete(apActor);
      if (!Actor_DidPathingFail(apActor)) {
        Actor *payee = 0;
        if (AsActor(spref)) {
          payee = AsActor(sptarget);
          if (payee) {
            ObjectHandle dropped;
            RemoveItemData data(self->pAcquireObject->item, 1, 2, apActor);
            data.stackData.Push(0);
            (*reinterpret_cast<ReferenceVTable **>(payee))->RemoveItem(payee, &dropped, data);
          }
        } else {
          TESNPC *npc = dynamic_cast<TESNPC *>(TESObjectREFR_GetOwner(spref));
          if (npc) {
            ActorHandle h;
            ActorHandle *ownerHandle = ProcessLists_GetActorRefInHigh_TESNPC(BSTSingletonSDMBase_pinstanceS_ProcessLists, &h, npc, false);
            NiPointer<Actor> spOwner;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(*ownerHandle, spOwner);
            payee = spOwner;
          }
          TESObjectREFR_ActivateRef(spref, apActor, self->pAcquireObject->item, 1, false, false, false);
          if (payee && self->pAcquireObject->extra) {
            unsigned uicontainerID = 0;
            unsigned short usuniqueID = 0;
            self->pAcquireObject->extra->GetUniqueID(usuniqueID, uicontainerID);
            if (usuniqueID) {
              ObjectHandle handle;
              ObjectHandle *seller = TESObjectREFR_GetHandle(payee, &handle);
              NiPointer<TESObjectREFR> sellerPtr;
              BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*seller, sellerPtr);
              TESObjectREFR_Events_SendSellEvent(sellerPtr, uicontainerID, usuniqueID);
            }
          }
        }
        if (payee) {
          const TBO_InstanceData *instance =
              self->pAcquireObject->extra ? self->pAcquireObject->extra->GetInstanceData() : 0;
          int value = TESValueForm_GetFormValue(reinterpret_cast<const TESForm *>(self->pAcquireObject->item), instance);
          TESObjectREFR_PayGoldToContainer(apActor, payee, self->pAcquireObject->count * value);
        }
      }
      if (self->pAcquireObject)
        ObjectstoAcquire_scalar_deleting_dtor(self->pAcquireObject, 1);
      AIProcess_ClearTarget(self);
      self->pAcquireObject = 0;
    }
  }
}
