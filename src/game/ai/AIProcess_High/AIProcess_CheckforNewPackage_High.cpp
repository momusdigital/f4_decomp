#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "types/ActorPackageData.h"

class Actor;
class AIProcess;
class Calendar;
class TESNPC;
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  signed char cPackType;
};
struct ActorPackage {
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  ActorPackageData* pData;
  unsigned hTarget;
  int iCurrentProcedureIndex;
  float fPackageStartTime;
  unsigned iModifiedPackageFlag;
  unsigned short iModifiedInterruptFlag;
  unsigned char ucActorPackageFlags, ucPreferredSpeed;
  bool HasFlag(unsigned bit) const {
    return ((iModifiedPackageFlag >> bit) & 1) != 0;
  }
};
struct MiddleLowProcessData {
  int iHourPackageEvaluated;
};
struct MiddleHighProcessData;
class IAIWorldLocation;
struct HighProcessData {
  char movementData[0x70];
  const IAIWorldLocation* pSandBoxLocation;
  char animationData[0x378 - 0x78];
  float fPackageEvalTimer, fActionTimer, fProcedureEvalTimer;
  char commandState[0x55c - 0x384];
  int eCommandType;
};
struct ActorState {
  struct Methods {
    void *actorStateMethods[36];
    unsigned (*DoGetSitSleepState)(const ActorState *);
  } *methods;
};
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class Actor {
public:
  struct Methods {
    void *referenceAndActorMethods[254];
    bool (*IsInCombat)(const Actor *);
  } *methods;
  char referenceState[0x128 - 8];
  ActorState state;
  char processState[0x380 - 0x130];
  ObjectRefHandle hMyKiller;
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRef();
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

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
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

class AIProcess {
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  ActorPackage CurrentPackage;
  const ActorPackage *GetPackageData() const {
    return CurrentPackage.pPackage ? &CurrentPackage : 0;
  }
  bool CheckforNewPackage_High(Actor *apActor, bool abFlag) throw();
};
extern Calendar *BSTSingletonSDMBase_pinstanceS_Calendar;
extern float fEvaluatePackageTimer_uValue_str, appTimer_fDelta;
extern TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *);
extern bool AIProcess_GetEndIdlesPlayed(const AIProcess *);
extern void AIProcess_ClearRunOncePackage(AIProcess *, Actor &);
extern float Calendar_GetHour(const Calendar *);
extern bool Actor_IsIgnoringCombat(const Actor *);

extern TESNPC *Actor_GetNPC(const Actor *);
extern TESPackage *TESNPC_ComputeEnterCombatOverrideInteruptPackage(TESNPC *, Actor *);
extern void AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(AIProcess *, Actor &, TESPackage &, TESObjectREFR *);
extern bool AIProcess_CheckforNewPackage_Priv(AIProcess *, Actor *, bool);
extern void MiddleHighUtil_ClearShootingAction(MiddleHighProcessData &, Actor &);
extern void Actor_RememberPackageStartLocation(Actor *);
extern void Actor_EquipBestWeapon(Actor *);

// src: PC_PDB_2019 0x140e54780
bool AIProcess::CheckforNewPackage_High(Actor *apActor, bool abFlag) throw() {
  const ActorPackage *oldPackage = GetPackageData();
  bool wasFlagged = false;
  if (oldPackage)
    wasFlagged = oldPackage->HasFlag(21);
  bool changed = false;
  if ((!pHigh || !pHigh->eCommandType) && apActor) {
    switch (apActor->state.methods->DoGetSitSleepState(&apActor->state)) {
    case 0:
    case 3:
    case 7:
      break;
    default:
      return false;
    }
    if ((AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this) && !abFlag) || AIProcess_GetEndIdlesPlayed(this))
      return false;
    if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this)) {
      int type = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this)->cPackType;
      if (type != 26 && type != 39)
        AIProcess_ClearRunOncePackage(this, *apActor);
    }
    float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    if (abFlag || !CurrentPackage.pPackage ||
        pHigh->fPackageEvalTimer <= 0.0f ||
        pMiddleLow->iHourPackageEvaluated != static_cast<int>(hour)) {
      if (apActor->methods->IsInCombat(apActor) && !Actor_IsIgnoringCombat(apActor)) {
        const ObjectRefHandle handle(apActor->hMyKiller);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR,
                                        HandleManager>::GetSmartPointer(handle,
                                                                        spref);
        TESPackage *package = TESNPC_ComputeEnterCombatOverrideInteruptPackage(Actor_GetNPC(apActor), apActor);
        if (package && package != CurrentPackage.pPackage)
          AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(this, *apActor, *package, spref.m_pObject);
      }
      changed = AIProcess_CheckforNewPackage_Priv(this, apActor, abFlag);
      pMiddleLow->iHourPackageEvaluated = static_cast<int>(hour);
      pHigh->fPackageEvalTimer = fEvaluatePackageTimer_uValue_str;
    }
    pHigh->fPackageEvalTimer -= appTimer_fDelta;
    pHigh->fProcedureEvalTimer -= appTimer_fDelta;
    if (changed) {
      TESPackage *runOnce = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
      if (runOnce && runOnce->cPackType != 26 && runOnce->cPackType != 39)
        AIProcess_ClearRunOncePackage(this, *apActor);
      MiddleHighUtil_ClearShootingAction(*pMiddleHigh, *apActor);
      Actor_RememberPackageStartLocation(apActor);
      pHigh->pSandBoxLocation = 0;
      const ActorPackage *package = GetPackageData();
      if (wasFlagged && package && !package->HasFlag(21))
        Actor_EquipBestWeapon(apActor);
    }
  }
  return changed;
}
