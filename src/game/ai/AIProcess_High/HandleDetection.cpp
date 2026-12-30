#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class Crime;
class CombatGroup;
class CombatManager;
class PackageLocation {
public:
  virtual ~PackageLocation();
};
class IPackageDataAIWorldLocationHandle {
public:
  const void *worldLocationMethods;
  const void *packageMethods;
};
class BGSPackageDataLocation : public IPackageDataAIWorldLocationHandle {
public:
  BSFixedString name;
  PackageLocation *location;
  BGSPackageDataLocation();
  ~BGSPackageDataLocation();
};
extern const void *BGSPackageDataLocation_vftable_IAIWorldLocationHandle[];
extern const void *BGSPackageDataLocation_vftable_IPackageData[];
extern const void *BGSPackageDataPointerTemplate_vftable[];
extern const void *BGSPackageDataPointerTemplate_vftable_2[];
extern const void *BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle[];
extern const void *BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData[];
extern void BGSPackageDataPointerTemplate_ctor_IPackageDataAIWorldLocationHandle(BGSPackageDataLocation *);
extern void BSFixedString_dtor(BSFixedString *);
inline BGSPackageDataLocation::BGSPackageDataLocation() {
  BGSPackageDataPointerTemplate_ctor_IPackageDataAIWorldLocationHandle(this);
  worldLocationMethods = BGSPackageDataLocation_vftable_IAIWorldLocationHandle;
  packageMethods = BGSPackageDataLocation_vftable_IPackageData;
}
inline BGSPackageDataLocation::~BGSPackageDataLocation() {
  worldLocationMethods = BGSPackageDataPointerTemplate_vftable;
  packageMethods = BGSPackageDataPointerTemplate_vftable_2;
  delete location;
  name.pData =
      reinterpret_cast<BSStringPool::Entry *>(size_t(name.pData) & ~size_t(3));
  worldLocationMethods = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IAIWorldLocationHandle;
  packageMethods = BGSNamedPackageData_IPackageDataAIWorldLocationHandle_vftable_IPackageData;
  BSFixedString_dtor(&name);
}

class TESObjectCELL : public TESForm {};
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  unsigned char cPackType;
};
class FleePackage : public TESPackage {
public:
  char fleeState[0xfa - sizeof(TESPackage)];
  bool bFleeSucceeded;
};
class ActorKnowledge : public NiRefObject {
public:
  ActorHandle hOwner, hTarget;
};
class ProcessLists {
public:
  char processState[0x30];
  bool bRunDetection;
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern Actor *pPlayer_2;
extern CombatManager *BSTSingletonSDMBase_pinstanceS_CombatManager;

struct ActorMethods {
  void *beforeDead[192];
  bool (*IsDead)(const Actor *, bool);
  void *beforeGroup[49];
  CombatGroup *(*GetCombatGroup)(Actor *);
  void *beforeFlee[5];
  void (*InitiateFlee)(Actor *, Actor *, bool, bool, bool, TESObjectREFR *,
                       TESObjectREFR *, float, float);
  void *beforeCombat[5];
  bool (*IsInCombat)(Actor *);
  static const ActorMethods &of(const Actor *actor) {
    return **reinterpret_cast<const ActorMethods *const *>(actor);
  }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->BSHandleRefObject::DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->BSHandleRefObject::DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// GetSmartPointer takes its handle and smart-pointer output by reference.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<Actor> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
// The process, assistance and confidence enums each return a 32-bit value.
extern int Actor_GetProcessLevel(Actor const *self); // GetProcessLevel
extern bool CheckShouldArrest_Actor(class Actor *apOwner,
                          class Actor *apTarget);        // CheckShouldArrest
extern void AIProcess_SetEndAlarm(AIProcess *self, bool abFlag); // SetEndAlarm
extern void Actor_InitiateAlarm(Actor *self, class Crime *apCrime,
                          int aiProcedureIndex, bool abSendAlarm,
                          class Actor *apActor); // InitiateAlarm
extern bool CheckShouldAggro(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldAggro
extern bool AIProcess_EnterCombat(AIProcess *self, class Actor *apActor,
                          class Actor *apTarget,
                          class Actor *apAlly); // EnterCombat
extern bool CheckShouldHelp(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldHelp
extern bool Actor_IsInCombatWithActor(Actor const *self,
                          class Actor *apActor); // IsInCombatWithActor
extern void CombatGroup_NotifyMemberKilled(CombatGroup *self, class Actor *apMember,
                          class Actor *apAttacker); // NotifyMemberKilled
extern bool CheckAggroRadius_Actor(class Actor *apOwner,
                          class Actor *apTarget); // CheckAggroRadius
extern class TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *self);
extern int Actor_GetActorAggression(Actor *self); // GetActorAssistance
extern int Actor_GetActorConfidence(Actor *self); // GetActorConfidence
extern bool Actor_IsTargetInAggroRadius(Actor *self, class Actor *apTarget,
                          int aeRadius); // IsTargetInAggroRadius
extern bool CheckShouldSpectate(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldSpectate
extern void
CombatManager_AddSpectatorForCombatGroup(CombatManager *self, class Actor *apSpectator,
              class Actor *apCombatant); // AddSpectatorForCombatGroup
extern bool CheckShouldWarnToLeave(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldWarnToLeave
extern void PackageLocation_SetLocCell(PackageLocation *self,
                          class TESForm *apObj); // SetLocObject
extern void Actor_InitiateWarnToLeavePackage(Actor *self, class Actor *apActorToPursue,
                          class IPackageDataAIWorldLocationHandle const
                              *apWhileWithinLoc); // InitiateWarnToLeavePackage
extern bool
CheckShouldCallTrespassAlarm_Actor(class Actor *apOwner,
              class Actor *apTarget); // CheckShouldCallTrespassAlarm
extern class TrespassPackage *
ExtraDataList_GetTrespassPackage(ExtraDataList *self); // GetTrespassPackage
extern bool
Actor_InitiateTresPassPackage(Actor *self,
              class TrespassPackage *apPack); // InitiateTresPassPackage
extern bool CheckShouldAvoid(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldAvoid
extern bool Actor_IsFleeing(Actor *self);           // IsFleeing
extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern bool CheckShouldReactToDeadBody(class Actor *apOwner,
                          class Actor *apTarget); // CheckShouldReactToDeadBody
extern void Actor_InitiateDeadReaction(Actor *self,
                          class Actor *apTarget); // InitiateDeadReaction
// The two member calls return a handle through a caller-owned slot after this.
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *,
                                RefHandle *);              // GetReferenceHandle
extern ActorHandle *Actor_GetActorHandle(Actor *, ActorHandle *); // GetActorHandle
// The static getter takes the result slot before the reference.
extern RefHandle *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(RefHandle *,
                                TESObjectREFR *); // GetHandleFromReference
// Each call passes the address of a by-value handle copy.
extern void FleePackage_AddAvoidedRef(FleePackage *, const RefHandle &); // AddAvoidedRef
extern void
Actor_InitiateAggroRadiusGuardPackage(Actor *, const ActorHandle &); // InitiateAggroRadiusGuardPackage
extern void AIProcess_AddActorToDeadBodyArray(AIProcess *,
                          const ActorHandle &); // AddActorToDeadBodyArray

#define GetSmartPointer BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2
#define GetProcessLevel Actor_GetProcessLevel
#define CheckShouldArrest CheckShouldArrest_Actor
#define SetEndAlarm AIProcess_SetEndAlarm
#define InitiateAlarm Actor_InitiateAlarm
#define EnterCombat AIProcess_EnterCombat
#define IsInCombatWithActor Actor_IsInCombatWithActor
#define NotifyMemberKilled CombatGroup_NotifyMemberKilled
#define CheckAggroRadius CheckAggroRadius_Actor
#define GetActorAssistance Actor_GetActorAggression
#define GetActorConfidence Actor_GetActorConfidence
#define GetReferenceHandle TESObjectREFR_GetHandle
#define AddAvoidedRef FleePackage_AddAvoidedRef
#define IsTargetInAggroRadius Actor_IsTargetInAggroRadius
#define InitiateAggroRadiusGuardPackage Actor_InitiateAggroRadiusGuardPackage
#define AddSpectatorForCombatGroup CombatManager_AddSpectatorForCombatGroup
#define SetLocObject PackageLocation_SetLocCell
#define InitiateWarnToLeavePackage Actor_InitiateWarnToLeavePackage
#define CheckShouldCallTrespassAlarm CheckShouldCallTrespassAlarm_Actor
#define GetTrespassPackage ExtraDataList_GetTrespassPackage
#define InitiateTresPassPackage Actor_InitiateTresPassPackage
#define IsFleeing Actor_IsFleeing
#define GetHandleFromReference BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle
#define InitiateDeadReaction Actor_InitiateDeadReaction
#define GetActorHandle Actor_GetActorHandle
#define AddActorToDeadBodyArray AIProcess_AddActorToDeadBodyArray

namespace {
// src: PC_PDB_2019 0x140e61e40
bool HandleDetection(ActorKnowledge *apKnowledge) {
  bool continueDetection = true;
  if (BSTSingletonSDMBase_pinstanceS_ProcessLists->bRunDetection) {
    ActorHandle ownerHandle = apKnowledge->hOwner;
    NiPointer<Actor> spowner;
    GetSmartPointer(ownerHandle, spowner);
    ActorHandle targetHandle = apKnowledge->hTarget;
    NiPointer<Actor> sptarget;
    GetSmartPointer(targetHandle, sptarget);

    if (!spowner || !sptarget || GetProcessLevel(spowner) ||
        ActorMethods::of(spowner).IsDead(spowner, false))
      continueDetection = false;
    else if (CheckShouldArrest(spowner, sptarget)) {
      if (sptarget->pCurrentProcess)
        SetEndAlarm(sptarget->pCurrentProcess, false);
      InitiateAlarm(spowner, 0, 0, false, pPlayer_2);
      continueDetection = false;
    } else if (CheckShouldAggro(spowner, sptarget) &&
               EnterCombat(spowner->pCurrentProcess, spowner, sptarget, 0))
      continueDetection = false;
    else if (CheckShouldHelp(spowner, sptarget)) {
      if (ActorMethods::of(sptarget).IsInCombat(sptarget) &&
          EnterCombat(spowner->pCurrentProcess, spowner, 0, sptarget))
        continueDetection = false;
      if (continueDetection && sptarget->hMyKiller.iBits) {
        ActorHandle killerHandle = sptarget->hMyKiller;
        NiPointer<Actor> spkiller;
        GetSmartPointer(killerHandle, spkiller);
        Actor *killer = spkiller.m_pObject;
        if (killer &&
            (IsInCombatWithActor(spowner, killer) ||
             EnterCombat(spowner->pCurrentProcess, spowner, killer, 0))) {
          CombatGroup *group =
              ActorMethods::of(spowner).GetCombatGroup(spowner);
          if (group)
            NotifyMemberKilled(group, sptarget, killer);
          continueDetection = false;
        }
      }
    }
    if (continueDetection && CheckAggroRadius(spowner, sptarget)) {
      if (!ActorMethods::of(spowner).IsInCombat(spowner)) {
        FleePackage *flee =
            static_cast<FleePackage *>(AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(spowner->pCurrentProcess));
        if (flee && flee->cPackType == 22 && !flee->bFleeSucceeded &&
            !GetActorAssistance(spowner) && !GetActorConfidence(spowner)) {
          RefHandle avoided;
          AddAvoidedRef(flee, *GetReferenceHandle(sptarget, &avoided));
        } else if (!IsTargetInAggroRadius(spowner, sptarget, 2) ||
                   !EnterCombat(spowner->pCurrentProcess, spowner, sptarget,
                                0)) {
          ActorHandle warn = apKnowledge->hTarget;
          InitiateAggroRadiusGuardPackage(spowner, warn);
        }
        continueDetection = false;
      } else if (EnterCombat(spowner->pCurrentProcess, spowner, sptarget, 0)) {
        continueDetection = false;
      }
    }
    if (continueDetection) {
      if (CheckShouldSpectate(spowner, sptarget)) {
        AddSpectatorForCombatGroup(BSTSingletonSDMBase_pinstanceS_CombatManager, spowner, sptarget);
        continueDetection = false;
      } else if (CheckShouldWarnToLeave(spowner, sptarget)) {
        BGSPackageDataLocation whileWithinCell;
        SetLocObject(whileWithinCell.location, sptarget->pParentCell);
        InitiateWarnToLeavePackage(spowner, sptarget, &whileWithinCell);
        continueDetection = false;
      } else if (CheckShouldCallTrespassAlarm(spowner, sptarget)) {
        InitiateTresPassPackage(spowner,
                                GetTrespassPackage(sptarget->spExtraList.pPtr));
        continueDetection = false;
      } else if (CheckShouldAvoid(spowner, sptarget)) {
        if (!IsFleeing(spowner))
          ActorMethods::of(spowner).InitiateFlee(spowner, sptarget, false, true,
                                                 true, 0, 0, -1.0f, -1.0f);
        FleePackage *flee =
            static_cast<FleePackage *>(AIProcess_GetPackageThatIsRunning_2(spowner->pCurrentProcess));
        if (flee && flee->cPackType == 22) {
          RefHandle avoided;
          AddAvoidedRef(flee, *GetHandleFromReference(&avoided, sptarget));
        }
        continueDetection = false;
      } else if (CheckShouldReactToDeadBody(spowner, sptarget)) {
        InitiateDeadReaction(spowner, sptarget);
        AIProcess *process = spowner->pCurrentProcess;
        ActorHandle dead;
        AddActorToDeadBodyArray(process, *GetActorHandle(sptarget, &dead));
        continueDetection = false;
      }
    }
  }
  return continueDetection;
}

} // namespace
#undef GetSmartPointer
#undef GetProcessLevel
#undef CheckShouldArrest
#undef SetEndAlarm
#undef InitiateAlarm
#undef CheckShouldAggro
#undef EnterCombat
#undef CheckShouldHelp
#undef IsInCombatWithActor
#undef NotifyMemberKilled
#undef CheckAggroRadius
#undef GetActorAssistance
#undef GetActorConfidence
#undef GetReferenceHandle
#undef AddAvoidedRef
#undef IsTargetInAggroRadius
#undef InitiateAggroRadiusGuardPackage
#undef CheckShouldSpectate
#undef AddSpectatorForCombatGroup
#undef CheckShouldWarnToLeave
#undef SetLocObject
#undef InitiateWarnToLeavePackage
#undef CheckShouldCallTrespassAlarm
#undef GetTrespassPackage
#undef InitiateTresPassPackage
#undef CheckShouldAvoid
#undef IsFleeing
#undef GetHandleFromReference
#undef CheckShouldReactToDeadBody
#undef InitiateDeadReaction
#undef GetActorHandle
#undef AddActorToDeadBodyArray
