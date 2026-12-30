#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/ActorPackageData.h"
#include "enums/DETECTION_PRIORITY.h"
extern const unsigned BSUntypedPointerHandle_21_5_hNull;

class TESObjectCELL;
class TESWorldSpace;
class PackageLocation;
class BSPathingAvoidNodeArray;
struct ReferenceMethods {
    void* preceding[192];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool IsDead(bool notEssential) const {
        return (*reinterpret_cast<ReferenceMethods* const*>(this))->IsDead(this, notEssential);
    }
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
    char eventAndValueComponents[0x88];
    TESObjectCELL* pParentCell;
};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
class TESPackageData;
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor*,bool,float,bool);
    bool IsWaiting() const { return (PackData.iPackFlags >> 16) & 1; }
    struct { unsigned iPackFlags; char parameters[12]; } PackData;
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    const NiPoint3 GetLocationCoord(Actor*);
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;


struct ActorPackage {
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    ObjectHandle hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
    bool TestFlag(unsigned bit) const { return (iModifiedPackageFlag >> bit) & 1; }
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
    bool ProcessFollowOneHour_High(Actor* apActor, bool abInterateIndex) throw();
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    char processingState[0x70];
    ObjectHandle hFollowTarget, hTarget;
};
extern PlayerCharacter* pPlayer_2;
extern int iNumberActorsAllowedToFollowPlayer_uValue_str;
extern const float real_bf800000;
extern class TESPackage * AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern bool PlayerCharacter_IsPlayerFollower(PlayerCharacter *self, class Actor * apActor);
extern int PlayerCharacter_GetNumberOfFollowers(PlayerCharacter *self);
extern void TESPackage_SetWaiting(TESPackage *self, bool abVal);
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor * apActor);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, class Actor * apActor, int ainumb);
extern void TESPackage_SetNeverRun(TESPackage *self, class TESObjectREFR * pref, bool abVal);
extern int PackageLocation_GetLocType(PackageLocation const *self);
extern bool TESPackage_GetIsCreated(TESPackage const *self);
extern void AIProcess_ClearCurrentPackage(AIProcess *self, class Actor & arActor);
extern bool AIProcess_CheckforNewPackage(AIProcess *self, class Actor * apActor, bool abFlag);
extern bool TESObjectCELL_IsActorCellOwner(TESObjectCELL *self, class TESObjectREFR * apActor);
extern bool Actor_RequestLOS(Actor *self, class Actor * apTarget, int aePriority);
extern float TESPackage_GetPackageRadiusActorToRefTarget(TESPackage *self, class Actor * apMobileObject, bool __formal);
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self, class TESObjectREFR const * apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern bool Actor_IsPathing(Actor const *self);
extern class TESWorldSpace * TESPackage_GetLocationWorld(TESPackage *self, class Actor * apActor);
extern class TESObjectCELL * TESPackage_GetLocationCell(TESPackage *self, class Actor * apActor);
extern bool Actor_SetPathfindingGoal_NiPoint3(Actor *self, class NiPoint3 const & aGoalLocation, class TESObjectCELL * apCell, class TESWorldSpace * apWorldSpace, float afTargetRadius, class BSPathingAvoidNodeArray * apAvoidNodes);

// src: PC_PDB_2019 0x140e50090
bool AIProcess::ProcessFollowOneHour_High(Actor* apActor, bool abInterateIndex) throw() {
    TESPackage* package = AIProcess_GetPackageThatIsRunning_2(this);
    if (!package) return false;
    if (package->IsWaiting()) {
        if (PlayerCharacter_IsPlayerFollower(pPlayer_2, apActor)) return false;
        int maxFollowers = iNumberActorsAllowedToFollowPlayer_uValue_str;
        if (PlayerCharacter_GetNumberOfFollowers(pPlayer_2) >= maxFollowers) return false;
        TESPackage_SetWaiting(package, false);
    }
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget) {
        AIProcess_SetTargetForPackage(this, apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
        if (!sptarget) {
            if (abInterateIndex) AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
            return false;
        }
    }
    TESObjectREFR* target = sptarget;
    if (target->IsDeleted() || target->IsDisabled()) {
        if (target->IsDeleted()) TESPackage_SetNeverRun(package, target, true);
        if (abInterateIndex) AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
    } else if (target->IsDead(true)) {
        TESPackage_SetNeverRun(package, target, true);
    } else {
        if (package->pPackLoc && PackageLocation_GetLocType(package->pPackLoc) < 2 &&
            package->IsActorAtLocation(apActor, false, real_bf800000, false)) {
            if (abInterateIndex) AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
            if (TESPackage_GetIsCreated(package)) {
                AIProcess_ClearCurrentPackage(this, *apActor);
                AIProcess_CheckforNewPackage(this, apActor, false);
                return false;
            }
        }
        Actor* targetActor = target->cFormType == 65 ? static_cast<Actor*>(target) : 0;
        if (TESPackage_GetIsCreated(package)) {
            ActorPackage* running = CurrentPackage.pPackage ? &CurrentPackage : 0;
            if (running) {
                TESObjectCELL* cell = apActor->pParentCell;
                if (running->TestFlag(9) && running->TestFlag(0) && cell &&
                    TESObjectCELL_IsActorCellOwner(cell, apActor) && targetActor && Actor_RequestLOS(apActor, targetActor, DETECTION_PRIORITY_NORMAL))
                    return false;
            }
        }
        float radius = TESPackage_GetPackageRadiusActorToRefTarget(package, apActor, false);
        if (TESObjectREFR_GetDistanceSqFromReference(apActor, target, false, false, true) > radius * radius &&
            (target != pPlayer_2 || !Actor_IsPathing(apActor))) {
            Actor_SetPathfindingGoal_NiPoint3(apActor, package->GetLocationCoord(apActor),
                TESPackage_GetLocationCell(package, apActor), TESPackage_GetLocationWorld(package, apActor), radius, 0);
        }
    }
    return false;
}
