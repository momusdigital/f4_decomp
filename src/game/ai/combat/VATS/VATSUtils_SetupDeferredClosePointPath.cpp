#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "types/BGSDeferredPathHelper.h"

template <class T> class NiPointer {
public:
  T *m_pObject;
  T *get() const { return m_pObject; }
};

// The returned location requires destruction at scope exit.
struct PathingLocation : BSPathingLocation {
  ~PathingLocation();
};
extern void BSPathingLocation_dtor(BSPathingLocation *self);
inline PathingLocation::~PathingLocation() { BSPathingLocation_dtor(this); }

class Pathing {
public:
  // The member receives result storage second. The returned location needs a
  // destructor.
  PathingLocation MakePathingLocation(const NiPoint3 &, TESObjectREFR *);
};
class BSNavmesh;
struct FindTriangleForLocationFilter {
  virtual bool IsValidTri(const NiPoint3 &, const BSNavmesh &, unsigned short,
                          const NiPoint3 &) = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMaxDistAbove, fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilterCheckDeltaZ {
  virtual bool IsValidTri(const NiPoint3 &, const BSNavmesh &, unsigned short,
                          const NiPoint3 &);
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char aeTraversalFlags,
                                           float afMaxDelta, float afMaxHeight);
};

extern bool VATS_IsValidGoalLocation(const TESObjectREFR *apTarget,
                          float &arNavmeshZ); // VATS::IsValidGoalLocation
extern unsigned char
Actor_GetTraversalFlags(const Actor *self);              // Actor::GetTraversalFlags
extern float Actor_GetRadius(const Actor *self); // Actor::GetRadius
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation *self,
                          FindTriangleForLocationFilter
                              &arFilter); // ResolveToClosestNavmeshAndTriangle
extern BSPathingLocation &
BSPathingLocation_operator_assign(BSPathingLocation *self,
              const BSPathingLocation &arLoc); // operator=
class BSPathingRequest;

extern void BSPathingRequest_SetActorAvoidanceParametersAllActors(
    BSPathingRequest
        *self); // BSPathingRequest::SetActorAvoidanceParametersAllActors
// The path builder receives the address of the retained request copy.
extern bool BGSDeferredPathHelper_BuildDeferredPath(
    BGSDeferredPathHelper *self, Actor &arActor,
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>
        &arspRequest,
    float afPredictionLookAheadTime, bool abForceBuild);

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    TargetHandle;
// Both handle getters take their result storage after the object and return its
// address.
extern ActorHandle &Actor_GetActorHandle(Actor *, ActorHandle &);
extern TargetHandle &TESObjectREFR_GetHandle(TESObjectREFR *, TargetHandle &);
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern BGSDeferredPathHelper VATSUtils_DeferredPathHelper;
extern float VATSUtils_fDesiredWarpRadius;
extern float VATSUtils_fPathGenerationTimer;
extern NiPoint3 VATSUtils_DeferredPathLoc;
extern bool VATSUtils_bWaitingForPath;

class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
  IValidateGoalFunctor() {
    BSIntrusiveRefCounted &base = *this;
    base.uiRefCount = 0;
  }
  virtual ~IValidateGoalFunctor();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void IncRef() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRef() {
    if (_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) == 0)
      delete this;
  }
};

template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      p->IncRef();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old &&
        !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
      delete old;
  }
  BSTSmartPointer &operator=(T *p) {
    T *old = ptr;
    if (p != old) {
      if (p)
        p->IncRef();
      ptr = p;
      if (old)
        old->DecRef();
    }
    return *this;
  }
};

namespace VATSUtils {
class ValidateStrangerLineOfSightGoalToOriginFunctor
    : public IValidateGoalFunctor {
public:
  ValidateStrangerLineOfSightGoalToOriginFunctor(const ActorHandle &aAttacker,
                                                 const TargetHandle &aTarget)
      : hStranger(aAttacker), hTarget(aTarget) {}
  virtual ~ValidateStrangerLineOfSightGoalToOriginFunctor();
  ActorHandle hStranger;
  TargetHandle hTarget;
};
} // namespace VATSUtils

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  void IncRef() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
    void SetLocation(const BSPathingLocation &location) {
      unsigned char saved = Location.uiClientData;
      BSPathingLocation_operator_assign(&Location, location);
      Location.uiClientData = saved;
    }
  } Start;
  char goalAndRestrictions[0xc0 - 0x48];
  struct BSPathingActorAttributes {
    float fRadius, fHeight, fFloatHeight;
    void *spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
  } ActorAttributes;
  char movementParameters[0x140 - 0xe0];
};
class PathingRequest : public BSPathingRequest {};
class PathingRequestClosePoint : public PathingRequest {
public:
  PathingRequestClosePoint();
  BSTSmartPointer<IValidateGoalFunctor> spValidGoalFunc; // +0x140
  BSPathingLocation MinDistLoc;                          // +0x148
  float fMinDistance;                                    // +0x178
  float fMaxDistance;                                    // +0x17c
  bool bPreferredTrisOnly;                               // +0x180
  bool NonPreferredTrisOnly;
  bool bStochastic;
  bool bSucceeded;
};

inline Actor *AsActor(TESObjectREFR *apRef) {
  return apRef->cFormType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}
namespace VATSUtils {
// src: PC_PDB_2019 0x140fe7e10
bool SetupDeferredClosePointPath(const NiPointer<Actor> &aspVATSAttacker,
                                 const NiPointer<TESObjectREFR> &aspVATSTarget,
                                 float afMinDist, float afMaxDist) {
  bool bResult = false;
  float fnavmeshZ;
  if (VATS_IsValidGoalLocation(aspVATSTarget.get(), fnavmeshZ)) {
    NiPoint3 targetPos = aspVATSTarget.get()->data.Location;
    targetPos.z = fnavmeshZ;
    PathingLocation goalLocation =
        BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(targetPos, aspVATSTarget.get());
    Actor *targetActor = AsActor(aspVATSTarget.get());
    if (targetActor) {
      FindTriangleForLocationTraversableFilter filter(
          Actor_GetTraversalFlags(targetActor), 180.0f, 64.0f);
      BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&goalLocation, filter);
    }
    VATSUtils_fDesiredWarpRadius = FLT_MAX;
    VATSUtils_DeferredPathLoc = targetPos;
    BSTSmartPointer<PathingRequestClosePoint> bsspRequest(
        new PathingRequestClosePoint());
    bsspRequest->ActorAttributes.ucTraversalFlags =
        Actor_GetTraversalFlags(aspVATSAttacker.get());
    bsspRequest->Start.SetLocation(goalLocation);
    bsspRequest->fMinDistance = afMinDist;
    BSPathingLocation_operator_assign(&bsspRequest->MinDistLoc, goalLocation);
    bsspRequest->fMaxDistance = afMaxDist;
    bsspRequest->bPreferredTrisOnly = false;
    bsspRequest->bStochastic = true;
    bsspRequest->ActorAttributes.fRadius = Actor_GetRadius(aspVATSAttacker.get());
    {
      ActorHandle attackerHandle;
      TargetHandle targetHandle;
      BSTSmartPointer<IValidateGoalFunctor> spFilter(
          new VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor(
              Actor_GetActorHandle(aspVATSAttacker.get(), attackerHandle),
              TESObjectREFR_GetHandle(aspVATSTarget.get(), targetHandle)));
      bsspRequest->spValidGoalFunc = spFilter.ptr;
    }
    BSPathingRequest_SetActorAvoidanceParametersAllActors(bsspRequest.ptr);
    BSTSmartPointer<BSPathingRequest> spRequest(bsspRequest.ptr);
    if (BGSDeferredPathHelper_BuildDeferredPath(&VATSUtils_DeferredPathHelper, *aspVATSAttacker.get(), spRequest, 1.0f,
                      true)) {
      bResult = true;
      VATSUtils_bWaitingForPath = bResult;
      VATSUtils_fPathGenerationTimer = 0.0f;
    }
  }
  return bResult;
}
} // namespace VATSUtils
