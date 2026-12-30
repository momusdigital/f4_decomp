#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSTArray_inst.h"
#include <float.h>
#include <intrin.h>
#include "types/BGSEquipSlot.h"
#include "types/BGSListForm.h"

class ActorEquipManager;
class PackageLocation;
class ProcessLists;
class TESBoundObject;
class TESDataHandler;
class TESNPC;
class TESObjectCELL;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *object) {
    if (m_pObject != object) {
      T *old = m_pObject;
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

enum SIT_SLEEP_STATE { SIT_SLEEP_NONE = 0, SIT_SLEEP_SITTING = 3, SIT_SLEEP_WAITING_FOR_GETUP = 7, SIT_SLEEP_COUNT = 9 };
enum PACK_TARG_TYPE { PACK_TARG_OBJECT = 1 };
enum PACKAGE_OBJECT_TYPE { PACKAGE_OBJECT_FOOD = 15 };
enum ACQUIRE_TYPE { ACQUIRE_BUY = 3 };
enum PACKAGE_PROCEDURE_TYPE { PACKAGE_PROCEDURE_EAT = 35 };

struct ActorStateMethods {
  void *movementAndWeaponState[36];
  SIT_SLEEP_STATE (*DoGetSitSleepState)(const void *);
};
struct ActorStateView {
  unsigned char referenceAndMagicTarget[0x128];
  ActorStateMethods *pStateMethods;
};
struct ActorMethods {
  void *beforeInitiateGetUpPackage[249];
  void (*InitiateGetUpPackage)(Actor *);
};
static inline SIT_SLEEP_STATE GetSitSleepState(const Actor *apActor) {
  const ActorStateView *view = reinterpret_cast<const ActorStateView *>(apActor);
  return view->pStateMethods->DoGetSitSleepState(&view->pStateMethods);
}

class PackageTarget {
public:
  PACK_TARG_TYPE GetTargType() const;
};
// Both food lookups read the form type through the full pointer returned here.
extern TESForm *PackageTarget_GetTargObject(const PackageTarget *self);

class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);
  PackageLocation *GetPackageSearchLocation();
  unsigned int GetSearchLocationRadius(Actor *apActor);
  TESObjectCELL *GetSearchLocationCell(Actor *apActor);
  const NiPoint3 GetSearchLocationCoord(Actor *apActor);
  TESObjectREFR *GetLocationReference(Actor *apActor);

  unsigned char PackData[0x20];
  PackageTarget *pPackTarg;
  unsigned char pad_0048[0xc0 - 0x48];
  PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE;
};

class TESObjectCELL {
public:
  unsigned char pad_0000[0x40];
  unsigned short sCellFlags;
};


class BGSDefaultObjectManager : public TESForm {
public:
  TESForm *pDefaultObjectA[16];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax);
}

class ExtraDataList;
struct ObjectstoAcquire {
  ObjectRefHandle hRef;
  TESBoundObject *pObject;
  int iamount;
  int iWantValue;
  ExtraDataList* spExtra;
  ACQUIRE_TYPE eType;
  bool bSteal;
  bool bKill;
};

extern void BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> *self, bool abFreeMemory);

struct EvaluateForAcquire_Results {
  EvaluateForAcquire_Results() : pActor(0), pReserved(0), eObjectType(0), pObject(0), pKeyword(0) {}
  ~EvaluateForAcquire_Results() { BSTArray_ObjectstoAcquire_BSScrapArrayAllocator_Clear(&objects, true); }
  Actor *pActor;
  AIProcess* pReserved;
  int eObjectType;
  TESForm *pObject;
  TESForm *pKeyword;
  BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> objects;
};

namespace AIProcessPriv {
bool EvaluateReferenceforAcquire(TESObjectREFR *apRef, __int64 aiData);
}

class TESDataHandler {
public:
  void EnumReferencesCloseToPoint(TESObjectCELL *apPoint1Cell, const NiPoint3 &aPoint1, float afRadius1,
                                  const NiPoint3 &aPoint2, float afRadius2,
                                  bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool);
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long uiRefCount;
};
template <class T, template <class> class RefManager> class BSTSmartPointer {
public:
  ~BSTSmartPointer() {
    T *object = pPtr;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
      delete object;
  }
  T *pPtr;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class ActorEquipManager {
public:
  bool EquipObject(Actor *apActor, const BGSObjectInstance &arObject, unsigned int auiStackID,
                   unsigned int auiNumber, const BGSEquipSlot *apSlot, bool abQueueEquip, bool abForceEquip,
                   bool abPlaySounds, bool abApplyNow, bool abLocked);
};
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

struct MiddleHighProcessData {
  unsigned char pad_0000[0xa8];
  BSSimpleList<TESObjectREFR *> RefListChairBed;
  unsigned char pad_00b8[0x3a4 - 0xb8];
  ObjectRefHandle hCurrentFurniture;
};
struct HighProcessData {
  unsigned char pad_0000[0x3a4];
  float fEvaluateAcquireTimer;
  unsigned char pad_03a8[0x3e4 - 0x3a8];
  float fIdleTimer;
};

struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern SettingT<GameSettingCollection> fAIAcquireObjectDistance;

extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern bool AIProcess_GetCurrentActionComplete(const AIProcess *self);
extern TESBoundObject *Actor_GetBestFoodItem(const Actor *self);
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *apPtr);
extern void AIProcess_ProcessAcquire_High(AIProcess *self, Actor *apActor);
extern void AIProcess_EvaluateOrderAcquireList_High(AIProcess *self, EvaluateForAcquire_Results &arResults);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, Actor *apActor, int ainumb);
extern void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire *> *self, ObjectstoAcquire *const &item, void *apDeallocateFn,
                          void *apArg);
// SetTarget takes the address of a separate handle copy at each call.
extern void AIProcess_SetTarget(AIProcess *self, Actor *apActor, const ObjectRefHandle &ahRef);
extern TESForm *TESObjectREFR_GetOwner(const TESObjectREFR *self);
extern void AIProcess_SetProcedureIndexRunning(AIProcess *self, int ainumb);
extern void AIProcess_FindBedChairs(AIProcess *self, Actor *apActor, bool abSit, TESObjectREFR *apRefLoc);
extern bool TESObjectREFR_HasFreeMarker(TESObjectREFR *self, bool abIgnoreReservations);
extern void BSSimpleList_TESObjectREFR_Remove(BSSimpleList<TESObjectREFR *> *self, TESObjectREFR *const &item, void *apDeallocateFn,
                          void *apArg);
extern bool AIProcess_ProcessActivate_High(AIProcess *self, Actor *apActor, bool abInterateindex);
extern void AIProcess_SetCurrentActionComplete(AIProcess *self, bool abValue);
extern void BSSimpleList_TESObjectREFR_RemoveAll(BSSimpleList<TESObjectREFR *> *self, void *apDeallocateFn, void *apArg);
extern bool Actor_DidPathingFail(const Actor *self);
extern void AIProcess_ClearFurniture(AIProcess *self, Actor &arActor, SIT_SLEEP_STATE aNewState);
extern void AIProcess_SetSitSleepState(AIProcess *self, Actor *apActor, SIT_SLEEP_STATE aeState);
extern void Actor_Eat(Actor *self, TESBoundObject *apFood, unsigned int auiStackID);

static inline bool IsDeleted(const TESForm *apForm) { return (apForm->iFormFlags >> 5) & 1; }
static inline bool IsDisabled(const TESForm *apForm) { return (apForm->iFormFlags >> 11) & 1; }

template <class T> static inline bool IsEmpty(const BSSimpleList<T> &arList) {
  return !arList.m_pkNext && !arList.m_item;
}
template <class T> static inline int ItemsInList(const BSSimpleList<T> *apList) {
  int count = 0;
  for (const BSSimpleList<T> *node = apList; node; node = node->m_pkNext)
    if (node->m_item)
      ++count;
  return count;
}
template <class T> static inline T GetNthItem(BSSimpleList<T> *apList, int aiIndex) {
  BSSimpleList<T> *node = apList;
  for (int i = 0; i < aiIndex; ++i)
    node = node->m_pkNext;
  return node->m_item;
}
static __forceinline void RemoveAllNodes(BSSimpleList<TESObjectREFR *> *apList) {
  while (apList->m_pkNext) {
    BSSimpleList<TESObjectREFR *> *next = apList->m_pkNext->m_pkNext;
    apList->m_pkNext->m_pkNext = 0;
    BSSimpleList<TESObjectREFR *> *node = apList->m_pkNext;
    if (node) {
      BSSimpleList_TESObjectREFR_RemoveAll(node, 0, 0);
      MemoryManager::Instance().Deallocate(node, false);
    }
    apList->m_pkNext = next;
  }
  apList->m_item = 0;
}

static inline ObjectRefHandle GetHandle(TESObjectREFR *apRef) {
  if (apRef && !(apRef->m_uiRefCount & 0x3ff))
    return BSUntypedPointerHandle_21_5_hNull;
  return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}
static inline ObjectRefHandle ToObjectRefHandle(const ActorHandle &arHandle) {
  ObjectRefHandle handle;
  handle.iBits = arHandle.iBits;
  return handle;
}
static inline bool IsHandleInUse(const ObjectRefHandle &arHandle) {
  unsigned int index = arHandle.iBits & 0x1fffff;
  const HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
  if (!((entry.iHandleEntryBits >> 26) & 1))
    return false;
  if ((entry.iHandleEntryBits ^ arHandle.iBits) & 0x3e00000)
    return false;
  return (entry.spPointer->m_uiRefCount >> 11) == index;
}

static inline void SetIdleTimer(AIProcess *apProcess, float afTime) {
  if (apProcess->pHigh)
    apProcess->pHigh->fIdleTimer = afTime;
}

static __forceinline TESBoundObject *GetFoodFromPackage(TESPackage *apPackage) {
  PackageTarget *target = apPackage->pPackTarg;
  TESForm *form;
  if (!target || target->GetTargType() != PACK_TARG_OBJECT || !(form = PackageTarget_GetTargObject(target))) {
    form = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pDefaultObjectA[15];
    if (!form)
      return 0;
  }
  if (form->cFormType == 0x5e) {
    BGSListForm *list = reinterpret_cast<BGSListForm *>(form);
    form = list->GetItemAtFormListIndex(BSRandom::UnsignedInt(list->QSizeOfArray()));
  }
  unsigned int type = form->cFormType;
  if (type == 0x21 || type == 0x30)
    return reinterpret_cast<TESBoundObject *>(form);
  return 0;
}

// AIProcess declares only fields here. The first argument is its receiver.
// src: PC_PDB_2019 0x140e590c0
void ProcessEat_High(AIProcess *self, Actor *apActor, TESObjectREFR *apLocRef) {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_2(self);
  SIT_SLEEP_STATE state = GetSitSleepState(apActor);
  if (state == SIT_SLEEP_WAITING_FOR_GETUP) {
    (*reinterpret_cast<ActorMethods **>(apActor))->InitiateGetUpPackage(apActor);
    return;
  }
  if (AIProcess_GetCurrentActionComplete(self)) {
    if (!self->pItemBeingUsed) {
      TESBoundObject *object = GetFoodFromPackage(package);
      if (object)
        self->pItemBeingUsed = object;
    }
    return;
  }
  TESBoundObject *food = Actor_GetBestFoodItem(apActor);
  if (food)
    self->pItemBeingUsed = food;
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
  if (!food && !self->pItemBeingUsed) {
    if (sptarget && !IsDeleted(sptarget) && !IsDisabled(sptarget)) {
      AIProcess_ProcessAcquire_High(self, apActor);
    } else if (IsEmpty(self->ObjectList)) {
      if (package->GetPackageSearchLocation()) {
        unsigned int radius = package->GetSearchLocationRadius(apActor);
        TESObjectCELL *cell = package->GetSearchLocationCell(apActor);
        NiPoint3 pointB = package->GetSearchLocationCoord(apActor);
        float searchRadius;
        if (radius)
          searchRadius = static_cast<float>(radius);
        else if (cell->sCellFlags & 1)
          searchRadius = FLT_MAX;
        else
          searchRadius = fAIAcquireObjectDistance.uValue.f;
        EvaluateForAcquire_Results results;
        results.pActor = apActor;
        results.eObjectType = PACKAGE_OBJECT_FOOD;
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(cell, pointB, searchRadius, pointB, searchRadius,
                                                  AIProcessPriv::EvaluateReferenceforAcquire,
                                                  reinterpret_cast<__int64>(&results));
        AIProcess_EvaluateOrderAcquireList_High(self, results);
      }
      if (IsEmpty(self->ObjectList)) {
        TESBoundObject *object = GetFoodFromPackage(package);
        if (object) {
          self->pItemBeingUsed = object;
        } else {
          self->pHigh->fEvaluateAcquireTimer = 20.0f;
          AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
        }
      }
    } else {
      self->pAcquireObject = self->ObjectList.m_item;
      self->pAcquireObject->iamount = 1;
      BSSimpleList_ObjectstoAcquire_Remove(&self->ObjectList, self->pAcquireObject, 0, 0);
      NiPointer<TESObjectREFR> spref;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pAcquireObject->hRef, spref);
      if (spref && self->pAcquireObject->eType == ACQUIRE_BUY) {
        Actor *actor = spref->cFormType == 0x41 ? static_cast<Actor *>(spref.m_pObject) : 0;
        if (actor) {
          AIProcess_SetTarget(self, apActor, ObjectRefHandle(self->pAcquireObject->hRef));
        } else {
          TESForm *owner = TESObjectREFR_GetOwner(spref);
          if (owner && owner->cFormType == 0x2d) {
            ObjectRefHandle ownerHandle =
                ToObjectRefHandle(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(reinterpret_cast<TESNPC *>(owner), false));
            if (IsHandleInUse(ownerHandle))
              AIProcess_SetTarget(self, apActor, ObjectRefHandle(ownerHandle));
          }
        }
        return;
      }
      AIProcess_SetTarget(self, apActor, ObjectRefHandle(self->pAcquireObject->hRef));
    }
  } else {
    NiPointer<TESObjectREFR> spcurrentFurniture;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
    if (!package->IsActorAtLocation(apActor, false, -1.0f, false) && !spcurrentFurniture) {
      AIProcess_SetProcedureIndexRunning(self, 0);
    } else {
      TESObjectREFR *locRef = apLocRef;
      if (!locRef)
        locRef = package->GetLocationReference(apActor);
      if (state == SIT_SLEEP_NONE) {
        if (!spcurrentFurniture && IsEmpty(self->pMiddleHigh->RefListChairBed))
          AIProcess_FindBedChairs(self, apActor, true, locRef);
      }
      if (state != SIT_SLEEP_SITTING) {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
        if (!spcurrentFurniture) {
          BSSimpleList<TESObjectREFR *> *list = &self->pMiddleHigh->RefListChairBed;
          if (ItemsInList(list)) {
            self->pMiddleHigh->hCurrentFurniture = GetHandle(list->m_item);
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
            while (spcurrentFurniture && !TESObjectREFR_HasFreeMarker(spcurrentFurniture, false)) {
              BSSimpleList_TESObjectREFR_Remove(&self->pMiddleHigh->RefListChairBed, spcurrentFurniture, 0, 0);
              self->pMiddleHigh->hCurrentFurniture = GetHandle(self->pMiddleHigh->RefListChairBed.m_item);
              BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
            }
            if (spcurrentFurniture && !TESObjectREFR_GetOwner(spcurrentFurniture)) {
              int count = ItemsInList(&self->pMiddleHigh->RefListChairBed);
              int index = BSRandom::UnsignedInt(0xffffffff) % count;
              if (index >= count)
                index = count;
              self->pMiddleHigh->hCurrentFurniture =
                  GetHandle(GetNthItem(&self->pMiddleHigh->RefListChairBed, index));
              BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hCurrentFurniture, spcurrentFurniture);
            }
          }
        }
        AIProcess_SetTarget(self, apActor, ObjectRefHandle(self->pMiddleHigh->hCurrentFurniture));
        if (spcurrentFurniture) {
          if (package->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_EAT)
            AIProcess_ProcessActivate_High(self, apActor, false);
        } else if (IsEmpty(self->pMiddleHigh->RefListChairBed)) {
          if (food) {
            self->pItemBeingUsed = food;
            BGSObjectInstance instance(reinterpret_cast<TESForm *>(food), 0);
            BSTSingletonSDMBase_pinstanceS_ActorEquipManager->EquipObject(apActor, instance, 0, 1, 0, false, false, true, false, false);
          }
          AIProcess_SetCurrentActionComplete(self, true);
          RemoveAllNodes(&self->pMiddleHigh->RefListChairBed);
          SetIdleTimer(self, 0.0f);
        }
        if (Actor_DidPathingFail(apActor)) {
          AIProcess_ClearFurniture(self, *apActor, SIT_SLEEP_COUNT);
          AIProcess_SetSitSleepState(self, apActor, SIT_SLEEP_NONE);
          SetIdleTimer(self, 0.0f);
        }
      } else {
        if (food)
          self->pItemBeingUsed = food;
        Actor_Eat(apActor, self->pItemBeingUsed, 0);
        AIProcess_SetCurrentActionComplete(self, true);
        RemoveAllNodes(&self->pMiddleHigh->RefListChairBed);
        SetIdleTimer(self, 0.0f);
      }
    }
  }
}
