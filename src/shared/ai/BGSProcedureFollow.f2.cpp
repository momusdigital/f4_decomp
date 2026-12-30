// Functions of shared/ai/BGSProcedureFollow in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <xmmintrin.h>
#include <math.h>
#include "Actor.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/HandleManager.h"
#include "types/BGSProcessContext.h"
#include "IMovementState.h"
#include "shared/IAIWorldLocation.h"

// @f4 0x1406de620  shared/ai/BGSProcedureFollow.cpp:1650
namespace ns_BGSProcedureFollowExecState_ProcessLow {
class Actor;
class TESObjectREFR;
class TESWorldSpace;
class TESObjectCELL {
public:
    char formAndComponents[0x40];
    unsigned short cellFlags;
    bool HasFlag(unsigned bit) const { return ((cellFlags >> bit) & 1) != 0; }
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void Release() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff)) DeleteThis();
    }
};
template<unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Base> class BSPointerHandle : public Base {
public:
    BSPointerHandle() { value = 0; }
    BSPointerHandle(const BSPointerHandle& other) { value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class TESForm {
public:
    virtual ~TESForm() throw();
    char formData[8];
    unsigned formFlags, formID;
    char formState[2];
    unsigned char formType;
    char formEnd[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    struct Methods {
        void* formMethods[192];
        bool (*IsDead)(TESObjectREFR*, bool);
    };
    bool IsDead(bool notInProcess) { return (*reinterpret_cast<Methods**>(this))->IsDead(this, notInProcess); }
    char referenceState[0x88];
    TESObjectCELL* pParentCell;
    char rotation[16];
    NiPoint3 location;
    char referenceTail[0x110-0xdc];
    bool HasFormFlag(unsigned bit) const { return ((formFlags >> bit) & 1) != 0; }
};
class AIProcess {
public:
    void SetTarget(Actor*, ObjectHandle) throw();
};
class Actor : public TESObjectREFR {
public:
    char magicTarget[0x18];
    IMovementState movement;
    char processState[0x300-0x130];
    AIProcess* pCurrentProcess;
    ActorHandle GetActorHandle() throw();
};
class BGSProcessContext {
public:
    struct Data { Actor* pActor; } *pData;
    void SetNodeSucceeded() throw();
    void SetNodeFailed() throw();
};
class IAIWorldLocation {
public:
    struct Methods {
        void* locationMethods[5];
        bool (*IsAtLocation)(const IAIWorldLocation*, TESObjectREFR*);
    } *methods;
    bool Contains(TESObjectREFR* ref) const { return methods->IsAtLocation(this, ref); }
};
class TaskQueueInterface {
public:
    void QueueAddFollower(ActorHandle, ActorHandle, float) throw();
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern float DEG_45_BGSProcedureFollow;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct BSPathingGoal {
    float fTargetAngle;
    char facingPoint[8];
    float fTargetAngleTolerance;
    char goalData[0x3b-0x10];
    unsigned char flags;
    void SetPointToFace(const NiPoint3&, float) throw();
    void SetAngleToFace(const float& angle, const float& tolerance) {
        flags &= ~8;
        flags |= 4;
        const float limit = tolerance;
        fTargetAngle = angle;
        if (limit != FLT_MIN) fTargetAngleTolerance = limit;
    }
};
struct BSIntrusiveRefCounted { long refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest() throw();
    char startLocation[0x48-0xc];
    BSPathingGoal Goal;
    char requestData[0x140-0x84];
    void SetActorAvoidanceParametersIgnoreOneActor(unsigned) throw();
};
extern void* operator_new(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
    PathingRequest() throw();
    static void* operator new(size_t n) throw() { return operator_new(n); }
};
template<class T> class RequestPointer {
public:
    T* ptr;
    RequestPointer(T* p = 0) : ptr(p) { if (p) _InterlockedIncrement(&p->refCount); }
    template<class U> RequestPointer(const RequestPointer<U>& p) : ptr(p.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~RequestPointer() { T* old = ptr; if (old && !_InterlockedDecrement(&old->refCount)) delete old; }
    __forceinline void Set(T* p) {
        T* old = ptr;
        if (p != old) {
            if (p) _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && !_InterlockedDecrement(&old->refCount)) delete old;
        }
    }
};
extern __declspec(thread) unsigned etMemContextS;
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS) { etMemContextS = 0x4a; }
    ~ScopedMemoryContext() { etMemContextS = previous; }
};
extern bool Actor_GetCurrentPathingRequest(const Actor*, void*) throw();
extern bool Actor_IsPathingComplete(const Actor*) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR*, const TESObjectREFR*, bool, bool, bool) throw();
extern bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext&, bool) throw();
extern TESWorldSpace* TESObjectREFR_GetWorldSpace(const TESObjectREFR*) throw();
extern void Actor_BuildRequest_TESObjectCELL(Actor*, const RequestPointer<BSPathingRequest>&, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*, bool) throw();
extern bool Actor_GetMoving(const Actor*) throw();
extern void IMovementState_GetDirectionAngles(const IMovementState*, NiPoint3&, bool) throw();
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor*, const RequestPointer<BSPathingRequest>&) throw();
class BGSProcedureFollowExecState {
    void* methods;
    ObjectHandle hTarget;
    const IAIWorldLocation *pEndWhenFollowerAtLocation, *pEndWhenLeaderAtLocation, *pEndWhenLeaderLeavesLocation;
    RequestPointer<PathingRequest> spRequest;
    void *spTargetNotFollowingPathBuildingQueue, *spTargetNotFollowingPathRequest, *spTargetNotFollowingPathNextPath;
    char WarpUtil[12];
    float SpliceParameter, fPursueTimer, fFollowRadiusMin, fFollowRadiusMax, fDelayUntilMove;
    bool bNeedLOS, bAccompany, bOnlyNeedLOS, bWarnToLeave, bProtectLeader, TargetNotFollowingPath;
protected:
    void ProcessLow(BGSProcessContext& arContext, bool abRideHorse) throw();
};

// src: PC_PDB_2019 0x1406de620
void BGSProcedureFollowExecState::ProcessLow(BGSProcessContext& arContext, bool abRideHorse)
{
    Actor* actor = arContext.pData->pActor;
    NiPointer<TESObjectREFR> sptarget;
    RefManager::GetSmartPointer(hTarget, sptarget);
    if (bWarnToLeave) {
        TESObjectCELL* cell = sptarget.ptr->pParentCell;
        if (!cell || !cell->HasFlag(9) || actor->pParentCell != cell) {
            arContext.SetNodeSucceeded();
            return;
        }
    }
    TESObjectREFR* target = sptarget.ptr;
    if (target->IsDead(false) || target->HasFormFlag(5) || target->HasFormFlag(11)) {
        arContext.SetNodeFailed();
        return;
    }
    if (actor->pCurrentProcess) actor->pCurrentProcess->SetTarget(actor, hTarget);
    RequestPointer<PathingRequest> spcurrentRequest;
    Actor_GetCurrentPathingRequest(actor, &spcurrentRequest);
    if (spRequest.ptr != spcurrentRequest.ptr) spRequest.Set(0);
    Actor* leader = sptarget.ptr->formType == 65 ? static_cast<Actor*>(sptarget.ptr) : 0;
    if (leader) {
        TaskQueueInterface* queue = TaskQueueInterface_pInstance;
        queue->QueueAddFollower(leader->GetActorHandle(), actor->GetActorHandle(), (fFollowRadiusMin + fFollowRadiusMax) * 0.5f);
    }
    if ((pEndWhenFollowerAtLocation && pEndWhenFollowerAtLocation->Contains(actor)) ||
        (pEndWhenLeaderAtLocation && pEndWhenLeaderAtLocation->Contains(sptarget.ptr)) ||
        (pEndWhenLeaderLeavesLocation && !pEndWhenLeaderLeavesLocation->Contains(sptarget.ptr))) {
        arContext.SetNodeSucceeded();
        return;
    }
    if (spRequest.ptr && !Actor_IsPathingComplete(actor)) return;
    const float radius = fFollowRadiusMax;
    if (!(TESObjectREFR_GetDistanceSqFromReference(actor, sptarget.ptr, false, false, true) > radius * radius ||
          pEndWhenFollowerAtLocation || pEndWhenLeaderAtLocation || pEndWhenLeaderLeavesLocation)) return;
    if (BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse)) return;
    ScopedMemoryContext memory;
    const NiPoint3& position = sptarget.ptr->location;
    RequestPointer<PathingRequest> request = new PathingRequest;
    {
        RequestPointer<BSPathingRequest> base(request);
        TESObjectREFR* ref = sptarget.ptr;
        TESObjectCELL* cell = ref->pParentCell;
        Actor_BuildRequest_TESObjectCELL(actor, base, position, cell, TESObjectREFR_GetWorldSpace(ref), fFollowRadiusMin, 0, false);
    }
    if (leader) {
        if (Actor_GetMoving(leader)) {
            NiPoint3 rotAngles;
            IMovementState_GetDirectionAngles(&leader->movement, rotAngles, true);
            request.ptr->Goal.SetAngleToFace(rotAngles.z, DEG_45_BGSProcedureFollow);
        } else request.ptr->Goal.SetPointToFace(leader->location, DEG_45_BGSProcedureFollow);
    }
    request.ptr->SetActorAvoidanceParametersIgnoreOneActor(sptarget.ptr->formID);
    BSPathingGoal& goal = request.ptr->Goal;
    goal.flags &= ~1;
    goal.flags |= 2;
    Actor_SetPathfindingGoal_BSTSmartPointer(actor, request);
    spRequest.Set(request.ptr);
}
}   // namespace ns_BGSProcedureFollowExecState_ProcessLow

// @f4 0x1406dec30  shared/ai/BGSProcedureFollow.cpp:1824
namespace ns_BGSProcedureFollowExecState_ValidateTargetNotFollowingPathRequest {
// src: PC_PDB_2019 0x1406dec30

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;

    NiPoint3A() {}
    NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    explicit NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }

    __m128 Quad() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const { return NiPoint3A(_mm_sub_ps(Quad(), other.Quad())); }

    float SqrLength() const
    {
        __m128 squares = _mm_mul_ps(Quad(), Quad());
        __m128 upper = _mm_shuffle_ps(squares, squares, 0x99);
        squares = _mm_add_ss(squares, upper);
        upper = _mm_shuffle_ps(upper, upper, 0x55);
        squares = _mm_add_ss(squares, upper);
        return _mm_cvtss_f32(squares);
    }
};


class BGSProcedureBase {
public:
    static bool MountOrDismountHorse(BGSProcessContext& context, bool rideHorse);
};

class BSNavmeshMath {
public:
    static float SqrDistanceFromLine(const NiPoint3A& point, const NiPoint3A& linePoint, const NiPoint3A& lineDirection);
};

namespace MovementUtils {
float ComputeAngleBetweenVectors(const NiPoint3& first, const NiPoint3& second);
}


class Actor {
public:
    void* pFormVtable;
    unsigned char formData[0xc8];
    NiPoint3A position;
    unsigned char referenceData[0x48];
    IMovementState movementState;
};

struct BSPathingPoint {
    NiPoint3 position;
    uint32_t triangle;
    void* pNavmeshInfo;
    void* pNavmesh;
    NiPoint3 normal;
    float speed;
    uint32_t flags;
    float length;
    NiPoint3 direction;
    uint32_t pointType;
};

class BSPathingSolution {
public:
    bool FindClosestPointOnPath(const NiPoint3& point, float startParameter, float& parameter, NiPoint3& closestPoint) const;  // FindClosestPointOnPathXY
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;

    const BSPathingPoint* GetLastPoint() const { return pointCount == 0 ? 0 : &points.data[pointCount - 1]; }
    uint32_t GetPointCount() const { return pointCount; }

    struct PointBlock {
        BSPathingPoint* data;
        uint32_t capacity;
    };

    void* pVtable;
    uint32_t refCount;
    unsigned char solutionData[0x84];
    PointBlock points;
    uint32_t pointCount;
};

class PathingRequest {
public:
    void* pVtable;
    uint32_t refCount;
    unsigned char requestData[0x77];
    enum {
        kBuildStateMask = 0xc,
        kBuildStateQueued = 0x4
    };
    uint8_t GetBuildState() const { return flags & kBuildStateMask; }

    uint8_t flags;
};

template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
    T* pObject;
};

extern float real_bf800000;
extern NiPoint3 NiPoint3_ZERO;
extern float fMaxAngleToConsiderForwardC_BGSProcedureFollow;

class BGSProcedureFollowExecState : public IProcedureTreeExecState {
protected:
    bool ValidateTargetNotFollowingPathRequest(BGSProcessContext& arContext, bool aRideHorseC, const Actor* apTarget, float aMinRadiusSqr) const;

    uint32_t hTarget;
    const IAIWorldLocation* pEndWhenFollowerAtLocation;
    const IAIWorldLocation* pEndWhenLeaderAtLocation;
    const IAIWorldLocation* pEndWhenLeaderLeavesLocation;
    BSTSmartPointer<PathingRequest> spRequest;
    BSTSmartPointer<void> spTargetNotFollowingPathBuildingQueue;
    BSTSmartPointer<PathingRequest> spTargetNotFollowingPathRequest;
    BSTSmartPointer<BSPathingSolution> spTargetNotFollowingPathNextPath;
};

bool BGSProcedureFollowExecState::ValidateTargetNotFollowingPathRequest(BGSProcessContext& arContext, bool aRideHorseC, const Actor* apTarget, float aMinRadiusSqr) const
{
    bool bInvalid = BGSProcedureBase::MountOrDismountHorse(arContext, aRideHorseC);
    if (!bInvalid) {
        if (spTargetNotFollowingPathRequest && !spTargetNotFollowingPathNextPath) {
            // Still building: give up when the target stops while we wait, or moves once the build has started.
            bool bTargetMoving = apTarget && apTarget->movementState.RequestedMoving();
            uint8_t buildState = spTargetNotFollowingPathRequest->GetBuildState();
            bool bWaiting = buildState == PathingRequest::kBuildStateQueued;
            bInvalid = !apTarget || (bWaiting && !bTargetMoving) ||
                       (buildState != 0 && !bWaiting && bTargetMoving);
        } else if (spTargetNotFollowingPathRequest && spTargetNotFollowingPathNextPath && apTarget) {
            const BSPathingPoint* pLastPoint = spTargetNotFollowingPathNextPath->GetLastPoint();
            const NiPoint3A& targetPosition = apTarget->position;
            if (pLastPoint && (pLastPoint->direction.x != 0.0f || pLastPoint->direction.y != 0.0f)) {
                const NiPoint3A lastPoint(pLastPoint->position);
                if ((lastPoint - targetPosition).SqrLength() > aMinRadiusSqr &&
                    BSNavmeshMath::SqrDistanceFromLine(targetPosition, lastPoint, NiPoint3A(pLastPoint->direction)) > aMinRadiusSqr) {
                    NiPoint3A closestPointOnPath;
                    NiPoint3A closestPointTangent;
                    float closestParameter = real_bf800000;
                    spTargetNotFollowingPathNextPath->FindClosestPointOnPath(targetPosition, 0.0f, closestParameter, closestPointOnPath);
                    if (spTargetNotFollowingPathNextPath->FindTangentOnPath(closestParameter, closestPointTangent)) {
                        if (closestParameter == float(spTargetNotFollowingPathNextPath->GetPointCount() - 1)) {
                            bInvalid = true;
                        } else {
                            NiPoint3A targetDirection_WS = NiPoint3_ZERO;
                            apTarget->movementState.GetDirectionAngles(targetDirection_WS, true);
                            bInvalid = MovementUtils::ComputeAngleBetweenVectors(closestPointTangent, targetDirection_WS) > fMaxAngleToConsiderForwardC_BGSProcedureFollow;
                        }
                    }
                }
            }
        }
    }
    return !bInvalid;
}
}   // namespace ns_BGSProcedureFollowExecState_ValidateTargetNotFollowingPathRequest

// @f4 0x1406df3b0  shared/ai/BGSProcedureFollow.cpp:669
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CalculateAnticipatedTargetLocation {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float real_40a00000, fSmallAngleSpeedS_BGSProcedureFollow, TWOPI_BGSProcedureFollow;
extern const __m128 DirectX_g_XMInfinity, DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;

// The movement interface leaves slots 5 and 8 untyped. They return speed and fill a rotation vector.
struct MotionMethods
{
    void* methods[5];
    float (*speed)(const IMovementState*);
    void* directionMethods[2];
    void (*angularVelocity)(const IMovementState*, NiPoint3&);
};

struct __declspec(align(16)) Velocity
{
    NiPoint3A angles;
    float speed;
};
// GetDirectionAngles takes the movement interface before its angle output and heading flag.
extern void IMovementState_GetDirectionAngles(const IMovementState*, NiPoint3&, bool);
namespace MovementUtils { void ComputeDirectionFromEulerAngles(const NiPoint3&, NiPoint3&); }
namespace DirectX { void XMScalarSinCos(float*, float*, float); }

static inline __m128 unitVector(__m128 v)
{
    __m128 sum = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(sum, sum, 0x99);
    sum = _mm_add_ss(sum, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    sum = _mm_add_ss(sum, yz);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
    return _mm_and_ps(_mm_and_ps(_mm_div_ps(v, length), _mm_cmpneq_ps(length, _mm_setzero_ps())),
                      _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}

struct MotionVector {
    __m128 v;
    MotionVector(__m128 a) : v(a) {}
    operator __m128() const { return v; }
    MotionVector operator*(MotionVector b) const { return _mm_mul_ps(v, b.v); }
    MotionVector operator+(MotionVector b) const { return _mm_add_ps(v, b.v); }
};

// src: PC_PDB_2019 0x1406df3b0
void CalculateAnticipatedTargetLocation(const Actor& arTarget, float aTimeDelta, float aMinDistance,
                                        NiPoint3A& arAnticipatedLocation)
{
    arAnticipatedLocation = arTarget.data.Location;
    if (aTimeDelta > 0)
    {
        const IMovementState& motion = arTarget;
        const MotionMethods* const& methods = *reinterpret_cast<const MotionMethods* const*>(&motion);
        float speed = methods->speed(&motion);
        float required = aMinDistance / aTimeDelta;
        speed = speed > required ? speed : required;
        if (speed >= real_40a00000)
        {
            __declspec(align(16)) NiPoint3A angular(NiPoint3::ZERO);
            methods->angularVelocity(&motion, angular);
            float rotationalSpeed = angular.z;
            Velocity movement_WS;
            {
                __declspec(align(16)) NiPoint3A targetDirection_WS;
                IMovementState_GetDirectionAngles(&motion, targetDirection_WS, true);
                movement_WS.speed = speed;
                movement_WS.angles = static_cast<const NiPoint3&>(targetDirection_WS);
            }
            __declspec(align(16)) NiPoint3A movementVector_WS(NiPoint3::ZERO);
            float moveX = movementVector_WS.x, moveY = movementVector_WS.y;
            if (speed > 0)
            {
                MovementUtils::ComputeDirectionFromEulerAngles(movement_WS.angles, movementVector_WS);
                moveX = movementVector_WS.x * movement_WS.speed;
                moveY = movementVector_WS.y * movement_WS.speed;
            }
            movementVector_WS.y = moveY;
            movementVector_WS.x = moveX;
            movementVector_WS.z = 0;
            float turn = fabsf(rotationalSpeed);
            if (turn < fSmallAngleSpeedS_BGSProcedureFollow)
                arAnticipatedLocation = MotionVector(_mm_load_ps(&arAnticipatedLocation.x)) +
#ifdef __clang__
                    MotionVector(_mm_mul_ps(_mm_load_ps(&movementVector_WS.x), _mm_set1_ps(aTimeDelta)));
#else
                    _mm_mul_ps(_mm_load_ps(&movementVector_WS.x), _mm_set1_ps(aTimeDelta));
#endif
            else
            {
                float angle = rotationalSpeed * aTimeDelta, period = TWOPI_BGSProcedureFollow;
                if (period >= 0)
                {
                    if (angle > period)
                        angle = fmodf(angle, period);
                    else if (angle < 0)
                        angle = fmodf(angle, period) + period;
                }
                float radius = speed / turn;
                __declspec(align(16)) NiPoint3A accelerationVector;
                float ny = rotationalSpeed > 0 ? -movementVector_WS.x : movementVector_WS.x;
                float nx = rotationalSpeed > 0 ? movementVector_WS.y : -movementVector_WS.y;
                accelerationVector.y = ny;
                accelerationVector.x = nx;
                accelerationVector.z = 0;
                __m128 unit = unitVector(accelerationVector);
                NiPoint3A center;
                center = MotionVector(_mm_load_ps(&arAnticipatedLocation.x)) +
#ifdef __clang__
                         MotionVector(_mm_mul_ps(unit, _mm_set1_ps(radius)));
#else
                         _mm_mul_ps(unit, _mm_set1_ps(radius));
#endif
                float sine, cosine;
                DirectX::XMScalarSinCos(&sine, &cosine, -angle);
                MotionVector x = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
                MotionVector y = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xe1), DirectX_g_XMNegateX);
                __m128 radial = (MotionVector(_mm_shuffle_ps(unit, unit, 0x55)) * y +
                                 MotionVector(_mm_shuffle_ps(unit, unit, 0)) * x) +
                                MotionVector(_mm_shuffle_ps(unit, unit, 0xaa)) * MotionVector(DirectX_g_XMIdentityR2);
                arAnticipatedLocation = _mm_add_ps(_mm_mul_ps(radial, _mm_set1_ps(-radius)), center);
            }
        }
    }
}
}   // namespace ns_CalculateAnticipatedTargetLocation
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
