#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSFaceGenAnimationData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSTArray.h"
#include "types/PackageLocation.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSEquipSlot.h"
#include "enums/SIT_SLEEP_STATE.h"

class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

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

class ActorEquipManager;
class PlayerCharacter;
extern const __m128 DirectX_g_XMInfinity;
extern const float real_bf800000;

extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
// CreateHandle writes to the caller's four-byte result slot.
extern ObjectHandle *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectHandle *, TESObjectREFR *);
static inline ObjectHandle GetHandle(TESObjectREFR *ref) {
  ObjectHandle handle;
  if (!(ref->m_uiRefCount & 0x3ff))
    handle = BSUntypedPointerHandle_21_5_hNull;
  else
    BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, ref);
  return handle;
}

struct RefMethods {
  void *beforeAngle[105];
  // The virtual call takes a result slot and returns its address.
  NiPoint3 *(*GetLookingAngle)(TESObjectREFR *, NiPoint3 *);
  void *beforePosition[96];
  void (*SetPosition)(TESObjectREFR *, const NiPoint3 &, bool);
  void *beforeStop[46];
  void (*StopMoving)(Actor *);
};
static inline RefMethods *GetMethods(TESObjectREFR *ref) {
  return *reinterpret_cast<RefMethods **>(ref);
}
static inline float Heading(TESObjectREFR *ref) {
  NiPoint3 angle;
  return GetMethods(ref)->GetLookingAngle(ref, &angle)->z;
}
// The state interface follows the reference and magic bases.
struct ActorStateDispatch {
  TESObjectREFR reference;
  MagicTarget magicTarget;
  ActorState state;
};
static inline ActorState *StateOf(Actor &actor) {
  return &reinterpret_cast<ActorStateDispatch &>(actor).state;
}
// Slot 36 returns the state used by the two sitting tests.
static inline int SitSleepState(ActorState *state) {
  struct StateMethods {
    void *preceding[36];
    int (*GetSitSleepState)(ActorState *);
  };
  return (*reinterpret_cast<StateMethods **>(state))->GetSitSleepState(state);
}
class TESBoundObject : public TESForm {};
class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);
  unsigned flags;
  unsigned char packType;
  char packData[0x38 - 0x25];
  PackageLocation *pPackLoc;
  char packData2[0xc0 - 0x40];
  int procedureType;
  bool AtLocation(Actor *apActor, float afRadius) { return IsActorAtLocation(apActor, false, afRadius, false); }
  bool QFlag2() const { return ((flags >> 2) & 1) != 0; }
  NiPoint3 const GetLocationCoord(Actor *apActor);
};

struct MiddleHighProcessData {
  char pad000[0x68];
  TESPackage* pPathing;
  char pad070[0xdc - 0x70];
  NiPoint3 furnitureEntryPoint;
  NiPoint3 lastTargetLocation;
  char pad0f4[0x3a4 - 0xf4];
  ObjectHandle hOccupiedFurniture;
  char pad3a8[0x418 - 0x3a8];
  float furnitureHeading;
  char pad41c[0x478 - 0x41c];
  unsigned furnitureMarker;
  char pad47c[0x49c - 0x47c];
  bool unequippedForFurniture;
};

class EquippedRefObject : public NiRefObject {};
struct BGSObjectInstance {
  TESBoundObject *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = instanceData;
    if (instance && !instance->DecRef())
      delete instance;
  }
};
class EquippedItem {
public:
  BGSObjectInstance item;
  BGSEquipSlot* equipSlot;
  void *equipIndex;
  NiPointer<EquippedRefObject> data;
};
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);

template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  BSScrapArray() { BSTArrayBase_ctor(&elements); }
  __forceinline ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), elements.size);
      Deallocate();
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
  }
  static __forceinline void DestructItems(T *items, unsigned count) {
    for (unsigned i = 0; i < count; ++i)
      items[i].~T();
  }
  BSTArrayBase elements;
};
struct EquippedItemCollector {
  explicit EquippedItemCollector(BSScrapArray<EquippedItem> &items) : items(&items) {}
  BSScrapArray<EquippedItem> *items;
};

extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern bool Actor_IsPathingComplete(Actor const *self);
extern bool Actor_DidPathingFail(Actor const *self);
extern bool ActorState_DoSetMoveMode(ActorState *self, unsigned short anMoveMode);
extern TESWorldSpace *TESPackage_GetLocationWorld(TESPackage *self, Actor *apActor);
extern TESObjectCELL *TESPackage_GetLocationCell(TESPackage *self, Actor *apActor);
extern float TESObjectREFR_GetDistanceSqFromPoint(TESObjectREFR const *self, NiPoint3 const &aPt);
extern float TESPackage_GetPackageRadiusActorToLocation(TESPackage *self, Actor *apMobileObject, bool abSecondLoc);

extern TESObjectREFR *PackageLocation_GetLocReference(PackageLocation const *self);
// The procedure type and sit states travel as 32-bit enum values.
extern int Procedure_GetProcedureCount(int aetype);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void ActorEquipManager_UnequipItems(ActorEquipManager *self, Actor *apActor,
                          const BSScrapArray<EquippedItem> &arEquippedItemArray, bool abQueueEquip);
extern bool PlayerCharacter_IsSleepingorResting(PlayerCharacter *self);
extern void Actor_SetHeading_float(Actor *self, float afAngle);
extern bool TESObjectREFR_SetMarkerUsed(TESObjectREFR *self, unsigned int aiMarkerIndex, Actor &arActor, bool abVal,
                          bool abIgnoreReservations);
extern void BSFaceGenAnimationData_SetDead(BSFaceGenAnimationData *self, bool abDead, bool abInstant);
extern int PackageLocation_GetLocType(PackageLocation const *self);
extern void AIProcess_ForEachEquippedItem_lambda_18ba0da5(AIProcess *self, unsigned char aSlot, const EquippedItemCollector &arFunctor);
extern ActorEquipManager *BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern PlayerCharacter *pPlayer_2;
extern float fAIMoveDistanceToRecalcFollowPath_uValue_str;

extern bool TESObjectREFR_IsFurniture(const TESObjectREFR *);
extern bool TESObjectREFR_GetMarkerUsed(TESObjectREFR *, unsigned, bool);
// Both handle arguments use the same caller-owned result slot.
extern ObjectHandle *TESObjectREFR_GetHandle(TESObjectREFR *, ObjectHandle *);
extern void AIProcess_SetFurniture(AIProcess *, Actor &, ObjectHandle *);
extern bool AIProcess_SetupPathFinding(AIProcess *self, Actor *apActor, NiPoint3 const &aDestPoint, TESObjectCELL *apDestIntCell,
                          TESWorldSpace *apDestWorld);
// The state argument is the 32-bit sit or sleep enum.
extern void AIProcess_ClearFurniture(AIProcess *self, Actor &arActor, int aNewState);
extern bool AIProcess_CalculateFurnitureEntryPointandAnimation(AIProcess *self, Actor &arActor, bool abPreferStandingEnters);
extern void AIProcess_SetProcedureIndexRunning(AIProcess *self, int ainumb);
// This call passes a 32-bit sit or sleep state.
extern void AIProcess_SetSitSleepState(AIProcess *self, Actor *apActor, int aeState);
extern void AIProcess_ProcessRemoveWorn(AIProcess *self, Actor *apActor, bool abInterateIndex);
extern BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *self, Actor &arActor);
extern void AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(AIProcess *self, Actor &arActor);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, Actor *apActor, int ainumb);

static inline ActorPackage *GetCurrentPackage(AIProcess *self) {
  return self->CurrentPackage.pPackage ? &self->CurrentPackage : 0;
}
static inline bool HasFlag21(ActorPackage *current) {
  return ((current->iModifiedPackageFlag >> 21) & 1) != 0;
}

// The shared process layout has no methods. The process arrives in the first argument.
// src: PC_PDB_2019 0x140e7f820
void ProcessTravel_MiddleHigh(AIProcess *self, Actor *apActor, bool abNewpackage, bool abInterateindex,
                              int aemovemode) {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_2(self);
  const float fradius = real_bf800000;
  if ((abNewpackage && !package->AtLocation(apActor, fradius)) ||
      (Actor_IsPathingComplete(apActor) && !package->AtLocation(apActor, fradius) && !Actor_DidPathingFail(apActor))) {
    ActorState_DoSetMoveMode(StateOf(*apActor), (unsigned short)aemovemode);
    if (!AIProcess_SetupPathFinding(self, apActor, package->GetLocationCoord(apActor), TESPackage_GetLocationCell(package, apActor),
                       TESPackage_GetLocationWorld(package, apActor)))
      return;
  }
  float distanceSq = TESObjectREFR_GetDistanceSqFromPoint(apActor, package->GetLocationCoord(apActor));
  float radius = TESPackage_GetPackageRadiusActorToLocation(package, apActor, false);
  TESObjectREFR *pref = 0;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hGenericLocation, spref);
  if (package->pPackLoc)
    pref = PackageLocation_GetLocReference(package->pPackLoc);
  if (spref && (!self->pMiddleHigh || !self->pMiddleHigh->pPathing))
    pref = spref;
  if (package->packType == 5)
    radius = 20.0f;
  NiPointer<TESObjectREFR> spcurrentFurniture;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hOccupiedFurniture, spcurrentFurniture);
  int state = SitSleepState(StateOf(*apActor));
  if (pref && TESObjectREFR_IsFurniture(pref) && package->packType != 5) {
    if (!spcurrentFurniture)
      self->pMiddleHigh->hOccupiedFurniture = GetHandle(pref);
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hOccupiedFurniture, spcurrentFurniture);
    if (state != 0)
      goto arrived; // An occupied marker joins the arrival path.
    if (TESObjectREFR_GetMarkerUsed(spcurrentFurniture, self->pMiddleHigh->furnitureMarker, true) && !Actor_IsPathingComplete(apActor)) {
      AIProcess_ClearFurniture(self, *apActor, SIT_SLEEP_COUNT);
      goto advance; // Clearing the marker skips the usual index test.
    }
  }
  if (!package->AtLocation(apActor, fradius) && !Actor_DidPathingFail(apActor)) {
    if (state != 3 && state != 7) {
      if (pref && TESObjectREFR_IsFurniture(pref)) {
        NiPointer<TESObjectREFR> spcurrentfurn;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hOccupiedFurniture, spcurrentfurn);
        if (!spcurrentFurniture) {
          self->pMiddleHigh->hOccupiedFurniture = GetHandle(pref);
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->pMiddleHigh->hOccupiedFurniture, spcurrentfurn);
        }
        if (spcurrentfurn && AIProcess_CalculateFurnitureEntryPointandAnimation(self, *apActor, false)) {
          if (NiPoint3::ZERO == self->pMiddleHigh->furnitureEntryPoint ||
              AIProcess_SetupPathFinding(self, apActor, self->pMiddleHigh->furnitureEntryPoint, TESPackage_GetLocationCell(package, apActor),
                            TESPackage_GetLocationWorld(package, apActor)))
            return;
        } else {
          AIProcess_ClearFurniture(self, *apActor, SIT_SLEEP_COUNT);
          AIProcess_SetProcedureIndexRunning(self, Procedure_GetProcedureCount(package->procedureType) - 1);
          return;
        }
      } else if (package->pPackLoc && PackageLocation_GetLocReference(package->pPackLoc)) {
        Actor *target = dynamic_cast<Actor *>(PackageLocation_GetLocReference(package->pPackLoc));
        if (target) {
          const NiPoint3 &last = self->pMiddleHigh->lastTargetLocation;
          const NiPoint3 &current = target->data.Location;
          __declspec(align(16)) NiPoint3A offset;
          offset.x = last.x - current.x;
          offset.y = last.y - current.y;
          offset.z = last.z - current.z;
          __m128 v = _mm_load_ps(&offset.x);
          __m128 squares = _mm_mul_ps(v, v);
          __m128 zy = _mm_shuffle_ps(squares, squares, 0x66);
          squares = _mm_add_ss(squares, zy);
          zy = _mm_shuffle_ps(zy, zy, 0x55);
          __m128 sum = _mm_add_ss(squares, zy);
          __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
          float lengthToTarget = _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DirectX_g_XMInfinity), length));
          if (lengthToTarget > fAIMoveDistanceToRecalcFollowPath_uValue_str || (distanceSq > radius * radius && Actor_IsPathingComplete(apActor))) {
            TESObjectCELL *cell = target->pParentCell;
            if (AIProcess_SetupPathFinding(self, apActor, target->data.Location, cell, TESObjectREFR_GetWorldSpace(target)))
              self->pMiddleHigh->lastTargetLocation = target->data.Location;
          }
        }
      }
    } else {
      GetMethods(apActor)->StopMoving(apActor);
    }
  } else {
  arrived: {
    ActorPackage *current = GetCurrentPackage(self);
    if (current && !self->pMiddleHigh->unequippedForFurniture && HasFlag21(current)) {
      self->pMiddleHigh->unequippedForFurniture = true;
      BSScrapArray<EquippedItem> itemArray;
      AIProcess_ForEachEquippedItem_lambda_18ba0da5(apActor->pCurrentProcess, 0x2b, EquippedItemCollector(itemArray));
      AIProcess_ForEachEquippedItem_lambda_18ba0da5(apActor->pCurrentProcess, 0x2c, EquippedItemCollector(itemArray));
      ActorEquipManager_UnequipItems(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, apActor, itemArray, false);
    }
  }
    if (pref && TESObjectREFR_IsFurniture(pref)) {
      if (state != 3 && state != 7) {
        if (PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
          ObjectHandle handle;
          AIProcess_SetFurniture(self, *apActor, TESObjectREFR_GetHandle(pref, &handle));
          AIProcess_CalculateFurnitureEntryPointandAnimation(self, *apActor, false);
          Actor_SetHeading_float(apActor, self->pMiddleHigh->furnitureHeading);
          TESObjectREFR_SetMarkerUsed(pref, self->pMiddleHigh->furnitureMarker, *apActor, true, true);
          GetMethods(apActor)->SetPosition(apActor, self->pMiddleHigh->furnitureEntryPoint, true);
          if (package->packType == 4) {
            AIProcess_SetSitSleepState(self, apActor, SIT_SLEEP_WANT_TO_SLEEP);
            AIProcess_SetProcedureIndexRunning(apActor->pCurrentProcess, 1);
            AIProcess_ProcessRemoveWorn(apActor->pCurrentProcess, apActor, false);
            BSFaceGenAnimationData *face = AIProcess_GetFaceAnimationData(self, *apActor);
            if (face && !face->bDead)
              BSFaceGenAnimationData_SetDead(face, true, false);
            AIProcess_SetSitSleepState(self, apActor, SIT_SLEEP_IS_SLEEPING);
          } else {
            AIProcess_SetSitSleepState(self, apActor, SIT_SLEEP_WANT_TO_SIT);
            AIProcess_SetSitSleepState(self, apActor, SIT_SLEEP_IS_SITTING);
          }
        } else {
          AIProcess_AlignToFurnitureAndAddPostAnimSitSleep(self, *apActor);
        }
      } else if (abInterateindex) {
        AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
      }
    } else {
      if ((pref && pref->data.pObjectReference->IsHeadingMarker()) ||
          (package->pPackLoc && PackageLocation_GetLocType(package->pPackLoc) == 3)) {
        if (!Actor_DidPathingFail(apActor) && state == 0)
          Actor_SetHeading_float(apActor, pref ? pref->data.Angle.z : Heading(apActor));
      }
      if (abInterateindex && (!Actor_DidPathingFail(apActor) || !package->QFlag2())) {
      advance:
        AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
      }
    }
  }
}
