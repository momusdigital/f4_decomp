#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"

class BSHandleRefObject : public NiRefObject {
public:
    void ReleaseHandle() {
        long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xc0 - 0x30];
    NiPoint3 angle;
    unsigned angleAlignment;
    NiPoint3 location;
    TESBoundObject *pObjectReference;
};
class TESBoundObject : public TESForm {};
struct ActorState;
struct ActorStateMethods {
    void (*stateQueries[36])();
    int (*GetState)(ActorState *);
};
struct ActorState { ActorStateMethods *methods; };
class Actor : public TESObjectREFR {
public:
    char actorData[0x128 - sizeof(TESObjectREFR)];
    ActorState state;
};
class TESPackage;
class BSPathingAvoidNodeArray;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  void release() {
    if (m_pObject)
      m_pObject->ReleaseHandle();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->ReleaseHandle();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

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
};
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

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> RefManager;
class AIProcess {
    char processData[0xbc];
    RefHandle hTarget;
    void ProcessUseIdleMarker_High(Actor *, TESObjectREFR *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern float TWOPI_AIProcess_High, fIdleMarkerAngleTolerance_uValue_str, DEG_TO_RAD_AIProcess_High;
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned *, TESObjectREFR *);
extern void AIProcess_SetTarget(AIProcess *, Actor *, const unsigned *);
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor * apActor);
extern bool Actor_DidPathingFail(Actor const *self);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess *self, class Actor * apActor, int ainumb);
extern bool Actor_IsPathing(Actor const *self);
extern class TESPackage * AIProcess_GetPackageThatIsRunning_2(AIProcess *self);
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self, class TESObjectREFR const * apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight);
extern float TESPackage_GetPackageRadiusActorToLocation(TESPackage *self, class Actor * apMobileObject, bool abSecondLoc);
extern int AIProcess_CalculateMoveMode(AIProcess *self, class Actor * apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);
extern void AIProcess_SetActorsAnimation(AIProcess *self, class Actor * apActor, int emovemode, bool abCheckAlwaysRun);
extern bool Actor_RequestRotate(Actor *self, float afTargetAngle, float afAngleTolerance);
extern void AIProcess_ClearAllHeadTrackTargets(AIProcess *self, class Actor * apForActor);
extern bool Actor_SetPathfindingGoalAndAngle_TESObjectREFR(Actor *self, class TESObjectREFR * apReference, float afTargetRadius, float afAngleTolerance, class BSPathingAvoidNodeArray * apAvoidNodes);

// src: PC_PDB_2019 0x140e5d180
void AIProcess::ProcessUseIdleMarker_High(Actor *apActor, TESObjectREFR *apRef)
{
    NiPointer<TESObjectREFR> sptarget;
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (apRef) {
        unsigned handle;
        if (!(apRef->m_uiRefCount & 0x3ff)) handle = BSUntypedPointerHandle_21_5_hNull;
        else BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&handle, apRef);
        AIProcess_SetTarget(this, apActor, &handle);
        RefManager::GetSmartPointer(hTarget, sptarget);
    } else if (!sptarget) {
        AIProcess_SetTargetForPackage(this, apActor);
        RefManager::GetSmartPointer(hTarget, sptarget);
        if (!sptarget || !sptarget->pObjectReference || sptarget->pObjectReference->cFormType != 49)
            goto done;
    }
    if (Actor_DidPathingFail(apActor)) {
        AIProcess_AddToProcedureIndexRunning(this, apActor, -1);
    } else if (Actor_IsPathing(apActor)) {
        TESPackage *package = AIProcess_GetPackageThatIsRunning_2(this);
        float distanceSq = TESObjectREFR_GetDistanceSqFromReference(apActor, apRef, false, false, true);
        int mode = 65;
        bool moving = distanceSq > 4096.0f;
        if (moving) {
            float radius = TESPackage_GetPackageRadiusActorToLocation(package, apActor, false);
            radius *= radius;
            mode = AIProcess_CalculateMoveMode(this, apActor, distanceSq, radius, radius * 4.0f, false, false);
        }
        AIProcess_SetActorsAnimation(this, apActor, mode, moving);
    } else {
        NiPoint3 delta = sptarget->location - apActor->location;
        if (delta.x * delta.x + delta.y * delta.y > 100.0f || fabsf(delta.z) > 100.0f) {
            Actor_SetPathfindingGoalAndAngle_TESObjectREFR(apActor, sptarget, 10.0f, DEG_TO_RAD_AIProcess_High * fIdleMarkerAngleTolerance_uValue_str, 0);
        } else {
            if (sptarget && !Actor_DidPathingFail(apActor) && !apActor->state.methods->GetState(&apActor->state)) {
                float heading = sptarget->angle.z;
                float turn = heading - apActor->angle.z;
                if (turn != 0.0f) {
                    if (turn < 0.0f) turn = turn > -3.14159265f ? -turn : turn + TWOPI_AIProcess_High;
                    else if (turn > 3.14159265f) turn = TWOPI_AIProcess_High - turn;
                }
                if (fabsf(turn) > 0.1f) {
                    Actor_RequestRotate(apActor, heading, DEG_TO_RAD_AIProcess_High * fIdleMarkerAngleTolerance_uValue_str);
                    goto done;
                }
            }
            AIProcess_ClearAllHeadTrackTargets(this, apActor);
        }
    }
done:
    sptarget.release();
}
