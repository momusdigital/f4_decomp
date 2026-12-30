// Functions of shared/ai/BGSProcedureUseIdleMarker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <new>
#include <intrin.h>
#include "Actor.h"
#include "AIProcess.h"
#include "types/BGSAIOperationsMeter.h"

// @f4 0x14070a300  shared/ai/BGSProcedureUseIdleMarker.cpp:283
namespace ns_BGSProcedureUseIdleMarkerExecState_StartMoving {
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR;

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &other) : m_pObject(other.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (m_pObject != rhs.m_pObject) {
      T *old = m_pObject;
      if (rhs.m_pObject)
        rhs.m_pObject->IncRefCount();
      m_pObject = rhs.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  NiPointer<T> get() const;
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
  template <class U>
  bool operator==(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits == aRhs.iBits;
  }
  template <class U>
  bool operator!=(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits != aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class TESForm {
public:
  virtual ~TESForm();
  char state[8];
  unsigned formFlags, formID;
  char end[8];
};
class TESBoundObject {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  NiPoint3 angle;
  float scale;
  NiPoint3 location;
  float locationPad;
  TESBoundObject *pObjectReference; // 0xe0
};

extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = rEntry.pObject;
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = BSUntypedPointerHandle_21_5_hNull;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class H> NiPointer<T> BSPointerHandle<T, H>::get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     result);
  return result;
}

struct BSTSmartPointerIntrusiveRefCount;
class BSIntrusiveRefCounted {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  long refCount;
};
class BSPathingSolution : public BSIntrusiveRefCounted {};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  char start[0x48 - 0x10];
  float angle;
  char goalData[8];
  float angleTolerance;
  char goalState[0x83 - 0x58];
  unsigned char flags;
  char requestState[0x140 - 0x84];
};
class PathingRequest : public BSPathingRequest {
public:
  void SetAngleToFace(float heading, float limit) {
    flags &= ~8;
    flags |= 4;
    angle = heading;
    if (limit != FLT_MIN)
      angleTolerance = limit;
  }

public:
  PathingRequest();
};

template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis(1);
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U, Policy> &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  void operator=(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        old->DeleteThis(1);
    }
  }
  void Reset() throw() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      if (_InterlockedDecrement(&old->refCount) == 0)
        old->DeleteThis(1);
    }
  }
};



class BGSProcessContext {
public:
  struct Data {
    Actor *pActor;
  } *pData;
  void SetNodeFailed() throw();
};

class TESIdleForm;

class BGSProcedureUseIdleMarkerExecState {
public:
  void *vtbl;
  void *sinkVtbl;
  bool bNewPackage;          // 0x10
  ObjectRefHandle hActorRef; // 0x14
  ObjectRefHandle hTarget;   // 0x18
  TESIdleForm *pCurrentIdle; // 0x20
  int iPackageIdleNumber;    // 0x28
  BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>
      spPathRequest;          // 0x30
  AITimeStamp AllowIdleTimer; // 0x38
  int PathingFailedCounter;   // 0x3c
  bool bSkipMovement;         // 0x40
protected:
  void ProcessHigh(BGSProcessContext &arContext);
  void UpdateAtTarget(BGSProcessContext &arContext) throw();
  void UpdateMovingToTarget(BGSProcessContext &arContext) throw();
  void StartMoving(BGSProcessContext &arContext);
};

class MemoryManager;
extern bool BGSAIOperationsMeter_CheckAndLogPermissionForPathing(BGSAIOperationsMeter *self);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern void Actor_BuildRequest_TESObjectCELL(Actor *self, void *aspRequest,
                          class NiPoint3 const &aGoalLocation,
                          class TESObjectCELL *apCell,
                          class TESWorldSpace *apWorldSpace,
                          float afTargetRadius,
                          class BSPathingAvoidNodeArray *apAvoidNodes,
                          bool bWalkingExitsOnly);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *self, void *aspPathingRequest);
extern BGSAIOperationsMeter *BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern __declspec(thread) unsigned etMemContextS;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  ~MemoryContext() { etMemContextS = previous; }
};
extern SettingT<GameSettingCollection> fIdleMarkerAngleTolerance;
extern SettingT<GameSettingCollection> fAIMarkerDestinationRadius;
extern float fIdleMarkerAngleTolerance_uValue_str, DEG_TO_RAD_BGSProcedureUseIdleMarker;
// src: PC_PDB_2019 0x14070a300
void BGSProcedureUseIdleMarkerExecState::StartMoving(
    BGSProcessContext &arContext) {
  if (!BGSAIOperationsMeter_CheckAndLogPermissionForPathing(BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter))
    return;
  MemoryContext context(74);
  Actor *actor = arContext.pData->pActor;
  {
    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(hTarget,
                                                                    sptarget);
    if (sptarget.m_pObject) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      void *storage =
          MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                        sizeof(PathingRequest), 0, false);
      spPathRequest = new (storage) PathingRequest;
      typedef BSTSmartPointer<BSPathingRequest,
                              BSTSmartPointerIntrusiveRefCount>
          RequestPtr;
      {
        RequestPtr request(spPathRequest);
        TESObjectREFR *target = sptarget.m_pObject;
        TESObjectCELL *cell = target->parentCell;
        Actor_BuildRequest_TESObjectCELL(actor, &request, target->location, cell,
                      TESObjectREFR_GetWorldSpace(target),
                      fAIMarkerDestinationRadius.uValue.f, 0, false);
      }
      PathingRequest *path = spPathRequest.ptr;
      path->flags &= ~2;
      path->flags |= 1;
      float tolerance = fIdleMarkerAngleTolerance.uValue.f * DEG_TO_RAD_BGSProcedureUseIdleMarker;
      float angle = sptarget.m_pObject->angle.z;
      PathingRequest *request = spPathRequest.ptr;
      request->SetAngleToFace(angle, tolerance);
      {
        RequestPtr goal(spPathRequest);
        Actor_SetPathfindingGoal_BSTSmartPointer(actor, &goal);
      }
      pCurrentIdle = 0;
    }
  }
}
}   // namespace ns_BGSProcedureUseIdleMarkerExecState_StartMoving
