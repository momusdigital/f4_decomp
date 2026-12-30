#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_CTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

#include "MemoryManager.h"
#include "Actor.h"
#include "AITimer.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/CombatBlackboard.h"
#include "types/BGSEncounterZone.h"

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Release(T *p) {
    if (p)
      p->DecRefCount();
  }
  ~NiPointer() { Release(ptr); }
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
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle() {
    handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatGroup;
class CombatThreatMap;
class Pathing;

struct RACE_DATA {
  char attributes[0x20];
  int iFlags;
};
class TESRace {
public:
  char components[0x180];
  RACE_DATA Data;
};
inline bool IsFlagSet(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }

class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation() {}
  explicit BGSWorldLocation(const NiPoint3 &point) : Point(point), pSpace(0) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class DoorTeleportData {
public:
  TESObjectCELL *pTransitionCell;
  RefHandle hLinkedDoor;
  RefHandle GetLinkedDoor() const { return hLinkedDoor; }
};
extern TESForm *TESObjectREFR_GetSpace(const TESObjectREFR *);
// GetWorldLocation receives its return buffer after the door pointer.
extern BGSWorldLocation &TESObjectREFR_GetWorldLocation(const TESObjectREFR *, BGSWorldLocation &);
extern DoorTeleportData *TESObjectREFR_GetTeleport(TESObjectREFR const *self);
extern BGSEncounterZone *TESObjectREFR_GetEncounterZone(TESObjectREFR const *self);
extern void DoorTeleportData_GetTeleportWorldLocation(DoorTeleportData *self, BGSWorldLocation &arOutTeleportWorld);

extern float BSRandom_Float0To1();
extern float Actor_GetRadius(Actor const *self);
// The speed selector is passed as a 32-bit integer.
extern float CombatPath_CalculateSpeed_Actor(Actor *apActor, int aeSpeed);
extern bool CombatUtilities_CheckEncounterZoneBoundary(Actor *apActor, BGSEncounterZone *apDestinationZone);
extern bool Actor_DoesSwim(Actor const *self);
extern Actor *CombatGroup_FindTargetNearLocation(CombatGroup const *self, BGSWorldLocation const &arWorldLoc, float afRadius,
                            bool abDetectedOnly);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(TESObjectREFR const *apRef1, TESObjectREFR const *apRef2);
// The handle copy travels by address in the second argument.
extern bool CombatThreatMap_CheckLocationForThreats(CombatThreatMap const *self, const ActorHandle &ahActor, NiPoint3 const &arLocation,
                          float afRadius, float afStartTime);

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char groupState[0x10];
  CombatBlackboard *pCombatBlackboard;
  char blackboardState[8];
  ActorHandle hAttacker, hTarget;
  char behaviorState[0x108];
  NiPointer<Actor> spCachedAttacker;
  NiPointer<Actor> spCachedTarget;
};
extern bool CombatController_CheckMovement_BGSWorldLocation(CombatController const *self, BGSWorldLocation const &arWorldLoc, float afRadius);
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *self, bool abFailed);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *self);

inline CombatController *CurrentController() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
struct DoorTimeTuple {
  TESObjectREFR *pRef;
  float fTime;
};
extern char LastFleeDoorKey;
// The blackboard fills the tuple through a hidden second argument.
extern DoorTimeTuple &CombatBlackboard_GetValue_BSTTuple_TESObjectREFR_AITimeStamp(CombatBlackboard const *self, DoorTimeTuple &out, const void *arKey);

template <class T> struct DoorArena {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const { return entry != other.entry; }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  BSTObjectArenaScrapAllocBase allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  DoorArena() : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0), count(0) {}
  ~DoorArena() { BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop(); }
  void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop();
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const { return read == write ? end() : Iterator(head ? read : 0, head); }
};
// DoorArena models the 32-entry chunks and the return queue passed as the fifth argument.
extern unsigned int Pathing_FindTeleportDoorsForLocation(Pathing *self, TESForm *apSpace, NiPoint3 const &arLocation, float afRadius,
                                  DoorArena<TESObjectREFR *> &arRetDoors);
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;

template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(const T &value) : flags(value) {}
};

struct PathState {
  char pathData[0xba];
  unsigned short pathFlags;
  char movementData[0x20];
  unsigned char movementFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual void vf9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual PathState *GetState();
};
extern CombatPath *CombatPathUtilities_CreatePath_BGSWorldLocation(Actor *apActor, BGSWorldLocation const &arDestination, float afRadius,
                                 CombatFlagsT<__int64> aParameters);
extern void CombatBehaviorContextFlee_AddFleeAvoidNodes(CombatPath *apPath, float afCost);

struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  enum PRIORITY { FleePriority = 5 };
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void vf5();
  virtual void vf6();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void CheckExactAim();
  virtual void GetTargetLocation();
  virtual void Update();
  char command[0x24];
  unsigned Flags;
  AITimer UpdateTimer;
  bool IsClear(unsigned bit) const { return ((~(Flags >> bit)) & 1) != 0; }
  // The constructor takes the current controller as an opaque pointer.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  // Allocation failure skips the constructor.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern float fCombatFleeUseDoorChance_uValue_str, fCombatFleeLastDoorRestrictTime_uValue_str, fCombatFleeDoorDistanceMax_uValue_str, AITimer_fTimer, fCombatFleeDoorTargetCheckDistance_uValue_str;
extern bool bEncounterZoneTargetRestrict_uValue_str;
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern const float real_7f7fffff, CombatPath_DEFAULT_RADIUS;

inline bool RandomChance(float afChance) { return !(BSRandom_Float0To1() > afChance); }

class CombatBehaviorFleeBase {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatDisableAimController> spAim;
};
class CombatBehaviorFleeThroughDoor : public CombatBehaviorFleeBase {
public:
  void Enter();
};

// src: PC_PDB_2019 0x14113b090
void CombatBehaviorFleeThroughDoor::Enter() {
  CombatController *state = CurrentController();
  ActorRef spattacker(ActorSource(state->spCachedAttacker.ptr, ActorHandle(state->hAttacker)));
  state = CurrentController();
  ActorRef sptarget(ActorSource(state->spCachedTarget.ptr, ActorHandle(state->hTarget)));
  if (!IsFlagSet(spattacker.actor->pRace->Data.iFlags, 20) && RandomChance(fCombatFleeUseDoorChance_uValue_str) &&
      TESObjectREFR_GetSpace(sptarget.actor) == TESObjectREFR_GetSpace(spattacker.actor)) {
    CombatController *pController = CurrentController();
    float fRadius = Actor_GetRadius(spattacker.actor);
    float fSpeed = CombatPath_CalculateSpeed_Actor(spattacker.actor, 5);
    DoorTimeTuple lastFleeDoorData;
    CombatBlackboard_GetValue_BSTTuple_TESObjectREFR_AITimeStamp(pController->pCombatBlackboard, lastFleeDoorData, &LastFleeDoorKey);
    TESObjectREFR *pClosestDoor = 0;
    float fMaxDistance = fCombatFleeDoorDistanceMax_uValue_str;
    float fClosestDistanceSq = fMaxDistance * fMaxDistance;
    TESObjectREFR *pLastDoor =
        fCombatFleeLastDoorRestrictTime_uValue_str > AITimer_fTimer - lastFleeDoorData.fTime ? lastFleeDoorData.pRef : 0;
    BGSWorldLocation closestDoorTeleportWorldLoc(NiPoint3::ZERO);
    DoorArena<TESObjectREFR *> doorArray;
    Pathing *pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
    Pathing_FindTeleportDoorsForLocation(pPathing, TESObjectREFR_GetSpace(spattacker.actor), spattacker.actor->data.Location, fMaxDistance,
                  doorArray);
    for (TESObjectREFR *const &rpDoor : doorArray) {
      TESObjectREFR *pDoor = rpDoor;
      if (pDoor && !IsFlagSet(pDoor->iFormFlags, 11) && !IsFlagSet(pDoor->iFormFlags, 5) &&
          pDoor != pLastDoor) {
        DoorTeleportData *pTeleport = TESObjectREFR_GetTeleport(pDoor);
        NiPointer<TESObjectREFR> splinkedDoor;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(pTeleport->GetLinkedDoor(), splinkedDoor);
        TESObjectREFR *pLinked = splinkedDoor.ptr;
        if (!pLinked || pLinked == pLastDoor || IsFlagSet(pLinked->iFormFlags, 11) ||
            IsFlagSet(pLinked->iFormFlags, 5))
          continue;
        if (bEncounterZoneTargetRestrict_uValue_str && !CombatUtilities_CheckEncounterZoneBoundary(spattacker.actor, TESObjectREFR_GetEncounterZone(pLinked)))
          continue;
        BGSWorldLocation doorWorldLocation;
        TESObjectREFR_GetWorldLocation(pDoor, doorWorldLocation);
        if (!CombatController_CheckMovement_BGSWorldLocation(pController, doorWorldLocation, 0.0f))
          continue;
        BGSWorldLocation teleportWorldLoc(NiPoint3::ZERO);
        DoorTeleportData_GetTeleportWorldLocation(pTeleport, teleportWorldLoc);
        if (!CombatController_CheckMovement_BGSWorldLocation(pController, teleportWorldLoc, 0.0f))
          continue;
        if (CombatGroup_FindTargetNearLocation(pController->pCombatGroup, doorWorldLocation, fCombatFleeDoorTargetCheckDistance_uValue_str, false))
          continue;
        float fDistanceSq = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(spattacker.actor, pDoor);
        if (CombatThreatMap_CheckLocationForThreats(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, ActorHandle(CurrentController()->hAttacker), doorWorldLocation.Point,
                          fRadius, sqrtf(fDistanceSq) / fSpeed))
          continue;
        if (fDistanceSq < fClosestDistanceSq) {
          fClosestDistanceSq = fDistanceSq;
          pClosestDoor = pDoor;
          closestDoorTeleportWorldLoc = teleportWorldLoc;
        }
      }
    }
    if (pClosestDoor) {
      spPath = CombatPathUtilities_CreatePath_BGSWorldLocation(spattacker.actor, closestDoorTeleportWorldLoc, CombatPath_DEFAULT_RADIUS, 7);
      CombatPath *pPath = spPath.ptr;
      bool walk = Actor_DoesSwim(spattacker.actor);
      PathState *movement = pPath->GetState();
      if (walk)
        movement->movementFlags |= 2;
      else
        movement->movementFlags &= ~2;
      CombatBehaviorContextFlee_AddFleeAvoidNodes(spPath.ptr, real_7f7fffff);
      spPath.ptr->Start();
      spAim = new CombatDisableAimController(CurrentController(), CombatDisableAimController::FleePriority,
                                             CommandFlag(0));
      CombatDisableAimController *aim = spAim.ptr;
      if (AITimer_fTimer - aim->UpdateTimer.fStartTime >= aim->UpdateTimer.fTargetTime && aim->IsClear(1))
        aim->Update();
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(pThread, true);
    CombatBehaviorThread_Ascend(pThread);
  }
}
