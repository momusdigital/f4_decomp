#include "shared/hknpQueryFilterData.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BGSObjectInstanceExtra.h"
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_PlayerCharacter
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_PlayerCharacter[16 * 4];
}
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "NiAVObject.h"
#include "Setting.h"
#include <intrin.h>

#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonImplicit.h"
#include "NiTransform.h"
#include "AIProcess.h"
#include "NiPointer.h"
#include "MemoryManager.h"
#include "BSPathingLocation.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"

extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull; // the null handle

class CFilter {
public:
  unsigned uiFilter;
  CFilter() {}
  CFilter(unsigned auiFilter) : uiFilter(auiFilter) {}
  unsigned short GetGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
};

typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
};
struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    hknpMaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
class hknpCollisionQueryCollector;
class hknpBSWorld : public hkReferencedObject {};

class bhkPickData {
public:
  bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arDir, float afLength);
  hknpRayCastQuery npCastQuery;
  hknpRayCastQueryResult npResult;
  hkRefPtr<const hknpBSWorld> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
};

class NiCamera : public NiAVObject {};

class TESWorldSpace;
class TESObjectCELL {
public:
  NiAVObject *Pick(bhkPickData &arResult);
};
class TESWorldSpace {
public:
  TESObjectCELL *GetCellFromWorldCoord(const NiPoint3 &aCoord) const;
};

// The reference and actor queries take the receiver as their first argument.
extern class TESObjectREFR *TESObjectREFR_FindReferenceFor3D(class NiAVObject *apAVObjectIn);
extern class TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR const *self);
extern bool TESObjectREFR_GetInterior(TESObjectREFR const *self);
extern float Actor_GetRadius(Actor const *self);
extern unsigned char Actor_GetTraversalFlags(Actor const *self);
extern class BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, class BSPathingLocation const &arLoc);
// The process receives two 32-bit dialogue codes and the speaker and target pointers.
extern bool AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess *self, class Actor *apActor, int aeType, int aeSubtype,
                          class TESObjectREFR *apTarget, class BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);
extern void AIProcess_SetDoingCommand(AIProcess *self, bool abLineFired);

extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(ObjectRefHandle &aHandle);
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and result by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class TESCameraState {
public:
  char pad00[0x20];
  unsigned id;
};
class PlayerCamera {
public:
  char pad00[0x28];
  // Only the pointee of spCurrentState is read. No reference is acquired.
  TESCameraState *pCurrentState;
  char pad30[0x64 - 0x30];
  ActorHandle hCameraTarget;
  bool UsesShoulderOffset() const { return pCurrentState ? pCurrentState->id >= 8 : false; }
  bool QCameraEquals(unsigned auiState) const;
  bool GetCameraPosition(NiPoint3 &arPosition, bool abAddPlayerPos);
  void Get1stPersonCameraPosition(NiPoint3 &arPosition);
  // The offset call also passes true as the third argument.
  void Get3rdPersonShoulderOffset(NiPoint3 &arOffset, bool abFlag);
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class BSSceneGraph {
public:
  char pad00[0x140];
  NiPointer<NiCamera> spCamera;
};
extern BSSceneGraph *Main_spWorldRoot;

class BSPathingCell : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingCell();
};
template <class T> class ScopedPathPointer {
public:
  ScopedPathPointer() : ptr(0) {}
  ScopedPathPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
  }
  ~ScopedPathPointer() {
    T *p = ptr;
    if (p && !p->DecRef())
      delete p;
  }
  T *ptr;
};
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;
struct ScopedPathingCell : BSPathingCellPtr {
  ScopedPathingCell() { pPtr = 0; }
  ~ScopedPathingCell() {
    BSPathingCell *p = pPtr;
    if (p && !p->DecRef())
      delete p;
  }
};

extern void BSPathingLocation_dtor(BSPathingLocation *);
struct ScopedLocation : BSPathingLocation {
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

struct BSPathingStart {
  BSPathingLocation Location;
  float Tangent;
  void SetLocation(const BSPathingLocation &arDestination) {
    unsigned char data = Location.uiClientData;
    BSPathingLocation_operator_assign(&Location, arDestination);
    Location.uiClientData = data;
  }
};
struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
};
class IMovementParameters;
class __declspec(novtable) BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  BSPathingStart Start;
  BSPathingGoal Goal;
  unsigned __int64 Restrictions[3];
  unsigned __int64 SearchParameters[2];
  BSPathingActorAttributes ActorAttributes;
  unsigned __int64 ActorAvoidanceParameters[4];
  IMovementParameters* spDefaultParameters;
  unsigned __int64 MeanderSettings[3];
  unsigned __int64 OptionalStartArray[3];
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
};
class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
  ~PathingRequest();
};
class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
  virtual ~IValidateGoalFunctor();
};
class __declspec(novtable) PathingRequestClosePoint : public PathingRequest {
public:
  PathingRequestClosePoint();
  ScopedPathPointer<IValidateGoalFunctor> spValidGoalFunc;
  ScopedLocation MinDistLoc;
  float fMinDistance;
  float fMaxDistance;
  bool bPreferredTrisOnly;
  bool NonPreferredTrisOnly;
  bool bStochastic;
  bool bSucceeded;
};
template <class T> class BSPathfindingTemporary : public T {
public:
  BSPathfindingTemporary() { _InterlockedIncrement(reinterpret_cast<long *>(&this->uiRefCount)); }
  virtual ~BSPathfindingTemporary() { this->DecRef(); }
};
// The request argument is a single intrusive pointer whose lifetime spans the search call.
typedef ScopedPathPointer<PathingRequestClosePoint> PathingRequestClosePointPtr;

struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() {}
};
struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
  float fMaxDeltaZ;
  float fMaxDeltaXY;
  FindTriangleForLocationFilterCheckDeltaZ(float afMaxDeltaZ, float afMaxDeltaXY)
      : fMaxDeltaZ(afMaxDeltaZ), fMaxDeltaXY(afMaxDeltaXY) {}
};

class Pathing {
public:
  bool GetPathingCell(TESObjectCELL *apCell, BSPathingCellPtr &aspRetCell);
  bool FindClosestPointOnNavmesh(const BSPathingCellPtr &aspCell, const NiPoint3 &arLocation,
                     FindTriangleForLocationFilter &arFilter, NiPoint3 &arRetPt);
  // The caller destroys the returned location after the sphere and close point tests.
  ScopedLocation MakePathingLocation(const NiPoint3 &arLocation, TESObjectCELL *apCell,
                               TESWorldSpace *apWorldSpace);
  bool FindClosePointViaNavMesh(const PathingRequestClosePointPtr &aspRequest, NiPoint3 *apRetPt);
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
class BSPathing {
public:
  bool CheckSphere(BSPathingLocation &arLocation, float afRadius,
                     unsigned char aucActorTraversalFlags) const;
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList *);
class ExtraDataList : public BSIntrusiveRefCounted {
public:
  void release() {
    if (!DecRef()) {
      ExtraDataList_dtor(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};

class BGSPrimitive;
class INSTANCE_FILTER;
struct NEW_REFR_DATA {
  virtual void HandlePre3D(TESObjectREFR *) {}
  NiPoint3 location, direction;
  TESBoundObject *object;
  TESObjectCELL *interior;
  TESWorldSpace *world;
  TESObjectREFR *reference;
  BGSPrimitive* addPrimitive;
  void *additionalData;
  struct ExtraOwner : BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> {
    ~ExtraOwner() {
      if (pPtr)
        pPtr->release();
    }
  } extra;
  INSTANCE_FILTER* instanceFilter;
  BGSObjectInstanceExtra* modExtra;
  unsigned short maxLevel;
  bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;

  NEW_REFR_DATA(TESBoundObject *apObject, const NiPoint3 &arLocation, const NiPoint3 &arDirection,
                TESObjectCELL *apInterior, TESWorldSpace *apWorld) {
    location = arLocation;
    direction = arDirection;
    object = apObject;
    interior = apInterior;
    world = apWorld;
    reference = 0;
    addPrimitive = 0;
    additionalData = 0;
    extra.pPtr = 0;
    instanceFilter = 0;
    modExtra = 0;
    maxLevel = 0;
    forcePersist = false;
    clearStillLoadingFlag = true;
    initializeScripts = true;
    initiallyDisabled = false;
  }
};
class TESDataHandler {
public:
  ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA &arData);
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TESBoundObject : public TESForm {};
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
  enum { kCommandMarker = 249 };
  TESForm *pObjectArray[394];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern TESBoundObject *pXMarker;

extern SettingT<INISettingCollection> bValidateTravelCommand;
extern SettingT<INISettingCollection> fMaxCommandTravelShiftMult;
extern float fHk2BSScaleSC_PlayerCharacter;

class PlayerCharacter : public Actor {
public:
  // Both calls use the Actor base as receiver and return through the second argument.
  ActorHandle Actor_GetActorHandle();
  CFilter Actor_GetCollisionFilter() const;
  char pad490[0x6c4 - 0x490];
  ObjectRefHandle hCommandWaitMarker;
  char pad6c8[0xb1c - 0x6c8];
  ActorHandle hActorDoingPlayerCommand;

  ObjectRefHandle FindTravelCommandLocation();
};
extern PlayerCharacter *pPlayer_2;

static __forceinline void HavokToWorld(NiPoint3 &arOut, const hkVector4f &arVector) {
  float fX = arVector.getComponent(0).getReal();
  arOut.x = fX * fHk2BSScaleSC_PlayerCharacter;
  float fY = arVector.getComponent(1).getReal();
  arOut.y = fY * fHk2BSScaleSC_PlayerCharacter;
  float fZ = arVector.getComponent(2).getReal();
  arOut.z = fZ * fHk2BSScaleSC_PlayerCharacter;
}

static inline NiPointer<Actor> ResolveActor(ActorHandle &handle) {
  NiPointer<Actor> actor;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor);
  return actor;
}

static inline void GetWorldDirection(const NiCamera &camera, NiPoint3 &dir) {
  const NiPoint4 &forward = camera.m_kWorld.m_Rotate.m_pEntry[0];
  NiPoint3 axis;
  axis.x = forward.v.x;
  axis.y = forward.v.y;
  dir.x = axis.x;
  axis.z = forward.v.z;
  dir.z = axis.z;
  dir.y = axis.y;
}

// src: PC_PDB_2019 0x140eb6810
ObjectRefHandle PlayerCharacter::FindTravelCommandLocation() {
  BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(hCommandWaitMarker);
  Actor *pActor = ResolveActor(pPlayer_2->hActorDoingPlayerCommand);
  if (pActor) {
    NiPoint3 origin(NiPoint3_ZERO);
    NiPoint3 dir;
    GetWorldDirection(*Main_spWorldRoot->spCamera, dir);
    if (Actor_GetActorHandle() == BSTSingletonSDMBase_pinstanceS_PlayerCamera->hCameraTarget && BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(0)) {
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraPosition(origin, true);
    } else {
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get1stPersonCameraPosition(origin);
      origin += data.Location;
      if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->UsesShoulderOffset()) {
        NiPoint3 shoulderOffset;
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get3rdPersonShoulderOffset(shoulderOffset, true);
        origin += shoulderOffset;
      }
    }

    bhkPickData pickData(CFilter((pPlayer_2->Actor_GetCollisionFilter().GetGroup() << 16) | 0x29), origin, dir,
                         5000.0f);
    TESObjectCELL *pParent = pPlayer_2->pParentCell;
    NiAVObject *pHit = pParent->Pick(pickData);
    if (pHit) {
      NiPoint3 targetLocation(NiPoint3_ZERO);
      TESObjectREFR *pRef = TESObjectREFR_FindReferenceFor3D(pHit);
      NiPointer<TESObjectREFR> spRef(pRef);

      TESWorldSpace *pWorldSpace = 0;
      TESObjectCELL *pCell;
      HavokToWorld(targetLocation, pickData.npResult.m_position);
      if (pRef) {
        pCell = pRef->pParentCell;
        pWorldSpace = TESObjectREFR_GetWorldSpace(pRef);
      } else if (!TESObjectREFR_GetInterior(this)) {
        pWorldSpace = TESObjectREFR_GetWorldSpace(this);
        if (pWorldSpace)
          pCell = pWorldSpace->GetCellFromWorldCoord(targetLocation);
        else
          pCell = pParentCell;
      } else
        pCell = pParentCell;
      NiPoint3 navmeshLocation(targetLocation);
      ScopedPathingCell spcell;
      FindTriangleForLocationFilterCheckDeltaZ triFilter(180.0f, 64.0f);
      if (BSTSingletonSDMBase_pinstanceS_Pathing->GetPathingCell(pCell, spcell) &&
          BSTSingletonSDMBase_pinstanceS_Pathing->FindClosestPointOnNavmesh(spcell, targetLocation, triFilter, navmeshLocation))
        targetLocation = navmeshLocation;
      bool bValid = true;
      if (bValidateTravelCommand.uValue.b) {
        float fRadius = Actor_GetRadius(pActor);
        ScopedLocation destination = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(targetLocation, pCell, pWorldSpace);
        BSPathing *pPathing = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
        if (!pPathing->CheckSphere(destination, fRadius, Actor_GetTraversalFlags(pActor))) {
          BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
          closePointRequest.ActorAttributes.ucTraversalFlags = Actor_GetTraversalFlags(pActor);
          closePointRequest.Start.SetLocation(destination);
          closePointRequest.fMinDistance = 0.01f;
          BSPathingLocation_operator_assign(&closePointRequest.MinDistLoc, destination);
          closePointRequest.ActorAttributes.fRadius = fRadius;
          closePointRequest.fMaxDistance = fMaxCommandTravelShiftMult.uValue.f * fRadius;
          closePointRequest.bPreferredTrisOnly = false;
          closePointRequest.bStochastic = true;
          NiPoint3 dest(NiPoint3_ZERO);
          if (BSTSingletonSDMBase_pinstanceS_Pathing->FindClosePointViaNavMesh(PathingRequestClosePointPtr(&closePointRequest), &dest) &&
              dest != NiPoint3_ZERO)
            targetLocation = dest;
          else
            bValid = false;
        }
      }
      if (bValid) {
        TESBoundObject *pMarker = static_cast<TESBoundObject *>(
            BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pObjectArray[BGSDefaultObjectManager::kCommandMarker]);
        if (!pMarker) {
          NEW_REFR_DATA refData(pXMarker, targetLocation, data.Angle, pCell, pWorldSpace);
          hCommandWaitMarker = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
        } else {
          NEW_REFR_DATA refData(pMarker, targetLocation, data.Angle, pCell, pWorldSpace);
          hCommandWaitMarker = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
        }
      }
      if (hCommandWaitMarker == BSUntypedPointerHandle_21_5_hNull && pActor->pCurrentProcess) {
        AIProcess_ProcessGreet_DIALOGUE_TYPE(pActor->pCurrentProcess, pActor, 4, 0x14, this, 0, false, false, true, false);
        AIProcess_SetDoingCommand(pActor->pCurrentProcess, false);
      }
    }
  }
  return hCommandWaitMarker;
}
