// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <float.h>
#include "shared/BSTTuple3.h"
#include "BSPointerHandle.h"

// @f4 0x1411f8180  game/ai/combat/CombatPathUtilities.cpp:252
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_CombatPathUtilities_CreateFollowPath {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS

class Actor;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : iBits(h.iBits) {}
  unsigned iBits;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class Actor {
public:
  float GetRadius() const;
  ActorHandle GetActorHandle();
  float GetPathingRadius() const;
};
template <class T> class CombatFlagsT {
public:
  CombatFlagsT(T f = 0) : Flags(f) {}
  T Flags;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  BSTArray(const BSTArray &);
  ~BSTArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  void Destroy() {
    BSPathingSolution_dtor(this);
    MemoryManager::Instance().Deallocate(this, false);
  }
};
class CombatPathingSolution {
public:
  BSPathingSolution *spPath;
  float fPosition;
  CombatPathingSolution() : spPath(0), fPosition(0) {}
  CombatPathingSolution(const CombatPathingSolution &other)
      : spPath(other.spPath) {
    if (other.spPath)
      _InterlockedIncrement(&other.spPath->refCount);
    fPosition = other.fPosition;
  }
  ~CombatPathingSolution() {
    BSPathingSolution *path = spPath;
    if (path && !_InterlockedDecrement(&path->refCount))
      path->Destroy();
  }
};
class BSNavmesh;
class BSFastNavmeshTriHandle {
public:
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &other)
      : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
};
class BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
public:
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &other)
      : BSFastNavmeshTriHandle(other),
        Location(other.Location.x, other.Location.y, other.Location.z) {}
  NiPoint3 Location;
};
class CombatNavmeshSearch;
class CombatPathingGoalPolicyFollow {
public:
  CombatNavmeshSearch *pSearch;
  BSFastNavmeshTriLocation Goal;
  ActorHandle hTarget;
  float fTargetAimHeading, fTargetRadius, fDistance;
  BSTArray<BSTTuple3<unsigned, float, NiPoint3>, BSTArrayHeapAllocator>
      GoalLocationArray;
  unsigned uiDesiredGoalIndex, uiCurrentGoalIndex;
  CombatPathingSolution TargetPath;
  CombatPathingGoalPolicyFollow(Actor &target, float distance)
      : pSearch(0), hTarget(target.GetActorHandle()), fTargetAimHeading(0),
        fTargetRadius(target.GetPathingRadius()), fDistance(distance),
        uiDesiredGoalIndex(-1), uiCurrentGoalIndex(-1) {}
};
class CombatPathingRequest {
public:
  virtual ~CombatPathingRequest();
  long refCount;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *pSearch;
  CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pSearch(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
        bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
};
class CombatRequestOwner {
public:
  CombatPathingRequest *spRequest;
  CombatRequestOwner() : spRequest(0) {}
  ~CombatRequestOwner() {
    CombatPathingRequest *request = spRequest;
    if (request && !_InterlockedDecrement(&request->refCount))
      delete request;
  }
};
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatRequestOwner {
public:
  Goal GoalData;
  Search SearchData;
  CombatPathRequestGeneric(const Goal &goal, const Search &search)
      : GoalData(goal), SearchData(search) {}
  ~CombatPathRequestGeneric() {}
};
struct AITimer {
  AITimer() : start(-FLT_MAX), end(-FLT_MAX) {}
  float start, end;
};
class TESForm;
class TESObjectREFR;
class CombatPath;
struct BGSWorldLocation {
  NiPoint3 Point;
  TESForm *pSpace;
};
class CombatPathDestinationLocation {
public:
  BGSWorldLocation Destination;
  float fRadius;
};
class CombatPathDestinationRef : public CombatPathDestinationLocation {
public:
  virtual unsigned Update(CombatPath *);
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;
  AITimer UpdateRefTimer;
};
class CombatPathDestinationActor : public CombatPathDestinationRef {
public:
  float fHeight;
};
class CombatPathDestinationFollowActor : public CombatPathDestinationActor {
public:
  CombatPathDestinationFollowActor(Actor *, float);
  float fAimHeading;
};
class BSPathingRequest {
public:
  char requestState[0x13a];
  bool bDisablePathEndIdle;
};
class __declspec(novtable) CombatObject : public NiRefObject {
public:
  CombatObject() {
    m_uiRefCount = 0;
    _InterlockedIncrement(reinterpret_cast<long *>(&ms_uiObjects));
  }
};
class __declspec(novtable) CombatPathController : public CombatObject {
public:
  CombatPathController() : spNextController(0) {}
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  CombatPathController *spNextController;
};
class CombatAimController;
class CombatFollowTargetPathController : public CombatPathController {
public:
  virtual ~CombatFollowTargetPathController();
  CombatFollowTargetPathController(ActorHandle target, float distance,
                                   CombatFlagsT<int> flags)
      : hTarget(target), fDistance(distance), spAimController(0), Flags(flags) {
  }
  ActorHandle hTarget;
  float fDistance;
  AITimer UpdateTimer;
  CombatAimController *spAimController;
  CombatFlagsT<int> Flags;
};
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(class BGSSaveGameBuffer *) const;
  virtual void LoadGame(class BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void Slot8();
  virtual bool GetPathDestination(class BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void Slot13();
  virtual void Slot14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void GetPathRequest();
  virtual BSPathingRequest *GetPathingRequest() const;
  void AddPathController(CombatPathController *);
};
extern SettingT<GameSettingCollection> fCombatFollowTargetAccelerationMult;
extern SettingT<GameSettingCollection> fCombatFollowTargetDecelerationMult;
class CombatPathUtilities {
public:
  template <class Goal, class Search, class Destination>
  static inline CombatPath *CreateGenericPath(Actor *actor, const Goal &goal,
                                              const Search &search,
                                              const Destination &destination,
                                              CombatFlagsT<__int64> flags) {
    return CreateCombatPath(
        actor, CombatPathRequestGeneric<Goal, Search>(goal, search),
        destination, flags);
  }
  static CombatPath *CreateFollowPath(Actor *, Actor *, float,
                                      CombatFlagsT<__int64>);

protected:
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *, const Request &,
                                      const Destination &,
                                      CombatFlagsT<__int64>);
};
// src: PC_PDB_2019 0x1411f8180
CombatPath *
CombatPathUtilities::CreateFollowPath(Actor *apActor, Actor *apTarget,
                                      float afDistance,
                                      CombatFlagsT<__int64> aParameters) {
  float distance = apTarget->GetRadius() + (apActor->GetRadius() + afDistance);
  const CombatFlagsT<__int64> &parameters =
      CombatFlagsT<__int64>(aParameters.Flags | 0x20408);
  CombatPath *path = CreateGenericPath(
      apActor, CombatPathingGoalPolicyFollow(*apTarget, distance),
      CombatPathingSearchPolicyStandard(),
      CombatPathDestinationFollowActor(apTarget, distance), parameters);
  path->SetAccelerationDecelerationMult(
      fCombatFollowTargetAccelerationMult.uValue.f,
      fCombatFollowTargetDecelerationMult.uValue.f);
  path->GetPathingRequest()->bDisablePathEndIdle = true;
  path->AddPathController(new CombatFollowTargetPathController(
      apTarget->GetActorHandle(), distance, 0));
  return path;
}
}   // namespace ns_CombatPathUtilities_CreateFollowPath
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")
