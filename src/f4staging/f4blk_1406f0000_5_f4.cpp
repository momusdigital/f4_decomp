// src/f4staging/f4blk_1406f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1406f5ad0
namespace f4m_1406f5ad0 {
class Actor;
class TESObjectCELL;
class TESWorldSpace;
class BSPathingRequest;
class BSActorPathingMessageQueue;
class BGSProcessContext;
struct BSIntrusiveRefCounted {
  unsigned int IncRef() {
    return _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned int DecRef() {
    return _InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount));
  }
  unsigned int uiRefCount;
};

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T *apPtr) { apPtr->IncRef(); }
  static void Release(T *apPtr) {
    if (apPtr->DecRef() == 0)
      apPtr->DeleteThis();
  }
};

template <class T, template <class> class RefManager =
                       BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : _ptr(nullptr) {}
  ~BSTSmartPointer() {
    T *pold = _ptr;
    if (pold)
      RefManager<T>::Release(pold);
  }
  const BSTSmartPointer &operator=(T *apRhs);
  void Assign(T *apRhs) {
    T *pold = _ptr;
    if (apRhs != pold) {
      if (apRhs)
        RefManager<T>::Acquire(apRhs);
      _ptr = apRhs;
      if (pold)
        RefManager<T>::Release(pold);
    }
  }
  void Reset() { Assign(nullptr); }
  operator bool() const { return _ptr != nullptr; }
  T *operator->() const { return _ptr; }
  bool operator!=(const BSTSmartPointer &arRhs) const {
    return _ptr != arRhs._ptr;
  }
  T *_ptr;
};

class ActorState {
public:
  virtual void StateSlot0();
  virtual void StateSlot1();
  virtual void StateSlot2();
  virtual void StateSlot3();
  virtual void StateSlot4();
  virtual void StateSlot5();
  virtual void StateSlot6();
  virtual void StateSlot7();
  virtual void StateSlot8();
  virtual void StateSlot9();
  virtual void StateSlot10();
  virtual void StateSlot11();
  virtual void StateSlot12();
  virtual void StateSlot13();
  virtual void StateSlot14();
  virtual void StateSlot15();
  virtual void StateSlot16();
  virtual void StateSlot17();
  virtual void StateSlot18();
  virtual void StateSlot19();
  virtual void StateSlot20();
  virtual void StateSlot21();
  virtual void StateSlot22();
  virtual void StateSlot23();
  virtual void StateSlot24();
  virtual void StateSlot25();
  virtual void StateSlot26();
  virtual void StateSlot27();
  virtual void StateSlot28();
  virtual void StateSlot29();
  virtual void StateSlot30();
  virtual void StateSlot31();
  virtual void StateSlot32();
  virtual void StateSlot33();
  virtual void StateSlot34();
  virtual void StateSlot35();
  virtual unsigned GetSitSleepState() const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceData[0xb8 - 0x20];
  TESObjectCELL *parentCell;
  char extraData[0x128 - 0xc0];
};
class Actor : public TESObjectREFR, public ActorState {
public:
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual void Slot107();
  virtual void Slot108();
  virtual void Slot109();
  virtual void Slot110();
  virtual void Slot111();
  virtual void Slot112();
  virtual void Slot113();
  virtual void Slot114();
  virtual void Slot115();
  virtual void Slot116();
  virtual void Slot117();
  virtual void Slot118();
  virtual void Slot119();
  virtual void Slot120();
  virtual void Slot121();
  virtual void Slot122();
  virtual void Slot123();
  virtual void Slot124();
  virtual void Slot125();
  virtual void Slot126();
  virtual void Slot127();
  virtual void Slot128();
  virtual void Slot129();
  virtual void Slot130();
  virtual void Slot131();
  virtual void Slot132();
  virtual void Slot133();
  virtual void Slot134();
  virtual void Slot135();
  virtual void Slot136();
  virtual void Slot137();
  virtual void Slot138();
  virtual void Slot139();
  virtual void Slot140();
  virtual void Slot141();
  virtual void Slot142();
  virtual void Slot143();
  virtual void Slot144();
  virtual void Slot145();
  virtual void Slot146();
  virtual void Slot147();
  virtual void Slot148();
  virtual void Slot149();
  virtual void Slot150();
  virtual void Slot151();
  virtual void Slot152();
  virtual void Slot153();
  virtual void Slot154();
  virtual void Slot155();
  virtual void Slot156();
  virtual void Slot157();
  virtual void Slot158();
  virtual void Slot159();
  virtual void Slot160();
  virtual void Slot161();
  virtual void Slot162();
  virtual void Slot163();
  virtual void Slot164();
  virtual void Slot165();
  virtual void Slot166();
  virtual void Slot167();
  virtual void Slot168();
  virtual void Slot169();
  virtual void Slot170();
  virtual void Slot171();
  virtual void Slot172();
  virtual void Slot173();
  virtual void Slot174();
  virtual void Slot175();
  virtual void Slot176();
  virtual void Slot177();
  virtual void Slot178();
  virtual void Slot179();
  virtual void Slot180();
  virtual void Slot181();
  virtual void Slot182();
  virtual void Slot183();
  virtual void Slot184();
  virtual void Slot185();
  virtual void Slot186();
  virtual void Slot187();
  virtual void Slot188();
  virtual void Slot189();
  virtual void Slot190();
  virtual void Slot191();
  virtual void Slot192();
  virtual void Slot193();
  virtual void Slot194();
  virtual void Slot195();
  virtual void Slot196();
  virtual void Slot197();
  virtual void Slot198();
  virtual float GetHeading() const;
  void StopInteractingQuick(bool, bool, bool);
  void WarpTo(const NiPoint3 &, float, float, TESObjectCELL *, TESWorldSpace *, bool, bool, bool);
};
struct BGSProcessParams { Actor &rProcessingActor; };
class BGSProcessContext { public: BGSProcessParams &rParams; };
class TES { public: bool IsCellLoaded(TESObjectCELL *, bool); };
extern TES *DAT_145aa4288;
class IAIWorldLocation {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual float GetOrientation() const;
  virtual const NiPoint3 &GetLocationCoord() const;
  virtual TESObjectCELL *GetParentCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
  virtual float GetOuterBoundRadius() const;
  virtual void Slot11(); virtual void Slot12();
  virtual bool GetPathingShouldOrientAtEnd() const;
};
struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  void DeleteThis() { delete this; }
  unsigned int IncRef() { return RefCount.IncRef(); }
  unsigned int DecRef() { return RefCount.DecRef(); }
  BSIntrusiveRefCounted RefCount;
  char startData[0x48 - 0xc];
  BSPathingGoal Goal;
  char requestAttributes[0x140 - 0x98];
};
extern void *FUN_1400030d0(size_t);
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  static void *operator new(size_t size) { return FUN_1400030d0(size); }
};
extern void *FUN_14000da30(BSActorPathingMessageQueue *self, unsigned int arg0);
class BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
public:
  void DeleteThis() { FUN_14000da30(this, 1); }
};

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned int uiPrevious;
  MemoryContextScope(unsigned int auiContext) : uiPrevious(DAT_146a8c9c0) {
    DAT_146a8c9c0 = auiContext;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
};

template <class T> inline T NiMax(T a, T b) { return a > b ? a : b; }
extern bool FUN_140dae8e0(Actor const *self,
                          BSTSmartPointer<BSPathingRequest> &aspRetRequest);
extern bool FUN_140daf7e0(Actor const *self);
extern bool FUN_140daf800(Actor const *self);
class BSPathingAvoidNodeArray;
extern void FUN_140daf050(Actor *self,
                          const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          NiPoint3 const &aGoalLocation, TESObjectCELL *apCell,
                          TESWorldSpace *apWorldSpace, float afTargetRadius,
                          BSPathingAvoidNodeArray *apAvoidNodes,
                          bool bWalkingExitsOnly);
extern bool FUN_140dae310(Actor *self,
                          const BSTSmartPointer<BSPathingRequest> &aspRequest);
template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
struct SandBoxTarget;
struct SandboxFurnitureInfo;
class PackageTarget;
extern const float DAT_14302e5b4;
class BGSProcedureSandboxExecState {
public:
  virtual ~BGSProcedureSandboxExecState();
  int eState;
  BSTArray<SandBoxTarget> PotentialTargets;
  BSTArray<SandboxFurnitureInfo> PotentialFurnitures;
  const IAIWorldLocation *pLocation;
  const PackageTarget *pAllowedTargets;
  BSTSmartPointer<BSPathingRequest> spPathRequest;
  BSTSmartPointer<BSActorPathingMessageQueue> spPathToFurnitureQueue;
  int iNumPendingPathRequests;
private:
  void ReleaseReservations();
protected:
  bool UpdateIsActorAtLocation(Actor &);
  bool MoveToNextLocation(Actor &);
  void ProcessLow(BGSProcessContext &);
};

// src: PC_PDB_2019 0x1406f5ad0
void BGSProcedureSandboxExecState::ProcessLow(BGSProcessContext &arContext) {
  Actor &actor = arContext.rParams.rProcessingActor;
  if (spPathRequest) {
    BSTSmartPointer<BSPathingRequest> spcurrentRequest;
    FUN_140dae8e0(&actor, spcurrentRequest);
    if ((spPathRequest != spcurrentRequest || !FUN_140daf800(&actor)) && !FUN_140daf7e0(&actor))
      spPathRequest.Reset();
  }
  switch (eState) {
    case 0:
      if (!FUN_140daf800(&actor)) eState = 1;
      break;
    case 1:
    case 2:
      eState = 3;
    case 3:
      if (pLocation && !spPathRequest) {
        float radius = NiMax(pLocation->GetOuterBoundRadius(), DAT_14302e5b4);
        if (!UpdateIsActorAtLocation(actor)) {
          if (actor.GetSitSleepState())
            actor.StopInteractingQuick(true, true, true);
          ReleaseReservations();
          MoveToNextLocation(actor);
          TESObjectCELL *parent = actor.parentCell;
          TESObjectCELL *cell = pLocation->GetParentCell();
          if (parent && parent == cell && !DAT_145aa4288->IsCellLoaded(parent, false)) {
            float heading = pLocation->GetPathingShouldOrientAtEnd() ? pLocation->GetOrientation() : actor.GetHeading();
            actor.WarpTo(pLocation->GetLocationCoord(), heading, 0.0f, cell, pLocation->GetWorldSpace(), false, false, false);
          } else {
            MemoryContextScope context(0x4a);
            spPathRequest = new PathingRequest;
            FUN_140daf050(&actor, spPathRequest, pLocation->GetLocationCoord(), pLocation->GetParentCell(), pLocation->GetWorldSpace(), radius, 0, false);
            BSPathingLocation &goal = spPathRequest->Goal.Location;
            goal.uiClientData &= ~1;
            goal.uiClientData |= 2;
            FUN_140dae310(&actor, spPathRequest);
          }
        }
      }
      break;
    case 4:
      spPathToFurnitureQueue.Reset();
      iNumPendingPathRequests = 0;
      eState = 2;
      break;
  }
}
}   // namespace f4m_1406f5ad0
