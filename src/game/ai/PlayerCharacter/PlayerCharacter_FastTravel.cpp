#define NIPOINT3A_SPECIAL_MEMBERS
#include "NiMatrix3.h"
#include <float.h>
#include "Actor.h"
#include "AIProcess.h"
#include "TESObjectREFR.h"
#include "types/Calendar.h"
#include "types/BGSKeyword.h"
#include "types/PLAYER_TARGET_LOC.h"
#include "enums/INTERACTION_EXIT.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *obj) {
    T *old = m_pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : m_pObject(0) {}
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
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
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

class BGSLocation;
class CombatGroup;
class PlayerCharacter;
class ProcessLists;
class TES;
class TESObjectCELL;
class TESWorldSpace;
class bhkCharacterController;
struct PositionPlayerEvent;
extern bool Actor_IsOverEncumbered(Actor const *self);
extern void Actor_SetCommandState(Actor *self, bool abFlag, bool abWorkShopCommandMode);
extern bool Actor_SetSwimming(Actor *self, bool abTF);
extern class bhkCharacterController *Actor_GetCharController(Actor const *self);
extern bool Actor_CanInteractionTeleport(Actor *self);
extern void Actor_StopInteractingQuick(Actor *self, bool abInstant, bool abMoveActor, bool abUpdate3d);
extern float Actor_GetWalkSpeed(Actor const *self);
extern class BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self);
extern void TES_ShowLoadingMenu(TES *self, class BGSLocation *apLoadLocation, bool aLoadingToInterior,
                          bool aSimpleView);
extern void BSTEventSource_PositionPlayerEvent_Notify(BSTEventSource<PositionPlayerEvent> *self,
                          struct PositionPlayerEvent const &arEvent);
extern void Calendar_Update(Calendar *self, float afSeconds);
extern void Actor_UpdateMagic(Actor *self, float afDelta);
extern void ProcessLists_UpdateLowProcessStaticGameTimeValues(ProcessLists *self);
extern void ProcessLists_RunActorUpdates(ProcessLists *self, float afTimeDelta, bool abOnlyPackages);
extern void ProcessLists_UpdateActorsMovementImmediate(ProcessLists const *self, float afDelta);
// The update passes the combined level flags as a 32-bit mask.
extern void ProcessLists_UpdateNonHighActors(ProcessLists *self, float afSecondsPassed, bool abSleeping, int aeFlags);
extern void ProcessLists_ChangeProcessLevelTempList(ProcessLists *self);
extern void Actor_RestoreHealth(Actor *self, float afSecondsElapsed);
extern void Actor_RestoreCondition(Actor *self, float afSecondsElapsed);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern bool TESObjectREFR_IsAnOwner(TESObjectREFR const *self, class Actor const *apTestOwner,
                          bool abUseFaction, bool abRequiresOwner);

extern bool TESWorldSpace_PlayerFollowersCantWarpHere(TESWorldSpace const *self);
extern bool TESObjectCELL_PlayerFollowersCantWarpHere(TESObjectCELL const *self);
extern bool Actor_GetMount(Actor const *self, NiPointer<Actor> &arspMount);
extern void TESObjectCELL_RemoveReference(TESObjectCELL *self, class TESObjectREFR *apRef);
// Dismount receives the integer exit mode 2.
extern bool Actor_Dismount(Actor *self, int aeExitType);
extern void WeaponHandlerHelper_WeaponSheatheHandler(class Actor &arActor);
extern bool BGSAnimationSystemUtils_InitializeActorInstant(class Actor &arActor, bool abUpdate3d);
extern void PlayerCharacter_PositionPlayer(PlayerCharacter *self, class NiPoint3 const &aPos,
                          class NiPoint3 const &aAngle, class TESObjectCELL *apCell,
                          bool abResetWeather);
extern void PlayerCharacter_PositionPlayerExterior(PlayerCharacter *self, class NiPoint3 const &aPos,
                          class NiPoint3 const &aAngle, class TESWorldSpace *apWorld,
                          bool abResetWeather);
extern void TES_SetAllowUnusedPurge(TES *self, bool abAllow);
extern void ProcessLists_MoveActorsToReference(ProcessLists *self, class TESObjectREFR *apMarker,
                          bool abCommandedUseHorseMarker, class TESObjectREFR *apHorseMarker);
extern bool Actor_PlaceMountAtClosestMountMarker(Actor *self, class Actor *apMount);
extern void Actor_WarpTo(Actor *self, class NiPoint3 const &arPos, float fHeading, float fPitch,
                          class TESObjectCELL *apInterior, class TESWorldSpace *apWorld,
                          bool abUpdateData, bool abFromMount,
                          bool abIgnorePlayerFollowerWarpRestrictions);
extern void ProcessLists_ProcessHighActorsForFastTravel(ProcessLists *self);
extern void ProcessLists_Update3DAfterResting(ProcessLists *self);
extern void PlayerCharacter_StopPlayerCombat(PlayerCharacter *self);
extern void AIProcess_ClearDetection(AIProcess *self);
extern bool CombatGroup_IsTarget(CombatGroup const *self, class Actor *apActor);
extern void CombatGroup_RemoveTarget_Actor(CombatGroup *self, class Actor *apActor);

struct __declspec(align(16)) TravelOffset : NiPoint3A {
  TravelOffset() {}
  TravelOffset(const TravelOffset &v) { _mm_store_ps(&x, _mm_load_ps(&v.x)); }
  TravelOffset &operator=(const TravelOffset &v) {
    _mm_store_ps(&x, _mm_load_ps(&v.x));
    return *this;
  }
};
static inline TravelOffset rotate(const NiMatrix3 &mat, const NiPoint3A &point) {
  __m128 v = _mm_load_ps(&point.x);
  TravelOffset result;
  _mm_store_ps(
      &result.x,
      _mm_add_ps(
          _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0), _mm_load_ps(mat.m_pEntry[0].m_pt)),
                     _mm_mul_ps(_mm_shuffle_ps(v, v, 85), _mm_load_ps(mat.m_pEntry[1].m_pt))),
          _mm_mul_ps(_mm_shuffle_ps(v, v, 170), _mm_load_ps(mat.m_pEntry[2].m_pt))));
  return result;
}
static inline TravelOffset operator+(const NiPoint3A &a, const NiPoint3A &b) {
  TravelOffset result;
  _mm_store_ps(&result.x, _mm_add_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
  return result;
}
class TESObjectCELL {
public:
  char form[64];
  unsigned short sCellFlags;
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct ObjectHandle : RefHandle {
  ObjectHandle() { iBits = BSUntypedPointerHandle_21_5_hNull; }
  ObjectHandle(const ObjectHandle &h) { iBits = h.iBits; }
};
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

class BGSLocation {
public:
  char locationData[124];
  ObjectHandle hHorseLocMarker;
  ObjectHandle getMarker() const { return hHorseLocMarker; }
};
// The death check and draw call use the primary table at slots 192 and 201.
struct RefMethods {
  void *refMethods[192];
  bool (*IsDead)(TESObjectREFR *, bool);
  void *actorMethods[8];
  void (*DrawWeaponMagicHands)(Actor *, bool);
};
struct EffectList {
  char entries[24];
  unsigned char iterators;
};
// MagicTarget slot 7 returns the list whose iterator count surrounds the visit.
struct EffectMethods {
  void *access[7];
  EffectList *(*getData)(MagicTarget *);
};
// ActorState slot 36 returns the state tested before the dismount check.
struct StateView;
struct StateMethods {
  void *methods[34];
  bool (*SetWeaponState)(StateView *, unsigned);
  void *getWeaponState;
  unsigned (*GetSitSleepState)(StateView *);
};
struct StateView {
  StateMethods *methods;
  unsigned GetSitSleepState() { return methods->GetSitSleepState(this); }
  void SetWeaponState(unsigned state) { methods->SetWeaponState(this, state); }
};
static inline StateView &stateOf(ActorState &state) { return reinterpret_cast<StateView &>(state); }
struct PositionPlayerEvent {
  unsigned eType;
  bool bNoLoadScreen;
};
class PlayerCharacter : public Actor {
public:
  char eventSources[0x578 - 0x490];
  BSTEventSource<PositionPlayerEvent> positionPlayerEvents;
  char playerState[0xb1c - 0x5d0];
  ActorHandle hActorDoingPlayerCommand;
  char commandData[0xb6c - 0xb20];
  unsigned uiSleepSeconds;
  char travelData[0xbb4 - 0xb70];
  ActorHandle hLastRiddenMount;
  char playerData[0xdfc - 0xbb8];
  bool bInsideMemoryHUDMode : 1;
  bool bXPSyncedWithHUDNotification : 1;
  bool bTravelUseDoor : 1;
  bool bTransporting : 1;
  bool bOverAutoAimTarget : 1;
  bool bShowQuestItemsInInventory : 1;
  bool bHostileDetection : 1;
  bool bEscaping : 1;
  bool bForceQuestTargetRepath : 1;
  bool bSpeaking : 1;
  bool bIsSleeping : 1;
  EffectList *getEffects() {
    // The visit uses the secondary interface directly, with no null adjustment.
    struct EffectSource {
      TESObjectREFR reference;
      MagicTarget target;
    };
    MagicTarget &target = reinterpret_cast<EffectSource *>(this)->target;
    return (*reinterpret_cast<EffectMethods **>(&target))->getData(&target);
  }
  void FastTravel(TESObjectREFR *, PLAYER_TARGET_LOC &);
};
class bhkCharacterController {
public:
  char controllerData[0x304];
  unsigned eWantState;
};
class ProcessLists {
public:
  char scheduling[64];
  BSTArray<ActorHandle, BSTArrayHeapAllocator> actorList;
};
struct CombatGroups {
  char header[16];
  CombatGroup **groups;
  unsigned short capacity, count;
};
struct KeywordFilter {
  BGSKeyword **keyword;
  PlayerCharacter *player;
};
extern void BSTArray_ForEach_lambda_247a5d98(EffectList *, KeywordFilter *);
struct MoveToSafePoint {};
struct ActorVisit {
  const MoveToSafePoint *visitor;
};
extern void BSTArray_ForEach_lambda_5f30213e(BSTArray<ActorHandle, BSTArrayHeapAllocator> *, const ActorVisit &);
extern unsigned CombatGroup_ForEachMemberT_lambda_620b808c(CombatGroup *, void *, void *);
extern ActorValueInfo *FastTravelSkipEncumberanceTest_DO_pForm;
extern BGSKeyword *RemoveBeforeFastTravel_DO_pForm;
extern PlayerCharacter *pPlayer_2;
extern TES *tes_2;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern CombatGroups *BSTSingletonSDMBase_pinstanceS_CombatManager;
extern float fFastTravelSpeedMult_uValue_str, fHorseFastTravelOffsetC;
extern bool TES_bSelectivePurgeUnusedOnFastTravel_uValue_str;

// src: PC_PDB_2019 0x140e9ca70
void PlayerCharacter::FastTravel(TESObjectREFR *apRef, PLAYER_TARGET_LOC &arTargetLocationData) {
  BGSKeyword *premoveKeyword = 0;
  if ((!FastTravelSkipEncumberanceTest_DO_pForm || GetActorValue(*FastTravelSkipEncumberanceTest_DO_pForm) == 0.0f) && Actor_IsOverEncumbered(this))
    return;
  if (RemoveBeforeFastTravel_DO_pForm) {
    premoveKeyword = RemoveBeforeFastTravel_DO_pForm;
    KeywordFilter filter = {&premoveKeyword, this};
    EffectList *items = pPlayer_2->getEffects();
    if (items) {
      ++items->iterators;
      BSTArray_ForEach_lambda_247a5d98(items, &filter);
      --items->iterators;
    }
  }
  bTransporting = true;
  Actor *commandActor;
  {
    NiPointer<Actor> commanded;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActorDoingPlayerCommand, commanded);
    commandActor = commanded.m_pObject;
  }
  if (commandActor)
    Actor_SetCommandState(commandActor, false, false);
  Actor_SetSwimming(this, false);
  Actor_GetCharController(this)->eWantState = 0;
  if (stateOf(*this).GetSitSleepState() && !Actor_CanInteractionTeleport(this))
    Actor_StopInteractingQuick(this, true, true, true);
  if (arTargetLocationData.fFastTravelDist == FLT_MAX)
    arTargetLocationData.fFastTravelDist = 0;
  float speed = Actor_GetWalkSpeed(pPlayer_2);
  if (!(speed > 0))
    speed = 1;
  float elapsed = arTargetLocationData.fFastTravelDist / (speed * fFastTravelSpeedMult_uValue_str);
  bIsSleeping = false;
  uiSleepSeconds = static_cast<unsigned>(elapsed);
  TES_ShowLoadingMenu(tes_2, TESObjectREFR_GetCurrentLocation(apRef), false, false);
  PositionPlayerEvent before = {1, false};
  BSTEventSource_PositionPlayerEvent_Notify(&positionPlayerEvents, before);
  Calendar_Update(BSTSingletonSDMBase_pinstanceS_Calendar, elapsed);
  Actor_UpdateMagic(pPlayer_2, elapsed);
  ProcessLists *lists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
  ProcessLists_UpdateLowProcessStaticGameTimeValues(lists);
  ProcessLists_RunActorUpdates(lists, elapsed, true);
  ProcessLists_UpdateActorsMovementImmediate(lists, elapsed);
  ProcessLists_UpdateNonHighActors(lists, elapsed, true, 7);
  ProcessLists_ChangeProcessLevelTempList(lists);
  Actor_RestoreHealth(pPlayer_2, 2);
  Actor_RestoreCondition(pPlayer_2, 2);
  uiSleepSeconds = 0;
  PositionPlayerEvent after = {2, false};
  BSTEventSource_PositionPlayerEvent_Notify(&positionPlayerEvents, after);
  TESWorldSpace *srcWorld = TESObjectREFR_GetWorldSpace(this), *dstWorld = TESObjectREFR_GetWorldSpace(apRef);
  NiPointer<Actor> splastridden;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hLastRiddenMount, splastridden);
  if (splastridden.m_pObject &&
      (!TESObjectREFR_IsAnOwner(splastridden.m_pObject, pPlayer_2, true, false) ||
       (*reinterpret_cast<RefMethods **>(splastridden.m_pObject))
           ->IsDead(splastridden.m_pObject, false))) {
    hLastRiddenMount.iBits = BSUntypedPointerHandle_21_5_hNull;
    Actor *previous = splastridden.m_pObject;
    splastridden.m_pObject = 0;
    if (previous)
      previous->DecRefCount();
  }
  BGSLocation *location = TESObjectREFR_GetCurrentLocation(apRef);
  ObjectHandle marker(location ? location->getMarker() : ObjectHandle());
  NiPointer<TESObjectREFR> sphorseMarker;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(marker, sphorseMarker);
  bool sameWorld;
  if (srcWorld && dstWorld && srcWorld == dstWorld)
    sameWorld = true;
  else
    sameWorld = false;
  bool followers = false;
  NiPointer<Actor> spmount;
  if ((!dstWorld || !TESWorldSpace_PlayerFollowersCantWarpHere(dstWorld)) &&
      (!apRef->pParentCell || !TESObjectCELL_PlayerFollowersCantWarpHere(apRef->pParentCell))) {
    followers = true;
    if (Actor_GetMount(this, spmount) && sameWorld && spmount.m_pObject->pParentCell) {
      TESObjectCELL_RemoveReference(spmount.m_pObject->pParentCell, spmount.m_pObject);
    } else if (spmount.m_pObject) {
      Actor_Dismount(this, INTERACTION_EXIT_INSTANT);
      // The draw transition calls slot 34. The shared declaration dispatches one slot later.
      stateOf(*this).SetWeaponState(4);
      (*reinterpret_cast<RefMethods **>(this))->DrawWeaponMagicHands(this, false);
      WeaponHandlerHelper_WeaponSheatheHandler(*this);
      BGSAnimationSystemUtils_InitializeActorInstant(*this, true);
    }
  }
  if (apRef->pParentCell && (apRef->pParentCell->sCellFlags & 1))
    PlayerCharacter_PositionPlayer(this, apRef->data.Location, apRef->data.Angle, apRef->pParentCell, true);
  else
    PlayerCharacter_PositionPlayerExterior(this, apRef->data.Location, apRef->data.Angle, dstWorld, true);
  if (TES_bSelectivePurgeUnusedOnFastTravel_uValue_str)
    TES_SetAllowUnusedPurge(tes_2, false);
  if (followers) {
    if (TESObjectREFR_GetCurrentLocation(apRef)) {
      ObjectHandle handle = TESObjectREFR_GetCurrentLocation(apRef)->getMarker();
      NiPointer<TESObjectREFR> plocmarker;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, plocmarker);
      ProcessLists_MoveActorsToReference(BSTSingletonSDMBase_pinstanceS_ProcessLists, apRef, true, plocmarker.m_pObject);
    } else
      ProcessLists_MoveActorsToReference(BSTSingletonSDMBase_pinstanceS_ProcessLists, apRef, false, 0);
    if ((spmount.m_pObject || splastridden.m_pObject) && srcWorld && dstWorld) {
      if (sameWorld) {
        if (splastridden.m_pObject && splastridden.m_pObject != spmount.m_pObject) {
          if (sphorseMarker.m_pObject)
            Actor_PlaceMountAtClosestMountMarker(this, splastridden.m_pObject);
          else {
            TravelOffset loc;
            loc.x = fHorseFastTravelOffsetC;
            loc.y = loc.z = 0;
            NiMatrix3 mat;
            mat.FromEulerAnglesZYX(apRef->data.Angle.z, 0, 0);
            loc = apRef->data.Location + rotate(mat, loc);
            Actor_WarpTo(splastridden.m_pObject, loc, apRef->data.Angle.z, 0, apRef->pParentCell,
                          dstWorld, true, false, false);
          }
        }
        if (spmount.m_pObject)
          Actor_WarpTo(spmount.m_pObject, apRef->data.Location, apRef->data.Angle.z, 0,
                        apRef->pParentCell, dstWorld, true, false, false);
      } else
        Actor_PlaceMountAtClosestMountMarker(this, (splastridden.m_pObject ? splastridden : spmount).m_pObject);
    }
  }
  ProcessLists_ChangeProcessLevelTempList(BSTSingletonSDMBase_pinstanceS_ProcessLists);
  uiSleepSeconds = 0;
  // The actor loop receives a reference to an empty visitor.
  MoveToSafePoint visit = {};
  ActorVisit capture = {&visit};
  BSTArray_ForEach_lambda_5f30213e(&BSTSingletonSDMBase_pinstanceS_ProcessLists->actorList, capture);
  if (TES_bSelectivePurgeUnusedOnFastTravel_uValue_str)
    TES_SetAllowUnusedPurge(tes_2, true);
  ProcessLists_ProcessHighActorsForFastTravel(BSTSingletonSDMBase_pinstanceS_ProcessLists);
  bTransporting = false;
  ProcessLists_Update3DAfterResting(BSTSingletonSDMBase_pinstanceS_ProcessLists);
  PlayerCharacter_StopPlayerCombat(this);
  AIProcess_ClearDetection(pCurrentProcess);
  CombatGroups *groups = BSTSingletonSDMBase_pinstanceS_CombatManager;
  Actor *player = pPlayer_2;
  for (unsigned i = 0; i < groups->count; ++i) {
    CombatGroup *group = groups->groups[i];
    if (group && CombatGroup_IsTarget(group, player)) {
      struct TargetFilter {
      } filter;
      if (CombatGroup_ForEachMemberT_lambda_620b808c(group, &filter, 0))
        CombatGroup_RemoveTarget_Actor(group, pPlayer_2);
    }
  }
  pPlayer_2->bTravelUseDoor = false;
}
