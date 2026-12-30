// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <float.h>
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include <new>
#include "hkcdRay.h"
#include "havok_base.h"
#include "shared/BGSEquipIndex.h"
#include "shared/CombatInventory.h"
#include "hknpCollisionTypes.h"
#include "types/CombatBehaviorController.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatBlackboard.h"
#include "types/CombatCoverSegment.h"

// @f4 0x1410090e0  game/ai/combat/CombatCoverUtilities.cpp:530
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCoverSearchData_ctor_CombatController {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    const HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
class ActorStance {
public:
  unsigned char eStance;
  unsigned char eState;
  unsigned char eSide;
  ActorStance(unsigned char aeStance, unsigned char aeState, unsigned char aeSide)
      : eStance(aeStance), eState(aeState), eSide(aeSide) {}
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;
  void Deallocate();
  void *GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
class StanceHeightStorage : public BSTSmallArrayHeapAllocator<24> {
protected:
  BSTSmallArrayHeapAllocatorCore &GetAllocator() {
    return *reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(ExtendedBuffer);
  }
  StanceHeightStorage() {
    GetAllocator().uiAllocSize = 0;
    GetAllocator().uiUsingInternalBuffer = 1;
  }
};
template <> class BSTSmallArray<float, 6> : public StanceHeightStorage, public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (GetAllocator().GetBuffer()) {
      GetAllocator().Deallocate();
      size = 0;
    }
  }
  float &operator[](unsigned index) { return static_cast<float *>(GetAllocator().GetBuffer())[index]; }
};
class TESForm;
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm* pSpace;
  BGSWorldLocation() : Point(NiPoint3::ZERO), pSpace(0) {}
};
// The actor supplies the flight test through its primary virtual table.
struct ActorMethods {
  void *other[90];
  bool (*IsFlying)(const Actor *);
};
// These direct calls pass the actor in the first argument register.
extern float Actor_GetForwardLength(const Actor *self);
extern float Actor_GetWidth(const Actor *self);
extern bool Actor_CanEnterCover(const Actor *self);
// The member call takes the actor first and the result address second.
extern void Actor_GetRangedWeaponEquipIndex(const Actor *self, BGSEquipIndex &equipIndex);
extern float Actor_GetFireLocationHorizontalOffset(const Actor *self, BGSEquipIndex aEquipIndex, const ActorStance &arStance);
extern float Actor_GetFireLocationVerticalOffset(const Actor *self, BGSEquipIndex aEquipIndex, const ActorStance &arStance);
enum ACTOR_STANCE_LOCATION { kStanceOrigin = 0 };
extern bool Actor_GetStanceLocationOffset(const Actor *self, ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance &arStance,
                          NiPoint3 &arStanceLocationOffset);
extern void Actor_GetStanceHeights(const Actor *self, BSTSmallArray<float, 6> &arHeightArray);
extern float Actor_GetFloatHeight(const Actor *self);
class CombatPath {
public:
  enum SPEED { kSpeedRun = 5 };
  static float CalculateSpeed(Actor *apActor, SPEED aeSpeed);
};
class BSNavmeshCoverEdge {
public:
  static unsigned char GetCoverHeight(float afHeight, bool abRoundUp, bool abRoundDown);
};
class CombatAimController : public NiRefObject {
public:
  char aimData[0x34 - 0x10];
  unsigned int uiFlags;
  void ClearAim();
};
class CombatAimControllerOwner {
public:
  struct Methods {
    void *other[15];
    CombatAimController *(*GetAimController)(CombatAimControllerOwner *);
  } *methods;
  CombatAimController *GetAimController() { return methods->GetAimController(this); }
};
class CombatGroup {
public:
  void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3, BSTArrayHeapAllocator> &arLastSeenLocationArray, float afMaxTime,
                                        Actor *apIgnoreActor) const;
  bool GetTargetLastVisibleLocation(Actor *apTarget, BGSWorldLocation &arLastVisibleLocation, float afMaxTime) const;
};
class CombatState {
public:
  char stateData[0x21];
  bool bInCover;
  bool bTargetVisible;
  bool bLeavingCover;
  char targetData[0x3c - 0x24];
  NiPoint3 TargetLastKnownAimLocation;
  AITimeStamp TargetLastKnownAimTime;
  bool GetTargetLastSuspectedLocation(NiPoint3 &arLastSuspectedLocation) const;
  bool IsInCover() const { return bInCover && !bLeavingCover; }
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0xb0 - 0x70];
  CombatAimControllerOwner *pAimControllerOwner;
  char cacheState[0x178 - 0xb8];
  Actor *spCachedAttacker, *spCachedTarget;
};
enum ACTOR_LOS_LOCATION { kTargetAim = 2 };
class CombatUtilities {
public:
  static NiPoint3 GetTargetAttackOffset(TESObjectREFR *apTarget, ACTOR_LOS_LOCATION aeLOSLocation);
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT() : Flags(0) {}
  bool IsSet(T aFlag) const { return (Flags & aFlag) != 0; }
  void Set(T aFlag, bool abSet) {
    if (abSet)
      Flags |= aFlag;
    else
      Flags &= ~aFlag;
  }
};
class CombatRange {
public:
  float fMin, fMax;
  CombatRange() : fMin(0.0f), fMax(0.0f) {}
};
inline float NiMax(float a, float b) { return a > b ? a : b; }
inline float NiAbs(float a) { return fabsf(a); }
extern const float real_7f7fffff;
extern float AITimer_fTimer;
extern float fCombatCoverMinHeightMult_uValue_str;
extern float fCombatCoverLowNarrowCoverHeightMult_uValue_str;
extern float fCombatCoverSecondaryThreatLastSeenTime_uValue_str;
extern float fCombatCoverLastVisibleLocationTime_uValue_str;
extern float fCombatCoverLastVisibleLocationDistance_uValue_str;
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    const ActorHandle &selected = ptr ? BSUntypedPointerHandle_21_5_hNull : h;
    handle.iBits = selected.iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, held);
      actor = held;
    } else {
      actor = source.direct;
    }
  }
};
class CombatCoverSearchData {
public:
  ActorHandle hActor;
  CombatFlagsT<int> Flags;
  CombatRange OptimalRange;
  CombatRange MaximumRange;
  float fActorRadius;
  float fActorHighAttackOffset;
  float fActorLowAttackOffset;
  float fActorSpeed;
  unsigned char ucActorMinCoverHeight;
  unsigned char ucActorVeryLowCoverHeight;
  unsigned char ucActorLowCoverHeight;
  unsigned char ucActorLowNarrowCoverHeight;
  unsigned char ucActorMidCoverHeight;
  unsigned char ucActorHighCoverHeight;
  unsigned char ucActorStandCoverHeight;
  unsigned char ucActorCrouchCoverHeight;
  NiPoint3 ActorLocation;
  NiPoint3 ThreatLocation;
  NiPoint3 ThreatAimLocation;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> SecondaryThreatArray;
  NiPointer<CombatAimController> spAimController;
  CombatCoverSearchData(CombatController *apCombatController, CombatFlagsT<int> aFlags,
                        const CombatRange &arOptimalRange, const CombatRange &arMaximumRange);
  __forceinline float GetHorizontalAttackOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                                unsigned char aeStance) const {
    float foffset = Actor_GetFireLocationHorizontalOffset(apActor, aEquipIndex, ActorStance(aeStance, 1, 0));
    NiPoint3 stanceOffset(NiPoint3::ZERO);
    if (!(foffset > 0.0f)) {
      if (Flags.IsSet(4) && Actor_GetStanceLocationOffset(apActor, kStanceOrigin, ActorStance(aeStance, 1, 0), stanceOffset))
        foffset = stanceOffset.x;
      if (!(foffset > 0.0f))
        foffset = -1.0f;
    }
    return foffset;
  }
  __forceinline float GetVerticalAttackOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                              unsigned char aeStance) const {
    float foffset = Actor_GetFireLocationVerticalOffset(apActor, aEquipIndex, ActorStance(aeStance, 1, 0));
    NiPoint3 stanceOffset(NiPoint3::ZERO);
    if (foffset > 0.0f)
      return foffset;
    if (Flags.IsSet(4) && Actor_GetStanceLocationOffset(apActor, kStanceOrigin, ActorStance(aeStance, 1, 0), stanceOffset))
      foffset = stanceOffset.z;
    return foffset > 0.0f ? foffset : -1.0f;
  }
};
// src: PC_PDB_2019 0x1410090e0
CombatCoverSearchData::CombatCoverSearchData(CombatController *apCombatController, CombatFlagsT<int> aFlags,
                                             const CombatRange &arOptimalRange, const CombatRange &arMaximumRange)
    : ThreatAimLocation(NiPoint3::ZERO) {
  const ActorHandle hAttacker = apCombatController->hAttacker;
  ActorRef spattacker(ActorSource(apCombatController->spCachedAttacker, hAttacker));
  const ActorHandle hTarget = apCombatController->hTarget;
  ActorRef sptarget(ActorSource(apCombatController->spCachedTarget, hTarget));
  hActor.iBits = apCombatController->hAttacker.iBits;
  Flags = aFlags;
  fActorRadius = NiMax(Actor_GetWidth(spattacker.actor) * 0.5f, Actor_GetForwardLength(spattacker.actor));
  fActorSpeed = CombatPath::CalculateSpeed(spattacker.actor, CombatPath::kSpeedRun);
  OptimalRange = arOptimalRange;
  MaximumRange = arMaximumRange;
  Flags.Set(0x20000, apCombatController->pCombatState->IsInCover());
  bool bcanEnterCover = Actor_CanEnterCover(spattacker.actor) && !aFlags.IsSet(0x100);
  Flags.Set(0x10000, bcanEnterCover);
  BGSEquipIndex equipIndex;
  Actor_GetRangedWeaponEquipIndex(spattacker.actor, equipIndex);
  fActorHighAttackOffset = bcanEnterCover ? GetHorizontalAttackOffset(spattacker.actor, equipIndex, 5) : real_7f7fffff;
  fActorLowAttackOffset = bcanEnterCover ? GetHorizontalAttackOffset(spattacker.actor, equipIndex, 4) : real_7f7fffff;
  float fmidHeight = bcanEnterCover ? GetVerticalAttackOffset(spattacker.actor, equipIndex, 3) : real_7f7fffff;
  float fveryLowHeight = GetVerticalAttackOffset(spattacker.actor, equipIndex, 1);
  BSTSmallArray<float, 6> heightArray;
  Actor_GetStanceHeights(spattacker.actor, heightArray);
  if ((*reinterpret_cast<ActorMethods *const *>(spattacker.actor))->IsFlying(spattacker.actor)) {
    float ffloatHeight = Actor_GetFloatHeight(spattacker.actor);
    if (ffloatHeight > 0.0f) {
      for (unsigned int i = 0; i < 6; ++i)
        heightArray[i] += ffloatHeight;
    }
  }
  bool buseCover = bcanEnterCover || Flags.IsSet(1);
  ucActorStandCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(heightArray[0], true, false);
  ucActorCrouchCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(heightArray[1], true, false);
  ucActorMinCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(fCombatCoverMinHeightMult_uValue_str * heightArray[1], true, false);
  ucActorVeryLowCoverHeight = BSNavmeshCoverEdge::GetCoverHeight(fveryLowHeight, false, false);
  ucActorLowCoverHeight =
      buseCover ? BSNavmeshCoverEdge::GetCoverHeight(heightArray[3], true, false) : ucActorCrouchCoverHeight;
  ucActorLowNarrowCoverHeight = buseCover
                                    ? BSNavmeshCoverEdge::GetCoverHeight(fCombatCoverLowNarrowCoverHeightMult_uValue_str * heightArray[3], true, false)
                                    : ucActorCrouchCoverHeight;
  unsigned char ucminMidHeight = ucActorLowCoverHeight + BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY;
  unsigned char ucmidHeight = BSNavmeshCoverEdge::GetCoverHeight(fmidHeight, false, false);
  ucActorMidCoverHeight = ucmidHeight > ucminMidHeight ? ucmidHeight : ucminMidHeight;
  ucActorHighCoverHeight =
      buseCover ? BSNavmeshCoverEdge::GetCoverHeight(heightArray[5], true, false) : ucActorStandCoverHeight;
  ActorLocation = spattacker.actor->data.Location;
  ThreatLocation = sptarget.actor->data.Location;
  apCombatController->pCombatGroup->BuildTargetLastSeenLocationArray(SecondaryThreatArray, fCombatCoverSecondaryThreatLastSeenTime_uValue_str,
                                                                      sptarget.actor);
  if (!apCombatController->pCombatState->bTargetVisible) {
    apCombatController->pCombatState->GetTargetLastSuspectedLocation(ThreatLocation);
    OptimalRange.fMin = 0.0f;
    MaximumRange.fMin = 0.0f;
  }
  if (Flags.IsSet(1)) {
    if (apCombatController->pAimControllerOwner) {
      spAimController = apCombatController->pAimControllerOwner->GetAimController();
      CombatAimController *paimController = spAimController;
      paimController->uiFlags |= 2;
      paimController->ClearAim();
    }
    BGSWorldLocation targetLastVisibleWorldLocation;
    CombatState *pstate = apCombatController->pCombatState;
    if (pstate->bTargetVisible) {
      if (AITimer_fTimer - AITimeStamp(pstate->TargetLastKnownAimTime).fTimeStamp < fCombatCoverLastVisibleLocationTime_uValue_str)
        ThreatAimLocation = pstate->TargetLastKnownAimLocation;
      else if (apCombatController->pCombatGroup->GetTargetLastVisibleLocation(
                   sptarget.actor, targetLastVisibleWorldLocation, fCombatCoverLastVisibleLocationTime_uValue_str))
        ThreatAimLocation = targetLastVisibleWorldLocation.Point;
    }
    const float aimX = ThreatAimLocation.x;
    if (ThreatAimLocation == NiPoint3::ZERO || NiAbs(aimX - ThreatLocation.x) >= fCombatCoverLastVisibleLocationDistance_uValue_str ||
        NiAbs(ThreatAimLocation.y - ThreatLocation.y) >= fCombatCoverLastVisibleLocationDistance_uValue_str)
      ThreatAimLocation = ThreatLocation + CombatUtilities::GetTargetAttackOffset(sptarget.actor, kTargetAim);
  }
}
}   // namespace ns_CombatCoverSearchData_ctor_CombatController
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14100c530  game/ai/combat/CombatCoverUtilities.cpp:1468
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCoverUtilities_CheckCoverLocation_CombatCoverEdge {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
template<int V0, int V1> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& akOther) : iBits(akOther.iBits) {}
    unsigned int iBits;
};

extern const float DEG_1_CombatCoverUtilities;
extern float fCombatCoverSecondaryThreatMinDistance_uValue_str;
extern float fCombatCoverSearchCheckAngleOffset_uValue_str;
extern unsigned uioffset_CombatCoverUtilities_2;
extern unsigned S28_CombatCoverUtilities;
extern unsigned uioffset_CombatCoverUtilities_3;
extern unsigned S29_CombatCoverUtilities;

enum ACTOR_STANCE
{
    ACTOR_STANCE_NONE = 0
};


class BSPathingLocation
{
public:
    BSPathingLocation(const NiPoint3& akLocation, const BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>& aspCell);
    BSPathingLocation(const NiPoint3& akLocation, const BSPathingLocation& akOther);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class CombatCoverLocation;
class CombatPathingRequest
{
public:
    unsigned char pad[0xdc];
    unsigned char ucFlags;
};

class BSNavmeshInfo
{
public:
    unsigned char pad[0x50];
    BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> spCell;
};

class CombatCoverEdge
{
public:
    BSNavmeshInfo* hEdge;
    unsigned char pad[0x30 - 8];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float GetHeading() const;
};

class CombatCoverEdgeSegment
{
public:
    unsigned int uiType;
    unsigned short usPad;
    short sFlags;
};

class ActorStance
{
public:
    unsigned char eStance;
    unsigned char ucOne;
    unsigned char ucFlip;
};

class CombatCoverSearchData
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    unsigned char pad04[2];
    unsigned char ucFlags;
    unsigned char pad07[9];
    float fMinDist;
    float fMaxDist;
    float fNavmeshRadius;
    float fExtentA;
    float fExtentB;
    float fRadiusScale;
    unsigned char pad28[0x14];
    NiPoint3 ThreatLocation;
    unsigned char pad48[0x10];
    BSTArray<NiPoint3, BSTArrayHeapAllocator> ThreatLocations;

    inline float GetNavmeshRadius() const { return fNavmeshRadius; }
    bool CheckRange(const NiPoint3& akPos, float afRange) const;
    bool CheckSecondaryThreatDistance(const NiPoint3& akPos, float afDist) const;
    ACTOR_STANCE GetActorStance(const CombatCoverEdgeSegment& arSegment, float afOffset) const;
    bool CheckAim(const ActorStance& arStance, float afHeading, const NiPoint3& akPos) const;
};

class CombatCoverSearch
{
public:
    unsigned char pad[0x10];
    CombatCoverSearchData SearchData;
    unsigned char pad2[0x138 - 0x10 - sizeof(CombatCoverSearchData)];
    const CombatPathingRequest* pRequest;
    unsigned char pad3[0x164 - 0x140];
    float fCurrentCoverOffset;

    bool CheckSearchArea(const NiPoint3& akPos);

    __forceinline unsigned char GetNavmeshFlags() const {
        return pRequest ? pRequest->ucFlags : 1;
    }
};

class CombatCoverMap
{
public:
    CombatCoverLocation* ReserveCover(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment,
                                      const CombatCoverSearch* apSearch, float afOffset);
};
extern CombatCoverMap* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;

class CombatCoverLocation
{
public:
    void Initialize(const CombatCoverSearchData& arData, const NiPoint3& akCover, const NiPoint3& akAttack,
                    float afOffset, ACTOR_STANCE aeStance);
};

class CombatPositionMap
{
public:
    bool CheckPosition(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, float afRadius,
                       const NiPoint3& akPos) const;
};
extern CombatPositionMap* BSTSingletonSDMBase_pinstanceS_CombatPositionMap;

class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor,
                                 const NiPoint3& akPos, float afRadius, float afScale) const;
};
extern CombatThreatMap* BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

class CombatUtilities
{
public:
    static bool CheckNavmeshLocation(BSPathingLocation& arLoc, float afRadius, unsigned char aucFlags);
    static bool CheckNavmeshLocation(const BSPathingLocation& arLoc, float afRadius, unsigned char aucFlags);
};

class CombatCoverUtilities
{
public:
    static CombatCoverLocation* CheckCoverLocation(const CombatCoverEdge& arCoverEdge,
                                                   const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                   float afCoverOffset, CombatCoverSearch* apCoverSearch);
    static bool CheckCover(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment,
                           const NiPoint3& akPos, unsigned int auiDir, const NiPoint3& akThreat);
    static bool GetCoverOffsetEdge(float afOffset);
    static bool CheckCoverAngle(const CombatCoverEdge& arEdge, const NiPoint3& akPos, const NiPoint3& akThreat,
                                bool abEdge, unsigned int auiDir, float afAngle);

protected:
    static float CalculateCoverLocations(const CombatCoverEdge& arEdge, const CombatCoverEdgeSegment& arSegment,
                                         const CombatCoverSearchData& arData, float afOffset, NiPoint3& akCover,
                                         NiPoint3& akAttack);
    static void AdjustCoverLocations(const CombatCoverEdgeSegment& arSegment, const CombatCoverSearchData& arData,
                                     NiPoint3& akCover, NiPoint3& akAttack);
    static bool CheckThreatLOS(BSPathingLocation& arLoc, const BSTArray<NiPoint3, BSTArrayHeapAllocator>& arThreats);
};

static __forceinline bool GetOffsetAttackFlag(float afOffset)
{
    if (!(S29_CombatCoverUtilities & 1)) {
        S29_CombatCoverUtilities |= 1;
        uioffset_CombatCoverUtilities_3 = 0;
    }
    return (((const unsigned char*)&afOffset)[uioffset_CombatCoverUtilities_3] & 2) != 0;
}

static __forceinline unsigned int GetOffsetOrient(float afOffset)
{
    if (!(S28_CombatCoverUtilities & 1)) {
        S28_CombatCoverUtilities |= 1;
        uioffset_CombatCoverUtilities_2 = 0;
    }
    return ((const unsigned char*)&afOffset)[uioffset_CombatCoverUtilities_2] & 1;
}

static __forceinline bool CheckAttackRangeSq(const NiPoint3& akAttack, const NiPoint3& akThreat, const CombatCoverSearchData& arData)
{
    NiPoint3 d = akAttack - akThreat;
    float fDistSq = d.x * d.x + d.y * d.y + d.z * d.z;
    float fMax = arData.fMaxDist;
    float fMin = arData.fMinDist;
    return fDistSq >= fMin * fMin && fDistSq <= fMax * fMax;
}
static __forceinline bool CheckNavWrap(unsigned char aucFlags, float afRadius, const BSPathingLocation& arLoc)
{
    return CombatUtilities::CheckNavmeshLocation(arLoc, afRadius, aucFlags);
}
static __forceinline NiPoint3 MulScalarLeft(float f, const NiPoint3& v)
{
    return NiPoint3(v.x * f, v.y * f, v.z * f);
}

// src: PC_PDB_2019 0x14100c530
CombatCoverLocation* CombatCoverUtilities::CheckCoverLocation(const CombatCoverEdge& arCoverEdge,
                                                              const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                              float afCoverOffset,
                                                              CombatCoverSearch* apCoverSearch)
{
    CombatCoverLocation* pLocation = 0;
    NiPoint3 coverLocation;
    NiPoint3 attackLocation;
    CombatCoverSearchData& data = apCoverSearch->SearchData;

    float fResult = CalculateCoverLocations(arCoverEdge, arCoverEdgeSegment, data, afCoverOffset, coverLocation,
                                            attackLocation);

    bool bUseAttack = (data.ucFlags & 1) && fResult != -FLT_MAX && GetOffsetAttackFlag(afCoverOffset);
    NiPoint3& rChosen = bUseAttack ? attackLocation : coverLocation;
    bool bCheckAttack = fResult != -FLT_MAX && !bUseAttack;

    if (apCoverSearch->CheckSearchArea(rChosen)) {
        unsigned int uiDir = GetOffsetOrient(afCoverOffset);

        int iFlags = arCoverEdgeSegment.sFlags;
        bool bOffsetCover = (bool)(((unsigned)iFlags >> 2) & 1) &&
            !(!uiDir ? (bool)(((unsigned)iFlags >> 4) & 1) : (bool)(((unsigned)iFlags >> 3) & 1));
        NiPoint3 kCheckLoc = bOffsetCover ? (rChosen + MulScalarLeft((arCoverEdgeSegment.uiType == 6) ? data.fExtentA : data.fExtentB, !uiDir ? -arCoverEdge.EdgeVector : arCoverEdge.EdgeVector) * 0.5f) : rChosen;

        if (fResult != FLT_MAX && CheckCover(arCoverEdge, arCoverEdgeSegment, kCheckLoc, uiDir, data.ThreatLocation)) {
            if (CheckCoverAngle(arCoverEdge, attackLocation, data.ThreatLocation, GetCoverOffsetEdge(afCoverOffset), uiDir,
                                DEG_1_CombatCoverUtilities * fCombatCoverSearchCheckAngleOffset_uValue_str) &&
                data.CheckRange(rChosen, 0.0f)) {
                if (!bCheckAttack || CheckAttackRangeSq(attackLocation, data.ThreatLocation, data)) {
                    if (data.CheckSecondaryThreatDistance(rChosen, fCombatCoverSecondaryThreatMinDistance_uValue_str)) {
                        BSPathingLocation coverPathingLocation(rChosen, arCoverEdge.hEdge->spCell);
                        if (CombatUtilities::CheckNavmeshLocation(coverPathingLocation, data.fNavmeshRadius, apCoverSearch->GetNavmeshFlags()) &&
                            BSTSingletonSDMBase_pinstanceS_CombatPositionMap->CheckPosition(data.hActor, data.fNavmeshRadius, rChosen)) {
                            bool bAttackFail = bCheckAttack &&
                                (!CombatUtilities::CheckNavmeshLocation(BSPathingLocation(attackLocation, coverPathingLocation), data.GetNavmeshRadius(), apCoverSearch->GetNavmeshFlags()) ||
                                 !BSTSingletonSDMBase_pinstanceS_CombatPositionMap->CheckPosition(data.hActor, data.fNavmeshRadius, attackLocation));
                            if (!bAttackFail) {
                                float fScale = apCoverSearch->fCurrentCoverOffset / data.fRadiusScale;
                                if (!BSTSingletonSDMBase_pinstanceS_CombatThreatMap->CheckLocationForThreats(data.hActor, coverLocation, data.fNavmeshRadius, fScale) &&
                                    !(bCheckAttack && BSTSingletonSDMBase_pinstanceS_CombatThreatMap->CheckLocationForThreats(data.hActor, attackLocation, data.fNavmeshRadius, fScale))) {
                                    BSPathingLocation checkCoverPathingLocation(kCheckLoc, coverPathingLocation);
                                    if (!CheckThreatLOS(checkCoverPathingLocation, data.ThreatLocations)) {
                                        AdjustCoverLocations(arCoverEdgeSegment, data, coverLocation, attackLocation);
                                        ActorStance stance;
                                        stance.eStance = (unsigned char)data.GetActorStance(arCoverEdgeSegment, afCoverOffset);
                                        stance.ucOne = 1;
                                        stance.ucFlip = (uiDir == 0);
                                        if (data.CheckAim(stance, arCoverEdge.GetHeading(), attackLocation)) {
                                            pLocation = BSTSingletonSDMBase_pinstanceS_CombatCoverMap->ReserveCover(arCoverEdge, arCoverEdgeSegment, apCoverSearch, afCoverOffset);
                                            if (pLocation) {
                                                pLocation->Initialize(data, coverLocation, attackLocation, fResult, (ACTOR_STANCE)stance.eStance);
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return pLocation;
}
}   // namespace ns_CombatCoverUtilities_CheckCoverLocation_CombatCoverEdge
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14100cc40  game/ai/combat/CombatCoverUtilities.cpp:2301
namespace ns_CombatCoverUtilities_CheckCoverEdge_CombatCoverEdge {
static inline float AbsFloat(float fVal)
{
    return fVal < 0.0f ? -fVal : fVal;
}

extern float fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str;

struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    uint16_t GetCoverIndexForEdge(uint16_t ausTriangle, int aiEdge) const;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(&apObj->uiRefCount) == 0)
            delete apObj;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavmesh) const;
};

namespace BSNavmeshCoverUtilities
{
    void GetCoverEdgeVertices(const BSNavmesh* apNavmesh, uint16_t ausIndex0, uint16_t ausIndex1, NiPoint3& arVertex0, NiPoint3& arVertex1);
}

struct BSNavmeshEdgeHandle
{
    BSNavmeshInfo* pNavmeshInfo;
    uint16_t usTriangle;
    uint16_t usUnused0A;
    uint32_t uiUnused0C;
    int iEdge;
    uint32_t uiUnused14;
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverUtilities
{
public:
    static bool CheckCoverEdge(const CombatCoverEdge& arCoverEdge);
};

// src: PC_PDB_2019 0x14100cc40
bool CombatCoverUtilities::CheckCoverEdge(const CombatCoverEdge& arCoverEdge)
{
    bool bResult = false;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.hEdge.pNavmeshInfo && arCoverEdge.hEdge.pNavmeshInfo->GetNavMesh(spnavmesh))
    {
        uint16_t usEdgeCover = spnavmesh->GetCoverIndexForEdge(arCoverEdge.hEdge.usTriangle, arCoverEdge.hEdge.iEdge);
        uint16_t usExpected = arCoverEdge.usCoverEdgeIndexArray[0];
        if (usEdgeCover == usExpected)
        {
            NiPoint3 vertexArray[2];
            BSNavmeshCoverUtilities::GetCoverEdgeVertices(
                spnavmesh,
                usExpected,
                arCoverEdge.usCoverEdgeIndexArray[1],
                vertexArray[0],
                vertexArray[1]);
            if (AbsFloat(vertexArray[0].x - arCoverEdge.VertexArray[0].x) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str &&
                AbsFloat(vertexArray[0].y - arCoverEdge.VertexArray[0].y) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str &&
                AbsFloat(vertexArray[0].z - arCoverEdge.VertexArray[0].z) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str &&
                AbsFloat(vertexArray[1].x - arCoverEdge.VertexArray[1].x) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str &&
                AbsFloat(vertexArray[1].y - arCoverEdge.VertexArray[1].y) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str &&
                AbsFloat(vertexArray[1].z - arCoverEdge.VertexArray[1].z) < fCombatCoverCheckCoverEdgeVertexThreshold_uValue_str)
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_CombatCoverUtilities_CheckCoverEdge_CombatCoverEdge

// @f4 0x14100eea0  game/ai/combat/CombatCoverUtilities.cpp:1979
namespace ns_CombatCoverUtilities_ClipCoverSegment {
// src: PC_PDB_2019 0x14100eea0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

class BSNavmesh;
class BSNavmeshInfo;
class CombatCoverLocation;
template <class TSmartPointerObject> struct BSTSmartPointerIntrusiveRefCount;
template <class TSmartPointerObject, template <class TSmartPointerTraitsObject> class TSmartPointerTraits> class BSTSmartPointer;



// src: PDB 1.10.155 (the navmesh: the reference count base, QNavmeshID and QCoverEdge; the rest is a gap named by its offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;
    unsigned char unknown00c[0x1fc];
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausCoverEdgeIndex) const;
};

// src: PDB 1.10.155 (the smart pointer: the constructors, the destructor, the assignment and the dereference)
template <>
class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(BSNavmesh* apPtr);
    BSTSmartPointer(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arOther);
    ~BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>()
    {
        BSNavmesh* pDel = pPtr;
        if (pDel != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&pDel->uiRefCount)) == 0)
        {
            delete pDel;
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    BSNavmesh* operator->() const { return pPtr; }
    BSNavmesh* pPtr;
};

// src: PDB 1.10.155 (the navmesh info: GetNavMesh; the rest is a gap named by its offset)
class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arNavMesh) const;
    unsigned char unknown000[0x60];
};

// src: PDB 1.10.155 (the triangle handle: the navmesh info pointer)
class BSNavmeshTriHandle
{
public:
    BSNavmeshInfo* pNavMeshInfo;
};

// src: PDB 1.10.155 (the edge handle: its triangle handle base; the rest is a gap named by its offset)
class BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
public:
    unsigned char unknown008[0x10];
};

// src: PDB 1.10.155 (the cover edge: the handle, the vertices, the normal, the edge vector, the length, the cover key and the index array)
class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
    float QLength() const { return fLength; }
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspRetNavmesh) const
    {
        return hEdge.pNavMeshInfo != 0 && hEdge.pNavMeshInfo->GetNavMesh(arspRetNavmesh);
    }
};


namespace BSNavmeshCoverUtilities
{
    float GetVertexPosition(const BSNavmeshCoverEdge& arCoverEdge, unsigned int auiIndex);
}

// src: PDB 1.10.155 (the utilities: ClipCoverSegment and GetCoverIndex)
class CombatCoverUtilities
{
public:
    static void ClipCoverSegment(const CombatCoverEdge& arCoverEdge, float afOffset, unsigned char aucMinHeight, CombatCoverSegment& arSegment);
    static unsigned short GetCoverIndex(const CombatCoverEdge& arCoverEdge, float afOffset);
};

extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;
extern unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;

// src: PC_PDB_2019 0x14100eea0
void CombatCoverUtilities::ClipCoverSegment(const CombatCoverEdge& arCoverEdge, float afOffset, unsigned char aucMinHeight, CombatCoverSegment& arSegment)
{
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spnavmesh;
    if (arCoverEdge.GetNavMesh(spnavmesh))
    {
        unsigned short usStartIndex = 0xffff;
        unsigned short usEndIndex = 0xffff;
        if (afOffset <= 0.0f)
        {
            usEndIndex = arCoverEdge.usCoverEdgeIndexArray[0];
        }
        else if (afOffset >= arCoverEdge.QLength())
        {
            usStartIndex = arCoverEdge.usCoverEdgeIndexArray[1];
        }
        else
        {
            usStartIndex = GetCoverIndex(arCoverEdge, afOffset);
            usEndIndex = usStartIndex;
        }
        for (unsigned short usIndex = usStartIndex; usIndex != 0xffff; --usIndex)
        {
            const BSNavmeshCoverEdge& rCoverEdge = spnavmesh->QCoverEdge(usIndex);
            if ((static_cast<unsigned char>(rCoverEdge.uiData) & BSNavmeshCoverEdgeBase_HEIGHT_MASK) < aucMinHeight)
            {
                float fVertexPosition = BSNavmeshCoverUtilities::GetVertexPosition(rCoverEdge, 1) * arCoverEdge.QLength(); // Q14: the scaled vertex position, kept for the bytes (the PDB lists no such local); 422 B with it (exact), 476 B without it with 368 bytes differing
                arSegment.fStart = fVertexPosition > arSegment.fStart ? fVertexPosition : arSegment.fStart;
                break;
            }
            if ((rCoverEdge.uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) == 0)
            {
                break;
            }
        }
        for (unsigned short usIndex = usEndIndex; usIndex != 0xffff; ++usIndex)
        {
            const BSNavmeshCoverEdge& rCoverEdge = spnavmesh->QCoverEdge(usIndex);
            if ((static_cast<unsigned char>(rCoverEdge.uiData) & BSNavmeshCoverEdgeBase_HEIGHT_MASK) < aucMinHeight)
            {
                float fVertexPosition = BSNavmeshCoverUtilities::GetVertexPosition(rCoverEdge, 0) * arCoverEdge.QLength(); // Q14: the scaled vertex position, kept for the bytes (the PDB lists no such local); 422 B with it (exact), 446 B without it with 301 bytes differing
                arSegment.fEnd = fVertexPosition < arSegment.fEnd ? fVertexPosition : arSegment.fEnd;
                break;
            }
            if ((rCoverEdge.uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) == 0)
            {
                break;
            }
        }
    }
}
}   // namespace ns_CombatCoverUtilities_ClipCoverSegment

// @f4 0x14100f050  game/ai/combat/CombatCoverUtilities.cpp:1681
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCoverUtilities_FindCoverEdgeSegments {
// Names and layouts: src: PC_PDB_2019
#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

enum COVER_TYPE : int
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6,
};

template <class T>
__forceinline T BSMin(T a, T b) { return a < b ? a : b; }

template <class T>
__forceinline T BSMax(T a, T b) { return a > b ? a : b; }

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() {}
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    bool Check(T aFlag) const { return (Flags & aFlag) != 0; }
    void Set(T aFlag, bool abSet)
    {
        if (abSet)
            Flags = static_cast<T>(Flags | aFlag);
        else
            Flags = static_cast<T>(Flags & ~aFlag);
    }

    T Flags;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const T1& a1, const T2& a2) : first(a1), second(a2) {}
    T1 first;
    T2 second;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    void Deallocate();

    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return uiUsingInternalBuffer ? &Buffer.InternalA[0] : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? &Buffer.InternalA[0] : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator()
    {
        Core.Initialize();
    }
    ~BSTSmallArrayHeapAllocator() {}

    unsigned int QAllocSize() const { return Core.QAllocSize(); }
    void* QBuffer() { return Core.QBuffer(); }
    const void* QBuffer() const { return Core.QBuffer(); }
    void Deallocate() { Core.Deallocate(); }

    BSTSmallArrayHeapAllocatorCore Core;
    unsigned char BufferSpaceExtension[N - 8];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const T* operator->() const { return p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };

    BSTArray() {}
    ~BSTArray()
    {
        if (this->Core.uiUsingInternalBuffer || this->Core.Buffer.pExternal)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }
    const T* QBuffer() const { return static_cast<const T*>(Allocator::QBuffer()); }
    unsigned int QSize() const { return this->size; }

    T& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return QBuffer()[auiIndex]; }

    const_iterator begin() const { return const_iterator(this->size == 0 ? 0 : QBuffer()); }
    const_iterator end() const { return const_iterator(this->size == 0 ? 0 : QBuffer() + this->size); }

    unsigned int Add(const T& arVal);

    template <class A1, class A2, class A3, class A4, class A5>
    unsigned int Add(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5);

    template <class A1, class A2>
    __forceinline unsigned int Emplace2(const A1& a1, const A2& a2)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pDest = &QBuffer()[uiIndex];
            if (pDest)
            {
                new (pDest) T(a1, a2);
            }
        }
        return uiIndex;
    }

    template <class A1, class A2, class A3, class A4, class A5>
    __forceinline unsigned int Emplace5(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pDest = &QBuffer()[uiIndex];
            if (pDest)
            {
                new (pDest) T(a1, a2, a3, a4, a5);
            }
        }
        return uiIndex;
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
public:
};

struct BSNavmeshCoverEdgeBase
{
    struct BitMask
    {
        unsigned int uiMask;
        unsigned int uiStart;
        unsigned int uiBits;
        unsigned int uiShift;
    };
};

extern BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_HEIGHT_MASK;    // HEIGHT_MASK
extern BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[2]; // CONTINUOUS_MASK[2]
extern BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_LOS_MASK[2]; // LOS_MASK[2]
extern BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[2]; // EXTEND_EDGE_MASK[2]
extern const unsigned char BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT;                // LEDGE_COVER_HEIGHT (16)
extern const float BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT;                        // VERTEX_POSITION_MULT (1/65535)
extern float fCombatCoverReservationRadius_uValue_str;                              // fCombatCoverEdgeOffset
extern const float real_7f7fffff;                        // NI_INFINITY (FLT_MAX)
extern const float real_38d1b717;                        // FPERROR (0.0001f)

class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase
{
public:
    unsigned char QHeight() const { return static_cast<unsigned char>(uiData & BSNavmeshCoverEdgeBase_HEIGHT_MASK.uiMask); }
    unsigned int QContinuous() const { return uiData & (BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[0].uiMask | BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[1].uiMask); }
    unsigned int QContinuous(unsigned int auiEnd) const { return uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[auiEnd].uiMask; }
    unsigned int QHasLOS() const { return uiData & (BSNavmeshCoverEdgeBase_LOS_MASK[0].uiMask | BSNavmeshCoverEdgeBase_LOS_MASK[1].uiMask); }
    unsigned int QHasLOS(unsigned int auiEnd) const { return uiData & BSNavmeshCoverEdgeBase_LOS_MASK[auiEnd].uiMask; }
    unsigned int QLOSDistance(unsigned int auiEnd) const { return (uiData & BSNavmeshCoverEdgeBase_LOS_MASK[auiEnd].uiMask) >> BSNavmeshCoverEdgeBase_LOS_MASK[auiEnd].uiShift; }
    unsigned int QExtendEdge(unsigned int auiEnd) const { return (uiData & BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[auiEnd].uiMask) >> BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[auiEnd].uiShift; }
    float QVertexPosition(unsigned int auiEnd) const { return static_cast<float>(usVertexArray[auiEnd]) * BSNavmeshCoverEdgeBase_VERTEX_POSITION_MULT; }

    unsigned short usVertexArray[2]; // +0x00
    unsigned int uiData;             // +0x04
};

class BSNavmeshVertex
{
public:
    NiPoint3 Location;
};

class BSNavmesh
{
public:
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const;
    NiPoint3 GetVertexLocation(unsigned short ausIndex) const { return pVertices[ausIndex].Location; }

    unsigned char pad00[0x10];
    BSNavmeshVertex* pVertices; // +0x10
    unsigned char pad18[0x1f0];
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;     // +0x00
    unsigned short usTriIdx; // +0x08
    unsigned char pad0A[0x6];
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdgeIndex;          // +0x10
    unsigned char pad14[0x4];
};

struct BSNavmeshTriHandle
{
    BSNavmeshTriHandle& operator=(const BSNavmeshTriHandle& r)
    {
        pNavMeshInfo = r.pNavMeshInfo;
        usTriIdx = r.usTriIdx;
        return *this;
    }

    BSNavmeshInfo* pNavMeshInfo;      // +0x00
    unsigned short usTriIdx; // +0x08
    unsigned char pad0A[0x6];
};

struct BSNavmeshEdgeHandle : public BSNavmeshTriHandle
{
    BSNavmeshEdgeHandle& operator=(const BSNavmeshEdgeHandle& r)
    {
        BSNavmeshTriHandle::operator=(r);
        iEdgeIndex = r.iEdgeIndex;
        return *this;
    }

    int iEdgeIndex;          // +0x10
    unsigned char pad14[0x4];
};

class CombatNavmeshCoverEdge
{
public:
    NiPoint3 VertexArray[2];         // +0x00
    BSFastNavmeshEdgeHandle hEdge;   // +0x18
    unsigned int uiCoverKey;         // +0x30
    unsigned short usCoverEdgeIndex; // +0x34
};

class CombatCoverEdge
{
public:
    // Q14: same-TU callee CombatCoverEdge::CombatCoverEdge (0x1410085b0) does not escape vertex refs
    __declspec(noalias) CombatCoverEdge(
        const BSFastNavmeshEdgeHandle& arEdge,
        unsigned short ausStartIndex,
        unsigned short ausEndIndex,
        const NiPoint3& arStartVertex,
        const NiPoint3& arEndVertex);

    __forceinline CombatCoverEdge& operator=(const CombatCoverEdge& r)
    {
        hEdge = r.hEdge;
        VertexArray[0] = r.VertexArray[0];
        VertexArray[1] = r.VertexArray[1];
        Normal = r.Normal;
        EdgeVector = r.EdgeVector;
        fLength = r.fLength;
        uiCoverKey = r.uiCoverKey;
        usCoverEdgeIndexArray[0] = r.usCoverEdgeIndexArray[0];
        usCoverEdgeIndexArray[1] = r.usCoverEdgeIndexArray[1];
        return *this;
    }

    BSNavmeshEdgeHandle hEdge;               // +0x00
    NiPoint3 VertexArray[2];                 // +0x18
    NiPoint3 Normal;                         // +0x30
    NiPoint3 EdgeVector;                     // +0x3c
    float fLength;                           // +0x48
    unsigned int uiCoverKey;                 // +0x4c
    unsigned short usCoverEdgeIndexArray[2]; // +0x50
};

class CombatCoverData
{
public:
    CombatCoverData() {}
    CombatCoverData(COVER_TYPE aeType, unsigned char aucMinH, unsigned char aucMaxH)
        : eCoverType(aeType), Flags(0)
    {
        ucMinCoverHeight = aucMinH;
        ucMaxCoverHeight = aucMaxH;
    }

    COVER_TYPE eCoverType;          // +0x00
    unsigned char ucMinCoverHeight; // +0x04
    unsigned char ucMaxCoverHeight; // +0x05
    CombatFlagsT<short> Flags;      // +0x06
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    CombatCoverEdgeSegment() {}
    CombatCoverEdgeSegment(const CombatCoverData& arData, float afStart, float afEnd, float afLeftLOS, float afRightLOS)
        : CombatCoverData(arData)
    {
        fOffsetArray[0] = afStart;
        fOffsetArray[1] = afEnd;
        fLOSOffsetArray[0] = afLeftLOS;
        fLOSOffsetArray[1] = afRightLOS;
    }

    float fOffsetArray[2];    // +0x08
    float fLOSOffsetArray[2]; // +0x10
};

class CombatCoverSearchData
{
public:
    COVER_TYPE GetCoverType(unsigned char aucHeight, float afLength) const;

    unsigned char GetCoverHeight(COVER_TYPE aeType) const
    {
        unsigned char ucHeight = 0xFF;
        switch (aeType)
        {
        case COVER_LEDGE:
            if (ucActorCrouchCoverHeight < ucActorStandCoverHeight)
                ucHeight = BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT;
            break;
        case COVER_CROUCH:
            ucHeight = ucActorVeryLowCoverHeight;
            break;
        case COVER_VERY_LOW:
            if (ucActorVeryLowCoverHeight >= ucActorLowCoverHeight)
                ucHeight = ucActorLowCoverHeight;
            break;
        case COVER_LOW:
            ucHeight = ucActorLowCoverHeight;
            break;
        case COVER_MID:
            ucHeight = ucActorMidCoverHeight;
            break;
        case COVER_HIGH:
            ucHeight = ucActorHighCoverHeight;
            break;
        }
        return ucHeight;
    }

    float QActorWidth() const { return fActorRadius * 2.0f; }

    float QActorAttackOffset(COVER_TYPE aeType) const
    {
        return (aeType == COVER_HIGH) ? fActorHighAttackOffset : fActorLowAttackOffset;
    }

    __forceinline bool CheckUseCoverType(COVER_TYPE aeType) const
    {
        return GetCoverHeight(aeType) < 0xFF &&
            (Flags.Check(0x800) ? (aeType >= COVER_HIGH) : (Flags.Check(5) || aeType >= COVER_VERY_LOW));
    }

    bool CheckUseEdges(const CombatCoverData& arData) const
    {
        return Flags.Check(5) && arData.eCoverType >= COVER_MID;
    }

    bool CheckUseEdgeMiddle(const CombatCoverData& arData) const
    {
        return (Flags.Check(2) || arData.eCoverType < COVER_MID) && !arData.Flags.Check(4);
    }

    __forceinline float GetEdgeOffset(const CombatCoverEdgeSegment& arSegment, unsigned int auiEdge) const
    {
        float fResult = real_7f7fffff;
        if (arSegment.fLOSOffsetArray[auiEdge] < real_7f7fffff)
        {
            float fOffset = Flags.Check(0x10000) ? QActorAttackOffset(arSegment.eCoverType) : (fActorRadius + fCombatCoverReservationRadius_uValue_str);
            float fBase = Flags.Check(0x10000) ? arSegment.fLOSOffsetArray[auiEdge] : arSegment.fOffsetArray[auiEdge];

            if (arSegment.Flags.Check(4))
            {
                fResult = (arSegment.fOffsetArray[1] + arSegment.fOffsetArray[0]) * 0.5f;
            }
            else if (auiEdge == 0)
            {
                fResult = BSMin(fBase + fOffset, (arSegment.fOffsetArray[1] - fActorRadius) - real_38d1b717);
            }
            else
            {
                fResult = BSMax(fBase - fOffset, (arSegment.fOffsetArray[0] + fActorRadius) + real_38d1b717);
            }

            if (!arSegment.Flags.Check(4))
            {
                float fDist = (auiEdge == 0) ? fResult : (arSegment.fOffsetArray[1] - fResult);
                if (fDist < fActorRadius)
                    fResult = real_7f7fffff;
            }
        }
        return fResult;
    }

    unsigned int hActor;                        // +0x00
    CombatFlagsT<int> Flags;                    // +0x04
    unsigned char pad08[0x10];
    float fActorRadius;                         // +0x18
    float fActorHighAttackOffset;               // +0x1c
    float fActorLowAttackOffset;                // +0x20
    float fActorSpeed;                          // +0x24
    unsigned char ucActorMinCoverHeight;        // +0x28
    unsigned char ucActorVeryLowCoverHeight;    // +0x29
    unsigned char ucActorLowCoverHeight;        // +0x2a
    unsigned char ucActorLowNarrowCoverHeight;  // +0x2b
    unsigned char ucActorMidCoverHeight;        // +0x2c
    unsigned char ucActorHighCoverHeight;       // +0x2d
    unsigned char ucActorStandCoverHeight;      // +0x2e
    unsigned char ucActorCrouchCoverHeight;     // +0x2f
    unsigned char pad30[0x48];
};

namespace BSNavmeshCoverUtilities
{
    unsigned short FindContinuousEdgeExtent(const BSNavmesh* apNavMesh, unsigned short ausEdgeIndex, unsigned int auiDir);
    float GetVertexPosition(const BSNavmeshCoverEdge& arEdge, unsigned int auiVertex);
}

namespace
{
    class CoverSegment : public CombatCoverData
    {
    public:
        CoverSegment(unsigned short ausStart, unsigned short ausEnd, COVER_TYPE aeType, unsigned char aucMinH, unsigned char aucMaxH)
            : CombatCoverData(aeType, aucMinH, aucMaxH), usStartIndex(ausStart), usEndIndex(ausEnd)
        {
        }

        unsigned short usStartIndex; // +0x08
        unsigned short usEndIndex;   // +0x0a
    };

    class CoverHeightArray : public BSTSmallArray<BSTTuple<unsigned char, float>, 64>
    {
    public:
        CoverHeightArray() : ucMinHeight(0xFF), ucMaxHeight(0) {}

        void AddHeight(unsigned char aucHeight, float afLength)
        {
            Emplace2(aucHeight, afLength);
            ucMinHeight = BSMin(ucMinHeight, aucHeight);
            ucMaxHeight = BSMax(ucMaxHeight, aucHeight);
        }

        unsigned char ucMinHeight; // +0x210
        unsigned char ucMaxHeight; // +0x211
    };

    template <class T>
    struct BetweenFunctor
    {
        BetweenFunctor(T aMin, T aMax) : MinValue(aMin), MaxValue(aMax) {}
        bool operator()(T aVal) const { return aVal >= MinValue && aVal <= MaxValue; }
        bool TestRange(T aMin, T aMax) const { return aMin <= MaxValue && aMax >= MinValue; }
        T MinValue;
        T MaxValue;
    };

    template <class T>
    struct EqualFunctor
    {
        EqualFunctor(T aVal) : Value(aVal) {}
        bool operator()(T aVal) const { return aVal == Value; }
        bool TestRange(T aMin, T aMax) const { return aMin <= Value && aMax >= Value; }
        T Value;
    };

    template <class T>
    struct GreaterOrEqualFunctor
    {
        GreaterOrEqualFunctor(T aVal) : Value(aVal) {}
        bool operator()(T aVal) const { return aVal >= Value; }
        bool TestRange(T aMin, T aMax) const { (void)aMin; return aMax >= Value; }
        T Value;
    };

    template <class HeightPred, class LengthPred>
    __forceinline void FindCoverSegments(
        const CombatCoverSearchData& arSearchData,
        const CoverHeightArray& arHeights,
        COVER_TYPE aeCoverType,
        unsigned short ausBaseIndex,
        const HeightPred& arHeightPred,
        const LengthPred& arLengthPred,
        BSTSmallArray<CoverSegment, 32>& arSegments)
    {
        if (!arSearchData.CheckUseCoverType(aeCoverType))
            return;
        if (!arHeightPred.TestRange(arHeights.ucMinHeight, arHeights.ucMaxHeight))
            return;

        unsigned short usStart = 0xFFFF;
        unsigned char ucMin = 0xFF;
        unsigned char ucMax = 0;
        float fLen = 0.0f;
        for (unsigned short i = 0; i < arHeights.QSize() + 1; ++i)
        {
            unsigned char h = 0;
            if (i < arHeights.QSize() && (h = arHeights[i].first) != 0 && arHeightPred(h))
            {
                usStart = BSMin(usStart, i);
                ucMin = BSMin(ucMin, h);
                ucMax = BSMax(ucMax, h);
                fLen += arHeights[i].second;
            }
            else if (usStart != 0xFFFF)
            {
                if (arLengthPred(fLen))
                {
                    arSegments.Emplace5(
                        static_cast<unsigned short>(ausBaseIndex + usStart),
                        static_cast<unsigned short>(ausBaseIndex + static_cast<unsigned short>(i - 1)),
                        aeCoverType,
                        ucMin,
                        ucMax);
                }
                usStart = 0xFFFF;
                ucMin = 0xFF;
                ucMax = 0;
                fLen = 0.0f;
            }
        }
    }
}

class CombatCoverUtilities
{
protected:
    static bool FindCoverEdgeSegments(
        const CombatCoverSearchData& arSearchData,
        const CombatNavmeshCoverEdge& arNavmeshEdge,
        CombatCoverEdge& arCoverEdge,
        BSTSmallArray<CombatCoverEdgeSegment, 16>& arCoverEdgeSegmentArray);
};

// src: PC_PDB_2019 0x14100f050
bool CombatCoverUtilities::FindCoverEdgeSegments(
    const CombatCoverSearchData& arSearchData,
    const CombatNavmeshCoverEdge& arNavmeshEdge,
    CombatCoverEdge& arCoverEdge,
    BSTSmallArray<CombatCoverEdgeSegment, 16>& arCoverEdgeSegmentArray)
{
    BSNavmesh* pNavMesh = arNavmeshEdge.hEdge.pNavMesh;
    unsigned short usCoverEdgeIndex = arNavmeshEdge.usCoverEdgeIndex;
    const BSNavmeshCoverEdge& rStartEdge = pNavMesh->QCoverEdge(usCoverEdgeIndex);
    BSTSmallArray<CoverSegment, 32> segmentArray;

    if (rStartEdge.QContinuous())
    {
        unsigned short usEndIndex = BSNavmeshCoverUtilities::FindContinuousEdgeExtent(pNavMesh, usCoverEdgeIndex + 1, 1);
        const BSNavmeshCoverEdge& rEndEdge = pNavMesh->QCoverEdge(usEndIndex);

        {
            NiPoint3 coverEdgeVertexArray[2];
            coverEdgeVertexArray[0] = pNavMesh->pVertices[rStartEdge.usVertexArray[0]].Location;
            coverEdgeVertexArray[1] = pNavMesh->pVertices[rEndEdge.usVertexArray[1]].Location;
            arCoverEdge = CombatCoverEdge(
                arNavmeshEdge.hEdge,
                usCoverEdgeIndex,
                usEndIndex,
                coverEdgeVertexArray[0],
                coverEdgeVertexArray[1]);
        }

        if (arCoverEdge.fLength >= arSearchData.fActorRadius)
        {
            CoverHeightArray heightArray;
            for (unsigned short usIdx = usCoverEdgeIndex; usIdx <= usEndIndex; ++usIdx)
            {
                const BSNavmeshCoverEdge& rEdge = pNavMesh->QCoverEdge(usIdx);
                unsigned char ucHeight = rEdge.QHeight();
                float fEdgeLength = arCoverEdge.fLength;
                float fPos1 = BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 1);
                float fPos0 = BSNavmeshCoverUtilities::GetVertexPosition(rEdge, 0);
                heightArray.AddHeight(ucHeight, (fPos1 - fPos0) * fEdgeLength);
            }

            FindCoverSegments(arSearchData, heightArray, COVER_LEDGE, usCoverEdgeIndex,
                EqualFunctor<unsigned char>(BSNavmeshCoverEdgeBase_LEDGE_COVER_HEIGHT),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_CROUCH, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorMinCoverHeight, arSearchData.ucActorVeryLowCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_VERY_LOW, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorLowCoverHeight, arSearchData.ucActorVeryLowCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_LOW, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorLowCoverHeight, static_cast<unsigned char>(arSearchData.ucActorMidCoverHeight - 1)),
                GreaterOrEqualFunctor<float>(arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_MID, usCoverEdgeIndex,
                BetweenFunctor<unsigned char>(arSearchData.ucActorLowNarrowCoverHeight, static_cast<unsigned char>(arSearchData.ucActorLowCoverHeight - 1)),
                BetweenFunctor<float>(arSearchData.fActorRadius, arSearchData.QActorWidth()), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_MID, usCoverEdgeIndex,
                GreaterOrEqualFunctor<unsigned char>(arSearchData.ucActorLowCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.fActorRadius), segmentArray);
            FindCoverSegments(arSearchData, heightArray, COVER_HIGH, usCoverEdgeIndex,
                GreaterOrEqualFunctor<unsigned char>(arSearchData.ucActorHighCoverHeight),
                GreaterOrEqualFunctor<float>(arSearchData.fActorRadius), segmentArray);
        }
    }
    else
    {
        unsigned char ucHeight = rStartEdge.QHeight();
        NiPoint3 coverEdgeVertexArray[2];
        coverEdgeVertexArray[0] = pNavMesh->pVertices[rStartEdge.usVertexArray[0]].Location;
        coverEdgeVertexArray[1] = pNavMesh->pVertices[rStartEdge.usVertexArray[1]].Location;

        COVER_TYPE eCoverType = arSearchData.GetCoverType(ucHeight, (coverEdgeVertexArray[1] - coverEdgeVertexArray[0]).Length());
        if (eCoverType != COVER_NONE && arSearchData.CheckUseCoverType(eCoverType))
        {
            arCoverEdge = CombatCoverEdge(
                arNavmeshEdge.hEdge,
                usCoverEdgeIndex,
                usCoverEdgeIndex,
                coverEdgeVertexArray[0],
                coverEdgeVertexArray[1]);

            if (arCoverEdge.fLength >= arSearchData.fActorRadius)
            {
                segmentArray.Add(usCoverEdgeIndex, usCoverEdgeIndex, eCoverType, ucHeight, ucHeight);
                if (eCoverType == COVER_VERY_LOW)
                {
                    segmentArray.Add(usCoverEdgeIndex, usCoverEdgeIndex, COVER_LOW, ucHeight, ucHeight);
                }
                if ((eCoverType == COVER_VERY_LOW || eCoverType == COVER_LOW || eCoverType == COVER_HIGH) &&
                    rStartEdge.QHasLOS() &&
                    (arSearchData.ucActorMidCoverHeight < 0xFF && !arSearchData.Flags.Check(0x800)))
                {
                    segmentArray.Add(usCoverEdgeIndex, usCoverEdgeIndex, COVER_MID, ucHeight, ucHeight);
                }
            }
        }
    }

    for (BSTSmallArray<CoverSegment, 32>::const_iterator pSeg = segmentArray.begin(), pEnd = segmentArray.end(); pSeg != pEnd; ++pSeg)
    {
        const BSNavmeshCoverEdge& rFirst = pNavMesh->QCoverEdge(pSeg->usStartIndex);
        const BSNavmeshCoverEdge& rLast = pNavMesh->QCoverEdge(pSeg->usEndIndex);

        float fStartFrac = rFirst.QContinuous(0) ? rFirst.QVertexPosition(0) : 0.0f;
        float fEndFrac = rLast.QContinuous(1) ? rLast.QVertexPosition(1) : 1.0f;

        float fEdgeLen = arCoverEdge.fLength;
        float fStart = fEdgeLen * fStartFrac;
        float fEnd = fEdgeLen * fEndFrac;
        float fSegLen = fEnd - fStart;
        if (fSegLen < arSearchData.fActorRadius)
            continue;

        short sFlags = (arSearchData.QActorWidth() > fSegLen) ? 4 : 0;
        // Q14: 2-end loop preserves 4 -> 8 -> 0x10 flag evaluation order with 16-bit mask ops
        for (unsigned int uiEnd = 0; uiEnd < 2; ++uiEnd)
        {
            if (uiEnd == 0)
                sFlags |= rFirst.QExtendEdge(0) ? 8 : 0;
            else
                sFlags |= rLast.QExtendEdge(1) ? 0x10 : 0;
        }

        float fRightLOS = rLast.QHasLOS(1) ? (fEnd + static_cast<float>(rLast.QLOSDistance(1))) : real_7f7fffff;
        float fLeftLOS = rFirst.QHasLOS(0) ? (fStart - static_cast<float>(rFirst.QLOSDistance(0))) : real_7f7fffff;

        CombatCoverData kCoverData = *pSeg;
        kCoverData.Flags.Flags = sFlags;

        CombatCoverEdgeSegment coverEdgeSegment(kCoverData, fStart, fEnd, fLeftLOS, fRightLOS);

        if (arSearchData.CheckUseEdges(coverEdgeSegment))
        {
            float fLeftAttack = arSearchData.GetEdgeOffset(coverEdgeSegment, 0);
            float fRightAttack = arSearchData.GetEdgeOffset(coverEdgeSegment, 1);

            bool bRightValid = (fRightAttack >= coverEdgeSegment.fOffsetArray[0] && fRightAttack <= coverEdgeSegment.fOffsetArray[1]);
            bool bLeftValid = (fLeftAttack >= coverEdgeSegment.fOffsetArray[0] && fLeftAttack <= coverEdgeSegment.fOffsetArray[1]);
            coverEdgeSegment.Flags.Set(1, bLeftValid);
            coverEdgeSegment.Flags.Set(2, bRightValid);

            if (coverEdgeSegment.Flags.Check(1) || coverEdgeSegment.Flags.Check(2) || arSearchData.CheckUseEdgeMiddle(coverEdgeSegment))
            {
                arCoverEdgeSegmentArray.Add(coverEdgeSegment);
            }
        }
        else if (!coverEdgeSegment.Flags.Check(4))
        {
            arCoverEdgeSegmentArray.Add(coverEdgeSegment);
        }
    }

    return arCoverEdgeSegmentArray.QSize() > 0;
}
}   // namespace ns_CombatCoverUtilities_FindCoverEdgeSegments
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141012ef0  game/ai/combat/CombatCoverUtilities.cpp:3301
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMantlePathController_Start {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// The mirror test receives only the actor. The class has no declaration for it.
extern bool Actor_IsMirrored(const Actor *self);
static inline NiPoint3A ToPoint(__m128 value) {
  __declspec(align(16)) NiPoint3A result;
  _mm_store_ps(&result.x, value);
  return result;
}
static inline NiPoint3A Sub(const NiPoint3A &a, const NiPoint3A &b) {
  return ToPoint(_mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
}
static inline void setEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end) {
  hkVector4f direction;
  direction.setSub(end, start);
  const hkSimdFloat32 fraction = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  hkVector4f dir;
  dir.setXYZ_W(direction, fraction);
  dir.zeroIfTrue(dir.equalZero());
  hkVector4f inv;
  inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
  inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
  ray.m_direction = dir;
  ray.m_invDirection = inv;
  ray.m_origin = start;
}
class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class CombatObject : public NiRefObject {};
struct CombatCoverLocation : CombatObject {
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[24];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  ActorHandle hActor;
  int eActorStance;
  bool isLow() const {
    switch (eActorStance) {
    case 2:
    case 3:
    case 4:
    case 5:
      return true;
    default:
      return false;
    }
  }
};
class CombatPath : public CombatObject {
public:
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hActor;
  void Suspend();
};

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

struct bhkCollisionQueryResultHandle {
  unsigned __int64 uiHandle;
  bhkCollisionQueryResultHandle() {}
};
class bhkCollisionQueryRequest {
public:
  bhkCollisionQueryRequest(const hknpRayCastQuery &, unsigned char);
  hkVector4f From, To, Vec;
  unsigned __int64 CustomCollideLayers;
  hkRefPtr<const hknpShape> spShape;
  unsigned uiFilter, uiFlags, uiResultIdx;
};
class CombatUtilities {
public:
  static unsigned __int64 GetMovementCollisionLayers();
};
namespace bhkCollisionQuery {
bhkCollisionQueryResultHandle RequestQuery(bhkCollisionQueryRequest const &);
}

struct QueryEntry {
  bhkCollisionQueryResultHandle result;
  float value;
};
struct QueryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void reserve(unsigned n) {
    if (n > capacity) {
      SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, n,
                   sizeof(QueryEntry));
    }
  }
  void append(bhkCollisionQueryResultHandle h) {
    unsigned i = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity,
                                  sizeof(QueryEntry));
    if (i != ~0u) {
      QueryEntry *dst = static_cast<QueryEntry *>(data) + i;
      if (dst) {
        new (dst) QueryEntry;
        dst->result = h;
        dst->value = -1.f;
      }
    }
  }
};
class CombatPathController : public CombatObject {
public:
  NiPointer<CombatPathController> spNextController;
};
class CombatMantlePathController : public CombatPathController {
public:
  QueryArray CollisionQueryArray;
  NiPointer<CombatCoverLocation> spCoverLocation;
  virtual void Start(CombatPath *);
};
extern unsigned iCombatCoverMantleCollisionQueryCount_uValue_str;
extern float fCombatCoverMantleCollisionQueryForwardOffsetCover_uValue_str, fCombatCoverMantleCollisionQueryForwardOffsetCrouch_uValue_str, fCombatCoverMantleCollisionQueryHorizontalOffsetCover_uValue_str, fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch_uValue_str, fCombatCoverMantleCollisionQueryHeight_uValue_str,
    fCombatCoverMantleCollisionQueryTestOffset_uValue_str, fCombatCoverMantleCollisionQueryDistance_uValue_str, fBS2HkScaleSC_CombatCoverUtilities;
static inline hkVector4f ToHavok(const NiPoint3 &pt) {
  hkVector4f p;
  p.m_quad.m128_f32[0] = pt.x * fBS2HkScaleSC_CombatCoverUtilities;
  p.m_quad.m128_f32[1] = pt.y * fBS2HkScaleSC_CombatCoverUtilities;
  p.m_quad.m128_f32[2] = pt.z * fBS2HkScaleSC_CombatCoverUtilities;
  p.m_quad.m128_f32[3] = 0.0f;
  return p;
}
struct MantleSetup {
  NiPointer<Actor> spactor;
  Actor *actor;
};
// src: PC_PDB_2019 0x141012ef0
void CombatMantlePathController::Start(CombatPath *apPath) {
  apPath->Suspend();
  MantleSetup setup;
  NiPointer<Actor> &spactor = setup.spactor;
  ActorHandle handle = apPath->hActor;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spactor);
  setup.actor = spactor;
  if (setup.actor && spCoverLocation && (setup.actor->nVisFlags & 7) == 7) {

    float forward = spCoverLocation->isLow() ? fCombatCoverMantleCollisionQueryForwardOffsetCover_uValue_str : fCombatCoverMantleCollisionQueryForwardOffsetCrouch_uValue_str;
    float side = spCoverLocation->isLow() ? fCombatCoverMantleCollisionQueryHorizontalOffsetCover_uValue_str : fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch_uValue_str;
    __declspec(align(16)) NiPoint3A height(NiPoint3(0, 0, fCombatCoverMantleCollisionQueryHeight_uValue_str));
    if (Actor_IsMirrored(setup.actor))
      side = -side;
    __declspec(align(16)) NiPoint3A lateral = spCoverLocation->CoverEdge.EdgeVector * side;
    __declspec(align(16)) NiPoint3A offset = spCoverLocation->CoverEdge.Normal * forward;
    __declspec(align(16)) NiPoint3A adjusted = Sub(setup.actor->data.Location, offset);
    __declspec(align(16)) NiPoint3A shifted =
        ToPoint(_mm_add_ps(_mm_load_ps(&lateral.x), adjusted));
    __declspec(align(16)) NiPoint3A origin = ToPoint(_mm_add_ps(_mm_load_ps(&height.x), shifted));
    QueryArray &queries = CollisionQueryArray;
    queries.reserve(queries.size + iCombatCoverMantleCollisionQueryCount_uValue_str);
    for (unsigned i = 0; i < iCombatCoverMantleCollisionQueryCount_uValue_str; ++i) {
      float step = i * fCombatCoverMantleCollisionQueryTestOffset_uValue_str;
      NiPoint3 start =
          static_cast<const NiPoint3 &>(origin) - step * spCoverLocation->CoverEdge.Normal;
      NiPoint3 end = start - NiPoint3(0.f, 0.f, fCombatCoverMantleCollisionQueryDistance_uValue_str);
      hkVector4f to = ToHavok(end);
      hkVector4f from;
      from.m_quad.m128_f32[0] = start.x * fBS2HkScaleSC_CombatCoverUtilities;
      from.m_quad.m128_f32[1] = start.y * fBS2HkScaleSC_CombatCoverUtilities;
      hknpRayCastQuery rayQuery;
      from.m_quad.m128_f32[2] = start.z * fBS2HkScaleSC_CombatCoverUtilities;
      from.m_quad.m128_f32[3] = 0.f;
      rayQuery.m_filterData.m_collisionFilterInfo = 0x60000;
      setEndPoints(rayQuery.m_ray, from, to);
      bhkCollisionQueryRequest request(rayQuery, 1);
      request.CustomCollideLayers = CombatUtilities::GetMovementCollisionLayers();
      queries.append(bhkCollisionQuery::RequestQuery(request));
    }
  }
  spCoverLocation = nullptr;
}
}   // namespace ns_CombatMantlePathController_Start
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
