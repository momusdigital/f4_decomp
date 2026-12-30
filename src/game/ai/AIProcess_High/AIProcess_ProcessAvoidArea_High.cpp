#include "NiPoint3.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorCause.h"
#include "types/BGSScene.h"

struct PathingRefCounted {
  virtual ~PathingRefCounted() throw();
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() {
    if (_InterlockedDecrement(&uiRefCount) == 0)
      delete this;
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(T *p = 0) throw() : ptr(p) {
    if (p)
      p->Inc();
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old)
      old->Dec();
  }
  __forceinline void Set(T *p) throw() {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  template <class U> void operator=(const BSTSmartPointer<U> &other) {
    T *old = ptr;
    if (other.ptr)
      other.ptr->Inc();
    ptr = other.ptr;
    if (old)
      old->Dec();
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U> &other) : ptr(other.ptr) {
    if (other.ptr)
      other.ptr->Inc();
  }
  T *operator->() const { return ptr; }
};
struct IMovementParameters : PathingRefCounted {};

class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void ClearAlternateTangent() { uiClientData &= ~2; }
  void MarkStartTangent() { uiClientData |= 1; }
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSPathingStart {
  BSPathingLocation Location;
  float fHeading;
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char data = Location.uiClientData;
    Location = loc;
    Location.uiClientData = data;
  }
  void SetHeading(float angle) {
    fHeading = angle;
    Location.ClearAlternateTangent();
    Location.MarkStartTangent();
  }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingActorAttributes {
  char dimensionsAndLockData[0x18];
  union {
    unsigned uiData;
    struct {
      unsigned otherFlags : 2, avoidActors : 1, avoidArea : 1, highFlags : 28;
    };
  };
  unsigned char ucTraversalFlags;
};
struct BSPathingRequest : PathingRefCounted {
  BSPathingStart Start;
  BSPathingGoal Goal;
  char restrictionsAndSearch[0xc0 - 0x98];
  BSPathingActorAttributes ActorAttributes;
  char ActorAvoidanceParameters[0x20];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderAndIdle[0x140 - 0x108];
};
#include "MemoryManager.h"
class PathingRequest : public BSPathingRequest {};
class PathingRequestFlee : public PathingRequest {
public:
  static void *operator new(size_t n) throw() {
    return MemoryManager::Instance().Allocate(n, 0, false);
  }
  PathingRequestFlee() throw();
  float fFleeDistance;
};
class Actor;
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;

#include "NiRefObject.h"
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned v = 0) { value = v; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() {
    unsigned n = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(n & 0x3ff))
      DeleteThis();
  }
};
class BGSLocation;
class TESTopicInfo;
class TESPackage;
class DialogueResponse;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void DecRefCount() { Release(); }
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
  virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo *);
  virtual void AddDynamicIdleCRC(unsigned);
  virtual void GetPreviousDynamicIdleCRCS(unsigned *, unsigned) const;
  virtual bool GetFullLODRef() const;
  virtual void SetFullLODRef(bool);
  virtual BGSAnimationSequencer *GetSequencer() const;
  virtual bool QCanUpdateSync() const;
  virtual bool GetAllowPromoteToPersistent() const;
  virtual bool DoesFloat() const;
  virtual TESPackage *CheckForCurrentAliasPackage();
  virtual BGSScene *GetCurrentScene() const;
  virtual void SetCurrentScene(BGSScene *);
  virtual bool UpdateInDialogue(DialogueResponse *, bool);
  virtual BGSDialogueBranch *GetExclusiveBranch() const;
  virtual void SetExclusiveBranch(BGSDialogueBranch *);
  virtual void StopCurrentDialogue(bool);
  virtual void FadeCurrentDialogue();
  virtual void PauseCurrentDialogue();
  virtual void ResumeCurrentDialogue();
  virtual void SetActorCause(ActorCause *);
  virtual ActorCause *GetActorCause() const;
  virtual float GetActorWidthOrRefDiameter() const;
  virtual float GetActorHeightOrRefBound() const;
  virtual NiPoint3 GetStartingAngle();
  virtual NiPoint3 GetStartingLocation();
  virtual void SetStartingPosition(const NiPoint3 &);
  virtual void UpdateRefLight(float);

  bool OutsideRadius(const TESObjectREFR *other, float radius) const {
    return GetDistanceSqFromReference(other, false, false, true) >=
           radius * radius;
  }
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  void Assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
};

class TESRace : public TESForm {
public:
  char raceData[0x1a0 - 0x20];
  unsigned dataFlags;
  bool HasFlag(unsigned bit) const { return (dataFlags >> bit) & 1; }
};
struct BSPathingSolution : PathingRefCounted {};
class Actor : public TESObjectREFR {
public:
  // Remaining inherited virtual slots preceding GetHeading.
  virtual void ActorSlot109();
  virtual void ActorSlot110();
  virtual void ActorSlot111();
  virtual void ActorSlot112();
  virtual void ActorSlot113();
  virtual void ActorSlot114();
  virtual void ActorSlot115();
  virtual void ActorSlot116();
  virtual void ActorSlot117();
  virtual void ActorSlot118();
  virtual void ActorSlot119();
  virtual void ActorSlot120();
  virtual void ActorSlot121();
  virtual void ActorSlot122();
  virtual void ActorSlot123();
  virtual void ActorSlot124();
  virtual void ActorSlot125();
  virtual void ActorSlot126();
  virtual void ActorSlot127();
  virtual void ActorSlot128();
  virtual void ActorSlot129();
  virtual void ActorSlot130();
  virtual void ActorSlot131();
  virtual void ActorSlot132();
  virtual void ActorSlot133();
  virtual void ActorSlot134();
  virtual void ActorSlot135();
  virtual void ActorSlot136();
  virtual void ActorSlot137();
  virtual void ActorSlot138();
  virtual void ActorSlot139();
  virtual void ActorSlot140();
  virtual void ActorSlot141();
  virtual void ActorSlot142();
  virtual void ActorSlot143();
  virtual void ActorSlot144();
  virtual void ActorSlot145();
  virtual void ActorSlot146();
  virtual void ActorSlot147();
  virtual void ActorSlot148();
  virtual void ActorSlot149();
  virtual void ActorSlot150();
  virtual void ActorSlot151();
  virtual void ActorSlot152();
  virtual void ActorSlot153();
  virtual void ActorSlot154();
  virtual void ActorSlot155();
  virtual void ActorSlot156();
  virtual void ActorSlot157();
  virtual void ActorSlot158();
  virtual void ActorSlot159();
  virtual void ActorSlot160();
  virtual void ActorSlot161();
  virtual void ActorSlot162();
  virtual void ActorSlot163();
  virtual void ActorSlot164();
  virtual void ActorSlot165();
  virtual void ActorSlot166();
  virtual void ActorSlot167();
  virtual void ActorSlot168();
  virtual void ActorSlot169();
  virtual void ActorSlot170();
  virtual void ActorSlot171();
  virtual void ActorSlot172();
  virtual void ActorSlot173();
  virtual void ActorSlot174();
  virtual void ActorSlot175();
  virtual void ActorSlot176();
  virtual void ActorSlot177();
  virtual void ActorSlot178();
  virtual void ActorSlot179();
  virtual void ActorSlot180();
  virtual void ActorSlot181();
  virtual void ActorSlot182();
  virtual void ActorSlot183();
  virtual void ActorSlot184();
  virtual void ActorSlot185();
  virtual void ActorSlot186();
  virtual void ActorSlot187();
  virtual void ActorSlot188();
  virtual void ActorSlot189();
  virtual void ActorSlot190();
  virtual void ActorSlot191();
  virtual void ActorSlot192();
  virtual void ActorSlot193();
  virtual void ActorSlot194();
  virtual void ActorSlot195();
  virtual void ActorSlot196();
  virtual void ActorSlot197();
  virtual void ActorSlot198();
  virtual float GetHeading() const;
  char actorState[0x418 - 0x30];
  TESRace *pRace;
  void ClearLookAtTarget();
  unsigned char GetTraversalFlags() const;
  void SetLookAtTarget(float, float, float, float);
};
extern bool Actor_IsPathing(const Actor *), Actor_DidPathingFail(const Actor *);
extern bool Actor_GetCurrentPathingRequest(const Actor *, BSTSmartPointer<BSPathingSolution> &);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor *, const BSTSmartPointer<BSPathingRequest> &);
struct HighProcessData {
  char highState[0x2d8];
  float fAvoidWaitTimer;
  char pathingState[0x4d0 - 0x2dc];
  BSTSmartPointer<PathingRequest> spRequest;
};
extern float fAvoidPlayerDistance_uValue_str, appTimer_fDelta;
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char targets[0xbc - 0x18];
  RefHandle hTarget;
  void AddToProcedureIndexRunning(Actor *, int);
  bool SetTargetForPackage(Actor *);

private:
  void WaitForAvoidance(Actor *actor) {
    if (!(pHigh->fAvoidWaitTimer > 0)) {
      AddToProcedureIndexRunning(actor, 1);
      actor->ClearLookAtTarget();
    } else
      pHigh->fAvoidWaitTimer -= appTimer_fDelta;
  }
  void ProcessAvoidArea_High(Actor *apActor);
};
// src: PC_PDB_2019 0x140e5b800
void AIProcess::ProcessAvoidArea_High(Actor *apActor) {
  NiPointer<TESObjectREFR> sptarget;
  typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
  Handles::GetSmartPointer(hTarget, sptarget);
  if (sptarget.ptr && sptarget.ptr->OutsideRadius(apActor, fAvoidPlayerDistance_uValue_str)) {
    if (!Actor_IsPathing(apActor) || Actor_DidPathingFail(apActor))
      WaitForAvoidance(apActor);
  } else {
    SetTargetForPackage(apActor);
    Handles::GetSmartPointer(hTarget, sptarget);
    BSTSmartPointer<BSPathingSolution> spcurrentrequest;
    Actor_GetCurrentPathingRequest(apActor, spcurrentrequest);
    if (sptarget.ptr &&
        pHigh->spRequest.ptr !=
            static_cast<PathingRefCounted *>(spcurrentrequest.ptr)) {
      BSTSmartPointer<PathingRequestFlee> request(new PathingRequestFlee);
      pHigh->spRequest = request;
      request->ActorAttributes.ucTraversalFlags = apActor->GetTraversalFlags();
      request->Start.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor));
      request->Start.SetHeading(apActor->GetHeading());
      request->ActorAttributes.avoidActors = !apActor->pRace->HasFlag(20);
      request->ActorAttributes.avoidArea = 1;
      request->Goal.fGoalRadius = 20.0f;
      request->fFleeDistance = 50.0f;
      request->Goal.Location.uiFlags |= 2;
      request->spDefaultParameters.Set(0);
      apActor->SetLookAtTarget(apActor->GetHeading(), FLT_MIN, 1.0f, 1.0f);
      Actor_SetPathfindingGoal_BSTSmartPointer(apActor, pHigh->spRequest);
    } else
      WaitForAvoidance(apActor);
  }
}
