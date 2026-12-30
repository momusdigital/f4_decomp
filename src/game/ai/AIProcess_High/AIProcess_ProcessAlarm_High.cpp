#include <string.h>
#include "BSSimpleList.h"
#include "Actor.h"
#include "AIProcess.h"
#include "types/BSInputEnableManager.h"
#include "types/TESFaction.h"
#include "types/PackageTarget.h"
#include "types/PACKAGE_DATA.h"
#include "types/TESPackage.h"
#include "types/TESActorBaseData.h"
#include "types/TrespassPackage.h"
#include "enums/PackageNS.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef NiPointer<Actor> ActorPointer;
class TESBoundObject : public TESForm {};


class TESActorBase {
public:
  char boundObject[0x68];
  // GetFactionRank receives the actor base data subobject at offset 104.
  TESActorBaseData actorData;
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xa30 - sizeof(Actor)];
  unsigned iJailSentence;
};

// The actor header omits the primary virtual methods. The sitting branch calls slot 249.
struct ActorMethods {
  void (*otherMethods[249])();
  void (*InitiateGetUpPackage)(Actor *);
};

static inline void InitiateGetUpPackage(Actor *actor) {
  const ActorMethods *methods;
  memcpy(&methods, actor, sizeof(methods));
  methods->InitiateGetUpPackage(actor);
}

namespace PackageNS {
}
class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE ecrime;
  Handle hCrimetarget;
  ActorHandle hCriminal;
  char crimeData[0x40 - 0x10];
  TESForm *pOwnership;
  unsigned iCrimeNumber;
  bool bguardrespond;
  Handle GetRefHandle() const { return hCrimetarget; }
  ActorHandle GetActorHandle() const { return hCriminal; }
};
class AlarmPackage : public TESPackage {
public:
  BSSimpleList<Crime *> Crimes;
};
class MenuTopicManager {
public:
  char events[0x14];
  Handle hSpeaker;
  char timers[0x4c - 0x18];
  bool bMenuOpen;
  Handle GetSpeakerHandle() const { return hSpeaker; }
};
static inline bool HasFlag(Actor *apActor, unsigned bit) {
  unsigned flags;
  memcpy(&flags, apActor->m_uFlags, sizeof(flags));
  return ((flags >> bit) & 1) != 0;
}

static inline bool IsTrespassing(const Actor *actor) { return ((actor->uiFlags >> 12) & 1) != 0; }
class TaskQueueInterface {
public:
  void QueueCallForHelp(Actor *, Crime *);
};
class ExtraDataList {
public:
  TrespassPackage *GetTrespassPackage();
  TESPackage *GetPackageExtra() const;
};

// GetTargReference writes its handle to a result slot and returns that address.
extern Handle *PackageTarget_GetTargReference(const PackageTarget *, Handle *);
extern NiPointer<PlayerCharacter> pPlayer;
extern BSInputEnableManager *BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern Handle hPlayer_2;
extern const float real_3f800000;

// The actor and process calls below pass the receiver as the first argument.
extern void PlayerCharacter_SetEscaping(PlayerCharacter *self, bool abFlag, bool abEscaped);
extern bool AIProcess_GetEndAlarm(const AIProcess *self);
extern void Actor_StopAlarmOnActor(Actor *self);
extern void Actor_StopMoving(Actor *self, float afDecelerationMult);
extern bool Actor_IsInSittingSleepingState(Actor *self, bool abIncludeMount);
extern void AIProcess_SetDefaultHeadTrackTarget(AIProcess *self, Actor *apForActor, TESObjectREFR *apRef);
extern TESActorBase *Actor_GetActorBase(const Actor *self);
extern bool Actor_GetShouldAttackActor(Actor *self, Actor *apActor, char acAttacked);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern void Actor_SetAngryAtPlayer(Actor *self, bool abFlag);
extern bool AIProcess_EnterCombat(AIProcess *self, Actor *apActor, Actor *apTarget, Actor *apAlly);
extern bool Actor_InitiateTresPassPackage(Actor *self, TrespassPackage *apPack);
// SetTarget takes the address of a by-value handle copy.
extern void AIProcess_SetTarget(AIProcess *self, Actor *apActor, Handle *ahRef);
extern void AIProcess_ProcessFollow(AIProcess *self, Actor *apActor, bool abFlag, int aeMovemode, bool abPursuit);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, Actor *apActor, int ainumb);

// The process layout omits methods. Each call passes the receiver first.
// src: PC_PDB_2019 0x140e57da0
void ProcessAlarm_High(AIProcess *process, Actor *apActor) {
  TESPackage *current = process->CurrentPackage.pPackage;
  if (current && current->PackData.cPackType == 0x15) {
    AlarmPackage *package = static_cast<AlarmPackage *>(current);
    bool bFactionAlarm = false;
    Actor *speaker = 0;
    if (package->pPackTarg) {
      Handle handle;
      Handle *result = PackageTarget_GetTargReference(package->pPackTarg, &handle);
      RefPointer sptarget;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*result, sptarget);
      speaker = static_cast<Actor *>(sptarget.m_pObject);
    }
    if (speaker == pPlayer && pPlayer->iJailSentence > 0)
      PlayerCharacter_SetEscaping(pPlayer, true, false);
    if (speaker && speaker->pCurrentProcess) {
      if (AIProcess_GetEndAlarm(speaker->pCurrentProcess)) {
        Actor_StopAlarmOnActor(apActor);
        return;
      }
    }
    if (speaker == pPlayer && !BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(0x40))
      Actor_StopMoving(apActor, real_3f800000);
    bool bAttack = false;
    if (Actor_IsInSittingSleepingState(apActor, false)) {
      InitiateGetUpPackage(apActor);
      return;
    }
    RefPointer spspeaker;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->GetSpeakerHandle(), spspeaker);
    Actor *speakerActor = 0;
    if (spspeaker.m_pObject) {
      if (spspeaker.m_pObject->cFormType == 0x41)
        speakerActor = static_cast<Actor *>(spspeaker.m_pObject);
      if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen && speakerActor && HasFlag(speakerActor, 30)) {
        AIProcess_SetDefaultHeadTrackTarget(process, speakerActor, pPlayer);
        return;
      }
    }
    if (!HasFlag(apActor, 30)) {
      bool bAllowWarn = true;

      for (BSSimpleList<Crime *> *node = &package->Crimes; node;) {
        Crime *crime = node->m_item;
        if (!crime)
          break;
        RefPointer spcrimeRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(crime->GetRefHandle(), spcrimeRef);
        if (!crime->bguardrespond)
          TaskQueueInterface_pInstance->QueueCallForHelp(apActor, crime);
        if (crime->bguardrespond) {
          bAllowWarn = false;
        } else {
          ActorPointer spcrimeAct;
          BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(crime->GetActorHandle(), spcrimeAct);
          int type = crime->ecrime;
          if (static_cast<unsigned>(type) <= 1 && spcrimeAct.m_pObject == pPlayer) {
            TESForm *form = crime->pOwnership;
            TESFaction *faction = 0;
            if (form && form->cFormType == 0xe)
              faction = static_cast<TESFaction *>(form);
            if (type == 1 || apActor->data.pObjectReference == form ||
                (faction && static_cast<float>(Actor_GetActorBase(apActor)->actorData.GetFactionRank(
                                faction, apActor == pPlayer)) > -1.0f))
              bFactionAlarm = true;
          }
        }
        if (!bAttack) {
          if (crime->ecrime > PackageNS::CRIME_TYPE_TRESPASS) {
            if (spcrimeRef.m_pObject == apActor)
              bAttack = true;
          } else if (Actor_GetShouldAttackActor(apActor, speaker, -1)) {
            bAttack = true;
          }
        }
        node = node->m_pkNext;
      }

      if (bAttack) {
        Actor_EndInterruptPackage(apActor, false);
        AIProcess_EnterCombat(process, apActor, speaker, 0);
        return;
      } else if (bAllowWarn) {
        if (bFactionAlarm) {
          if (speaker && HasFlag(speaker, 15)) {
            Actor_EndInterruptPackage(apActor, false);
            Actor_SetAngryAtPlayer(apActor, true);
            AIProcess_EnterCombat(process, apActor, speaker, 0);
            return;
          } else {
            AIProcess_AddToProcedureIndexRunning(process, apActor, 3);
          }
        } else if (speaker && IsTrespassing(speaker)) {
          Actor_EndInterruptPackage(apActor, false);
          TrespassPackage *trespass = speaker->spExtraList.pPtr->GetTrespassPackage();
          if (trespass)
            trespass->ModWarning(0);
          Actor_InitiateTresPassPackage(apActor, trespass);
        } else {
          AIProcess_AddToProcedureIndexRunning(process, apActor, 2);
        }
      } else {
        TESPackage *extra = apActor->spExtraList.pPtr->GetPackageExtra();
        if (speaker != pPlayer && !(extra && extra->PackData.cPackType == 4 &&
                                    extra->IsActorAtLocation(apActor, false, -1.0f, false))) {
          AIProcess_AddToProcedureIndexRunning(process, apActor, 4);
        } else if (speaker == pPlayer && IsTrespassing(speaker)) {
          Handle targetHandle = hPlayer_2;
          AIProcess_SetTarget(process, apActor, &targetHandle);
          AIProcess_ProcessFollow(process, apActor, false, -1, false);
        } else
          AIProcess_AddToProcedureIndexRunning(process, apActor, 4);
      }
    } else {
      AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
    }
  }
}
