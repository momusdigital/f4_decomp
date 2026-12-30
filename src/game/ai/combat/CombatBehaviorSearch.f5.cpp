// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <new>
#include <math.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "AITimeStamp.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <float.h>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSPathingRequest.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x1411971c0  game/ai/combat/CombatBehaviorSearch.cpp:752
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorSearchLocation_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
// Each lookup reads a separate copy of the controller handle.
struct ActorHandleCopy : ActorHandle {
  ActorHandleCopy(const ActorHandle &h) { iBits = h.iBits; }
  ActorHandleCopy(const ActorHandleCopy &h) { iBits = h.iBits; }
};
struct ActorSource {
  Actor *direct;
  ActorHandleCopy handle;
  ActorSource(Actor *a, const ActorHandle &h) : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class CombatGroup;
class CombatController {
public:
  char state[0x40];
  CombatGroup *pCombatGroup;
  char state2[0x68 - 0x48];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  struct StackEntry {
    unsigned __int64 node;
    unsigned offset, state;
  };
  struct Stack {
    char *data;
    void *allocator;
    unsigned capacity, size;
    union {
      StackEntry *entries;
      StackEntry local[1];
    };
  };
  char executionState[0x128];
  struct BehaviorCursor {
    Stack *frames;
    unsigned index, depth;
  } current;
  char controllers[0x158 - 0x138];
  BehaviorCursor GetCurrent() const { return current; }
  unsigned Priority() const {
    BehaviorCursor cursor = GetCurrent();
    Stack *stack = cursor.frames;
    const StackEntry *entries = (stack->capacity & 0x80000000) ? stack->local : stack->entries;
    struct SearchState {
      char state[0x2c];
      unsigned priority;
    };
    return reinterpret_cast<SearchState *>(stack->data + entries[cursor.index].offset)->priority;
  }
  CombatBehaviorController *pController;
  CombatController *GetCombatController() const { return pController->pCombatController; }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class TESForm;
class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
  BGSWorldLocation() {}
  BGSWorldLocation(const NiPoint3 &p, void *s) : Point(p), pSpace(s) {}
};
class CombatSearchLocation {
public:
  BGSWorldLocation WorldLoc;
  ActorHandle hActor;
  int eType;
  float fTimeStamp;
  float fRadius;
  float Radius() const { return fRadius; }
  unsigned uiFlags;
};

class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange(float a, float b) : fMinRange(a), fMaxRange(b) {}
};
template <class T> class CombatFlagsT {
public:
  T flags;
  CombatFlagsT(const T &f) : flags(f) {}
  void SetUpperParameter(unsigned parameter) {
    flags = (flags & 0xffffffffffffULL) | (static_cast<unsigned __int64>(parameter) << 48);
  }
};
class CombatAimController;
class CombatCoverSearchData {
public:
  ActorHandle hActor;
  CombatFlagsT<int> Flags;
  CombatRange OptimalRange, MaximumRange;
  float fActorRadius, fActorHighAttackOffset, fActorLowAttackOffset, fActorSpeed;
  unsigned char ucCoverHeights[8];
  NiPoint3 ActorLocation, ThreatLocation, ThreatAimLocation;
  struct {
    void *allocator;
    void *data;
    unsigned capacity, size;
  } SecondaryThreatArray;
  CombatAimController* spAimController;
  CombatCoverSearchData(CombatController *, CombatFlagsT<int>, const CombatRange &, const CombatRange &);
  ~CombatCoverSearchData();
};
class CombatCoverSearch : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  char searchState[0x4];
  unsigned uiFlags;
  char searchParameters[0x4c - 0x18];
  NiPoint3 location;
  NiPoint3 offset;
  char searchResults[0x178 - 0x64];
  CombatCoverSearch(const CombatCoverSearchData &);
};
class CombatCoverSearchResult : public NiRefObject {
public:
  char resultState[0x20 - 0x10];
  CombatCoverSearchResult(CombatCoverSearch *);
};
template <class T> inline void *AllocateObject() {
  return MemoryManager::Instance().Allocate(sizeof(T), 0, false);
}

class CombatPathingRequest {
public:
  // The final release calls slot zero with the free-storage flag.
  virtual void *ScalarDeletingDestructor(unsigned flags);
  long refs;
  char state[0xba - 12];
  unsigned short flags;
};
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Start();
  virtual void Rotate();
  virtual void vf8();
  virtual void vf9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult();
  virtual void GetPathRequest();
  virtual CombatPathingRequest *GetRequest();
};
// Assignment consumes the returned location before its cell is released.
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
class Pathing;
// The member returns its location in the second argument and passes it on to assignment.
extern BSPathingLocation *Pathing_MakePathingLocation_BGSWorldLocation(Pathing *, BSPathingLocation *, const BGSWorldLocation &);
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
struct FindTriangleForLocationTraversableFilter {
  void *vtable;
  float minDeltaZ, maxDeltaZ;
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class CombatBehaviorSearchLocation {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  NiPointer<class CombatCoverLocation> spCoverLocation;
  NiPointer<class CombatAimController> spAimController;
  AITimer CheckTimer;
  CombatSearchLocation SearchLocation;
  BSPathingLocation SearchPathingLocation;
  void Enter();
};
extern bool CombatGroup_FindSearchLocation(const CombatGroup *, Actor *, unsigned, CombatSearchLocation &, float, float);
extern unsigned char Actor_GetTraversalFlags(const Actor *);
// The call passes the traversable filter at its base address.
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation *, FindTriangleForLocationTraversableFilter &);
extern float CombatSearchLocation_GetBaseScore(const CombatSearchLocation *);
// The priority result passes straight through as a 32-bit argument.
extern int CombatSearchLocation_CalculatePriority(const CombatSearchLocation *, float);
// The search action base starts at the address of this object.
extern void CombatBehaviorSearchAction_SetSearchPriority(CombatBehaviorSearchLocation *, unsigned);
extern bool CombatBehaviorSearchLocation_CheckSearchLocationSeen(CombatBehaviorSearchLocation *, Actor *);
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(const TESObjectREFR *, const BGSWorldLocation &);
// The caller sign-extends the movement speed before combining the flags.
extern int CalculateSearchMovementSpeed();
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
extern float fCombatSearchLocationCoverDistanceMin_uValue_str, fCombatSearchLocationCoverDistanceMax_uValue_str, fCombatSearchLocationLOSDistance_uValue_str, fCombatSearchLocationFindPartnerDistance_uValue_str, fCombatSearchLocationInitialCheckTime_uValue_str, AITimer_fTimer;
struct CombatPathingSearchPolicyStandard {
  void *pState, *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
};
extern const float CombatPath_DEFAULT_RADIUS;
struct CombatPathDestinationLocation {
  BGSWorldLocation Destination;
  float fRadius;
  explicit CombatPathDestinationLocation(const BGSWorldLocation &l, float radius = CombatPath_DEFAULT_RADIUS)
      : Destination(l), fRadius(radius) {}
};
struct BSFastNavmeshTriHandle {
  BSNavmeshInfo *pNavmeshInfo;
  unsigned short iTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &o)
      : pNavmeshInfo(o.pNavmeshInfo), iTriangle(o.iTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
class CombatPathingSearch;
class CombatPathingGoalPolicy {
public:
  CombatPathingSearch *pSearch;
  CombatPathingGoalPolicy() : pSearch(0) {}
};
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
  BSFastNavmeshTriLocation Goal;
};
struct CombatPathingGoalPolicyFindCover : CombatPathingGoalPolicy {
  // Retain before storing the copy and reread the owner after the last decrement.
  CombatCoverSearch *pCoverSearch;
  explicit CombatPathingGoalPolicyFindCover(CombatCoverSearch *c) : pCoverSearch(c) {
    if (c)
      c->IncRefCount();
  }
  CombatPathingGoalPolicyFindCover(const CombatPathingGoalPolicyFindCover &o)
      : CombatPathingGoalPolicy(o) {
    CombatCoverSearch *search = o.pCoverSearch;
    if (search)
      search->IncRefCount();
    pCoverSearch = search;
  }
  ~CombatPathingGoalPolicyFindCover() {
    if (pCoverSearch && !_InterlockedDecrement(reinterpret_cast<long *>(&pCoverSearch->m_uiRefCount)))
      pCoverSearch->DeleteThis();
  }

private:
  CombatPathingGoalPolicyFindCover &operator=(const CombatPathingGoalPolicyFindCover &);
};
struct CombatPathingGoalPolicyInvestigateLocation : CombatPathingGoalPolicyFindCover {
  CombatPathingGoalPolicyLocation GoalLocation;
  float fLOSDistance;
  CombatPathingGoalPolicyInvestigateLocation(CombatCoverSearch *c, float r)
      : CombatPathingGoalPolicyFindCover(c), fLOSDistance(r) {}
};
template <class T> struct RequestRefCount {
  static void Release(T *const &value) {
    if (!_InterlockedDecrement(&value->refs))
      value->ScalarDeletingDestructor(1);
  }
};
template <class T, class Policy> struct RequestPointer {
  T *ptr;
  RequestPointer() : ptr(0) {}
  ~RequestPointer() {
    if (ptr)
      Policy::Release(ptr);
  }
};
template <class T> struct CombatPathRequest {
  RequestPointer<T, RequestRefCount<T>> spRequest;
};
template <class Goal> struct CombatPathRequestGeneric : CombatPathRequest<CombatPathingRequest> {
  Goal GoalData;
  CombatPathingSearchPolicyStandard SearchData;
  explicit CombatPathRequestGeneric(const Goal &goal, const CombatPathingSearchPolicyStandard &search)
      : GoalData(goal), SearchData(search) {}
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation> PathRequest;
extern CombatPath *CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation(Actor *, const PathRequest &, const CombatPathDestinationLocation &,
                                 CombatFlagsT<__int64>);
extern CombatPath *CombatPathUtilities_CreateRotatePath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
static inline float SearchRadius(float limit, float distance, float radius) {
  float offset = distance;
  if (!(offset < limit))
    offset = limit;
  return radius + offset;
}
static inline CombatFlagsT<__int64> MakeParameters() {
  CombatFlagsT<__int64> flags(static_cast<__int64>(CalculateSearchMovementSpeed()) | 0x8800);
  flags.SetUpperParameter(static_cast<unsigned>(fCombatSearchLocationFindPartnerDistance_uValue_str));
  return flags;
}
// src: PC_PDB_2019 0x1411971c0
void CombatBehaviorSearchLocation::Enter() {
  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker, ActorHandleCopy(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
  CombatGroup *group = thread->pController->pCombatController->pCombatGroup;
  if (CombatGroup_FindSearchLocation(group, attacker, thread->Priority(), SearchLocation, -3.402823466e+38F,
                    3.402823466e+38F)) {
    {
      BSPathingLocation location;
      BSPathingLocation_operator_assign(&SearchPathingLocation,
                    *Pathing_MakePathingLocation_BGSWorldLocation(BSTSingletonSDMBase_pinstanceS_Pathing, &location, SearchLocation.WorldLoc));
      BSPathingLocation_dtor(&location);
    }
    FindTriangleForLocationTraversableFilter filter(Actor_GetTraversalFlags(attacker), 0, 64);
    if (BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&SearchPathingLocation, filter)) {
      CombatBehaviorSearchAction_SetSearchPriority(this, CombatSearchLocation_CalculatePriority(&SearchLocation, CombatSearchLocation_GetBaseScore(&SearchLocation)));
      if (!CombatBehaviorSearchLocation_CheckSearchLocationSeen(this, attacker)) {

        float dist = sqrtf(CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(attacker, SearchLocation.WorldLoc));
        spCoverSearch =
            new (AllocateObject<CombatCoverSearch>()) CombatCoverSearch(CombatCoverSearchData(
                CombatBehaviorController_pCurrentThread->GetCombatController(), 0x205,
                CombatRange(0, SearchRadius(fCombatSearchLocationCoverDistanceMin_uValue_str, dist * 0.5f, SearchLocation.Radius())),
                CombatRange(0, SearchRadius(fCombatSearchLocationCoverDistanceMax_uValue_str, dist * 0.75f, SearchLocation.Radius()))));
        CombatCoverSearch *cover = spCoverSearch;
        cover->offset += SearchLocation.WorldLoc.Point - cover->location;
        cover->location = SearchLocation.WorldLoc.Point;
        cover->uiFlags |= 0x40000;
        spCoverSearchResult =
            new (AllocateObject<CombatCoverSearchResult>()) CombatCoverSearchResult(spCoverSearch);
        CombatPathingGoalPolicyInvestigateLocation investigateGoal(
            spCoverSearch, SearchRadius(fCombatSearchLocationLOSDistance_uValue_str, dist * .5f, SearchLocation.Radius()));
        CombatPathDestinationLocation investigateLocation(
            BGSWorldLocation(SearchPathingLocation.Location, SearchLocation.WorldLoc.pSpace));

        CombatPath *path =
            CombatPathUtilities_CreateCombatPath_CombatPathingGoalPolicyInvestigateLocation(attacker, PathRequest(investigateGoal, CombatPathingSearchPolicyStandard()),
                          investigateLocation, MakeParameters());
        spPath = path;
        spPath->GetRequest()->flags |= 0x10;
        spPath->Start();
        float interval = fCombatSearchLocationInitialCheckTime_uValue_str;
        CheckTimer.fStartTime = AITimer_fTimer;
        CheckTimer.fTargetTime = interval;
      } else {
        spPath = CombatPathUtilities_CreateRotatePath(attacker, SearchLocation.WorldLoc.Point, 5);
        spPath->Rotate();
        CheckTimer.fStartTime = AITimer_fTimer;
        CheckTimer.fTargetTime = 1000;
      }
    }
  }
  if (!spPath) {
    thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(thread, true);
    CombatBehaviorThread_Ascend(thread);
  }
}
}   // namespace ns_CombatBehaviorSearchLocation_Enter
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141197870  game/ai/combat/CombatBehaviorSearch.cpp:798
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorSearchLocation_Update {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern float AITimer_fTimer;   // the current game time
extern SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMin;
extern SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMax;
extern SettingT<GameSettingCollection> fCombatSearchLocationCoverActiveDistance;
extern SettingT<GameSettingCollection> fCombatSearchLocationLOSDistance;
extern SettingT<GameSettingCollection> fCombatSearchLocationCheckTime;
static const float fMaxTimeStamp = FLT_MAX;   // Q14: the upper time bound kept as a namespace constant


inline void RestartTimer(AITimer& timer, float duration) { timer.fStartTime = AITimer_fTimer; timer.fTargetTime = duration; }

class CombatController;
class CombatCoverSearch;
class CombatCoverLocation;
class HandleManager;

// Q14: the squared length of a point, written as the engine's inline point product
inline float SqrLength(const NiPoint3& arPoint)
{
    return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}

// Q14: the smaller of two values, the engine's inline minimum
template <class T> inline T Min(T aA, T aB)
{
    return aA < aB ? aA : aB;
}

// Q14: the larger of two values, the engine's inline maximum
template <class T> inline T Max(T aA, T aB)
{
    return aA > aB ? aA : aB;
}

enum ACTOR_LOS_LOCATION { ACTOR_LOS_LOCATION_EYE = 2 };


template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: retained Actor const-handle overload, also emitted out of line.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;   // the null handle

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject)
    {
        hObject.iBits = (apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject).iBits; // Q14: the handle bits copied as a plain value
    }

    T* pObject;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    T Flags;
};

class CombatRange
{
public:
    CombatRange(float afMinRange, float afMaxRange) : fMinRange(afMinRange), fMaxRange(afMaxRange) {}
    float fMinRange;
    float fMaxRange;
};

class BGSWorldLocation
{
public:
    BGSWorldLocation() {}
    BGSWorldLocation(const NiPoint3& aPoint, TESForm* apSpace) : Point(aPoint), pSpace(apSpace) {}
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatSearchLocation
{
public:
    enum TYPE {};
    CombatSearchLocation() : WorldLoc(NiPoint3::ZERO, 0)
    {
        hActor.iBits = 0;
        fTimeStamp.fTimeStamp = -FLT_MAX;
        Flags.Flags = 0;
    }

    // Q14: the radius read through the inline accessor
    float GetRadius() const { return fRadius; }

    BGSWorldLocation WorldLoc;   // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x18
    TYPE eType;   // 0x1c
    AITimeStamp fTimeStamp;   // 0x20
    float fRadius;   // 0x24
    CombatFlagsT<unsigned int> Flags;   // 0x28
};

struct FindTriangleForLocationFilter
{
public:
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri();
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);
    unsigned char ucTraversalFlags;
    float fMinZ;
    float fMaxZ;
};


class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

    NiPoint3 Location;   // 0x0
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
};

class CombatCoverSearchData
{
public:
    CombatCoverSearchData(CombatController* apCombatController, CombatFlagsT<int> aFlags, const CombatRange& arRange, const CombatRange& arCoverRange);
    ~CombatCoverSearchData();
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t SecondaryThreatArray_pBuffer;
    uint64_t unk060;
    uint64_t unk068;
};

class CombatCoverSearch : public NiRefObject
{
public:
    CombatCoverSearch(const CombatCoverSearchData& arData);

    // Q14: the search location update, kept as the inline member the code reads like
    void SetSearchLocation(const NiPoint3& arLocation)
    {
        SearchOffset += arLocation - SearchLocation;
        SearchLocation = arLocation;
        Flags.Flags |= 0x40000;
    }

    uint32_t SearchData_hActor_iBits;
    CombatFlagsT<unsigned int> Flags;   // 0x14
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint32_t SearchData_ActorLocation_z;
    NiPoint3 SearchLocation;   // 0x4c
    NiPoint3 SearchOffset;   // 0x58
    uint32_t unk064;
    uint64_t SearchData_SecondaryThreatArray_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t SearchData_spAimController_m_pObject;
    uint64_t CoverEdgeArray_pBuffer;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t CoverEdgeSegmentArray_pBuffer;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t CoverEdgeLocationArray_pBuffer;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t CoverKeySet_pTerminator;
    uint64_t unk0f0;
    uint64_t CoverKeySet_pTable;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t CoverLocationKeySet_pTerminator;
    uint64_t unk120;
    uint64_t CoverLocationKeySet_pTable;
    uint64_t pCoverSearchResult;
    uint64_t pRequest;
    uint64_t spSearchArea_m_pObject;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
};

class CombatCoverLocation : public NiRefObject
{
public:
    uint64_t CoverEdge_hEdge_pNavMeshInfo;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t CoverEdgeSegment_fOffsetArray;
    uint64_t CoverEdgeSegment_fLOSOffsetArray;
    NiPoint3 Location;   // 0x80
    NiPoint3 SecondLocation;   // 0x8c, second point copied by Initialize
};

class CombatCoverSearchResult : public NiRefObject
{
public:
    CombatCoverSearchResult(CombatCoverSearch* apCoverSearch);
    bool GetResult(NiPointer<CombatCoverLocation>& arspCoverLocation);
    uint64_t spCoverSearch_m_pObject;
    uint64_t spCoverLocation_m_pObject;
};

class CombatPathController : public NiRefObject
{
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
    CombatEnterCoverPathController(CombatCoverLocation* apCoverLocation, float afMinDistance, float afMaxDistance, float afMinTime, float afMaxTime);
    uint64_t spNextController_m_pObject;
    uint64_t spCoverLocation_m_pObject;
    uint64_t spDisableAimController_m_pObject;
    uint64_t spTweener_m_pObject;
    uint64_t unk030;
    uint64_t unk038;
};

class CombatAimController : public NiRefObject
{
public:
    enum PRIORITY { PRIORITY_NORMAL = 2 };
    CombatAimController(CombatController* apCombatController, PRIORITY aePriority, const NiPoint3& arLocation);
    void Start();
    uint64_t pCombatController;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
};

class CombatPathingRequest
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint8_t unk080;
    uint8_t unk081;
    uint8_t Goal_Location_uiFlags;
    uint8_t bUseGoalDistance : 1;
    uint8_t bGoalDistanceSet : 1;
    uint32_t unk084;
    uint32_t Goal_fZDelta;
    float fGoalDistance;   // 0x8c
    uint64_t unk090;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    float fMinGoalDistance;   // 0xc0
};

class CombatPathingGoalPolicyInvestigateLocation
{
public:
    void SetData(CombatCoverSearch* apCoverSearch, float afDistance);
    uint64_t pSearch;
};

class CombatPathingSearchPolicyStandard;

class CombatPathingRequestInvestigate
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    CombatPathingGoalPolicyInvestigateLocation GoalPolicy;   // 0x168
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingRequestInvestigate* pRequest;   // 0x0
    TGoalPolicy GoalPolicy;   // 0x8
};

class CombatPathDestinationLocation
{
public:
    BGSWorldLocation Location;
};

class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

// src: native request-type cache and one-time initialization gate.
extern unsigned int CombatPathRequestRotatePath_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestRotatePath_GetClassType_uiclassType;
// src: retained cover-search ownership assignments.
NiPointer<CombatCoverSearch>& NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath_2(NiPointer<CombatCoverSearch>& target, CombatCoverSearch* value);
NiPointer<CombatCoverSearchResult>& NiPointer_CombatCoverSearchResult_operator_assign(NiPointer<CombatCoverSearchResult>& target, CombatCoverSearchResult* value);

class CombatPathRequestRotatePath
{
public:
    static unsigned int GetClassType()
    {
        if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
            CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
            CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatPathRequestRotatePath");
        }
        return CombatPathRequestRotatePath_GetClassType_uiclassType;
    }
};

class CombatPath : public NiRefObject
{
public:
    enum STATE {};
    enum SPEED {};
    virtual ~CombatPath();
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual bool GetPathDestination(BSPathingLocation& arLocation) const;
    virtual void* GetPathDestination(unsigned int auiIndex);
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CheckFinalPathSegment() const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetSpeed(float afSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int auiIndex);
    virtual CombatPathingRequest* GetRequest() const;
    virtual BSPathingRequest* GetPathingRequest() const;
    virtual unsigned int GetPathType() const;
    virtual unsigned int GetRequestType() const;

    // Q14: the finished-state test, kept as the inline member the code reads like
    bool QFinished() const
    {
        return eState == 1 || eState == 3 || eState == 7 || eState == 9;
    }

    void AddPathController(CombatPathController* apController);
    void RemovePathController(CombatPathController* apController);
    template <class T> T* GetPathDestination();
    template <class T> T* GetPathRequest();
    template <class T> T* GetPathController() const;

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;   // 0x10
    STATE eState;   // 0x14
    STATE eLastState;   // 0x18
    SPEED eSpeed;   // 0x1c
    AITimer RetryTimer;   // 0x20
    AITimer WaitTimer;   // 0x28
    NiPointer<CombatPathController> spPathController;   // 0x30
    CombatFlagsT<unsigned int> Flags;   // 0x38
};

class CombatGroup
{
public:
    void InvestigatedSearchLocation(const BGSWorldLocation& arLocation);
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget); }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;   // 0x40
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    uint64_t pBehaviorController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x6c
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    uint64_t unk170;
    Actor* pCachedAttacker;   // 0x178
    Actor* pCachedTarget;   // 0x180
};

class CombatBehaviorController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t ResourceMap_pTerminator;
    uint64_t unk020;
    uint64_t ResourceMap_pTable;
    uint64_t ThreadArray_pBuffer;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t CurrentThreadStack_pBuffer;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t pDefaultThread;
    CombatController* pCombatController;   // 0x68
};

struct CombatBehaviorStackFrame
{
    uint64_t unk000;
    unsigned int uiDataOffset;   // 0x8
    unsigned int unk00c;
};

class CombatBehaviorStack
{
public:
    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(unsigned int auiFrame) { return reinterpret_cast<T*>(pDataBuffer + GetFrames()[auiFrame].uiDataOffset); }

    char* pDataBuffer;   // 0x0
    uint64_t unk008;
    unsigned int uiCapacity : 31;   // 0x10
    unsigned int bLocal : 1;
    unsigned int unk014;
    union
    {
        CombatBehaviorStackFrame* pHeap;   // 0x18
        CombatBehaviorStackFrame kLocal[1];
    };
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
        CombatBehaviorStack* pStack;
        unsigned int uiIndex;
    };

    void SetFailed(bool abFailed);
    void Ascend();
    // Q14: the thread's combat controller, read through the inline accessor
    CombatController* GetCombatController() const { return pController->pCombatController; }

    uint64_t Stack_pBuffer;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    ObjectPtr ContextPtr;   // 0x128
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint64_t unk148;
    uint64_t unk150;
    CombatBehaviorController* pController;   // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the current combat behaviour thread

class CombatBehaviorContextSearch
{
public:
    bool FindSearchLocation(CombatSearchLocation& arSearchLocation);
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x0
    BGSWorldLocation InvestigateLocation;   // 0x8
};

template <class TContext, class TParent>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

class CombatBehaviorAction : public CombatBehaviorContextChild<CombatBehaviorContextSearch, CombatBehaviorAction>
{
};

class CombatBehaviorSearchAction : public CombatBehaviorAction
{
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;   // the pathing singleton

namespace CombatCoverActorUtilities
{
    bool CheckCoverSafe(const Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arLocation);
    bool CheckCoverAim(Actor* apActor, const CombatCoverLocation* apCoverLocation, const NiPoint3& arLocation);
}

class CombatUtilities
{
public:
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLocation);
    static float CalculateDistanceSquared(const TESObjectREFR* apObject, const BGSWorldLocation& arLocation);
};

class CombatBehaviorSearchLocation : public CombatBehaviorSearchAction
{
public:
    void Update();

protected:
    bool CheckSearchLocationSeen(Actor* apActor);

public:
    NiPointer<CombatPath> spPath;   // 0x0
    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x8
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;   // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x18
    NiPointer<CombatAimController> spAimController;   // 0x20
    AITimer CheckTimer;   // 0x28
    CombatSearchLocation SearchLocation;   // 0x30
    BSPathingLocation SearchPathingLocation;   // 0x60
};

// src: PC_PDB_2019 0x141197870
struct CoverMetric {
    float distanceSquared;
    float combinedRadius;
    CoverMetric(const NiPoint3& center,const CombatSearchLocation& location) {
        distanceSquared = SqrLength(center-location.WorldLoc.Point);
        combinedRadius = location.GetRadius() + fCombatSearchLocationCoverActiveDistance.Float();
    }
    bool overlaps() const { return distanceSquared < combinedRadius * combinedRadius; }
};

void CombatBehaviorSearchLocation::Update()
{
    spPath->Update();
    const CombatPath::STATE eState = spPath->eState; // Q14: the path state read once for both tests
    if (eState == 6)
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread; // Q14: the current thread read once for both calls
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (eState == 5)
    {
        spPath = 0;
    }
    else
    {
        if (spCoverSearchResult && (spPath->eLastState == 1 || spPath->eLastState == 7) && !spPath->QFinished())
        {
            BSPathingLocation pathDestination;
            if (spCoverSearchResult->GetResult(spCoverLocation))
            {
                spPath->AddPathController(new CombatEnterCoverPathController(spCoverLocation, -1.0f, -1.0f, 0.0f, 0.0f));
            }
            else if (spPath->GetPathDestination(pathDestination))
            {
                CombatPathingRequest* pRequest = spPath->GetRequest();
                // Q14: the squared XY distance and the goal distance are named locals for readability
                float fDistanceSquared = (pathDestination.Location.y - SearchLocation.WorldLoc.Point.y) * (pathDestination.Location.y - SearchLocation.WorldLoc.Point.y) +
                                         (pathDestination.Location.x - SearchLocation.WorldLoc.Point.x) * (pathDestination.Location.x - SearchLocation.WorldLoc.Point.x);
                if (pathDestination.Location == SearchPathingLocation.Location && fDistanceSquared < SearchLocation.fRadius * SearchLocation.fRadius)
                {
                    float fGoalDistance = Max(SearchLocation.fRadius - sqrtf(fDistanceSquared), pRequest->fMinGoalDistance);
                    if (fGoalDistance <= 0.0f)
                        fGoalDistance = fMaxTimeStamp; // Q14: the upper bound read from the namespace constant
                    float& rfGoal = pRequest->fGoalDistance; // Q14: the goal slot named for readability
                    rfGoal = fGoalDistance;
                    pRequest->bUseGoalDistance = false;
                    pRequest->bGoalDistanceSet = true;
                }
                spAimController = new CombatAimController(CombatBehaviorController_pCurrentThread->GetCombatController(), CombatAimController::PRIORITY_NORMAL, SearchLocation.WorldLoc.Point);
                spAimController->Start();
            }
            if (spPath->eState == 8)
                spPath->Start();
            spCoverSearchResult = 0;
        }
        else if (AITimer_fTimer - CheckTimer.fStartTime >= CheckTimer.fTargetTime)
        {
            CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
            if (!spCoverLocation && spPath->CheckFinalPathSegment() && CheckSearchLocationSeen(spattacker))
                spPath = 0;
            RestartTimer(CheckTimer, fCombatSearchLocationCheckTime.Float());
        }

        if (spPath && spPath->GetRequestType() != CombatPathRequestRotatePath::GetClassType())
        {
            CombatSearchLocation newSearchLocation;
            if (GetContext()->FindSearchLocation(newSearchLocation))
            {
                CombatHandlePtr<Actor> spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetAttacker());
                FindTriangleForLocationTraversableFilter filter(spattacker->GetTraversalFlags(), 0.0f, 64.0f);
                BSPathingLocation searchPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(newSearchLocation.WorldLoc);
                CombatPathDestinationLocation* pathDestination = spPath->GetPathDestination<CombatPathDestinationLocation>();
                if (pathDestination && SearchPathingLocation.ResolveToClosestNavmeshAndTriangle(filter))
                {
                    if (spCoverLocation)
                    {
                        if (CoverMetric(spCoverLocation->Location,newSearchLocation).overlaps())
                        {
                            CombatHandlePtr<Actor> sptarget(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
                            if (CombatCoverActorUtilities::CheckCoverSafe(spattacker, spCoverLocation, newSearchLocation.WorldLoc.Point) &&
                                CombatCoverActorUtilities::CheckCoverAim(spattacker, spCoverLocation, newSearchLocation.WorldLoc.Point + CombatUtilities::GetTargetAttackOffset(sptarget, ACTOR_LOS_LOCATION_EYE)))
                            {
                                SearchLocation = newSearchLocation;
                                SearchPathingLocation = searchPathingLocation;
                                newSearchLocation.fTimeStamp.fTimeStamp = -FLT_MAX;
                            }
                        }
                    }

                    if (newSearchLocation.fTimeStamp.fTimeStamp > -FLT_MAX && newSearchLocation.fTimeStamp.fTimeStamp < fMaxTimeStamp)
                    {
                        spPath->RemovePathController(spCoverLocation ? spPath->GetPathController<CombatEnterCoverPathController>() : 0);
                        spCoverLocation = 0;
                        SearchLocation = newSearchLocation;
                        SearchPathingLocation = searchPathingLocation;

                        // Q14: the attacker distance is a named local, read by both range bounds and the request data
                        float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker, SearchLocation.WorldLoc));
                        NiPointer_CombatCoverSearch_operator_assign_CombatCoveredPath_2(spCoverSearch, new CombatCoverSearch(CombatCoverSearchData(CombatBehaviorController_pCurrentThread->GetCombatController(), 0x201,
                            CombatRange(0.0f, SearchLocation.GetRadius() + Min(fDistance * 0.5f, fCombatSearchLocationCoverDistanceMin.Float())),
                            CombatRange(0.0f, SearchLocation.GetRadius() + Min(fDistance * 0.75f, fCombatSearchLocationCoverDistanceMax.Float())))));
                        spCoverSearch->SetSearchLocation(SearchLocation.WorldLoc.Point);
                        NiPointer_CombatCoverSearchResult_operator_assign(spCoverSearchResult, new CombatCoverSearchResult(spCoverSearch));

                        CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>* pPathRequest =
                            spPath->GetPathRequest<CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard> >();
                        pPathRequest->GoalPolicy.SetData(spCoverSearch, SearchLocation.GetRadius() + Min(fDistance * 0.5f, fCombatSearchLocationLOSDistance.Float()));
                        pPathRequest->pRequest->GoalPolicy.SetData(spCoverSearch, SearchLocation.GetRadius() + Min(fDistance * 0.5f, fCombatSearchLocationLOSDistance.Float()));

                        pathDestination->Location = BGSWorldLocation(SearchPathingLocation.Location, SearchLocation.WorldLoc.pSpace);
                        spPath->Flags.Flags |= 1;
                    }
                }
            }
        }
    }

    if (!spPath)
    {
        CombatBehaviorController_pCurrentThread->ContextPtr.Get<CombatBehaviorContextSearch>()->spCoverLocation = static_cast<CombatCoverLocation*>(spCoverLocation); // Q14: assigned through the raw pointer
        CombatBehaviorController_pCurrentThread->ContextPtr.Get<CombatBehaviorContextSearch>()->InvestigateLocation = SearchLocation.WorldLoc;
        CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatGroup->InvestigatedSearchLocation(SearchLocation.WorldLoc);
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorSearchLocation_Update
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
