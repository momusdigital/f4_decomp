#include "AIProcess.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "types/Calendar.h"
#include "shared/TESDataHandler.h"
#include "types/TESObjectCELL.h"
class PackageSchedule;
class TESPackage;
extern float Calendar_GetHour(Calendar const *self);
extern bool Actor_IsAlarmed(Actor *self);
extern class TESPackage *AIProcess_GetCommandPackage(AIProcess const *self);
enum PROCEDURE { kProcedure55 = 55 };
extern PROCEDURE AIProcess_GetProcedureThatIsRunning(AIProcess const *self);
extern bool TESPackage_GetUnlockDoorsAtEnd(TESPackage *self);
extern bool AIProcess_SetCurrentPackageFromSchedule(AIProcess *self, class Actor *apActor);
extern void AIProcess_ClearTarget_MiddleHigh(AIProcess *self);
extern void TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(TESDataHandler *self,
                          class TESObjectCELL *apPoint1Cell,
                          NiPoint3 const &aPoint1, float afRadius1,
                          NiPoint3 const &aPoint2, float afRadius2,
                          bool (*apfnEnumFunc)(TESObjectREFR *, __int64), __int64 aiEnumData);
extern bool TESPackage_GetUnlockDoorsAtStart(TESPackage *self);
extern bool TESPackage_IsTargetAnActor(TESPackage *self, class Actor *apActor);
extern class TESObjectREFR *TESPackage_GetEscortTargetForPackage(TESPackage *self,
                                          class Actor *apActor,
                                          bool abSkipExistingFollowers);
extern int AIProcess_GetProcedureIndexRunning(AIProcess const *self);
extern bool TESPackage_IsScriptPackage(TESPackage *self);
extern bool TESPackage_GetIsCreated(TESPackage const *self);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern void AIProcess_ClearCurrentDataforProcess(AIProcess *self, class Actor *apActor);
extern void ActorPackage_Clear(ActorPackage *self, class Actor &arActor);
extern bool TESPackage_IsInterruptPackage(TESPackage *self);
extern void AIProcess_SetContinuingPackage(AIProcess *self, bool abContinuing);
extern void AIProcess_SetCurrentPackage(AIProcess *self, class TESPackage *apNewPackage,
                          class Actor *apMob);
extern float PackageSchedule_GetPackageStartTime(PackageSchedule *self);
extern bool TESPackage_GetOncePerDay(TESPackage *self);
// The day is read from al and passed as a byte.
extern char Calendar_GetDay(Calendar const *self);
extern void Actor_SetRunOnceExtraPackage(Actor *self, class TESPackage *apPack,
                          char acDay);
extern bool TESForm_IsCreated(TESForm const *self);
extern bool Actor_GetMoving(Actor const *self);
extern void Actor_UnlockLockDoorsProcedure(Actor *self);
extern void Actor_UpdatePackageStartLocation(Actor *self);
extern class TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *self);
extern void AIProcess_ClearRunOncePackage(AIProcess *self, class Actor &arActor);
extern void Actor_RememberPackageStartLocation(Actor *self);
extern void AIProcess_StartNewPackage(AIProcess *self, class Actor *apActor,
                          class TESPackage *apPack);

struct PackageMethods {
  void *methods[74];
  bool (*IsActorAtLocation)(TESPackage *, Actor *, bool, float, bool);
};
class PackageSchedule {
public:
  signed char month, weekday, day, hour, minute;
  int duration;
};
class TESPackage : public TESForm {
public:
  unsigned packageFlags;
  unsigned char type;
  char data[0x50 - 0x25];
  PackageSchedule schedule;
  char otherData[0xc0 - 0x5c];
  int procedureType;
  bool testFlag(unsigned bit) const { return ((packageFlags >> bit) & 1) != 0; }
  bool atLocation(Actor *actor) {
    return (*reinterpret_cast<PackageMethods **>(this))->IsActorAtLocation(
        this, actor, false, -1.0f, false);
  }
};
struct ActorMethods {
  void *methods[92];
  void *(*GetCurrentScene)(Actor *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Actor *pPlayer_2;
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern const int *Procedure_Action[];
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
namespace AIProcessUtils {
bool UnLockDoorsatLocation(TESObjectREFR *, __int64);
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
// GetCurrentTarget returns the handle through the second argument.
extern ObjectRefHandle *Actor_GetCurrentTarget(Actor *, ObjectRefHandle *);
// CreateHandle receives the result buffer first and the reference second.
extern ObjectRefHandle *BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle *, TESObjectREFR *);
// SetTarget receives a pointer to a copy of the handle in r8.
extern void AIProcess_SetTarget_MiddleHigh(AIProcess *, Actor *, const ObjectRefHandle &);
struct ExtraDataList {
  long uiRefCount;
};
extern void ExtraDataList_dtor(ExtraDataList *);
struct ObjectstoAcquire {
  ObjectRefHandle handle;
  char acquisition[20];
  ExtraDataList *records;
  ~ObjectstoAcquire() {
    ExtraDataList *old = records;
    if (old) {
      unsigned remaining = _InterlockedDecrement(&old->uiRefCount);
      if (!remaining) {
        ExtraDataList_dtor(old);
        MemoryManager::Instance().Deallocate(old, false);
      }
    }
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
typedef BSSimpleList<ObjectstoAcquire *> ObjectListNode;
static inline void clearTarget(AIProcess *process) {
  if (process->pMiddleHigh)
    AIProcess_ClearTarget_MiddleHigh(process);
  else
    process->hTarget.iBits = BSUntypedPointerHandle_21_5_hNull;
}
static inline int procedure(AIProcess *process, const TESPackage *pack) {
  int type = pack->procedureType;
  return Procedure_Action[type][AIProcess_GetProcedureIndexRunning(process)];
}
static __forceinline void unlockDoors(Actor *actor) {
  TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(
      BSTSingletonSDMBase_pinstanceS_TESDataHandler, actor->pParentCell, actor->data.Location, 5000.0f,
      actor->data.Location, 5000.0f,
      &AIProcessUtils::UnLockDoorsatLocation,
      reinterpret_cast<__int64>(actor));
}
static __forceinline void rememberRunOnce(Actor *actor, TESPackage *pack) {
  if (TESPackage_GetOncePerDay(pack))
    Actor_SetRunOnceExtraPackage(actor, pack, Calendar_GetDay(BSTSingletonSDMBase_pinstanceS_Calendar));
}
static __forceinline void releaseNode(ObjectListNode *node) {
  node->m_pkNext = 0;
  node->RemoveAll(0, 0);
  MemoryManager::Instance().Deallocate(node, false);
}
static __forceinline void removeItem(ObjectListNode *head,
                                     ObjectstoAcquire *item) {
  ObjectListNode *next = head->m_pkNext;
  if (!next && !head->m_item)
    return;
  ObjectListNode *node = head;
  ObjectListNode *previous = node;
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item) {
      if (node == head) {
        if (next) {
          head->m_pkNext = next->m_pkNext;
          head->m_item = next->m_item;
          releaseNode(next);
        } else
          head->m_item = 0;
      } else {
        previous->m_pkNext = node->m_pkNext;
        releaseNode(node);
      }
      return;
    }
    previous = node;
  }
}

// The process arrives in rcx. Its shared declaration omits this private method.
// src: PC_PDB_2019 0x140e2f1c0
bool CheckforNewPackage_Priv(AIProcess *process, Actor *apActor, bool abFlag) {
  float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
  TESPackage *old = process->CurrentPackage.pPackage;
  if (!abFlag && Actor_IsAlarmed(apActor))
    return false;
  bool changed = true;
  ActorPackage *running = process->CurrentPackage.pPackage ? &process->CurrentPackage : 0;
  bool continuing =
      running ? (static_cast<unsigned char>(running->iModifiedPackageFlag >> 9) & 1) != 0
              : false;
  if ((apActor->uiFlags & 1) &&
      ((*reinterpret_cast<ActorMethods **>(apActor))->GetCurrentScene(apActor) || (old && old->type == 28)))
    changed = false;
  else if (AIProcess_GetCommandPackage(process) && old == AIProcess_GetCommandPackage(process) &&
           !(process->ucLowProcessFlags & 2) && AIProcess_GetProcedureThatIsRunning(process) != kProcedure55)
    changed = false;
  else {
    if (process->CurrentPackage.pPackage)
      TESPackage_GetUnlockDoorsAtEnd(process->CurrentPackage.pPackage);
    if (!old) {
      changed = true;
      AIProcess_SetCurrentPackageFromSchedule(process, apActor);
      old = process->CurrentPackage.pPackage;
      if (!old)
        changed = false;
      clearTarget(process);
      process->ucLowProcessFlags &= ~1;
    } else {
      if (old->schedule.duration && old->testFlag(2)) {
        changed = false;
        bool timedType = false;
        bool canAdvance = (apActor->pCurrentProcess->ucLowProcessFlags & 2) ||
                          procedure(process, old) == kProcedure55;
        if (!canAdvance) {
          switch (old->type) {
          case 3:
          case 4:
          case 5:
          case 12:
            timedType = true;
            canAdvance = true;
            break;
          }
        }
        if (canAdvance && !abFlag) {
          float end;
          if (old->schedule.hour == -1)
            end = process->CurrentPackage.fPackageStartTime +
                  old->schedule.duration * (1.0f / 60.0f);
          else {
            int duration = old->schedule.duration;
            end = PackageSchedule_GetPackageStartTime(&old->schedule) + duration * (1.0f / 60.0f);
          }
          if (end > 23.0f)
            end -= 23.0f;
          else if (PackageSchedule_GetPackageStartTime(&old->schedule) > hour)
            changed = true;
          if (hour >= end)
            changed = true;
          if (timedType)
            rememberRunOnce(apActor, old);
        }
      } else if (old->testFlag(2) &&
                 (!TESForm_IsCreated(old) || Actor_GetMoving(apActor))) {
        if ((apActor->pCurrentProcess->ucLowProcessFlags & 2) ||
            procedure(process, old) == kProcedure55) {
          rememberRunOnce(apActor, old);
          changed = true;
        } else {
          changed = false;
          // A blocked procedure skips rescheduling even on a forced check.
          goto finish;
        }
      } else if (old->testFlag(1) && !(apActor->m_uFlags[2] & 1)) {
        if (old->atLocation(apActor) || procedure(process, old) == kProcedure55) {
          if (procedure(process, old) == kProcedure55)
            rememberRunOnce(apActor, old);
          changed = true;
        }
      } else
        changed = true;
      if (changed || (abFlag && !TESPackage_IsScriptPackage(old))) {
        if (TESPackage_GetIsCreated(old)) {
          Actor_EndInterruptPackage(apActor, false);
          if (process->CurrentPackage.pPackage && old == process->CurrentPackage.pPackage) {
            AIProcess_ClearCurrentDataforProcess(process, apActor);
            ActorPackage_Clear(&process->CurrentPackage, *apActor);
          }
          old = process->CurrentPackage.pPackage;
        }
        if (!AIProcess_SetCurrentPackageFromSchedule(process, apActor))
          return false;
        if (old == process->CurrentPackage.pPackage ||
            (process->CurrentPackage.pPackage && TESPackage_IsInterruptPackage(process->CurrentPackage.pPackage)))
          changed = false;
        else if (continuing &&
                 pPlayer_2->pParentCell == apActor->pParentCell) {
          if (AIProcess_GetProcedureIndexRunning(process))
            AIProcess_SetContinuingPackage(process, true);
          AIProcess_SetCurrentPackage(process, old, apActor);
          return false;
        }
      }
    }
  }
  if (changed) {
    if (old && process->CurrentPackage.pPackage != old && TESPackage_GetUnlockDoorsAtEnd(old))
      unlockDoors(apActor);
    if (process->CurrentPackage.pPackage && process->CurrentPackage.pPackage != old &&
        TESPackage_GetUnlockDoorsAtStart(process->CurrentPackage.pPackage))
      unlockDoors(apActor);
    ObjectRefHandle currentTarget;
    if (process->CurrentPackage.pPackage &&
        (old != process->CurrentPackage.pPackage ||
         !Actor_GetCurrentTarget(apActor, &currentTarget)->iBits) &&
        TESPackage_IsTargetAnActor(process->CurrentPackage.pPackage, apActor) &&
        process->CurrentPackage.pPackage->type != 0) {
      TESObjectREFR *ref =
          TESPackage_GetEscortTargetForPackage(process->CurrentPackage.pPackage, apActor, false);
      ObjectRefHandle htarg;
      if (ref && !(ref->m_uiRefCount & 1023))
        htarg.iBits = BSUntypedPointerHandle_21_5_hNull;
      else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&htarg, ref);
      if (process->pMiddleHigh) {
        ObjectRefHandle target = htarg;
        AIProcess_SetTarget_MiddleHigh(process, apActor, target);
      } else
        process->hTarget = htarg;
    }
    Actor_UnlockLockDoorsProcedure(apActor);
    process->ucLowProcessFlags &= ~128;
    Actor_UpdatePackageStartLocation(apActor);
    AIProcess_SetContinuingPackage(process, false);
    clearTarget(process);
    TESPackage *runOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(process);
    if (runOnce && runOnce->type != 26 && runOnce->type != 39)
      AIProcess_ClearRunOncePackage(process, *apActor);
    process->ucLowProcessFlags &= ~67;
    AIProcess_ClearCurrentDataforProcess(process, apActor);
    ObjectListNode &list = process->ObjectList;
    while (list.m_pkNext || list.m_item) {
      ObjectstoAcquire *item = list.m_item;
      if (item) {
        // Release the acquisition records before unlinking the list node.
        item->~ObjectstoAcquire();
        ObjectstoAcquire::operator delete(item);
        removeItem(&process->ObjectList, item);
      }
    }
    Actor_RememberPackageStartLocation(apActor);
    AIProcess_StartNewPackage(process, apActor, process->CurrentPackage.pPackage);
    process->ucLowProcessFlags &= ~32;
  }
finish:
  return changed;
}
