#include <string.h>
#include "BSSimpleList.h"
#include "Actor.h"
#include "AIProcess.h"
#include "types/TESPackage.h"
#include "types/AlarmPackage.h"
#include "enums/PackageNS.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  operator T *() const { return m_pObject; }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    if (m_pObject != other.m_pObject) {
      T *old = m_pObject;
      if (other.m_pObject)
        other.m_pObject->IncRefCount();
      m_pObject = other.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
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
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle &aHandle, RefPointer &spSmartPointerOut) {
  unsigned value = aHandle.iBits;
  if (value) {
    unsigned index = value & 0x1fffff;
    unsigned age = value & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != 0;
}

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle &aHandle, RefPointer &spSmartPointerOut);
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

namespace PackageNS {
}

class Crime {
public:
  unsigned iRefCount;
  PackageNS::CRIME_TYPE ecrime;
  Handle hCrimetarget;
  ActorHandle hCriminal;
};

static inline bool HasFlag(Actor *apActor, unsigned bit) {
  unsigned flags;
  memcpy(&flags, apActor->m_uFlags, sizeof(flags));
  return ((flags >> bit) & 1) != 0;
}

// Actor and reference calls pass the receiver first.
extern void Actor_StopAlarmOnActor(Actor *);
extern bool Actor_GetShouldAttackActor(Actor *, Actor *, char);
// These process methods receive the process in the first argument.
extern void AIProcess_ProcessFollow_Low(AIProcess *, Actor *);
extern bool AIProcess_EnterCombat(AIProcess *, Actor *, Actor *, Actor *);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *, Actor *, int);
// The pursuit call passes a zero movement mode in the third argument.
extern void AIProcess_ProcessPursue_Low(AIProcess *, Actor *, int);
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool, bool, bool);
class TESWorldSpace;
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);
extern void Actor_EndInterruptPackage(Actor *, bool);
class PlayerCharacter : public Actor {};
extern NiPointer<PlayerCharacter> pPlayer;

// The package lookup and the alarm flag use the process as the receiver.
// src: PC_PDB_2019 0x140e302e0
void ProcessAlarm_Low(AIProcess *process, Actor *apActor) {
  AlarmPackage *alarm = dynamic_cast<AlarmPackage *>(process->CurrentPackage.pPackage);
  if (alarm) {
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(process->hTarget, sptarget);
    Actor *target = 0;
    if (sptarget.m_pObject) {
      target = sptarget.m_pObject->cFormType == 65 ? static_cast<Actor *>(sptarget.m_pObject) : 0;
    }
    if (target && target->pCurrentProcess->bEndAlarmOnActor) {
      Actor_StopAlarmOnActor(apActor);
    } else {
      NiPointer<Actor> spactor;
      if (!HasFlag(apActor, 30)) {
        bool attack = false;
        BSSimpleList<Crime *> *entry = &alarm->Crimes;
        while (entry && entry->m_item && !attack) {
          Crime *pcrimeRef = entry->m_item;
          const Handle targetHandle = pcrimeRef->hCrimetarget;
          NiPointer<TESObjectREFR> victim;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(targetHandle, victim);
          const ActorHandle actorHandle = pcrimeRef->hCriminal;
          NiPointer<Actor> criminal;
          BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(actorHandle, criminal);
          // The two crime paths each call GetShouldAttackActor.
          if (pcrimeRef->ecrime > PackageNS::CRIME_TYPE_TRESPASS) {
            if (criminal.m_pObject && Actor_GetShouldAttackActor(apActor, criminal.m_pObject, -1))
              attack = true;
          } else if (criminal.m_pObject && Actor_GetShouldAttackActor(apActor, criminal.m_pObject, -1))
            attack = true;
          spactor = criminal;
          entry = entry->m_pkNext;
        }
        if (attack) {
          AIProcess_ProcessFollow_Low(process, apActor);
          AIProcess_EnterCombat(process, apActor, spactor.m_pObject, 0);
          return;
        }
        AIProcess_AddToProcedureIndexRunning(process, apActor, 3);
      } else {
        AIProcess_AddToProcedureIndexRunning(process, apActor, 1);
        AIProcess_ProcessPursue_Low(process, apActor, 0);
        if (TESObjectREFR_GetDistanceSqFromReference(apActor, pPlayer, false, false, true) > 12250000.0f && TESObjectREFR_GetWorldSpace(pPlayer)) {
          TESWorldSpace *world = TESObjectREFR_GetWorldSpace(pPlayer);
          if (world == TESObjectREFR_GetWorldSpace(apActor))
            Actor_EndInterruptPackage(apActor, false);
        }
      }
    }
  }
}
