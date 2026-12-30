#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <float.h>
#include <math.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "NiAVObject.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/TESChildCell.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/ActorPackageData.h"
#include "types/BGSStoryTeller.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"

class CombatController;
class TESObjectCELL;
class TESWorldSpace;
class TESTopic;
class TESTopicInfo;
class BSPathingAvoidNodeArray;
class PackageLocation;
class PackageTarget;
class PlayerCharacter;
struct HighProcessData;
struct MiddleLowProcessData;

#include "NiPoint3A.h"

// Aligned storage for the four-lane loads and stores.
// Q14: AlignedPoint is our name; the aligned storage is chosen for the vector stores.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint(const NiPoint3& p) : NiPoint3A(p) {}
    AlignedPoint(const __m128& v) { _mm_store_ps(&x, v); }
};

// Q14: the left operand uses the shared vector conversion and the right a direct load, chosen for the bytes.
inline AlignedPoint operator-(const NiPoint3A& lhs, const AlignedPoint& rhs)
{
    return _mm_sub_ps(static_cast<__m128>(lhs), _mm_load_ps(&rhs.x));
}

// Q14: our helper; the final sum is spelled in both shuffle operands, as a permute macro would expand it, for the bytes.
inline float SqrLength(const AlignedPoint& offset)
{
    __m128 v = offset;
    __m128 sq = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_shuffle_ps(_mm_add_ss(sq, yz), _mm_add_ss(sq, yz), 0));
}

// Q14: our helper; the in-place shuffle order is chosen for the bytes.
inline float SqrLengthXY(const AlignedPoint& offset)
{
    __m128 v = offset;
    __m128 sum = _mm_mul_ss(v, v);
    v = _mm_shuffle_ps(v, v, 0x55);
    v = _mm_mul_ss(v, v);
    return _mm_cvtss_f32(_mm_add_ss(sum, v));
}

#include "BSHandleRefObject.h"

#include "NiPointer.h"
#include "BSPointerHandle.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apPtr);
};

// The resolver reads handle bits and writes a strong reference through its second argument.
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &, NiPointer<TESObjectREFR> &);
// A smart pointer resolved from a handle when it is made.
template <class T>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, *this);
    }
};

#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"

// The pathing objects update both reference counts inline.
struct PathingRefCounted : public BSIntrusiveRefCounted {
    PathingRefCounted() { uiRefCount = 0; }
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
};

#include "Actor.h"
#include "AIProcess.h"
#include "BSPathingLocation.h"

template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { Acquire(); }
    // Q14: the count is taken through a local copy of the source pointer, for the bytes.
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        T* ptr = aRhs.pObject;
        if (ptr) {
            ptr->IncRef();
        }
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& aRhs) : pObject(aRhs.pObject) { Acquire(); }
    ~BSTSmartPointer() { Release(pObject); }

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOld = pObject;
        T* pNew = aRhs.pObject;
        if (pNew != pOld) {
            if (pNew) {
                pNew->IncRef();
            }
            pObject = pNew;
            Release(pOld);
        }
        return *this;
    }
    BSTSmartPointer& operator=(T* apObject)
    {
        T* pOld = pObject;
        if (apObject != pOld) {
            if (apObject) {
                apObject->IncRef();
            }
            pObject = apObject;
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;

private:
    void Acquire()
    {
        if (pObject) {
            pObject->IncRef();
        }
    }
    static void Release(T* apObject)
    {
        if (apObject) {
            if (apObject->DecRef() == 0) {
                delete apObject;
            }
        }
    }
};

class ExtraFollowerSwimBreadcrumbs;
struct ExtraFollowerSwimBreadcrumb {
    NiPoint3 Location;
    unsigned int uiNavMeshID;
    char pad10[0x10];
    bool bSwimming;
};

class ExtraDataList {
public:
    ObjectRefHandle GetContainerReferenceHandle() const;
};

static inline bool IsDeleted(const TESObjectREFR* ref) { return (ref->iFormFlags >> 5) & 1; }
static inline bool IsDisabled(const TESObjectREFR* ref) { return (ref->iFormFlags >> 11) & 1; }
static inline Actor* AsActor(TESObjectREFR* ref) { return ref->cFormType == 65 ? static_cast<Actor*>(ref) : nullptr; }

// The reference virtuals follow the shared form slots in the primary table.
#define DECLARE_SLOT(n) virtual void slot##n();
#define DECLARE_TEN(prefix) DECLARE_SLOT(prefix##0) DECLARE_SLOT(prefix##1) DECLARE_SLOT(prefix##2) DECLARE_SLOT(prefix##3) DECLARE_SLOT(prefix##4) DECLARE_SLOT(prefix##5) DECLARE_SLOT(prefix##6) DECLARE_SLOT(prefix##7) DECLARE_SLOT(prefix##8) DECLARE_SLOT(prefix##9)

template<class Base> class ReferenceVirtuals : public Base {
public:
    DECLARE_SLOT(74) DECLARE_SLOT(75) DECLARE_SLOT(76) DECLARE_SLOT(77) DECLARE_SLOT(78) DECLARE_SLOT(79)
    DECLARE_TEN(8) DECLARE_TEN(9) DECLARE_TEN(10) DECLARE_TEN(11) DECLARE_TEN(12) DECLARE_TEN(13)
    virtual NiAVObject* Get3D() const;
    DECLARE_SLOT(141) DECLARE_SLOT(142) DECLARE_SLOT(143) DECLARE_SLOT(144) DECLARE_SLOT(145) DECLARE_SLOT(146) DECLARE_SLOT(147) DECLARE_SLOT(148) DECLARE_SLOT(149)
    DECLARE_TEN(15) DECLARE_TEN(16) DECLARE_TEN(17) DECLARE_TEN(18)
    DECLARE_SLOT(190) DECLARE_SLOT(191)
    virtual bool IsDead(bool abNotEssential) const;
};
typedef ReferenceVirtuals<TESObjectREFR> TargetReference;
class FollowActor : public ReferenceVirtuals<Actor> {
public:
    DECLARE_SLOT(193) DECLARE_SLOT(194) DECLARE_SLOT(195) DECLARE_SLOT(196)
    DECLARE_SLOT(197) DECLARE_SLOT(198) DECLARE_SLOT(199)
    DECLARE_TEN(20) DECLARE_TEN(21) DECLARE_TEN(22) DECLARE_TEN(23)
    DECLARE_SLOT(240) DECLARE_SLOT(241) DECLARE_SLOT(242) DECLARE_SLOT(243) DECLARE_SLOT(244) DECLARE_SLOT(245) DECLARE_SLOT(246) DECLARE_SLOT(247) DECLARE_SLOT(248)
    virtual void InitiateGetUpPackage();
    DECLARE_TEN(25)
    DECLARE_SLOT(260) DECLARE_SLOT(261) DECLARE_SLOT(262) DECLARE_SLOT(263) DECLARE_SLOT(264)
    virtual bool IsAtPoint(const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight);

    // Both actor methods take the result address in the second argument.
    ActorHandle Actor_GetActorHandle();
    ObjectRefHandle Actor_GetCurrentPackageTarget();
    ActorHandle GetHandle()
    {
        if (this && !(NiRefObject::GetRefCount() & 0x3ff)) {
            return BSUntypedPointerHandle_21_5_hNull;
        }
        return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(this);
    }
};
#undef DECLARE_TEN
#undef DECLARE_SLOT

static inline bool IsUnderwater(const Actor* actor)
{
    unsigned int flags;
    memcpy(&flags, actor->m_uFlags, sizeof(flags));
    return (flags >> 18) & 1;
}

class PlayerCharacter : public FollowActor {};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Failed lookups clear the handle as well as the reference.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

struct PACKAGE_DATA {
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags;
    unsigned short iPackageSpecificFlags;
};

class TESPackageData;
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor* apActor, bool bignoredistance, float afExtraRadius, bool bInfurniture);

    PACKAGE_DATA PackData;
    TESPackageData* pPackData;
    PackageLocation* pPackLoc;
    PackageTarget* pPackTarg;
};

struct MiddleHighProcessData {
    char pad00[0xe8];
    NiPoint3 lastSeenPosition;
    char padF4[0x414 - 0xf4];
    float fPursueTimer;
};

struct HighProcessData {
    char pad00[0x570];
    bool bGreetingFlag;
};

class hknpCharacterContext {};
class bhkCharacterController {
public:
    char pad00[0x2a0];
    hknpCharacterContext Context;
};

class BSNavmesh;
class BSNavmeshInfo {
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    char pad10[0x30];
    BSNavmesh* pNavMesh;
};

class BSNavmesh : public PathingRefCounted {
public:
    virtual ~BSNavmesh();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void unresolved_vfunc_1();
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int aiNavMeshID);
};
class NavMeshInfoMap {
public:
    char pad00[0x20];
    BSNavmeshInfoMap infoMap;
};

extern void BSPathingLocation_dtor(BSPathingLocation* self);
// Each returned location is released on leaving its block.
// Q14: our name; the scoped cleanup call is a destructor here.
class ScopedLocation : public BSPathingLocation {
public:
    ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    float fA;
    float fB;
};
struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afA, float afB);
    unsigned char ucTraversalFlags;
};

class Pathing {
public:
    // The returned location uses the same layout and requires cleanup on scope exit.
    ScopedLocation MakePathingLocation(const Actor* apActor);
};

class TaskQueueInterface {
public:
    // The caller passes each handle copy by address.
    void QueueAddFollower(const ActorHandle& ahLeader, const ActorHandle& ahFollower, float afIntendedDistance);
};

extern void* operator_new(unsigned __int64 aSize);

class IMovementParameters : public PathingRefCounted {
public:
    virtual ~IMovementParameters();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual unsigned int GetClassTypeV() const;

    void* operator new(size_t aSize) { return operator_new(aSize); }
    void operator delete(void*);
};

extern const NiPoint3 DefaultRotationSpeedMultS_AIProcess_High;

class MovementParameters : public IMovementParameters {
public:
    MovementParameters(const NiPoint3& aAngular, float afSpeed, float afAcceleration, float afDeceleration, float afAngleAcceleration)
    {
        Angular = aAngular;
        fSpeed = afSpeed;
        fAcceleration = afAcceleration;
        fDeceleration = afDeceleration;
        fAngleAcceleration = afAngleAcceleration;
    }
    virtual ~MovementParameters();
    virtual unsigned int GetClassTypeV() const;

    void Set(float afSpeed, float afAcceleration, float afDeceleration, const NiPoint3& aAngular, float afAngleAcceleration)
    {
        fSpeed = afSpeed;
        fDeceleration = afDeceleration;
        fAcceleration = afAcceleration;
        Angular = aAngular;
        fAngleAcceleration = afAngleAcceleration;
    }

    NiPoint3 Angular;
    float fSpeed;
    float fAcceleration;
    float fDeceleration;
    float fAngleAcceleration;
};

class BSPathingRequest : public PathingRefCounted {
public:
    virtual ~BSPathingRequest();

    char pad10[0xf0];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    char pad108[0x38];
};
class PathingRequest : public BSPathingRequest {
public:
    PathingRequest();
    void* operator new(size_t aSize) { return operator_new(aSize); }
    void operator delete(void*);
};

class TES;

extern PlayerCharacter* pPlayer_2;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern TES* tes_2;
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern Setting fAIDistanceRadiusMinLocation;
extern Setting fAIMoveDistanceToRecalcFollowPath;
extern Setting fAIPursueDistanceLineOfSight;
extern float appTimer_fDelta;

extern class TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess* self);
extern bool PlayerCharacter_IsActorFollowingPlayer(PlayerCharacter* self, class Actor* apActor);
extern float TESPackage_GetPackageRadiusActorToRefTarget(TESPackage* self, class Actor* apMobileObject, bool __formal);
extern bool AIProcess_SetTargetForPackage(AIProcess* self, class Actor* apActor);
extern void TESPackage_SetNeverRun(TESPackage* self, class TESObjectREFR* pref, bool abVal);
extern void AIProcess_AddToProcedureIndexRunning(AIProcess* self, class Actor* apActor, int ainumb);
extern bool TESPackage_GetIsCreated(TESPackage const* self);
extern void Actor_EndInterruptPackage(Actor* self, bool bNotRunOnceDialogue);
extern void Actor_EvaluatePackage(Actor* self, bool abImmediate, bool abResetAI);
extern int PackageTarget_GetTargType(PackageTarget const* self);
extern void AIProcess_ClearTarget(AIProcess* self);
extern void AIProcess_SetProcedureIndexRunning(AIProcess* self, int ainumb);
extern bool ActorState_DoGetMoveModeBits(ActorState const* self, unsigned short asBits);
extern bool Actor_DoesSwim(Actor const* self);
extern bool Actor_IsAllowedToSwim(Actor const* self);
extern bool Actor_SwimsOnly(Actor const* self);
extern int Actor_GetProcessLevel(Actor const* self);
extern class TESWorldSpace* TESObjectREFR_GetWorldSpace(TESObjectREFR const* self);
extern void Actor_WarpActorAndFollowers_NiPoint3(Actor* self, class NiPoint3 const& aLocation, float afAngle, float afPitch, class TESObjectCELL* apCell, class TESWorldSpace* apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible, bool abUpdateData);
extern bool TESObjectCELL_IsActorCellOwner(TESObjectCELL* self, class TESObjectREFR* apActor);
extern void AIProcess_SetActionHeadTrackTarget(AIProcess* self, class Actor* apForActor, class TESObjectREFR* apRef);
extern bool Actor_RequestLOS(Actor* self, class Actor* apTarget, int aePriority);
extern bool Actor_IsPathingComplete(Actor const* self);
extern bool Actor_GetMoving(Actor const* self);
extern bool Actor_IsWaitingOnPath(Actor const* self);
extern bool ActorMover_IsPathing(ActorMover const* self);
extern bool Actor_IsInSittingSleepingState(Actor* self, bool abIncludeMount);
extern float AiFormulas_GetFollowRadiusFudgeForMultipleFollowers(class Actor* apActor, class Actor* apFollowTarget);
extern float AiFormulas_GetFollowRadiusStop(float afbasePackRadius);
extern float AiFormulas_GetFollowRadiusSlow(float afbasePackRadius);
extern int PackageLocation_GetLocType(PackageLocation const* self);
extern class TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self);
extern void AIProcess_ClearRunOncePackage(AIProcess* self, class Actor& arActor);
extern bool AIProcess_CheckforNewPackage(AIProcess* self, class Actor* apActor, bool abFlag);
extern void AIProcess_ClearCurrentPackage(AIProcess* self, class Actor& arActor);
extern float Actor_GetHeight(Actor const* self);
extern float TESObjectREFR_GetRelevantWaterHeight(TESObjectREFR const* self);
extern float AiFormulas_GetFollowRadiusStartMoving(float afbasePackRadius);
extern class ExtraFollowerSwimBreadcrumbs* ExtraDataList_GetOrCreateExtraFollowerSwimBreadcrumbs(ExtraDataList* self);
extern unsigned char Actor_GetTraversalFlags(Actor const* self);
extern bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation* self, struct FindTriangleForLocationFilter& arFilter);
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation* self, struct FindTriangleForLocationFilter& arFilter);
extern class bhkCharacterController* Actor_GetCharController(Actor const* self);
extern int hknpCharacterContext_getState(hknpCharacterContext const* self);
extern class BSNavmeshInfo const* BSPathingLocation_GetBestNavMeshInfo(BSPathingLocation const* self);
extern bool ExtraFollowerSwimBreadcrumbs_UpdateLeaderInfo(ExtraFollowerSwimBreadcrumbs* self, int aeLeaderState, class NiPoint3 aLeaderLocation, unsigned int aLeaderNavMeshID);
extern struct ExtraFollowerSwimBreadcrumb const* ExtraFollowerSwimBreadcrumbs_GetFirstCrumb(ExtraFollowerSwimBreadcrumbs* self);
extern bool Actor_DoesFly(Actor const* self);
extern void ExtraFollowerSwimBreadcrumbs_RemoveFirstCrumb(ExtraFollowerSwimBreadcrumbs* self);
extern class NavMeshInfoMap* TES_GetNavMeshInfoMap(TES* self);
extern class TESObjectCELL* NavMesh_GetParentCell(NavMesh const* self);
extern void Actor_StopMoving(Actor* self, float afDecelerationMult);
extern class bhkCharacterController* AIProcess_GetCharController(AIProcess* self);
extern void bhkCharacterController_SetTrueState(bhkCharacterController* self, int aeType);
extern void Actor_MakeMovementParametersRun(Actor* self, BSTSmartPointer<IMovementParameters>& aspRetParameters);
extern void BSPathingRequest_SetActorAvoidanceParametersNoActor(BSPathingRequest* self);
extern class TESForm* NavMesh_GetParentSpace(NavMesh const* self);
extern void Actor_BuildRequest_TESForm(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspRequest, class NiPoint3 const& aGoalLocation, class TESForm* apSpace, float afTargetRadius, class BSPathingAvoidNodeArray* apAvoidNodes, bool abWalkingExitsOnly);
extern void Actor_BuildRequest_TESObjectCELL(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspRequest, class NiPoint3 const& aGoalLocation, class TESObjectCELL* apCell, class TESWorldSpace* apWorldSpace, float afTargetRadius, class BSPathingAvoidNodeArray* apAvoidNodes, bool bWalkingExitsOnly);
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor* self, const BSTSmartPointer<BSPathingRequest>& aspPathingRequest);
extern bool Actor_IsPathing(Actor const* self);
extern unsigned short ActorState_DoGetMoveMode(ActorState const* self);
extern int AIProcess_CalculateMoveMode(AIProcess* self, class Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);
extern void AIProcess_SetActorsAnimation(AIProcess* self, class Actor* apActor, int emovemode, bool abCheckAlwaysRun);
extern int Actor_ModifyMoveModeForFollow(Actor* self, class Actor& arLeader, int emovemode, float afbaseRadius, float afDistToTargetSq);
extern bool ActorState_DoSetMoveMode(ActorState* self, unsigned short anMoveMode);
extern float Actor_GetRunSpeed(Actor const* self);
extern float AiFormulas_GetFollowRadiusMatchSpeed(float afbasePackRadius);
extern void Actor_AdjustSpeedForFollowing(Actor* self, class Actor& arLeader, float& fspeed, float afMinRadius, float afMaxRadius, float afDistToTarget);
extern float Actor_GetWalkSpeed(Actor const* self);
extern bool Actor_GetCurrentPathingRequest(Actor const* self, BSTSmartPointer<BSPathingRequest>& aspRetPathingRequest);
extern float IMovementState_NormalizeSpeed(IMovementState const* self, float afSpeed);
extern unsigned int MovementParameters_GetClassType();
extern float Actor_GetNormalizedAngleAcceleration(Actor const* self);
extern float Actor_GetNormalizedDeceleration(Actor const* self);
extern float Actor_GetNormalizedAcceleration(Actor const* self);
extern bool Actor_GetTurning(Actor const* self);
extern bool Actor_IsContinuingPackageforPC(Actor* self);
extern class TESTopicInfo* BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller* self, int aeType, int aeSubtype, class TESObjectREFR* apActor, class TESObjectREFR* apTarget, class TESTopic* apPrevTopic, class BGSDialogueBranch* apBranch, class BGSKeyword* apKeyword);
extern bool AIProcess_ProcessGreet_TESTopic(AIProcess* self, class Actor* apActor, class TESTopic* apGreetTopic, class TESTopicInfo* apGreetTopicInfo, bool abForceSub, bool abStop, bool abQue, bool abSayCallBack);

inline bool IsNavMeshInCell(const NavMesh* apNavMesh, const TESObjectCELL* apCell)
{
    return NavMesh_GetParentCell(apNavMesh) == apCell;
}

class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;
};

static inline bool QModifiedFlag(const ActorPackage* package, unsigned int bit)
{
    return (package->iModifiedPackageFlag >> bit) & 1;
}

static inline ActorPackage* GetCurrentPackage(AIProcess* self)
{
    return self->CurrentPackage.pPackage ? &self->CurrentPackage : nullptr;
}

static inline bool QGreetingFlag(const AIProcess* self)
{
    return self->pHigh ? self->pHigh->bGreetingFlag : false;
}

// The follower waits for the player when a created package runs in a cell the actor owns.
static __forceinline bool IsWaitingOnOwnedCell(AIProcess* self, TESPackage* apPackage, Actor* apActor)
{
    if (TESPackage_GetIsCreated(apPackage)) {
        ActorPackage* pcurrent = GetCurrentPackage(self);
        if (pcurrent && QModifiedFlag(pcurrent, 9) && QModifiedFlag(pcurrent, 0)) {
            TESObjectCELL* pcell = apActor->pParentCell;
            if (pcell && TESObjectCELL_IsActorCellOwner(pcell, apActor)) {
                return true;
            }
        }
    }
    return false;
}

// Q14: our helper; the early-return shape is chosen for the bytes.
static inline float GetFollowRadius(TESPackage* apPackage, Actor* apActor, TESObjectREFR* apTarget)
{
    if (apTarget == pPlayer_2 || apPackage->pPackTarg) {
        float fradius = TESPackage_GetPackageRadiusActorToRefTarget(apPackage, apActor, false);
        if (fradius >= 1.0f) {
            return fradius;
        }
    }
    return fAIDistanceRadiusMinLocation.uValue.f;
}

// AIProcess has a data-only declaration. The first parameter is the member receiver.
// src: PC_PDB_2019 0x140e4ea40
void ProcessFollow_High(AIProcess* self, Actor* apActor, bool abflag, int aemovemode, bool abPursuit)
{
    TESPackage* ppackage = AIProcess_GetPackageThatIsRunning_2(self);
    if (!ppackage || ((ppackage->PackData.iPackFlags >> 16) & 1)) {
        return;
    }
    if (PlayerCharacter_IsActorFollowingPlayer(pPlayer_2, apActor)) {
        PlayerCharacter* pplayer = pPlayer_2;
        TaskQueueInterface* ptaskQueue = TaskQueueInterface_pInstance;
        float fintendedDistance = TESPackage_GetPackageRadiusActorToRefTarget(ppackage, apActor, false);
        ptaskQueue->QueueAddFollower(pplayer->Actor_GetActorHandle(), static_cast<FollowActor*>(apActor)->Actor_GetActorHandle(), fintendedDistance);
    }

    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
    if (!sptarget) {
        AIProcess_SetTargetForPackage(self, apActor);
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(self->hTarget, sptarget);
    }
    if (!sptarget || IsDisabled(sptarget)) {
        if (abflag) {
            AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
        }
        return;
    }
    {
        BSPointerHandleSmartPointer<TESObjectREFR> sprefPointer(sptarget->spExtraList.pPtr->GetContainerReferenceHandle());
        bool bdeleted = IsDeleted(sptarget);
        if ((bdeleted && !sprefPointer) || IsDisabled(sptarget)) {
            if (bdeleted) {
                TESPackage_SetNeverRun(ppackage, sptarget, true);
            }
            if (abflag) {
                AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
            }
            return;
        }
        if (static_cast<TargetReference*>(sptarget.operator->())->IsDead(true)) {
            if (TESPackage_GetIsCreated(ppackage)) {
                Actor_EndInterruptPackage(apActor, false);
                Actor_EvaluatePackage(apActor, false, false);
            } else if (PackageTarget_GetTargType(ppackage->pPackTarg) != 0 && PackageTarget_GetTargType(ppackage->pPackTarg) != 3) {
                AIProcess_ClearTarget(self);
                AIProcess_SetProcedureIndexRunning(self, 0);
            } else {
                TESPackage_SetNeverRun(ppackage, sptarget, true);
            }
            return;
        }
    }

    bool bswimming = false;
    NiPointer<Actor> sptarg;
    NiPoint3 targetloc = sptarget->data.Location;
    FollowActor* ptarget = static_cast<FollowActor*>(AsActor(sptarget));
    if (ptarget) {
        sptarg = ptarget;
        bswimming = ActorState_DoGetMoveModeBits(ptarget, 0x400);
        if (bswimming) {
            if (!Actor_DoesSwim(apActor) || !Actor_IsAllowedToSwim(apActor)) {
                return;
            }
        } else if (Actor_SwimsOnly(apActor)) {
            return;
        }
        if (Actor_GetProcessLevel(ptarget) == 3 && !ptarget->IsDead(false) && !IsDisabled(ptarget) && ptarget != apActor
            && ptarget != pPlayer_2 && !(ptarget->Get3D() && (ptarget->nVisFlags & 7) == 7)
            && !(static_cast<FollowActor*>(apActor)->Get3D() && (apActor->nVisFlags & 7) == 7)) {
            TESObjectCELL* pcell = ptarget->pParentCell;
            Actor_WarpActorAndFollowers_NiPoint3(apActor, ptarget->data.Location, ptarget->data.Angle.z, 0.0f, pcell, TESObjectREFR_GetWorldSpace(ptarget), true, true, true);
            return;
        }
    }

    bool bwait = false;
    if (IsWaitingOnOwnedCell(self, ppackage, apActor)) {
        AIProcess_SetActionHeadTrackTarget(self, apActor, pPlayer_2);
        if (AsActor(sptarget) && Actor_RequestLOS(apActor, AsActor(sptarget), DETECTION_PRIORITY_NORMAL)) {
            Actor_IsPathingComplete(apActor);
            return;
        }
        if (!Actor_GetMoving(apActor) && !Actor_IsWaitingOnPath(apActor)) {
            bwait = true;
        } else if (Actor_IsInSittingSleepingState(apActor, false)) {
            static_cast<FollowActor*>(apActor)->InitiateGetUpPackage();
            return;
        }
    }

    ActorMover* pmover = apActor->pActorMover;
    CombatController* pcombat = apActor->pCombatController;
    const float fstraightDistSq = SqrLength(apActor->data.Location - AlignedPoint(targetloc));
    float fdistSq = fstraightDistSq;
    if (pmover && ActorMover_IsPathing(pmover)) {
        // Q14: the distance is still its initial zero when it reaches the finite check, for the bytes.
        float fpathDist = 0.0f;
        if (_finite(fpathDist) && fstraightDistSq <= fpathDist) {
            fdistSq = fpathDist;
        }
    }

    bool btargetMoving = sptarg && Actor_GetMoving(sptarg);
    float fbaseRadius = GetFollowRadius(ppackage, apActor, sptarget);
    fbaseRadius += AiFormulas_GetFollowRadiusFudgeForMultipleFollowers(apActor, sptarg);
    float fstopRadius = AiFormulas_GetFollowRadiusStop(fbaseRadius);
    float fslowRadius = btargetMoving ? fstopRadius : AiFormulas_GetFollowRadiusSlow(fbaseRadius);
    float fnearRadius = fslowRadius * 0.75f;
    bool bcrumb = false;

    if (ppackage->PackData.cPackType == 1 && ppackage->pPackLoc
        && (PackageLocation_GetLocType(ppackage->pPackLoc) < 2 || PackageLocation_GetLocType(ppackage->pPackLoc) == 6)
        && ppackage->IsActorAtLocation(apActor, false, -1.0f, false)) {
        if (abflag) {
            AIProcess_AddToProcedureIndexRunning(self, apActor, 1);
            if (TESPackage_GetIsCreated(ppackage)) {
                if (AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self)) {
                    AIProcess_ClearRunOncePackage(self, *apActor);
                    AIProcess_CheckforNewPackage(self, apActor, false);
                } else {
                    AIProcess_ClearCurrentPackage(self, *apActor);
                    AIProcess_CheckforNewPackage(self, apActor, false);
                }
                return;
            }
            Actor_IsPathingComplete(apActor);
        }
    } else {
        float fmoved = (self->pMiddleHigh->lastSeenPosition - targetloc).Length();
        if (sptarg && (bswimming || IsUnderwater(sptarg))) {
            targetloc.z += Actor_GetHeight(sptarg);
            float fwater = TESObjectREFR_GetRelevantWaterHeight(sptarg);
            if (targetloc.z >= fwater) {
                targetloc.z = fwater;
            }
        }
        if (fAIMoveDistanceToRecalcFollowPath.uValue.f < fnearRadius) {
            fnearRadius = fAIMoveDistanceToRecalcFollowPath.uValue.f;
        }
        float fextraRadius = pcombat ? 0.0f : 50.0f;
        float fstartRadius = AiFormulas_GetFollowRadiusStartMoving(fbaseRadius);

        if (sptarg && sptarg == pPlayer_2) {
            ExtraFollowerSwimBreadcrumbs* pcrumbs = ExtraDataList_GetOrCreateExtraFollowerSwimBreadcrumbs(apActor->spExtraList.pPtr);
            if (pcrumbs) {
                apActor->AddChange(0x80000000);
                ScopedLocation leaderLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(sptarg);
                FindTriangleForLocationTraversableFilter filter(Actor_GetTraversalFlags(apActor), 0.0f, 64.0f);
                if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&leaderLoc, filter) || BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&leaderLoc, filter)) {
                    int estate = 0;
                    if (bswimming || IsUnderwater(sptarg)) {
                        estate = 2;
                    } else {
                        bhkCharacterController* pcontroller = Actor_GetCharController(sptarg);
                        if (pcontroller && hknpCharacterContext_getState(&pcontroller->Context) == 0) {
                            estate = 1;
                        }
                    }
                    const BSNavmeshInfo* pleaderInfo = BSPathingLocation_GetBestNavMeshInfo(&leaderLoc);
                    unsigned int uileaderNavMesh = pleaderInfo ? pleaderInfo->NavMeshID : 0;
                    ExtraFollowerSwimBreadcrumbs_UpdateLeaderInfo(pcrumbs, estate, leaderLoc.Location, uileaderNavMesh);
                    if (ExtraFollowerSwimBreadcrumbs_GetFirstCrumb(pcrumbs)) {
                        if (Actor_DoesFly(apActor) || (estate == 2 && ActorState_DoGetMoveModeBits(apActor, 0x400)) || IsUnderwater(apActor)
                            || (estate == 1 && Actor_GetCharController(apActor) && hknpCharacterContext_getState(&Actor_GetCharController(apActor)->Context) == 0)) {
                            ScopedLocation myLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor);
                            FindTriangleForLocationTraversableFilter filter2(Actor_GetTraversalFlags(apActor), 0.0f, 64.0f);
                            if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&myLoc, filter2) || BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&myLoc, filter2)) {
                                const BSNavmeshInfo* pmyInfo = BSPathingLocation_GetBestNavMeshInfo(&myLoc);
                                unsigned int uimyNavMesh = pmyInfo ? pmyInfo->NavMeshID : 0;
                                if (uimyNavMesh == uileaderNavMesh) {
                                    bcrumb = false;
                                    while (ExtraFollowerSwimBreadcrumbs_GetFirstCrumb(pcrumbs)) {
                                        ExtraFollowerSwimBreadcrumbs_RemoveFirstCrumb(pcrumbs);
                                    }
                                }
                            }
                        }
                    }
                }
                const ExtraFollowerSwimBreadcrumb* pcrumb = ExtraFollowerSwimBreadcrumbs_GetFirstCrumb(pcrumbs);
                if (pcrumb) {
                    bcrumb = true;
                    if (Actor_IsPathingComplete(apActor)) {
                        BSTSmartPointer<NavMesh> spnavMesh;
                        BSNavmeshInfo* pcrumbInfo = TES_GetNavMeshInfoMap(tes_2)->infoMap.GetNavMeshInfo(pcrumb->uiNavMeshID);
                        if (pcrumbInfo) {
                            BSNavmesh* pnav = pcrumbInfo->pNavMesh;
                            if (pnav) {
                                spnavMesh = static_cast<NavMesh*>(pnav);
                            }
                        }
                        if ((!spnavMesh || IsNavMeshInCell(spnavMesh, apActor->pParentCell))
                            && SqrLengthXY(apActor->data.Location - AlignedPoint(pcrumb->Location)) < 10000.0f
                            && fabsf(apActor->data.Location.z - pcrumb->Location.z) < 100.0f) {
                            Actor_StopMoving(apActor, 1.0f);
                            if (!Actor_DoesFly(apActor)) {
                                bhkCharacterController* pcontroller = AIProcess_GetCharController(self);
                                if (pcontroller) {
                                    bhkCharacterController_SetTrueState(pcontroller, pcrumb->bSwimming ? 2 : 0);
                                }
                            }
                            ExtraFollowerSwimBreadcrumbs_RemoveFirstCrumb(pcrumbs);
                            bcrumb = ExtraFollowerSwimBreadcrumbs_GetFirstCrumb(pcrumbs) != nullptr;
                        } else {
                            BSTSmartPointer<PathingRequest> sppathRequest(new PathingRequest);
                            if (abPursuit) {
                                BSTSmartPointer<IMovementParameters> spparameters;
                                Actor_MakeMovementParametersRun(apActor, spparameters);
                                sppathRequest->spDefaultParameters = spparameters;
                                BSPathingRequest_SetActorAvoidanceParametersNoActor(sppathRequest);
                            }
                            if (spnavMesh) {
                                Actor_BuildRequest_TESForm(apActor, BSTSmartPointer<BSPathingRequest>(sppathRequest), pcrumb->Location, NavMesh_GetParentSpace(spnavMesh), 100.0f, nullptr, false);
                            } else {
                                // Q14: sprequest is our name; the symbols list no such local, but the bytes need a named one.
                                BSTSmartPointer<BSPathingRequest> sprequest(sppathRequest);
                                TESObjectCELL* pcell = apActor->pParentCell;
                                Actor_BuildRequest_TESObjectCELL(apActor, sprequest, pcrumb->Location, pcell, TESObjectREFR_GetWorldSpace(apActor), 100.0f, nullptr, false);
                            }
                            Actor_SetPathfindingGoal_BSTSmartPointer(apActor, sppathRequest);
                            targetloc = pcrumb->Location;
                        }
                    }
                }
            }
        }

        if (!bcrumb && (Actor_GetMoving(apActor) || fdistSq > fstartRadius * fstartRadius)) {
            if (!bwait && fmoved <= fnearRadius) {
                if ((!sptarg || !Actor_GetMoving(sptarg)) && static_cast<FollowActor*>(apActor)->IsAtPoint(targetloc, fextraRadius + fslowRadius, false, false)) {
                    // Skip the path request and continue with the movement update.
                    goto animate;
                }
                if (Actor_IsPathing(apActor)) {
                    Actor_IsWaitingOnPath(apActor);
                    // Skip the path request and continue with the movement update.
                    goto animate;
                }
            }
            if (abPursuit) {
                if (fdistSq > fAIPursueDistanceLineOfSight.uValue.f * fAIPursueDistanceLineOfSight.uValue.f) {
                    if (!Actor_RequestLOS(apActor, sptarg, DETECTION_PRIORITY_NORMAL)) {
                        self->pMiddleHigh->fPursueTimer += appTimer_fDelta;
                        if (self->pMiddleHigh->fPursueTimer >= 30.0f) {
                            AIProcess_AddToProcedureIndexRunning(self, apActor, 3);
                            self->pMiddleHigh->fPursueTimer = 0.0f;
                            return;
                        }
                    } else {
                        self->pMiddleHigh->fPursueTimer = 0.0f;
                    }
                } else {
                    self->pMiddleHigh->fPursueTimer = 0.0f;
                }
            }
            {
                BSTSmartPointer<PathingRequest> sppathRequest(new PathingRequest);
                BSTSmartPointer<IMovementParameters> spparameters;
                if (abPursuit) {
                    Actor_MakeMovementParametersRun(apActor, spparameters);
                    BSPathingRequest_SetActorAvoidanceParametersNoActor(sppathRequest);
                }
                {
                    // Q14: sprequest is our name; the symbols list no such local, but the bytes need a named one.
                    BSTSmartPointer<BSPathingRequest> sprequest(sppathRequest);
                    TESObjectCELL* pcell = sptarget->pParentCell;
                    Actor_BuildRequest_TESObjectCELL(apActor, sprequest, targetloc, pcell, TESObjectREFR_GetWorldSpace(sptarget), fslowRadius, nullptr, false);
                }
                sppathRequest->spDefaultParameters = spparameters;
                Actor_SetPathfindingGoal_BSTSmartPointer(apActor, sppathRequest);
                self->pMiddleHigh->lastSeenPosition = sptarget->data.Location;
            }
        }
    animate:
        if (!Actor_IsPathingComplete(apActor)) {
            bool balwaysRun = true;
            if (sptarg) {
                balwaysRun = (ActorState_DoGetMoveMode(sptarg.operator->()) >> 7) & 1;
            }
            // Q14: each branch makes its own movement update call; the compiler merges them, and the extra use orders the slots.
            if (aemovemode == -1) {
                bool balarm = false;
                if (ppackage->PackData.cPackType == 21) {
                    balarm = true;
                }
                if (IsWaitingOnOwnedCell(self, ppackage, apActor)) {
                    aemovemode = 65;
                } else {
                    aemovemode = AIProcess_CalculateMoveMode(self, apActor, fdistSq, fslowRadius * fslowRadius, fslowRadius * fslowRadius * 4.0f, balarm, false);
                }
                AIProcess_SetActorsAnimation(self, apActor, aemovemode, balwaysRun);
            } else {
                AIProcess_SetActorsAnimation(self, apActor, aemovemode, balwaysRun);
            }
        }
    }

    Actor* pleader = nullptr;
    // Q14: sppackTarget is our name; the symbols list no such local, but the bytes need a named one.
    BSPointerHandleSmartPointer<TESObjectREFR> sppackTarget(static_cast<FollowActor*>(apActor)->Actor_GetCurrentPackageTarget());
    if (sppackTarget) {
        pleader = AsActor(sppackTarget);
    }
    unsigned short emode = ActorState_DoGetMoveMode(apActor);
    if (pleader) {
        emode = Actor_ModifyMoveModeForFollow(apActor, *pleader, emode, fbaseRadius, fdistSq);
        ActorState_DoSetMoveMode(apActor, emode);
    }
    bool brun = (emode & 0x80) && (emode & 0xf);
    bool bwalk = !brun;
    float fdist = sqrtf(fdistSq);
    float fspeed = 0.0f;
    if (brun) {
        float frunSpeed = Actor_GetRunSpeed(apActor);
        if (pleader) {
            Actor_AdjustSpeedForFollowing(apActor, *pleader, frunSpeed, AiFormulas_GetFollowRadiusStop(fbaseRadius), AiFormulas_GetFollowRadiusMatchSpeed(fbaseRadius), fdist);
        }
        fspeed = frunSpeed;
    }
    if (bwalk) {
        float fwalkSpeed = Actor_GetWalkSpeed(apActor);
        if (pleader) {
            Actor_AdjustSpeedForFollowing(apActor, *pleader, fwalkSpeed, AiFormulas_GetFollowRadiusStop(fbaseRadius), AiFormulas_GetFollowRadiusMatchSpeed(fbaseRadius), fdist);
        }
        if (!brun) {
            fspeed = fwalkSpeed;
        }
    }
    {
        BSTSmartPointer<BSPathingRequest> sppathRequest;
        Actor_GetCurrentPathingRequest(apActor, sppathRequest);
        float fnormalSpeed = IMovementState_NormalizeSpeed(apActor, fspeed);
        if (sppathRequest) {
            BSTSmartPointer<IMovementParameters> spparameters(sppathRequest->spDefaultParameters);
            if (spparameters && spparameters->GetClassTypeV() == MovementParameters_GetClassType()) {
                static_cast<MovementParameters*>(spparameters.pObject)->Set(fnormalSpeed, Actor_GetNormalizedAcceleration(apActor), Actor_GetNormalizedDeceleration(apActor), DefaultRotationSpeedMultS_AIProcess_High, Actor_GetNormalizedAngleAcceleration(apActor));
            } else {
                BSTSmartPointer<MovementParameters> spnewParameters(
                    new MovementParameters(DefaultRotationSpeedMultS_AIProcess_High, fnormalSpeed, Actor_GetNormalizedAcceleration(apActor), Actor_GetNormalizedDeceleration(apActor), Actor_GetNormalizedAngleAcceleration(apActor)));
                sppathRequest->spDefaultParameters = BSTSmartPointer<IMovementParameters>(spnewParameters);
            }
        }
    }

    if (!bcrumb && fdistSq < fstopRadius * fstopRadius && (sptarget != pPlayer_2 || Actor_RequestLOS(apActor, pPlayer_2, DETECTION_PRIORITY_NORMAL))
        && !Actor_IsPathingComplete(apActor) && !Actor_GetTurning(apActor)) {
        AIProcess* pprocess = nullptr;
        if (Actor_GetProcessLevel(apActor) == 0) {
            pprocess = apActor->pCurrentProcess;
        }
        if (Actor_IsContinuingPackageforPC(apActor) && pprocess) {
            TESTopicInfo* pgreeting = BGSStoryTeller_GetRunningQuestTopicInfo(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, DT_MISCELLANEOUS, DST_MISC_TIME_TO_GO, apActor, pPlayer_2, nullptr, nullptr, nullptr);
            apActor->hDialogueItemTarget.iBits = pPlayer_2->GetHandle().iBits;
            if (pgreeting || QGreetingFlag(self)) {
                TESTopic* ptopic = nullptr;
                if (pgreeting) {
                    ptopic = pgreeting->pParentTopic;
                }
                AIProcess_ProcessGreet_TESTopic(pprocess, apActor, ptopic, pgreeting, false, false, true, false);
            }
        }
    }
}
