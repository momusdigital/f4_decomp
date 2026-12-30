// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/ArrayCount.h"
#include "shared/ConstructedObject.h"
#include "shared/CreatorObject.h"
#include "shared/DispatchObject.h"
#include "shared/FactoryBase.h"
#include "shared/IMovementPathManagerAgent.h"
#include "shared/IMovementPlannerAgent.h"
#include "shared/LookupKey.h"
#include "shared/MovementAgent.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/IMovementQueryPathFollowing.h"
#include "shared/IMovementSetPathFollowing.h"
#include "shared/IMovementPlayIdleResult.h"
#include "shared/IMovementHandlerAgent.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "shared/Point3.h"
#include "NiPoint3A.h"
#include "shared/MovementMessage.h"
#include "IMovementInterface.h"
#include "NiAVObject.h"
#include "fields/MovementAgentPathFollowerStandard.h"
#include "types/ScrapHeap.h"
#include "types/BSPathingRequest.h"
#include "types/MovementPathManagerUpdateData.h"
#include "types/MovementPathManagerAgentReturnData.h"
#include "types/BSPathingFaceTarget.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingNode.h"
#include "IMovementState.h"
#include "types/ICheckEndReachedFunctor.h"
#include "types/BSPathingSolution.h"
#include "shared/IPathFollowerState.h"
#include "types/IMovementSelectIdle.h"

// @f4 0x142503a80  bspathfinding/MovementAgentPathFollowerStandard.cpp:249
namespace ns_IMovementSelectIdle_dtor {
extern const char IMovementSelectIdle_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementSelectIdle_dtor(DispatchObject* self)
{
    self->dispatch = IMovementSelectIdle_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementSelectIdle_dtor

// @f4 0x142503aa0  bspathfinding/MovementAgentPathFollowerStandard.cpp:262
namespace ns_IPathFollowerAction_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathFollowerAction_vftable[];
}

void IPathFollowerAction_dtor(void* self)
{
    *(void**)self = IPathFollowerAction_vftable;
}
}   // namespace ns_IPathFollowerAction_dtor

// @f4 0x142503ac0  bspathfinding/MovementAgentPathFollowerStandard.cpp:271
namespace ns_IPathFollowerAction_Init {
class IPathFollowerAction;

bool IPathFollowerAction_Init(const IPathFollowerAction*)
{
    return false;
}
}   // namespace ns_IPathFollowerAction_Init

// @f4 0x142503ad0  bspathfinding/MovementAgentPathFollowerStandard.cpp:93
namespace ns_IMovementQueryPathFollowing_dtor {
extern const char IMovementQueryPathFollowing_vftable[];
void IMovementInterface_dtor(DispatchObject* self);

void IMovementQueryPathFollowing_dtor(DispatchObject* self)
{
    self->dispatch = IMovementQueryPathFollowing_vftable;
    IMovementInterface_dtor(self);
}
}   // namespace ns_IMovementQueryPathFollowing_dtor

// @f4 0x142503af0  bspathfinding/MovementAgentPathFollowerStandard.cpp:143
namespace ns_IMovementQueryPathFollowing_HasCurrentGoalAngle {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_HasCurrentGoalAngle(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_HasCurrentGoalAngle

// @f4 0x142503b00  bspathfinding/MovementAgentPathFollowerStandard.cpp:98
namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocation {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateAnticipatedLocation(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocation

// @f4 0x142503b10  bspathfinding/MovementAgentPathFollowerStandard.cpp:104
namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocationAndDirection {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateAnticipatedLocationAndDirection(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_CalculateAnticipatedLocationAndDirection

// @f4 0x142503b20  bspathfinding/MovementAgentPathFollowerStandard.cpp:117
namespace ns_IMovementQueryPathFollowing_CalculateMaximumSpeedToFollowPath {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_CalculateMaximumSpeedToFollowPath(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_CalculateMaximumSpeedToFollowPath

// @f4 0x142503b30  bspathfinding/MovementAgentPathFollowerStandard.cpp:124
namespace ns_IMovementQueryPathFollowing_FindPointOnPath_MovementAgentPathFollowerStandard {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindPointOnPath_MovementAgentPathFollowerStandard(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_FindPointOnPath_MovementAgentPathFollowerStandard

// @f4 0x142503b40  bspathfinding/MovementAgentPathFollowerStandard.cpp:131
namespace ns_IMovementQueryPathFollowing_FindPointOnPath_MovementAgentPathFollowerStandard_2 {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindPointOnPath_MovementAgentPathFollowerStandard_2(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_FindPointOnPath_MovementAgentPathFollowerStandard_2

// @f4 0x142503b50  bspathfinding/MovementAgentPathFollowerStandard.cpp:137
namespace ns_IMovementQueryPathFollowing_FindClosestPointOnPath_float {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_FindClosestPointOnPath_float(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_FindClosestPointOnPath_float

// @f4 0x142503b60  bspathfinding/MovementAgentPathFollowerStandard.cpp:150
namespace ns_IMovementQueryPathFollowing_GetDistanceToParameter {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetDistanceToParameter(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetDistanceToParameter

// @f4 0x142503b70  bspathfinding/MovementAgentPathFollowerStandard.cpp:158
namespace ns_IMovementQueryPathFollowing_GetDistanceToStoppingPoint {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetDistanceToStoppingPoint(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetDistanceToStoppingPoint

// @f4 0x142503b80  bspathfinding/MovementAgentPathFollowerStandard.cpp:167
namespace ns_IMovementQueryPathFollowing_GetStoppingPoint {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetStoppingPoint(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetStoppingPoint

// @f4 0x142503b90  bspathfinding/MovementAgentPathFollowerStandard.cpp:177
namespace ns_IMovementQueryPathFollowing_GetNextAction {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetNextAction(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetNextAction

// @f4 0x142503ba0  bspathfinding/MovementAgentPathFollowerStandard.cpp:202
int IMovementQueryPathFollowing_GetNumNodesRemaining()
{
    return -1;
}

// @f4 0x142503bb0  bspathfinding/MovementAgentPathFollowerStandard.cpp:209
namespace ns_IMovementQueryPathFollowing_GetNextNode {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetNextNode(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace ns_IMovementQueryPathFollowing_GetNextNode

// @f4 0x142503bc0  bspathfinding/MovementAgentPathFollowerStandard.cpp:216
namespace ns_IMovementQueryPathFollowing_GetLastNode {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetLastNode(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace ns_IMovementQueryPathFollowing_GetLastNode

// @f4 0x142503bd0  bspathfinding/MovementAgentPathFollowerStandard.cpp:223
namespace ns_IMovementQueryPathFollowing_GetLastNodeIndex {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_GetLastNodeIndex(const IMovementQueryPathFollowing*)
{
    return 0;
}
}   // namespace ns_IMovementQueryPathFollowing_GetLastNodeIndex

// @f4 0x142503be0  bspathfinding/MovementAgentPathFollowerStandard.cpp:238
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IMovementQueryPathFollowing_INodeVisitor_vftable[];
}

void IMovementQueryPathFollowing_INodeVisitor_dtor(void* self)
{
    *(void**)self = IMovementQueryPathFollowing_INodeVisitor_vftable;
}

// @f4 0x142503c00  bspathfinding/MovementAgentPathFollowerStandard.cpp:186
namespace ns_IMovementQueryPathFollowing_IterateOverNextNodes {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_IterateOverNextNodes(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_IterateOverNextNodes

// @f4 0x142503c10  bspathfinding/MovementAgentPathFollowerStandard.cpp:195
namespace ns_IMovementQueryPathFollowing_GetCurrentPathDirection {
class IMovementQueryPathFollowing;

bool IMovementQueryPathFollowing_GetCurrentPathDirection(const IMovementQueryPathFollowing*)
{
    return false;
}
}   // namespace ns_IMovementQueryPathFollowing_GetCurrentPathDirection

// @f4 0x142503c20  bspathfinding/MovementAgentPathFollowerStandard.cpp:229
namespace ns_IMovementQueryPathFollowing_IsPathFollowerTurningInPlace {
class IMovementQueryPathFollowing;

int IMovementQueryPathFollowing_IsPathFollowerTurningInPlace(const IMovementQueryPathFollowing*)
{
    return ::IMovementQueryPathFollowing::TIPR_NOT_TURNING;
}
}   // namespace ns_IMovementQueryPathFollowing_IsPathFollowerTurningInPlace

// @f4 0x142503c30  bspathfinding/MovementAgentPathFollowerStandard.cpp:3244
namespace ns_CheckParameterReachedFunctor_ctor {
struct CheckParameterReachedFunctor
{
	void** pVtable;
	unsigned int fParameter;
};
extern void* CheckParameterReachedFunctor_vftable[];
void ICheckEndReachedFunctor_ctor(CheckParameterReachedFunctor* apThis);

CheckParameterReachedFunctor* CheckParameterReachedFunctor_ctor(CheckParameterReachedFunctor* apThis)
{
	ICheckEndReachedFunctor_ctor(apThis);
	apThis->pVtable = CheckParameterReachedFunctor_vftable;
	apThis->fParameter = 0;
	return apThis;
}
}   // namespace ns_CheckParameterReachedFunctor_ctor

// @f4 0x142503c90  bspathfinding/MovementAgentPathFollowerStandard.cpp:3263
namespace ns_CheckParameterReachedFunctor_IsEndReached {
// src: PC_PDB_2019 0x142503c90

extern float real_40a00000;
extern float real_3dcccccd;
extern float real_3f800000;

class __declspec(align(16)) NiPoint3A {
public:
    float x;
    float y;
    float z;
    float w;
};

struct PathFollowerStateUpdateData;
class BSPathingSolution;

struct IMovementState {
    virtual void Vfn00();
    virtual void Vfn01();
    virtual void Vfn02();
    virtual void Vfn03();
    virtual void Vfn04();
    virtual float GetCurrentParameter() const;
    bool CanMoveVertical() const;
};

class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const;
};

struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentEuler;
    BSPathingRequest* spRequest;
    BSPathingSolution* spPath;
    IMovementState* rMovementState;
    IMovementControllerRegisterInterface* pRegisterInterface;
    NiPoint3A const* rCurrentPointOnPath;
    float fCurrentParameter;
    float fDistanceToGoal;
    float fTimeDelta;
};

struct ICheckEndReachedFunctor {
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const = 0;
};

struct CheckParameterReachedFunctor : ICheckEndReachedFunctor {
    float fParameter;
    virtual bool IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const;
};

bool CheckParameterReachedFunctor::IsEndReached(PathFollowerStateUpdateData const& arUpdateData) const
{
    bool bReached = !(fParameter > arUpdateData.fCurrentParameter);
    if (!bReached) {
        if (!(arUpdateData.rMovementState->GetCurrentParameter() >= real_40a00000)) {
            bool bClose = !((fParameter - real_3dcccccd) > arUpdateData.fCurrentParameter);
            if (bClose)
                return bClose;

            NiPoint3A parameterLocation;
            _mm_store_ps((float*)&parameterLocation, _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            arUpdateData.spPath->ComputeLocationFromParameter(fParameter, parameterLocation);

            if (!arUpdateData.rMovementState->CanMoveVertical()) {
                __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                       _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
                __m128 vX = _mm_mul_ss(vD, vD);
                vD = _mm_shuffle_ps(vD, vD, 0x55);
                vD = _mm_mul_ss(vD, vD);
                __m128 vSum = _mm_add_ss(vX, vD);
                float fDist = _mm_cvtss_f32(vSum);
                if (fDist >= real_3f800000) return false; return true;
            }

            __m128 vD = _mm_sub_ps(_mm_load_ps((const float*)&parameterLocation),
                                   _mm_load_ps((const float*)arUpdateData.rCurrentPointOnPath));
            __m128 vSqr = _mm_mul_ps(vD, vD);
            __m128 vShuf = _mm_shuffle_ps(vSqr, vSqr, 0x99);
            vSqr = _mm_add_ss(vSqr, vShuf);
            vShuf = _mm_shuffle_ps(vShuf, vShuf, 0x55);
            vSqr = _mm_add_ss(vSqr, vShuf);
            float fDist3 = _mm_cvtss_f32(vSqr);
            if (fDist3 >= real_3f800000) return false; return true;
        }
    }
    return bReached;
}
}   // namespace ns_CheckParameterReachedFunctor_IsEndReached

// @f4 0x142503da0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3304
namespace ns_CheckParameterReachedFunctor_SaveGame {
// An object that takes a float through its second virtual slot.
struct BSPathingStreamWrite
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct CheckParameterReachedFunctor
{
	void* m_unk00;  // 00
	float fParameter;  // 08

	void CheckParameterReachedFunctor_SaveGame(BSPathingStreamWrite& a_sink) const;
};

// Hands the float to the sink.
void CheckParameterReachedFunctor::CheckParameterReachedFunctor_SaveGame(BSPathingStreamWrite& arStream) const
{
	arStream.SetValue(fParameter);
}
}   // namespace ns_CheckParameterReachedFunctor_SaveGame

// @f4 0x142503dc0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3312
namespace ns_CheckParameterReachedFunctor_LoadGame {
struct CheckParameterReachedFunctor;

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Visit(void* value);
};

// src: RTTI (slot 3 of CheckParameterReachedFunctor's vtable); the function's name is not known. Lets the visitor it is
// given visit the functor's member at +0x8.
void CheckParameterReachedFunctor_LoadGame(CheckParameterReachedFunctor* object, BSPathingStreamRead& arStream)
{
    arStream.Visit(reinterpret_cast<char*>(object) + 0x8);
}
}   // namespace ns_CheckParameterReachedFunctor_LoadGame

// @f4 0x142503de0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3325
namespace ns_CheckGoalReachedFunctor_ctor {
struct CheckGoalReachedFunctor
{
	void** pVtable;
	unsigned int fPointOnRadiusParameter;
};
extern void* CheckGoalReachedFunctor_vftable[];
void ICheckEndReachedFunctor_ctor(CheckGoalReachedFunctor* apThis);

CheckGoalReachedFunctor* CheckGoalReachedFunctor_ctor(CheckGoalReachedFunctor* apThis)
{
	ICheckEndReachedFunctor_ctor(apThis);
	apThis->pVtable = CheckGoalReachedFunctor_vftable;
	apThis->fPointOnRadiusParameter = 0;
	return apThis;
}
}   // namespace ns_CheckGoalReachedFunctor_ctor

// @f4 0x142503ff0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3360
namespace ns_CheckGoalReachedFunctor_SaveGame {
// An object that takes a float through its second virtual slot.
struct BSPathingStreamWrite
{
	virtual void Unk00();
	virtual void SetValue(float a_value);  // 08
};

// An object holding a float at +8.
struct CheckGoalReachedFunctor
{
	void* m_unk00;  // 00
	float fPointOnRadiusParameter;  // 08

	void CheckGoalReachedFunctor_SaveGame(BSPathingStreamWrite& a_sink) const;
};

// Hands the float to the sink.
void CheckGoalReachedFunctor::CheckGoalReachedFunctor_SaveGame(BSPathingStreamWrite& arStream) const
{
	arStream.SetValue(fPointOnRadiusParameter);
}
}   // namespace ns_CheckGoalReachedFunctor_SaveGame

// @f4 0x142504010  bspathfinding/MovementAgentPathFollowerStandard.cpp:3368
namespace ns_CheckGoalReachedFunctor_LoadGame {
struct CheckGoalReachedFunctor;

struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Visit(void* value);
};

// src: RTTI (slot 3 of CheckGoalReachedFunctor's vtable); the function's name is not known. Lets the visitor it is
// given visit the functor's member at +0x8.
void CheckGoalReachedFunctor_LoadGame(CheckGoalReachedFunctor* object, BSPathingStreamRead& arStream)
{
    arStream.Visit(reinterpret_cast<char*>(object) + 0x8);
}
}   // namespace ns_CheckGoalReachedFunctor_LoadGame

// @f4 0x142504030  bspathfinding/MovementAgentPathFollowerStandard.cpp:3380
namespace ns_CheckStoppedMovingFunctor_ctor {
// Base constructor of the object.
void ICheckEndReachedFunctor_ctor(ConstructedObject* object);

extern const char CheckStoppedMovingFunctor_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CheckStoppedMovingFunctor_ctor(ConstructedObject* object)
{
    ICheckEndReachedFunctor_ctor(object);
    object->vtable = &CheckStoppedMovingFunctor_vftable;
    return object;
}
}   // namespace ns_CheckStoppedMovingFunctor_ctor

// @f4 0x142504080  bspathfinding/MovementAgentPathFollowerStandard.cpp:3392
namespace ns_CheckStoppedMovingFunctor_IsEndReached {
struct CheckStoppedMovingFunctor;

extern const float real_40a00000;  // a float threshold

struct IMovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual float GetSpeed();
};

// src: RTTI (slot 1 of CheckStoppedMovingFunctor's vtable); the function's name is not known. Answers whether the speed
// the context's mover (+0x30) reports is below the threshold real_40a00000.
bool CheckStoppedMovingFunctor_IsEndReached(const CheckStoppedMovingFunctor* object, char* arUpdateData)
{
    return !((*reinterpret_cast<IMovementState**>(arUpdateData + 0x30))->GetSpeed() >= real_40a00000);
}
}   // namespace ns_CheckStoppedMovingFunctor_IsEndReached

// @f4 0x1425040b0  bspathfinding/MovementAgentPathFollowerStandard.cpp:299
namespace ns_MovementAgentPathFollowerStandard_ctor {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};








class __declspec(novtable) PathFollowerBase_MovementAgent_ctor
    : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent,
      public IMovementQueryPathFollowing, public IMovementSetPathFollowing,
      public IMovementPlayIdleResult, public IMovementHandlerAgent, public IMovementTweenerAgent {
public:
    PathFollowerBase_MovementAgent_ctor() throw();
};

struct PathFollowerStatePlayIdle {
    PathFollowerStatePlayIdle() throw();
    unsigned char storage[0x18];
};
struct PathFollowerStateTurnToAngle {
    PathFollowerStateTurnToAngle() throw();
    unsigned char storage[0x28];
};
struct PathFollowerStateFollowPathToParameter {
    PathFollowerStateFollowPathToParameter() throw();
    unsigned char storage[0x40];
};
struct PathFollowerStateKeepLastDirection {
    PathFollowerStateKeepLastDirection() throw();
    unsigned char storage[0x30];
};
struct PathFollowerStateShortcut {
    PathFollowerStateShortcut() throw();
    unsigned char storage[0x28];
};

class __declspec(novtable) PathCheck_ICheckEndReachedFunctor_ctor {
public:
    PathCheck_ICheckEndReachedFunctor_ctor() throw();
    virtual bool Evaluate() = 0;
};

struct Position {
    float x;
    float y;
    float z;
    Position() {}
    Position(const float& a, const float& b, const float& c) : x(a), y(b), z(c) {}
};

extern const float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern const float NiPoint3_INFINITY_POINT3, NiPoint3_INFINITY_POINT3_y, NiPoint3_INFINITY_POINT3_z;

class CheckParameterReachedFunctor : public PathCheck_ICheckEndReachedFunctor_ctor {
public:
    CheckParameterReachedFunctor() : parameter(0) {}
    virtual bool Evaluate();
private:
    uint32_t parameter;
};

class CheckGoalReachedFunctor : public PathCheck_ICheckEndReachedFunctor_ctor {
public:
    CheckGoalReachedFunctor() : goal(0) {}
    virtual bool Evaluate();
private:
    uint32_t goal;
};

#pragma pack(push, 4)
class CheckStoppedMovingFunctor : public PathCheck_ICheckEndReachedFunctor_ctor {
public:
    CheckStoppedMovingFunctor() {
        position.x = NiPoint3_ZERO;
        position.y = NiPoint3_ZERO_y;
        position.z = NiPoint3_ZERO_z;
    }
    virtual bool Evaluate();
private:
    Position position;
};

#pragma pack(pop)

struct BSReadWriteLock : BSSpinLock {
    BSReadWriteLock() throw();
};

struct MotionMeasurement {
    float distance;
    float elapsed;
    void Reset() {
        distance = FLT_MAX;
        elapsed = 0.0f;
    }
};

struct MotionState {
    float distance;
    float elapsed;
    MotionState() : distance(FLT_MAX), elapsed(0.0f) {}
};

class PathIdleData;
class NiNode;
class MovementAgentPathFollowerStandard : public PathFollowerBase_MovementAgent_ctor { // src: named vtables
public:
    MovementAgentPathFollowerStandard();
    virtual void Update();
    virtual void Plan();
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();
    virtual void FinishIdle();
    virtual void Handle();
    virtual void Tween();

private:
    PathFollowerStatePlayIdle path;
    PathFollowerStateTurnToAngle pathTiming;
    PathFollowerStateFollowPathToParameter steering;
    PathFollowerStateKeepLastDirection progress;
    PathFollowerStateShortcut transitions;
    CheckParameterReachedFunctor parameterCheck;
    CheckGoalReachedFunctor goalCheck;
    CheckStoppedMovingFunctor stoppedCheck;
    Position previousPosition;
    uint32_t positionTag[2];
    Position desiredPosition;
    uint32_t desiredTag;
    Position direction;
    uint32_t directionTag;
    MotionState motion;
    uint64_t pathFlags;
    BSReadWriteLock lock;
    uint32_t requests;
    BSPathingRequest* activePath;
    BSPathingSolution* plannedPath;
    PathIdleData* transition;
    NiNode* notification;
    NiNode* source;
    IPathFollowerState* destination;
    uint32_t statePadding;
    MotionMeasurement previousMotion;
    int32_t pathIndex;
    void* owner;
    bool pending;
};

MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard()
    : previousPosition(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z),
      desiredPosition(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z),
      direction(NiPoint3_INFINITY_POINT3, NiPoint3_INFINITY_POINT3_y, NiPoint3_INFINITY_POINT3_z),
      motion(), pathFlags(0) {
    requests = 0;
    activePath = 0;
    plannedPath = 0;
    transition = 0;
    notification = 0;
    source = 0;
    destination = 0;
    previousMotion.Reset();
    pathIndex = -1;
    owner = 0;
    pending = false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_ctor

// @f4 0x142504300  bspathfinding/MovementAgentPathFollowerStandard.cpp:305
namespace ns_MovementAgentPathFollowerStandard_dtor {
struct MovementAgentPathFollowerStandard;
struct IMovementControllerRegisterInterface;
struct NiNode;
struct NiRefObject;
struct PathIdleData;
struct BSPathingRequest;
struct Object8;
struct Object9;
struct Object10;

struct MovementAgentPathFollowerStandard
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
    uint8_t pad51[0x17];
    unsigned char m68; // +0x68
    uint8_t pad69[0x27];
    unsigned char m90; // +0x90
    uint8_t pad91[0x3f];
    unsigned char md0; // +0xd0
    uint8_t padd1[0x2f];
    unsigned char m100; // +0x100
    uint8_t pad101[0x27];
    unsigned char m128; // +0x128
    uint8_t pad129[0xf];
    unsigned char m138; // +0x138
    uint8_t pad139[0xf];
    unsigned char m148; // +0x148
    uint8_t pad149[0x4f];
    IMovementControllerRegisterInterface* pRegisterInterface; // +0x198
    uint8_t pad1a0[0x10];
    BSPathingRequest* spRequest; // +0x1b0
    BSPathingSolution* spPath; // +0x1b8
    PathIdleData* spStoredIdle; // +0x1c0
    NiRefObject* spPathDebugGeometry; // +0x1c8
    NiNode* spCurrentStateDebugGeometry; // +0x1d0
};

struct IMovementControllerRegisterInterface
{
    virtual void vf0();
    virtual void RegisterInterface();
    virtual void vf2();
    virtual void vf3();
    virtual void* UnregisterInterface(void*);
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct PathIdleData
{
    int uiRefCount; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x16b];
    unsigned char m170; // +0x170
};


struct BSPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object8
{
    void* m0; // +0x0
};

struct Object9
{
    void* m0; // +0x0
};

struct Object10
{
    void* m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IMovementQueryPathFollowing_vftable[];
extern unsigned char IMovementSetPathFollowing_vftable[];
extern unsigned char CheckParameterReachedFunctor_vftable[];
extern unsigned char CheckGoalReachedFunctor_vftable[];
extern unsigned char CheckStoppedMovingFunctor_vftable[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_MovementAgent[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_IMovementPlannerAgent[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_IMovementPathManagerAgent[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_IMovementQueryPathFollowing[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_IMovementSetPathFollowing[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_IMovementPlayIdleResult[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_IMovementHandlerAgent[];
extern unsigned char MovementAgentPathFollowerStandard_vftable_IMovementTweenerAgent[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char IMovementSetPathFollowing_TypeString[];
extern unsigned char IMovementQueryPathFollowing_TypeString[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSPathingSolution_dtor(void*);
void MovementAgent_dtor(void*);
void* IMovementInterface_dtor(void*);
void* IPipelineStageInterface_dtor(void*);
void* IMovementPlayIdleResult_dtor(void*);
void* MovementCorrection_dtor(void*);
void* ICheckEndReachedFunctor_dtor(void*);
void* PathFollowerStatePlayIdle_dtor(void*);
void* PathFollowerStateFollowPathToParameter_dtor(void*);
void* PathFollowerStateKeepLastDirection_dtor(void*);
void* PathFollowerStateShortcut_dtor(void*);
void* PathFollowerStateTurnToAngle_dtor(void*);

void MovementAgentPathFollowerStandard_dtor(MovementAgentPathFollowerStandard* apArg1)
{
    apArg1->m0 = MovementAgentPathFollowerStandard_vftable_MovementAgent;
    apArg1->m18 = MovementAgentPathFollowerStandard_vftable_IMovementPlannerAgent;
    apArg1->m20 = MovementAgentPathFollowerStandard_vftable_IMovementPathManagerAgent;
    apArg1->m28 = MovementAgentPathFollowerStandard_vftable_IMovementQueryPathFollowing;
    apArg1->m30 = MovementAgentPathFollowerStandard_vftable_IMovementSetPathFollowing;
    apArg1->m38 = MovementAgentPathFollowerStandard_vftable_IMovementPlayIdleResult;
    apArg1->m40 = MovementAgentPathFollowerStandard_vftable_IMovementHandlerAgent;
    apArg1->m48 = MovementAgentPathFollowerStandard_vftable_IMovementTweenerAgent;
    if (apArg1->pRegisterInterface != 0)
    {
        apArg1->pRegisterInterface->UnregisterInterface(IMovementQueryPathFollowing_TypeString);
        apArg1->pRegisterInterface->UnregisterInterface(IMovementSetPathFollowing_TypeString);
        apArg1->pRegisterInterface = 0;
    }
    if (apArg1->spCurrentStateDebugGeometry != 0)
    {
        NiNode* value3 = apArg1->spCurrentStateDebugGeometry;
        long count0 = _InterlockedDecrement((long*)&apArg1->spCurrentStateDebugGeometry->m_uiRefCount);
        if (count0 == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apArg1->spPathDebugGeometry != 0)
    {
        NiRefObject* value5 = apArg1->spPathDebugGeometry;
        if (_InterlockedDecrement((long*)&apArg1->spPathDebugGeometry->m_uiRefCount) == 0)
        {
            value5->DeleteThis();
        }
    }
    void* value12 = apArg1->spStoredIdle;
    if (apArg1->spStoredIdle != 0)
    {
        PathIdleData* value7 = apArg1->spStoredIdle;
        if (_InterlockedDecrement((long*)&apArg1->spStoredIdle->uiRefCount) == 0)
        {
            BSFixedString_dtor(&value7->m170);
            MovementCorrection_dtor(&value7->m4);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value7, 0);
        }
        value12 = value7;
    }
    void* value17 = apArg1->spPath;
    if (apArg1->spPath != 0)
    {
        void* value13 = apArg1->spPath;
        if (_InterlockedDecrement((long*)&apArg1->spPath->uiRefCount) == 0)
        {
            BSPathingSolution_dtor(value13);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value13, 0);
        }
        value17 = value13;
    }
    if (apArg1->spRequest != 0)
    {
        BSPathingRequest* value18 = apArg1->spRequest;
        if (_InterlockedDecrement((long*)&apArg1->spRequest->uiRefCount) == 0)
        {
            value18->vf0(1);
        }
    }
    Object8* sub = (Object8*)&apArg1->m148;
    sub->m0 = CheckStoppedMovingFunctor_vftable;
    ICheckEndReachedFunctor_dtor(sub);
    Object9* sub2 = (Object9*)&apArg1->m138;
    sub2->m0 = CheckGoalReachedFunctor_vftable;
    ICheckEndReachedFunctor_dtor(sub2);
    Object10* sub3 = (Object10*)&apArg1->m128;
    sub3->m0 = CheckParameterReachedFunctor_vftable;
    ICheckEndReachedFunctor_dtor(sub3);
    PathFollowerStateShortcut_dtor(&apArg1->m100);
    PathFollowerStateKeepLastDirection_dtor(&apArg1->md0);
    PathFollowerStateFollowPathToParameter_dtor(&apArg1->m90);
    PathFollowerStateTurnToAngle_dtor(&apArg1->m68);
    PathFollowerStatePlayIdle_dtor(&apArg1->m50);
    IPipelineStageInterface_dtor(&apArg1->m48);
    IPipelineStageInterface_dtor(&apArg1->m40);
    IMovementPlayIdleResult_dtor(&apArg1->m38);
    apArg1->m30 = IMovementSetPathFollowing_vftable;
    IMovementInterface_dtor(&apArg1->m30);
    apArg1->m28 = IMovementQueryPathFollowing_vftable;
    IMovementInterface_dtor(&apArg1->m28);
    IPipelineStageInterface_dtor(&apArg1->m20);
    IPipelineStageInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
}
}   // namespace ns_MovementAgentPathFollowerStandard_dtor

// @f4 0x142504590  bspathfinding/MovementAgentPathFollowerStandard.cpp:322
namespace ns_MovementAgentPathFollowerStandard_GetPipelineStageInterface {
extern uint64_t IMovementPathManagerAgent_StageString;
extern uint64_t IMovementPlannerAgent_StageString;
extern uint64_t IMovementHandlerAgent_StageString;
extern uint64_t IMovementTweenerAgent_StageString;

struct MovementAgentPathFollowerStandard
{
    uint8_t unk00[0x18];
    uint8_t field18[8];
    uint8_t field20[0x20];
    uint8_t field40[8];
    uint8_t field48[8];
};

void* MovementAgentPathFollowerStandard_GetPipelineStageInterface(MovementAgentPathFollowerStandard* object, uint64_t* arStage)
{
    uint64_t key = *arStage;
    void* result = 0;

    if (key == IMovementPathManagerAgent_StageString)
    {
        if (object != 0)
            result = &object->field20;
    }
    else if (key == IMovementPlannerAgent_StageString)
    {
        if (object != 0)
            result = &object->field18;
    }
    else if (key == IMovementHandlerAgent_StageString)
    {
        if (object != 0)
            result = &object->field40;
    }
    else if (key == IMovementTweenerAgent_StageString)
    {
        if (object != 0)
            result = &object->field48;
    }
    return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetPipelineStageInterface

// @f4 0x1425045f0  bspathfinding/MovementAgentPathFollowerStandard.cpp:339
namespace ns_MovementAgentPathFollowerStandard_Activate {
extern const NiPoint3 NiPoint3_ZERO;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {
        x = NiPoint3_ZERO.x;
        y = NiPoint3_ZERO.y;
        z = NiPoint3_ZERO.z;
    }
};

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution* self) throw();
class BSPathingSolution {
public:
    long refCount;
    ~BSPathingSolution() { BSPathingSolution_dtor(this); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;

};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw() { T* old = ptr; if (old && !_InterlockedDecrement(&old->refCount)) delete old; }
};
struct IMovementState {
    virtual void unresolved_vfunc_0();
    virtual unsigned DoGetNumericID() const;
    virtual void unresolved_vfunc_2();
    virtual void GetPosition(NiPoint3A&) const;
};
struct PathFollowerStateUpdateData {
    NiPoint3A CurrentLocation;
    NiPoint3A CurrentRotation;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    char movementParameters[0x28];
    PathFollowerStateUpdateData(const BSTSmartPointer<BSPathingRequest>&, const BSTSmartPointer<BSPathingSolution>&,
        const IMovementState&, IMovementControllerRegisterInterface*, const NiPoint3A&, float, float, float);
};
class IMovementQueryPathFollowing {
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual bool FindClosestPointOnPath(const NiPoint3A&, float&, NiPoint3A&, NiPoint3A&) const;
    virtual void unresolved_vfunc_17();
    virtual bool GetDistanceToStoppingPoint(float&) const;
};
class MovementAgent {
public:
    virtual void Activate();
    char movementAgentState[8];
    IMovementState* pMovementState;
};
class PathFollowerStateKeepLastDirection {
public:
    void Init(const NiPoint3A&);
    char keepDirectionState[0x30];
};
class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent,
                                         public IMovementPathManagerAgent, public IMovementQueryPathFollowing {
public:
    void Activate();
private:
    void ResetLastMovementEuler();
    void StartMovingOnPathAfterRotation();
    void StartMovingTowardsHalfwayPoint(const PathFollowerStateUpdateData&) throw();
    char beforeKeepDirection[0xa0];
    PathFollowerStateKeepLastDirection KeepLastDirectionState;
    char beforeLastMovement[0x70];
    NiPoint3A LastMovementEuler;
    NiPoint3A LastPointOnPath;
    float fLastParameter;
    unsigned MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    char Lock[8];
    int eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
};
// src: PC_PDB_2019 0x1425045f0
void MovementAgentPathFollowerStandard::Activate() {
    MyID = pMovementState->DoGetNumericID();
    ResetLastMovementEuler();
    switch (eState) {
    case 3: {
        NiPoint3A currentPosition_WS;
        NiPoint3A unused;
        pMovementState->GetPosition(currentPosition_WS);
        FindClosestPointOnPath(currentPosition_WS, fLastParameter, LastPointOnPath, unused);
        float distanceToStoppingPoint = FLT_MAX;
        GetDistanceToStoppingPoint(distanceToStoppingPoint);
        PathFollowerStateUpdateData stateUpdateData(spRequest, spPath, *pMovementState, pRegisterInterface,
            LastPointOnPath, fLastParameter, distanceToStoppingPoint, 0.0f);
        StartMovingTowardsHalfwayPoint(stateUpdateData);
        break;
    }
    case 8: case 9: case 10: case 11: case 12:
        KeepLastDirectionState.Init(LastMovementEuler);
        break;
    case 16: case 17:
        StartMovingOnPathAfterRotation();
        break;
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_Activate

// @f4 0x142504810  bspathfinding/MovementAgentPathFollowerStandard.cpp:387
namespace ns_MovementAgentPathFollowerStandard_Init {
// src: reasoned layout from this function: the load stream's virtual readers (slot 4 a 32-bit value)
class BSPathingStreamRead {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
};

// src: reasoned layout from this function: a blackboard value (slot 5 refreshes it)
class IMovementSelectIdle {
public:
    virtual void v00(); virtual void SelectIdle(); virtual void RetrieveIdleData(); virtual void PlayIdle(); virtual void StopIdle();
    virtual void FlushIdle();
};

// src: reasoned layout from this function: the blackboard (slot 3 finds a key's value)
class IMovementControllerRegisterInterface {
public:
    virtual void v00(); virtual void RegisterInterface(); virtual void v02();
    virtual IMovementSelectIdle* v03(const void* key);
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
class PathIdleData;
struct MovementAgentPathFollowerStandard {
    uint8_t unk000[0x198];
    IMovementControllerRegisterInterface* pRegisterInterface;   // 198
    uint8_t unk1A0[8];
    int32_t eState;                    // 1A8
    uint8_t unk1AC[0x14];
    PathIdleData* spStoredIdle;                    // 1C0
    uint8_t unk1C8[0x2c];
    uint32_t eCannedTurnState;                  // 1F4
};

extern uint8_t IMovementSelectIdle_TypeString;            // the key refreshed after loading
void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(void* pending);       // releases the pending request

// src: RTTI (slot 7 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Reads +0x1F4;
// in states 2 and 6 refreshes the blackboard value for IMovementSelectIdle_TypeString and drops the pending request at +0x1C0.
void MovementAgentPathFollowerStandard_Init(MovementAgentPathFollowerStandard* agent, BSPathingStreamRead& arInitStream)
{
    {
        uint32_t value;
        arInitStream.ReadUInt32(&value);
        agent->eCannedTurnState = value;
    }
    int32_t state = agent->eState;
    if (state == 2 || state == 6) {
        if (agent->pRegisterInterface) {
            IMovementSelectIdle* entry = agent->pRegisterInterface->v03(&IMovementSelectIdle_TypeString);
            if (entry) {
                entry->FlushIdle();
            }
        }
        void* pending = agent->spStoredIdle;
        if (pending) {
            agent->spStoredIdle = 0;
            BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(pending);
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_Init

// @f4 0x1425048a0  bspathfinding/MovementAgentPathFollowerStandard.cpp:409
namespace ns_MovementAgentPathFollowerStandard_RegisterWithController {
class MovementAgentPathFollowerStandard;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Keeps the
// registry at +0x198 and asks it for its two interfaces, stored at +0x28 and +0x30.
void MovementAgentPathFollowerStandard_RegisterWithController(MovementAgentPathFollowerStandard* object, IMovementControllerRegisterInterface& arRegisterInterface)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x198) = &arRegisterInterface;
    arRegisterInterface.Find(&IMovementQueryPathFollowing_TypeString, bytes + 0x28);
    (*reinterpret_cast<IMovementControllerRegisterInterface**>(bytes + 0x198))->Find(&IMovementSetPathFollowing_TypeString, bytes + 0x30);
}
}   // namespace ns_MovementAgentPathFollowerStandard_RegisterWithController

// @f4 0x1425048f0  bspathfinding/MovementAgentPathFollowerStandard.cpp:429
namespace ns_MovementAgentPathFollowerStandard_UnregisterWithController {
class MovementAgentPathFollowerStandard;

extern const void* IMovementQueryPathFollowing_TypeString;  // an interface id
extern const void* IMovementSetPathFollowing_TypeString;  // an interface id

struct IMovementControllerRegisterInterface {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0x198 and forgets the registry.
void MovementAgentPathFollowerStandard_UnregisterWithController(MovementAgentPathFollowerStandard* object)
{
    IMovementControllerRegisterInterface*& registry = *reinterpret_cast<IMovementControllerRegisterInterface**>(reinterpret_cast<char*>(object) + 0x198);
    if (registry) {
        registry->Remove(&IMovementQueryPathFollowing_TypeString);
        registry->Remove(&IMovementSetPathFollowing_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_UnregisterWithController

// @f4 0x142504940  bspathfinding/MovementAgentPathFollowerStandard.cpp:461
namespace ns_MovementAgentPathFollowerStandard_GetAgentType {
extern int S7_MovementAgentPathFollowerStandard;
extern unsigned char typeString_MovementAgentPathFollowerStandard[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString();

void* MovementAgentPathFollowerStandard_GetAgentType()
{
    if ((S7_MovementAgentPathFollowerStandard & 1) == 0)
    {
        S7_MovementAgentPathFollowerStandard = S7_MovementAgentPathFollowerStandard | 1;
        BSFixedString_ctor_char(typeString_MovementAgentPathFollowerStandard, "Path Follower");
        atexit_atonexit(atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString);
    }
    return typeString_MovementAgentPathFollowerStandard;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetAgentType

// @f4 0x1425049a0  bspathfinding/MovementAgentPathFollowerStandard.cpp:471
namespace ns_MovementAgentPathFollowerStandard_QClassAgentType {
extern int S7_MovementAgentPathFollowerStandard;
extern unsigned char typeString_MovementAgentPathFollowerStandard[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString();

void* MovementAgentPathFollowerStandard_QClassAgentType()
{
    if ((S7_MovementAgentPathFollowerStandard & 1) == 0)
    {
        S7_MovementAgentPathFollowerStandard = S7_MovementAgentPathFollowerStandard | 1;
        BSFixedString_ctor_char(typeString_MovementAgentPathFollowerStandard, "Path Follower");
        atexit_atonexit(atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString);
    }
    return typeString_MovementAgentPathFollowerStandard;
}
}   // namespace ns_MovementAgentPathFollowerStandard_QClassAgentType

// @f4 0x142504a00  bspathfinding/MovementAgentPathFollowerStandard.cpp:480
namespace ns_MovementAgentPathFollowerStandard_GetAgentSaveType {
unsigned char MovementAgentPathFollowerStandard_GetAgentSaveType()
{
    return 13;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetAgentSaveType

// @f4 0x142504a10  bspathfinding/MovementAgentPathFollowerStandard.cpp:488
// Returns a small constant tag.
unsigned char MovementAgentPathFollowerStandard_QClassAgentSaveType()
{
    return 0x0D;
}

// @f4 0x142504a20  bspathfinding/MovementAgentPathFollowerStandard.cpp:3000
namespace ns_MovementAgentPathFollowerStandard_GetPlannerAgentType {
struct MovementAgentPathFollowerStandard
{
	virtual void F0();
	virtual void GetAgentType();
};

void MovementAgentPathFollowerStandard_GetPlannerAgentType(char* apThis)
{
	reinterpret_cast<MovementAgentPathFollowerStandard*>(apThis - 0x18)->GetAgentType();
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetPlannerAgentType

// @f4 0x142504a40  bspathfinding/MovementAgentPathFollowerStandard.cpp:3007
namespace ns_MovementAgentPathFollowerStandard_GetPathManagerAgentType {
struct MovementAgentPathFollowerStandard
{
    void* vftable;
    uint64_t unk08;
    uint64_t pMovementState;
    uint64_t unk18;
    uint64_t unk20;
};

void MovementAgentPathFollowerStandard_GetPathManagerAgentType(const MovementAgentPathFollowerStandard* self)
{
    MovementAgentPathFollowerStandard* other = (MovementAgentPathFollowerStandard*)((uint8_t*)self - 0x20);
    ((void (**)(MovementAgentPathFollowerStandard*))other->vftable)[1](other);
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetPathManagerAgentType

// @f4 0x1425051c0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1135
namespace ns_MovementAgentPathFollowerStandard_UpdateLargeDelta_MovementPlannerUpdateDataLargeDelta {
class MovementAgentPathFollowerStandard;

void MovementAgentPathFollowerStandard_UpdateLargeDelta_MovementPlannerUpdateDataLargeDelta(MovementAgentPathFollowerStandard*)
{
}
}   // namespace ns_MovementAgentPathFollowerStandard_UpdateLargeDelta_MovementPlannerUpdateDataLargeDelta

// @f4 0x1425056d0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1253
namespace ns_MovementAgentPathFollowerStandard_PathManagerUpdate {
extern float fMaxDistFromPathRadiusMult_uValue_str;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

union Vec4
{
    __m128 packed;
    float lanes[4];
};

struct IMovementState
{
    virtual void unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void getPosition(Vec4* out);
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual int getShape();
};

struct ShapeHolder
{
    IMovementState* shape;
};

struct PathRequest
{
    char pad[0xc0];
    float radius;
};



struct Agent
{
    char pad0[0x160];
    Vec4 lastPointOnPath;
    char pad170[0x10];
    char lock[8];
    int state;
    char pad18c[4];
    void* pathRequest;
};

class MovementAgentPathFollowerStandard
{
public:
    virtual void PathManagerUpdate(MovementPathManagerUpdateData const& formal,
                                   MovementPathManagerAgentReturnData& arReturnData); // src: PC_PDB_2019 0x1425056d0
};

static float dot3(__m128 value)
{
    value = _mm_mul_ps(value, value);
    __m128 pair = _mm_shuffle_ps(value, value, 0x99);
    value = _mm_add_ss(value, pair);
    pair = _mm_shuffle_ps(pair, pair, 0x55);
    value = _mm_add_ss(value, pair);
    return _mm_cvtss_f32(_mm_shuffle_ps(value, value, 0));
}

void MovementAgentPathFollowerStandard::PathManagerUpdate(
    MovementPathManagerUpdateData const& formal,
    MovementPathManagerAgentReturnData& arReturnData)
{
    Agent* self = (Agent*)this;
    char* lock = self->lock;
    BSReadWriteLock_LockForRead(lock);

    arReturnData.eResult = MovementPathManagerAgentReturnData::CONTINUE_PATHING;

    if (self->state == 4 || self->state == 13)
    {
        ShapeHolder* holder =
            (ShapeHolder*)((char*)self - 0x10);
        int shape = holder->shape->getShape();

        PathRequest* request =
            (PathRequest*)self->pathRequest;
        float limit = fMaxDistFromPathRadiusMult_uValue_str * request->radius;
        float limitSquared = limit * limit;

        Vec4 delta;
        holder->shape->getPosition(&delta);
        delta.packed = _mm_sub_ps(delta.packed, self->lastPointOnPath.packed);

        float distanceSquared = 0.0f;
        switch (shape)
        {
        case 0:
        case 6:
            distanceSquared = delta.lanes[1] * delta.lanes[1] +
                              delta.lanes[0] * delta.lanes[0];
            break;
        case 1:
            distanceSquared = 0.0f;
            break;
        case 2:
            distanceSquared = 0.0f;
            break;
        case 3:
        case 4:
        case 5:
            distanceSquared = dot3(delta.packed);
            break;
        }

        if (distanceSquared > limitSquared)
            arReturnData.eResult = MovementPathManagerAgentReturnData::SHOULD_REPATH;
    }

    if (lock)
        BSReadWriteLock_UnlockRead(lock);
}
}   // namespace ns_MovementAgentPathFollowerStandard_PathManagerUpdate

// @f4 0x142505820  bspathfinding/MovementAgentPathFollowerStandard.cpp:1320
bool MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed(char* follower, void* point);

// src: RTTI (slot 4 of MovementAgentPathFollowerStandard's vtable, a secondary base at +0x20); the function's name is
// not known. When the full follower does not accept the point (MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed), clears the point's low two flag bits
// (+0x3B) and sets its distance (+0x40) to the largest float.
void MovementAgentPathFollowerStandard_AddRestrictionsForRepath(char* base, char** point)
{
    if (*point && !MovementAgentPathFollowerStandard_CanReachGoalAtRequestedSpeed(base - 0x20, *point)) {
        char* target = *point;
        target[0x3B] &= ~3;
        *reinterpret_cast<float*>(target + 0x40) = 3.402823466e+38f;
    }
}

// @f4 0x1425059c0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1387
namespace ns_MovementAgentPathFollowerStandard_GetTweenerAgentType {
class MovementAgentPathFollowerStandard;
// MovementAgentPathFollowerStandard_GetTweenerAgentType -- virtual slot 1 thunk of MovementAgentPathFollowerStandard.
// The incoming object pointer sits 0x48 past the subobject that owns the vtable;
// adjust it back and tail-call that vtable's slot 1.
// src: RTTI (class key and virtual slot from the owner metadata).
struct MovementAgentPathFollowerStandard {
    virtual void slot0() = 0;
    virtual void GetAgentType() = 0;
};

void MovementAgentPathFollowerStandard_GetTweenerAgentType(const MovementAgentPathFollowerStandard* self) {
    MovementAgentPathFollowerStandard* base =
        (MovementAgentPathFollowerStandard*)((unsigned char*)self - 0x48);
    base->GetAgentType();
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetTweenerAgentType

// @f4 0x1425059e0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1394
namespace ns_MovementAgentPathFollowerStandard_Update {
class MovementAgentPathFollowerStandard;

// src: RTTI (slot 2 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Copies the six
// 32-bit values at +0x108 (two points) into the output.
void MovementAgentPathFollowerStandard_Update(MovementAgentPathFollowerStandard* object, void* unused, uint32_t* arRetData)
{
    const uint32_t* values = reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(object) + 0x108);
    arRetData[0] = values[0];
    arRetData[1] = values[1];
    arRetData[2] = values[2];
    arRetData[3] = values[3];
    arRetData[4] = values[4];
    arRetData[5] = values[5];
}
}   // namespace ns_MovementAgentPathFollowerStandard_Update

// @f4 0x142505a30  bspathfinding/MovementAgentPathFollowerStandard.cpp:1401
namespace ns_MovementAgentPathFollowerStandard_QLastGoalReached {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: reasoned layout. The path being followed: node count (+0x80) and the current node (+0x8C).
struct FollowedPath {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t nodeCount;     // 80
    uint32_t unk84;
    uint32_t unk88;
    uint32_t currentNode;   // 8C
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
class IMovementState;
class PathIdleData;
class ICheckEndReachedFunctor;
class hknpSphereShape;
class MovementAgentPathFollowerStandard {
public:
    virtual ~MovementAgentPathFollowerStandard();

    void* unk008;
    IMovementState* pMovementState;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    PathIdleData* PlayIdleState_spIdleData_pPtr;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    ICheckEndReachedFunctor* FollowPathToParameterState_pEndReachedFunctor;
    PathIdleData* FollowPathToParameterState_spAnimationAtEndParameter_pPtr;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    ICheckEndReachedFunctor* KeepLastDirectionState_pCheckEndReachedFunctor;
    void* unk100;
    void* ShortcutState_hCastResult_ullData;
    hknpSphereShape* ShortcutState_spCastShape_m_pntr;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* StoppedMovingFunctor;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    BSReadWriteLock lock;   // 178
    uint32_t state;         // 180
    uint32_t LastPointOnPath_y;
    void* request;          // 188
    FollowedPath* path;     // 190
};

// src: RTTI (slot 1 of MovementAgentPathFollowerStandard's vtable) and a reasoned name. Whether following is over:
// idle or done, or following a request whose path is on its last node.
bool IsFinished(MovementAgentPathFollowerStandard* follower)
{
    BSAutoReadLock locker(&follower->lock);
    uint32_t state = follower->state;
    bool finished = state == 0 || state == 12 ||
                    (state == 10 && follower->request && follower->path &&
                     follower->path->currentNode == follower->path->nodeCount - 1);
    return finished;
}
}   // namespace ns_MovementAgentPathFollowerStandard_QLastGoalReached

// @f4 0x142505ab0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1419
namespace ns_MovementAgentPathFollowerStandard_QLastPathInterrupted {
class MovementAgentPathFollowerStandard;


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 2 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Under the read
// lock at +0x178, answers whether the state at +0x180 is 9.
bool MovementAgentPathFollowerStandard_QLastPathInterrupted(MovementAgentPathFollowerStandard* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x178));
    return *reinterpret_cast<uint32_t*>(bytes + 0x180) == 9;
}
}   // namespace ns_MovementAgentPathFollowerStandard_QLastPathInterrupted

// @f4 0x142505b00  bspathfinding/MovementAgentPathFollowerStandard.cpp:1430
float MovementAgentPathFollowerStandard_QCurrentPathParameter(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x168);
}

// @f4 0x142505b10  bspathfinding/MovementAgentPathFollowerStandard.cpp:1436
namespace ns_MovementAgentPathFollowerStandard_IsPathing {

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct MovementAgentPathFollowerStandard {
    uint8_t headerBytes[0x178];
    BSReadWriteLock Lock;
    uint32_t eState;
};

// src: PC_PDB_2019 0x142505b10
bool LocalFn(const MovementAgentPathFollowerStandard* self) {
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&self->Lock));
    uint32_t s = self->eState;
    bool res = (s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 ||
                s == 10 || s == 11 || s == 13 || s == 15 || s == 16 || s == 17);
    return res;
}
}   // namespace ns_MovementAgentPathFollowerStandard_IsPathing

// @f4 0x142505b70  bspathfinding/MovementAgentPathFollowerStandard.cpp:1486
namespace ns_MovementAgentPathFollowerStandard_IsMoving {

// A path-following movement agent.  src: PC_PDB_2019 (MovementAgentPathFollowerStandard)
class MovementAgentPathFollowerStandard
{
public:
    virtual bool IsMoving() const;

    char m_pad008[0x170];
    mutable BSReadWriteLock Lock;    // 0x178
    uint32_t eState;         // 0x180
};

// A scoped read lock.  src: reasoned
class BSLockRead
{
public:
    explicit BSLockRead(BSReadWriteLock* apLock) : m_pLock(apLock)
    {
        m_pLock->LockForRead();
    }

    ~BSLockRead()
    {
        if (m_pLock != NULL)
            m_pLock->UnlockRead();
    }

private:
    BSReadWriteLock* m_pLock;
};

// src: PC_PDB_2019 0x142505b70
bool MovementAgentPathFollowerStandard::IsMoving() const
{
    BSLockRead kLock(&Lock);

    bool bMoving;
    switch (eState)
    {
    case 4:
    case 13:
    case 15:
        bMoving = true;
        break;
    default:
        bMoving = false;
        break;
    }
    return bMoving;
}
}   // namespace ns_MovementAgentPathFollowerStandard_IsMoving

// @f4 0x142505bd0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1498
namespace ns_MovementAgentPathFollowerStandard_GetCurrentRequest {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: modding community (BSIntrusiveRefCounted object with a virtual destructor: deleted when its count reaches 0)
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: assignment takes the new reference first, deletes the old object at zero)
struct StandardPathPointer {
    BSPathingRequest* object;

    StandardPathPointer& operator=(const StandardPathPointer& other) throw()
    {
        BSPathingRequest* next = other.object;
        BSPathingRequest* old = object;
        if (next != old) {
            if (next) {
                _InterlockedIncrement(&next->refCount);
            }
            object = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

// src: RTTI (.?AVMovementAgentPathFollowerStandard@@); fields from this function
struct MovementAgentPathFollowerStandard {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;   // 178
    void* unk180;
    void* path;             // 188 (a BSTSmartPointer)
};

// src: RTTI (slot 6 of MovementAgentPathFollowerStandard's vtable); the function's name is not known. Under the
// follower's read lock, copies its path into the output and reports whether there is one.
bool MovementAgentPathFollowerStandard_GetCurrentRequest(MovementAgentPathFollowerStandard* follower, StandardPathPointer& arspRetRequest)
{
    BSAutoReadLock locker(&follower->lock);
    StandardPathPointer& current = reinterpret_cast<StandardPathPointer&>(follower->path);
    arspRetRequest = current;
    return current.object != 0;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetCurrentRequest

// @f4 0x142505f20  bspathfinding/MovementAgentPathFollowerStandard.cpp:1675
namespace ns_MovementAgentPathFollowerStandard_CalculateAnticipatedLocation {
class BSPathingSolution;

struct IMovementState
{
    virtual void fn00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual float GetSpeed();
};

struct MovementAgentContext
{
    IMovementState* pController;    // +0x00
};

class MovementAgentPathFollowerStandard
{
public:
    unsigned char m_unk000[0x160];      // +0x000 (the vfptr is the first eight bytes)
    float fLastParameter;               // +0x168
    unsigned char m_unk16C[0x0C];       // +0x16C
    BSReadWriteLock Lock;               // +0x178
    unsigned int eState;                // +0x180
    unsigned char m_unk184[0x0C];       // +0x184
    const BSPathingSolution* spPath;    // +0x190

    virtual bool CalculateAnticipatedLocation(float afTime, NiPoint3& arRetPoint) const;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);
void BSPathingSolution_ComputeApproxLocationForDistance(const BSPathingSolution* apPath, float afParameter, float afDistance, float& arResult, NiPoint3& arPoint);

// src: PC_PDB_2019 0x142505f20
bool MovementAgentPathFollowerStandard::CalculateAnticipatedLocation(float afTime, NiPoint3& arRetPoint) const
{
    struct LockRef
    {
        BSReadWriteLock* pLock;
    };

    LockRef lock = { const_cast<BSReadWriteLock*>(&Lock) };
    MovementAgentContext* context = (MovementAgentContext*)((char*)this - 0x18);

    BSReadWriteLock_LockForRead(lock.pLock);

    bool result = false;
    if (eState == 1 || eState == 2 || eState == 3 || eState == 4 || eState == 6 || eState == 7 ||
        eState == 8 || eState == 13 || eState == 15 || eState == 16 || eState == 17)
    {
        if (spPath != NULL && *(const unsigned int*)((const char*)spPath + 0xA0) != 0)
        {
            float fDistance = context->pController->GetSpeed() * afTime;
            float fignore = 0.0f;
            BSPathingSolution_ComputeApproxLocationForDistance(spPath, fLastParameter, fDistance, fignore, arRetPoint);
            result = true;
        }
    }

    if (lock.pLock != NULL)
        BSReadWriteLock_UnlockRead(lock.pLock);

    return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_CalculateAnticipatedLocation

// @f4 0x142506460  bspathfinding/MovementAgentPathFollowerStandard.cpp:1737
namespace ns_MovementAgentPathFollowerStandard_FindPointOnPath {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};


struct PathCurve
{
    char unk00[0xA0];
    uint32_t pointCount;        // 0xa0
};

extern const float real_3f800000;
extern const float real_bf800000;

bool BSPathingSolution_FindPointOnPath(PathCurve* curve, float t, float length, bool flags, float* distance, Point3* point, float scale) throw();

class MovementAgentPathFollowerStandard
{
public:
    virtual void v0();
    bool MovementAgentPathFollowerStandard_FindPointOnPath(float length, Point3* outPoint);

    char pad08[0x168 - 0x8];
    float currentT;                         // 0x168
    char pad16c[0x178 - 0x16c];
    BSReadWriteLock lock;         // 0x178
    uint32_t state;                         // 0x180
    char pad184[0x190 - 0x184];
    PathCurve* volatile curve;             // 0x190
};

bool MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_FindPointOnPath(float afDistance, Point3* arRetPoint)
{
    BSAutoWriteLock guard(&lock);
    bool result = false;
    uint32_t s = state;
    if (s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8
        || s == 13 || s == 15 || s == 16 || s == 17)
    {
        PathCurve* c = curve;
        if (c && c->pointCount != 0)
        {
            float fretParameter = real_bf800000;
            result = BSPathingSolution_FindPointOnPath(curve, currentT, afDistance, true, &fretParameter, arRetPoint, real_3f800000);
        }
    }
    return result;
}
}   // namespace ns_MovementAgentPathFollowerStandard_FindPointOnPath

// @f4 0x142506780  bspathfinding/MovementAgentPathFollowerStandard.cpp:1829
namespace ns_MovementAgentPathFollowerStandard_GetDistanceToCurrentGoal {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
float MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal(const void*, float);
}


struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct BSPathingSolution {
    uint8_t m00[0xa0];
    uint32_t CurrentPathingNodes_iSize;
};

struct MovementAgentPathFollowerStandard {
    uint8_t m00[0x190];
    float dist190;
    uint8_t m194[12];
    BSReadWriteLock lock1a0;
    uint32_t state1a8;
    uint8_t m1ac[12];
    BSPathingSolution* path1b8;
};

struct PathFollowerSub {
    uint8_t m00[0x168];
    float dist168;
    uint8_t m16c[12];
    BSReadWriteLock lock178;
    uint32_t state180;
    uint8_t m184[12];
    BSPathingSolution* path190;
    const MovementAgentPathFollowerStandard* Base() const {
        return (const MovementAgentPathFollowerStandard*)((const char*)this - 0x28);
    }
};

// src: PC_PDB_2019 0x142506780
bool LocalFn(const PathFollowerSub* self, float* arfRetDistance) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lock178);
    const MovementAgentPathFollowerStandard* base = self->Base();
    uint32_t s = base->state1a8;
    bool res;
    if ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17)
        && base->path1b8 && base->path1b8->CurrentPathingNodes_iSize && self->path190) {
        res = true;
        *arfRetDistance = MovementAgentPathFollowerStandard_ComputeDistanceToCurrentGoal(base, self->dist168);
    } else {
        res = false;
    }
    return res;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetDistanceToCurrentGoal

// @f4 0x142506830  bspathfinding/MovementAgentPathFollowerStandard.cpp:1861
namespace ns_MovementAgentPathFollowerStandard_GetDistanceToStoppingPoint {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: reasoned layout from this function: the path's settings (a 2-bit mode at +0x83)
struct StandardPathSettings {
    uint8_t unk00[0x83];
    uint8_t mode;  // 83 (low two bits)
};

// src: reasoned layout from this function: the followed path (its node count at +0xA0)
struct StandardPathNodes {
    uint8_t unk00[0xa0];
    uint32_t nodeCount;  // A0
};

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct MovementAgentPathFollowerStandard {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;              // 178
    void* unk180;
    StandardPathSettings* settings;    // 188
    StandardPathNodes* path;           // 190
    uint8_t unk198[0x1b8 - 0x198];
    float time;                        // 1B8
};

// src: RTTI (slot 18 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Under the follower's read lock runs MovementAgentPathFollowerStandard_GetDistanceToParameterImpl at the follower's time, or at the last node for a path in
// mode 1.
bool MovementAgentPathFollowerStandard_GetDistanceToStoppingPoint(MovementAgentPathFollowerStandard* part, void* arfRetDistance)
{
    BSAutoReadLock locker(&part->lock);
    float time = part->time;
    if (part->settings && (part->settings->mode & 3) == 1) {
        time = static_cast<float>(part->path->nodeCount - 1);
    }
    return MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(part) - 0x28), time, arfRetDistance);
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetDistanceToStoppingPoint

// @f4 0x1425068d0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1882
namespace ns_MovementAgentPathFollowerStandard_GetStoppingPoint {

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) throw() : pLock(lock) { pLock->LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};


class BSPathingRequest
{
public:
    char pad00[0x83];
    uint8_t ucFlags;                // 0x83
};

class BSPathingSolution
{
public:
    bool ComputeLocationFromParameter(float afParameter, NiPoint3A& arLocation) const throw();

    char pad00[0xa0];
    uint32_t uiNumNodes;            // 0xa0
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

class MovementAgent
{
public:
    virtual ~MovementAgent();
    char pad08[0x10];
};

class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual void QLastGoalReached(); virtual void QLastPathInterrupted(); virtual void QCurrentPathParameter(); virtual void IsPathing(); virtual void IsMoving();
    virtual void GetCurrentRequest(); virtual void GetCurrentPath(); virtual void GetCurrentGoalAndRadius(); virtual void GetDistanceToCurrentGoal(); virtual void HasCurrentGoalAngle();
    virtual void CalculateAnticipatedLocation(); virtual void CalculateAnticipatedLocationAndDirection(); virtual void CalculateMaximumSpeedToFollowPath(); virtual void v14(); virtual void v15();
    virtual void FindClosestPointOnPath(); virtual void GetDistanceToParameter(); virtual void GetDistanceToStoppingPoint();
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    virtual bool GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const;

private:
    bool GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const throw();

public:
    char pad030[0x1a0 - 0x30];
    mutable BSReadWriteLock Lock;                       // 0x1a0
    uint32_t eState;                                    // 0x1a8
    BSTSmartPointer<BSPathingRequest> spRequest;        // 0x1b0
    BSTSmartPointer<BSPathingSolution> spPath;          // 0x1b8
    char pad1c0[0x1e0 - 0x1c0];
    float fPointOnRadiusParameter;                      // 0x1e0
};

// src: PC_PDB_2019 0x1425068d0
bool MovementAgentPathFollowerStandard::GetStoppingPoint(NiPoint3A& arRetStoppingPoint, float& arfRetDistance) const
{
    BSAutoReadLock lock(&Lock);
    float fParameter = fPointOnRadiusParameter;
    if (spRequest && (spRequest->ucFlags & 3) == 1)
        fParameter = (float)(spPath->uiNumNodes - 1);
    if (spPath
        && GetDistanceToParameterImpl(fParameter, arfRetDistance)
        && spPath->ComputeLocationFromParameter(fParameter, arRetStoppingPoint))
        return true;
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetStoppingPoint

// @f4 0x1425069b0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1847
namespace ns_MovementAgentPathFollowerStandard_GetDistanceToParameter {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class MovementAgentPathFollowerStandard;

bool MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(MovementAgentPathFollowerStandard* follower, float time, void* result) throw();  // the unlocked version

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct MovementAgentPathFollowerStandard {
    uint8_t unk000[0x178];
    BSReadWriteLock lock;  // 178 (MovementAgentPathFollowerStandard + 1A0)
};

// src: RTTI (slot 17 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Runs MovementAgentPathFollowerStandard_GetDistanceToParameterImpl on the full follower under the follower's read lock.
bool MovementAgentPathFollowerStandard_GetDistanceToParameter(MovementAgentPathFollowerStandard* base, float afParameter, void* arfRetDistance)
{
    BSAutoReadLock locker(&base->lock);
    return MovementAgentPathFollowerStandard_GetDistanceToParameterImpl(reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(base) - 0x28), afParameter, arfRetDistance);
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetDistanceToParameter

// @f4 0x142506a20  bspathfinding/MovementAgentPathFollowerStandard.cpp:2838
namespace ns_MovementAgentPathFollowerStandard_GetNextAction {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSPathingLocation
{
public:
    uint64_t unk00[6];
    BSPathingLocation& operator=(const BSPathingLocation& rhs);
};

class BSPathingNode
{
public:
    BSPathingLocation Location;
    uint64_t spActionAtNode_pPtr;
    uint64_t unk38;
    uint64_t unk40;

    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction) const;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(data)[index];
    }
};

class BSPathingSolution
{
public:
    uint64_t unk00[18];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodesA;

    const BSPathingNode* GetNode(uint32_t index) const
    {
        return index < NodesA.size ? &NodesA[index] : 0;
    }
};


class IMovementQueryPathFollowing
{
public:
    virtual ~IMovementQueryPathFollowing();
    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const = 0;
};

class MovementAgentPathFollowerStandard
    : public MovementAgent
    , public IMovementPlannerAgent
    , public IMovementPathManagerAgent
    , public IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_STATE
    {
        kState0 = 0
    };

    virtual bool GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const;

    uint64_t spActionAtNode_pPtr[47];
    PATH_FOLLOWER_STATE eState;
    uint32_t unk1AC;
    void* spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    uint64_t unk1C0[5];
    uint32_t unk1E8;
    uint32_t uiNextNodeWithAction;

    bool IsInPathState() const
    {
        uint32_t s = static_cast<uint32_t>(eState);
        return s == 1 || s == 2 || s == 3 || s == 4 || s == 6 || s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17;
    }
    bool HasPath() const
    {
        return IsInPathState() && spPath.pPtr && spPath.pPtr->NodesA.size != 0;
    }
};

// src: PC_PDB_2019 0x142506a20
bool MovementAgentPathFollowerStandard::GetNextAction(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& aspOutAction, float& arfOutParameter, BSPathingLocation& arOutLocation) const
{
    if (HasPath() && uiNextNodeWithAction < spPath.pPtr->NodesA.size)
    {
        const BSPathingNode& node = spPath.pPtr->NodesA[uiNextNodeWithAction];
        bool bFound = node.GetActionAtNode(aspOutAction);
        if (bFound)
        {
            arfOutParameter = static_cast<float>(uiNextNodeWithAction);
            arOutLocation = node.Location;
        }
        return bFound;
    }
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetNextAction

// @f4 0x142506c60  bspathfinding/MovementAgentPathFollowerStandard.cpp:3083
namespace ns_MovementAgentPathFollowerStandard_GetCurrentPathDirection {
// The agent that owns the path follower; slot 3 writes its current position.
struct MovementAgent {
    virtual void Slot0();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void GetPosition(__m128* position);
};

struct BSPathingSolution {
    char unknown00[0xa0];
    int32_t CurrentPathingNodes_iSize;  // A0
};

struct MovementParameters {
    char unknown00[0xc0];
    float speed;  // C0
};

// A 16-byte aligned point (x, y, z, w).
struct PathPoint {
    float x, y, z, w;
};

// The offset between two points, as a 16-byte vector.
struct NiPoint3A {
    __m128 v;
};

inline NiPoint3A operator-(const PathPoint& a, const __m128& b)
{
    NiPoint3A result = { _mm_sub_ps(_mm_load_ps(&a.x), b) };
    return result;
}

// States 1-4, 6-8, 13 and 15-17 follow a path.
inline bool IsFollowingState(uint32_t state)
{
    return state == 1 || state == 2 || state == 3 || state == 4 || state == 6 || state == 7 || state == 8 ||
           state == 13 || state == 15 || state == 16 || state == 17;
}

// Follow the path from `start` towards `target`.
bool PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(BSPathingSolution* path, const NiPoint3A* offset, float speed, float radius, const PathPoint* target, void* result);

// The path-following interface of MovementAgentPathFollowerStandard (it sits 0x18 bytes into the object).
struct MovementAgentPathFollowerStandard {
    void* vftable;                   // 000
    char unknown008[0x150];
    PathPoint target;                // 158
    float radius;                    // 168
    char unknown16c[0x14];
    uint32_t state;                  // 180
    MovementParameters* parameters;  // 188
    BSPathingSolution* path;              // 190

    bool GetCurrentPathDirection(void* result);
};

// src: RTTI - MovementAgentPathFollowerStandard, virtual function slot 26.
bool MovementAgentPathFollowerStandard::GetCurrentPathDirection(void* arRetPathTangent)
{
    if (!IsFollowingState(state))
    {
        return false;
    }
    if (path == NULL || path->CurrentPathingNodes_iSize == 0)
    {
        return false;
    }
    MovementAgent* agent = *reinterpret_cast<MovementAgent**>(reinterpret_cast<char*>(this) - 0x18);
    __m128 location;
    agent->GetPosition(&location);
    float speed = parameters->speed;
    NiPoint3A offset = target - location;
    return PathFollowerStateFollowPathToParameter_ComputeCurrentPathDirection(path, &offset, speed, radius, &target, arRetPathTangent);
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetCurrentPathDirection

// @f4 0x142506d10  bspathfinding/MovementAgentPathFollowerStandard.cpp:3097
struct PathPoints
{
    uint8_t unk00[0xa0];
    uint32_t count;  // A0
};

struct PathFollower
{
    uint8_t unk00[0x168];
    float progress;  // 168
    uint8_t unk16C[0x190 - 0x16c];
    PathPoints* path;  // 190

    int32_t MovementAgentPathFollowerStandard_GetNumNodesRemaining() const;
};

// Returns how many points of the path are left after the current one, or -1 without a path.
int32_t PathFollower::MovementAgentPathFollowerStandard_GetNumNodesRemaining() const
{
    int32_t result = -1;
    if (path)
    {
        uint32_t current = static_cast<uint32_t>(progress);
        result = path->count - current - 1;
    }
    return result;
}

// @f4 0x142506e80  bspathfinding/MovementAgentPathFollowerStandard.cpp:3139
namespace ns_MovementAgentPathFollowerStandard_IsPathFollowerTurningInPlace {
extern char IMovementQueryState_TypeString;


struct IMovementQueryState
{
    virtual ~IMovementQueryState();
    virtual BSPathingFaceTarget* Get();
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void RegisterInterface();
    virtual void v10();
    virtual IMovementQueryState* GetData(const void* key);
};

struct MovementController;
bool IMovementState_RequestedMoving(MovementController* p);

class MovementAgent
{
public:
    virtual ~MovementAgent();
    void* unk08;
    MovementController* pController;
};

class IMovementQueryPathFollowing
{
public:
    enum PATH_FOLLOWER_TURN_IN_PLACE_RESULT { kNone, kOne, kTwo, kThree, kFour };
    virtual ~IMovementQueryPathFollowing();
    virtual void QLastGoalReached() const;
    virtual void QLastPathInterrupted() const;
    virtual void QCurrentPathParameter() const;
    virtual bool IsFollowing() const = 0;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const = 0;
};

class MovementAgentPathFollowerStandard : public MovementAgent, public IMovementPlannerAgent, public IMovementPathManagerAgent, public IMovementQueryPathFollowing
{
public:
    virtual bool IsFollowing() const;
    virtual PATH_FOLLOWER_TURN_IN_PLACE_RESULT IsPathFollowerTurningInPlace() const;
    char pad30[0x198 - 0x30];
    IMovementControllerRegisterInterface* pRegisterInterface;
    char pad1a0[8];
    int eState;
};

// src: PC_PDB_2019 0x142506e80
IMovementQueryPathFollowing::PATH_FOLLOWER_TURN_IN_PLACE_RESULT MovementAgentPathFollowerStandard::IsPathFollowerTurningInPlace() const
{
    if (IsFollowing())
    {
        switch (eState)
        {
        case 3:
            return kOne;
        case 7:
            return kThree;
        case 16:
        case 17:
            return kTwo;
        }
    }
    else if (pRegisterInterface)
    {
        IMovementQueryState* h = pRegisterInterface->GetData(&IMovementQueryState_TypeString);
        if (h && h->Get()->HasFaceTarget() && !IMovementState_RequestedMoving(pController))
            return kFour;
    }
    return kNone;
}
}   // namespace ns_MovementAgentPathFollowerStandard_IsPathFollowerTurningInPlace

// @f4 0x142507150  bspathfinding/MovementAgentPathFollowerStandard.cpp:2446
namespace ns_MovementAgentPathFollowerStandard_SaveGame {
struct IMovementPlayIdleResult {
    virtual void Unk_00();
    virtual void OnPlayIdleResult();
    virtual void SelectIdleResultIncRef();
};
struct PathFollowerStateFollowPathToParameter {
    virtual void Unk_00();
    virtual void Update();
    virtual void SaveGame(__int64, __int64);
};
struct PathFollowerStateKeepLastDirection {
    virtual void Unk_00();
    virtual void Update();
    virtual void SaveGame(__int64, __int64);
};
struct PathFollowerStateShortcut {
    virtual void Unk_00();
    virtual void Update();
    virtual void SaveGame(__int64, __int64);
};
typedef void (*Callback)(__int64, int);
typedef void (*Callback2)(__int64, __int64);
typedef void (*Callback3)(__int64, float);
typedef void (*Callback4)(__int64, unsigned char);
typedef void (*Callback5)(__int64, __int64, __int64);
typedef int (*Callback6)(__int64);

extern unsigned char CheckEndReachedFunctorMapper_vftable[];
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
void CheckEndReachedFunctorMapper_ctor(__int64, __int64, __int64, __int64);
void ICheckEndReachedFunctorMapper_dtor(__int64);
void PathIdleData_Write(__int64, __int64);

void MovementAgentPathFollowerStandard_SaveGame(__int64 obj, __int64 arStream)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 unused1;
        int fourth;
        int unused2;
    } mapper;
    ((Callback)*(__int64*)((char*)*(__int64*)arStream + 0x20))(arStream, (int)(unsigned int)((fields::MovementAgentPathFollowerStandard *)obj)->eState);
    ((Callback2)*(__int64*)((char*)*(__int64*)arStream + 0x60))(arStream, obj + 432);
    ((Callback2)*(__int64*)((char*)*(__int64*)arStream + 0x68))(arStream, obj + 440);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->LastMovementEuler_x);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->LastMovementEuler_y);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->LastMovementEuler_z);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->LastPointOnPath_x);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->LastPointOnPath_y);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->LastPointOnPath_z);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->fLastParameter);
    __int64 ptr = obj + 56;
    __int64 ptr2 = ptr;
    if (ptr != 0) {
        *(__int64*)ptr;
        ((IMovementPlayIdleResult*)ptr)->SelectIdleResultIncRef();
    }
    ((Callback2)*(__int64*)((char*)*(__int64*)arStream + 0x70))(arStream, (__int64)&ptr2);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->fPointOnRadiusParameter);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->fNextActionParameter);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->fNextActionSpeed);
    ((Callback)*(__int64*)((char*)*(__int64*)arStream + 0x50))(arStream, (int)(unsigned int)*(unsigned char *)&((fields::MovementAgentPathFollowerStandard *)obj)->bNextActionNormalized);
    ((Callback)*(__int64*)((char*)*(__int64*)arStream + 0x20))(arStream, (int)(unsigned int)*(int *)&((fields::MovementAgentPathFollowerStandard *)obj)->uiNextNodeWithAction);
    ((Callback)*(__int64*)((char*)*(__int64*)arStream + 0x20))(arStream, (int)(unsigned int)((fields::MovementAgentPathFollowerStandard *)obj)->eCannedTurnState);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->TweenerOutput_DeltaVector_x);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->TweenerOutput_DeltaVector_y);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->TweenerOutput_DeltaVector_z);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->TweenerOutput_DeltaRotation_x);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->TweenerOutput_DeltaRotation_y);
    ((Callback3)*(__int64*)((char*)*(__int64*)arStream + 8))(arStream, ((fields::MovementAgentPathFollowerStandard *)obj)->TweenerOutput_DeltaRotation_z);
    ((Callback4)*(__int64*)((char*)*(__int64*)arStream + 0x50))(arStream, (unsigned char)(*(__int64 *)&((fields::MovementAgentPathFollowerStandard *)obj)->spStoredIdle_pPtr != 0));
    __int64 value = *(__int64 *)&((fields::MovementAgentPathFollowerStandard *)obj)->spStoredIdle_pPtr;
    if (value != 0) {
        PathIdleData_Write(value, arStream);
    }
    ((Callback2)*(__int64*)((char*)*(__int64*)(obj + 0x128) + 0x10))(obj + 296, arStream);
    ((Callback2)*(__int64*)((char*)*(__int64*)(obj + 0x138) + 0x10))(obj + 312, arStream);
    ((Callback2)*(__int64*)((char*)*(__int64*)(obj + 0x148) + 0x10))(obj + 328, arStream);
    CheckEndReachedFunctorMapper_ctor((__int64)&mapper, obj + 296, obj + 312, obj + 328);
    ((Callback5)*(__int64*)((char*)*(__int64*)(obj + 0x50) + 0x10))(obj + 80, arStream, (__int64)&mapper);
    __int64 ptr3 = obj + 144;
    __int64 value2 = (__int64)&mapper;
    *(__int64*)ptr3;
    ((PathFollowerStateFollowPathToParameter*)ptr3)->SaveGame(arStream, value2);
    ((Callback5)*(__int64*)((char*)*(__int64*)(obj + 0x68) + 0x10))(obj + 104, arStream, (__int64)&mapper);
    __int64 ptr4 = obj + 208;
    __int64 value3 = (__int64)&mapper;
    *(__int64*)ptr4;
    ((PathFollowerStateKeepLastDirection*)ptr4)->SaveGame(arStream, value3);
    __int64 ptr5 = obj + 256;
    __int64 value4 = (__int64)&mapper;
    *(__int64*)ptr5;
    ((PathFollowerStateShortcut*)ptr5)->SaveGame(arStream, value4);
    mapper.first = (__int64)CheckEndReachedFunctorMapper_vftable;
    if (mapper.third != 0) {
        BSScrapArrayAllocator_Deallocate((__int64)&mapper.second);
        mapper.fourth = 0;
    }
    BSTArrayBase_dtor((__int64)&mapper.fourth);
    ICheckEndReachedFunctorMapper_dtor((__int64)&mapper);
    __int64 ptr6 = ptr2;
    if (ptr6 != 0) {
        if ((unsigned int)((Callback6)*(__int64*)((char*)*(__int64*)ptr6 + 0x18))(ptr6) == 0) {
            ((Callback)*(__int64*)*(__int64*)ptr6)(ptr6, 1);
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_SaveGame

// @f4 0x142507940  bspathfinding/MovementAgentPathFollowerStandard.cpp:2578
namespace ns_MovementAgentPathFollowerStandard_FinishLoadGame {
extern unsigned char IMovementSelectIdle_TypeString[];

struct PathIdleData
{
    unsigned char gap00[0xa0];
    void* fieldA0;
    unsigned char gapA8[0xc8];
    void* IdleData_DynamicAnimationFilename_pData;
    unsigned int IdleData_IdleFormID;
};

struct IdleResult;

struct IdleResultVtbl
{
    void* unk00;
    void* unk08;
    bool (*invoke)(IdleResult*, unsigned int, void*, unsigned int*, void*);
};

struct IdleResult
{
    IdleResultVtbl* vtbl;
};

struct IMovementControllerRegisterInterface
{
    virtual void unk00() = 0;
    virtual void RegisterInterface() = 0;
    virtual void unk10() = 0;
    virtual IdleResult* getInterface(void* type) = 0;
};

struct StoredIdle
{
    PathIdleData* ptr;
};

struct MovementAgentPathFollowerStandard
{
    unsigned char gap00[0x90];
    void* state90;
    unsigned char gap98[0x100];
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned char gap1a0[8];
    unsigned int eState;
    unsigned char gap1ac[0x14];
    StoredIdle spStoredIdle;
};

void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData* idle);
void PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad(void* state, StoredIdle* idleSlot);

void MovementAgentPathFollowerStandard_FinishLoadGame(MovementAgentPathFollowerStandard* owner)
{
    IMovementControllerRegisterInterface* reg = owner->pRegisterInterface;
    if (reg == nullptr)
        return;

    if (owner->spStoredIdle.ptr == nullptr)
        return;

    IdleResult* result = reg->getInterface(&IMovementSelectIdle_TypeString);
    if (result == nullptr)
        return;

    IdleResultVtbl* const vtbl = result->vtbl;
    StoredIdle& stored = owner->spStoredIdle;
    unsigned int flags = 2;
    if (owner->eState == 1)
        flags = 0;

    bool accepted = vtbl->invoke(result, stored.ptr->IdleData_IdleFormID, &stored.ptr->IdleData_DynamicAnimationFilename_pData, &flags, &stored.ptr->fieldA0);
    if (!accepted)
    {
        PathIdleData* previous = stored.ptr;
        if (previous != nullptr)
        {
            stored.ptr = nullptr;
            BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(previous);
        }
    }

    if (owner->eState == 13)
        PathFollowerStateFollowPathToParameter_SetAnimationAtEndOnLoad(&owner->state90, &stored);
}
}   // namespace ns_MovementAgentPathFollowerStandard_FinishLoadGame

// @f4 0x142507a20  bspathfinding/MovementAgentPathFollowerStandard.cpp:2993
namespace ns_MovementAgentPathFollowerStandard_GetHandlerAgentType {
// The record that holds this part at 0x40 (virtual 0x08).
class MovementAgentPathFollowerStandard_GetHandlerAgentType_Outer
{
public:
    virtual void Unk00();
    virtual void Run();
};

struct MovementAgentPathFollowerStandard
{
    void MovementAgentPathFollowerStandard_GetHandlerAgentType();
};

void MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_GetHandlerAgentType()
{
    reinterpret_cast<MovementAgentPathFollowerStandard_GetHandlerAgentType_Outer*>(reinterpret_cast<char*>(this) - 0x40)->Run();
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetHandlerAgentType

// @f4 0x142507a40  bspathfinding/MovementAgentPathFollowerStandard.cpp:3015
namespace ns_MovementAgentPathFollowerStandard_UpdateSmallDelta_MovementHandlerAgentUpdateDataSmallDelta {

// src: reasoned 0x142507a40 - the update delta for the small-delta path follower tick.
extern float real_40a00000;

struct MovementHandlerUpdateDataSmallDelta;

struct MovementHandlerOutputDataSmallDelta
{
    unsigned int MovementRotation_x;                             // +0x00
};

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;       // +0x00
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;  // +0x08
};

struct MovementHandlerUpdateDataSmallDelta
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int MovingSphereObstacles_Size;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int PolygonObstacles_Size;
    unsigned int unk7C;
    unsigned int Translation_EulerAngles_x;
    unsigned int Translation_EulerAngles_y;
    unsigned int Translation_EulerAngles_z;
    unsigned int unk8C;
    float fUnk90;                       // +0x90
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9C;
    unsigned int Angle_x;
    unsigned int Angle_y;
    unsigned int Angle_z;
    bool bUnkAC;                        // +0xac
    unsigned char unkAD[3];             // +0xad
    float fUnkB0;                       // +0xb0
    unsigned int fPredictedGoalSpeedAtGoal;
    unsigned int unkB8;
    unsigned int fDistanceUntilAction;
    unsigned int fRequestedSpeedAtAction;
    unsigned int fTimeDelta;
    unsigned int fMaxAcceleration;
    float fUnkCC;                       // +0xcc
    unsigned int MaxRotationSpeed_x;
    unsigned int MaxRotationSpeed_y;
    float fUnkD8;                       // +0xd8
    float fUnkDC;                       // +0xdc
};

struct RotationQueryResult
{
    unsigned int unk00;     // +0x00
    unsigned int unk04;     // +0x04
    float fRotation;        // +0x08
    unsigned int unk0C;     // +0x0c
};

struct IMovementState
{
    virtual void fn00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void QueryRotation(RotationQueryResult* apResult);
};

struct MovementPathUpdater
{
    virtual void fn00();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void GetPipelineStageInterface();
    virtual void RegisterWithController();
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init();
    virtual void Kill();
    virtual void Deactivate();
    virtual void UnregisterWithController();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual bool ComputeRotationSpeed(float afSpeed, float afRotation, float afDC, float afCC, float afD8, float afB0, float* apResult);
};

struct MovementAgentUpdateContext
{
    IMovementState* pController;        // +0x00
    unsigned int unk08;                     // +0x08
    unsigned int unk10;                     // +0x10
    MovementPathUpdater Updater;            // +0x18
};


class MovementAgentPathFollowerStandard : public MovementAgent
{
public:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

// src: PC_PDB_2019 0x142507a40
void MovementAgentPathFollowerStandard::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    float fmaxPathSpeed = 0.0f;
    RotationQueryResult rotationSpeed;

    MovementAgentUpdateContext* context = (MovementAgentUpdateContext*)((char*)this - 0x30);
    context->pController->QueryRotation(&rotationSpeed);

    if (arUpdateData.rUpdateData.bUnkAC && arUpdateData.rUpdateData.fUnk90 >= real_40a00000)
    {
        MovementPathUpdater* updater = (MovementPathUpdater*)((char*)this - 0x18);
        if (updater->ComputeRotationSpeed(arUpdateData.rUpdateData.fUnk90, rotationSpeed.fRotation,
                                          arUpdateData.rUpdateData.fUnkDC, arUpdateData.rUpdateData.fUnkCC,
                                          arUpdateData.rUpdateData.fUnkD8, arUpdateData.rUpdateData.fUnkB0,
                                          &fmaxPathSpeed))
        {
            if (!(fmaxPathSpeed >= arUpdateData.rUpdateData.fUnk90))
            {
                arUpdateData.rUpdateData.fUnk90 = fmaxPathSpeed > real_40a00000 ? fmaxPathSpeed : real_40a00000;
            }
        }
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_UpdateSmallDelta_MovementHandlerAgentUpdateDataSmallDelta

// @f4 0x142507b20  bspathfinding/MovementAgentPathFollowerStandard.cpp:3033
namespace ns_MovementAgentPathFollowerStandard_UpdateLargeDelta_MovementHandlerAgentUpdateDataLargeDelta {
class MovementAgentPathFollowerStandard;

void MovementAgentPathFollowerStandard_UpdateLargeDelta_MovementHandlerAgentUpdateDataLargeDelta(MovementAgentPathFollowerStandard*)
{
}
}   // namespace ns_MovementAgentPathFollowerStandard_UpdateLargeDelta_MovementHandlerAgentUpdateDataLargeDelta

// @f4 0x142507b30  bspathfinding/MovementAgentPathFollowerStandard.cpp:3219
namespace ns_MovementAgentPathFollowerStandard_RecalculateNextActionNode {
class MovementAgentPathFollowerStandard;

// src: reasoned layout from this function: the followed path (its node count at +0xA0)
struct StandardFollowedPath {
    uint8_t unk00[0xa0];
    uint32_t nodeCount;  // A0
};

// src: reasoned layout: the path's speed source (slot 1 gives the current speed)
class IMovementParameters {
public:
    virtual void Slot00();
    virtual float GetSpeed();  // slot 1
};

// src: reasoned layout: the follower's path data (its speed source at +0x100)
struct StandardPathData {
    uint8_t unk000[0x100];
    IMovementParameters* speed;  // 100
};

float MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(MovementAgentPathFollowerStandard* follower);  // the speed at the end of the path
void MovementAgentPathFollowerStandard_SetNextActionParameter(MovementAgentPathFollowerStandard* follower);   // moves the follower to its current node

// src: RTTI (MovementAgentPathFollowerStandard, its base at +0x28); fields from this function
struct MovementAgentPathFollowerStandard {
    uint8_t unk000[0x188];
    StandardPathData* pathData;    // 188
    StandardFollowedPath* path;    // 190
    uint8_t unk198[0x1c0 - 0x198];
    float speed;                   // 1C0
    uint32_t currentNode;          // 1C4
    uint8_t unk1C8[8];
    bool speedValid;               // 1D0
};

// src: RTTI (slot 28 of MovementAgentPathFollowerStandard's vtable for its base at +0x28); the function's name is not
// known. Jumps to the node for the given position, then takes the speed from the path (or the end speed on the last
// node).
void MovementAgentPathFollowerStandard_RecalculateNextActionNode(MovementAgentPathFollowerStandard* part, float aParameter)
{
    if (part->path->nodeCount == 0) {
        return;
    }
    MovementAgentPathFollowerStandard* follower = reinterpret_cast<MovementAgentPathFollowerStandard*>(reinterpret_cast<char*>(part) - 0x28);
    part->currentNode = static_cast<uint32_t>(aParameter);
    MovementAgentPathFollowerStandard_SetNextActionParameter(follower);
    float speed;
    if (part->path && part->currentNode < part->path->nodeCount - 1) {
        speed = part->pathData->speed->GetSpeed();
    } else {
        speed = MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(follower);
    }
    part->speed = speed;
    part->speedValid = true;
}
}   // namespace ns_MovementAgentPathFollowerStandard_RecalculateNextActionNode

// @f4 0x142507bc0  bspathfinding/MovementAgentPathFollowerStandard.cpp:853
namespace ns_MovementAgentPathFollowerStandard_StartRotatingTowardsGoal {
struct Vec3 { float x, y, z; };
extern Vec3 NiPoint3_INFINITY_POINT3;
struct Params { unsigned int state; Vec3 dir; float offset; float minA; float minB; };
struct Sub { void PathFollowerStateTurnToAngle_Init(Params*); };
struct MovementAgentPathFollowerStandard {
    char pad[0x68]; Sub sub; char pad2[0x1a8 - 0x69]; unsigned int mode; char pad3[0x2c]; Sub* active;
    void MovementAgentPathFollowerStandard_GetCurrentGoalFaceTarget(Params*);
    void MovementAgentPathFollowerStandard_StartRotatingTowardsGoal();
};
void MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_StartRotatingTowardsGoal() {
    Params faceTarget;
    faceTarget.state = 0;
    faceTarget.dir.x = NiPoint3_INFINITY_POINT3.x;
    faceTarget.dir.y = NiPoint3_INFINITY_POINT3.y;
    faceTarget.dir.z = NiPoint3_INFINITY_POINT3.z;
    faceTarget.offset = 0.0f;
    faceTarget.minA = 3.402823466e+38f;
    faceTarget.minB = 3.402823466e+38f;
    MovementAgentPathFollowerStandard_GetCurrentGoalFaceTarget(&faceTarget);
    sub.PathFollowerStateTurnToAngle_Init(&faceTarget);
    active = &sub;
    mode = 7;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartRotatingTowardsGoal

// @f4 0x142507da0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1036
namespace ns_MovementAgentPathFollowerStandard_StartMovingTowardsIdlePoint {
struct Block {
    uint8_t unk00[0x40];
};

class IPathFollowerState;
struct MovementAgentPathFollowerStandard {
    uint8_t unk00[0x90];
    uint8_t embedded90[0x38];
    uint8_t unkC8[0x60];
    uint8_t unk128[8];
    float ParameterReachedFunctor_fParameter;
    uint8_t unk134[0x74];
    uint32_t eState;
    uint8_t unk1ac[0x2c];
    void* pCurrentState;
    uint8_t unk1e0[4];
    float fNextActionParameter;
    float fNextActionSpeed;
    uint8_t unk1ec[0xc];
    uint8_t bNextActionNormalized;
    void StartMovingTowardsIdlePoint(void* arg, bool extra);
};

void PathFollowerStateFollowPathToParameter_Init_BSTSmartPointer(void* target, void* arg, void* source, float scale, uint8_t flag, float value, void* output, uint8_t extra);

void MovementAgentPathFollowerStandard::StartMovingTowardsIdlePoint(void* arUpdateData, bool abForGoalIdle)
{
    ParameterReachedFunctor_fParameter = fNextActionParameter;
    PathFollowerStateFollowPathToParameter_Init_BSTSmartPointer(embedded90, arUpdateData, (uint8_t*)this + 0x1c0, fNextActionSpeed, bNextActionNormalized, fNextActionParameter, unk128, abForGoalIdle);
    pCurrentState = embedded90;
    eState = 0xd;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartMovingTowardsIdlePoint

// @f4 0x142508040  bspathfinding/MovementAgentPathFollowerStandard.cpp:826
namespace ns_MovementAgentPathFollowerStandard_StartLoadedPathCompleteState {
struct MovementAgentPathFollowerStandard;
struct BSPathingRequest;

struct PathFollowerStateKeepLastDirection
{
	char data[0x78];
};

struct CheckStoppedMovingFunctor
{
	char data[0x28];
};

struct NiPoint3A
{
	char data[0x38];
};

struct MovementAgentPathFollowerStandard
{
	char pad00[0xd0];
	PathFollowerStateKeepLastDirection KeepLastDirectionState;
	CheckStoppedMovingFunctor StoppedMovingFunctor;
	NiPoint3A LastMovementEuler;
	unsigned int eState;
	char pad1ac[0x4];
	BSPathingRequest* spRequest;
	char pad1b8[0x20];
	void* pCurrentState;
    void StartLoadedPathCompleteState();
};

struct BSPathingRequest
{
	char pad00[0x90];
	float Goal_fNormalizedSpeedAtGoal;
};

unsigned __int64 PathFollowerStateKeepLastDirection_Init_float(void*, void*, float, void*);

void MovementAgentPathFollowerStandard::StartLoadedPathCompleteState()
{
	BSPathingRequest* p1b02 = spRequest;
	unsigned __int64 k1482 = PathFollowerStateKeepLastDirection_Init_float(&KeepLastDirectionState, &LastMovementEuler, spRequest->Goal_fNormalizedSpeedAtGoal, &StoppedMovingFunctor);
	unsigned __int64 v1 = k1482;
	pCurrentState = &KeepLastDirectionState;
	eState = 0xa;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartLoadedPathCompleteState

// @f4 0x1425080a0  bspathfinding/MovementAgentPathFollowerStandard.cpp:839
namespace ns_MovementAgentPathFollowerStandard_StartWaitingForFullStopState {
struct MovementAgentPathFollowerStandard;

struct PathFollowerStateKeepLastDirection
{
	char data[0x78];
};

struct CheckStoppedMovingFunctor
{
	char data[0x28];
};

struct NiPoint3A
{
	char data[0x38];
};

struct MovementAgentPathFollowerStandard
{
	char pad00[0xd0];
	PathFollowerStateKeepLastDirection KeepLastDirectionState;
	CheckStoppedMovingFunctor StoppedMovingFunctor;
	NiPoint3A LastMovementEuler;
	unsigned int eState;
	char pad1ac[0x2c];
	void* pCurrentState;
    void StartWaitingForFullStopState();
};

unsigned __int64 PathFollowerStateKeepLastDirection_Init_float(void*, void*, float, void*);

void MovementAgentPathFollowerStandard::StartWaitingForFullStopState()
{
	unsigned __int64 k1482 = PathFollowerStateKeepLastDirection_Init_float(&KeepLastDirectionState, &LastMovementEuler, 0.0f, &StoppedMovingFunctor);
	unsigned __int64 v0 = k1482;
	pCurrentState = &KeepLastDirectionState;
	eState = 8;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartWaitingForFullStopState

// @f4 0x1425080f0  bspathfinding/MovementAgentPathFollowerStandard.cpp:865
namespace ns_MovementAgentPathFollowerStandard_StartPlayStartIdleState {
// Reference-counted interface: slot 2 adds a reference, slot 3 drops one and returns the count left.
struct IMovementPlayIdleResult
{
    virtual ~IMovementPlayIdleResult();
    virtual void OnPlayIdleResult();
    virtual void AddRef();
    virtual int Release();
};

// Holder for a counted reference, released by hand.
struct InterfacePtr
{
    IMovementPlayIdleResult* object;

    void Reset()
    {
        IMovementPlayIdleResult* current = object;
        if (current && current->Release() == 0)
            delete current;
    }
};

struct Track;
struct Range;
struct Source;

void PathFollowerStatePlayIdle_Init(Track* track, Source* source, Range* range, const InterfacePtr& owner);

struct MovementAgentPathFollowerStandard
{
    // The reference-counted interface lives at +0x38.
    IMovementPlayIdleResult* AsInterface()
    {
        uint8_t* base = reinterpret_cast<uint8_t*>(this);
        if (base)
            base += 0x38;
        return reinterpret_cast<IMovementPlayIdleResult*>(base);
    }
    Track* GetTrack() { return reinterpret_cast<Track*>(reinterpret_cast<uint8_t*>(this) + 0x50); }
    Range* GetRange() { return reinterpret_cast<Range*>(reinterpret_cast<uint8_t*>(this) + 0x1c0); }
    uint32_t& State() { return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(this) + 0x1a8); }
    Track*& ActiveTrack() { return *reinterpret_cast<Track**>(reinterpret_cast<uint8_t*>(this) + 0x1d8); }

    void MovementAgentPathFollowerStandard_StartPlayStartIdleState(Source* source);
};

// Passes the member at +0x50, the source and the range at +0x1c0 to PathFollowerStatePlayIdle_Init while holding a
// reference to this object, then records that member as active and sets the state to 2.
void MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_StartPlayStartIdleState(Source* arUpdateData)
{
    InterfacePtr spthisAsPlayIdleResult;
    spthisAsPlayIdleResult.object = AsInterface();
    if (spthisAsPlayIdleResult.object)
        spthisAsPlayIdleResult.object->AddRef();
    Track* track = GetTrack();
    PathFollowerStatePlayIdle_Init(track, arUpdateData, GetRange(), spthisAsPlayIdleResult);
    ActiveTrack() = track;
    State() = 2;
    spthisAsPlayIdleResult.Reset();
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartPlayStartIdleState

// @f4 0x142508a90  bspathfinding/MovementAgentPathFollowerStandard.cpp:1107
namespace ns_MovementAgentPathFollowerStandard_StartPathInterruptedState {
struct Component;
struct VectorParameters;
struct ComponentContext;

void PathFollowerStateKeepLastDirection_Init_float(Component* component, const VectorParameters* vector, float initialValue,
                   ComponentContext* context);

struct MovementAgentPathFollowerStandard
{
    void MovementAgentPathFollowerStandard_StartPathInterruptedState();

    template<class T>
    T& FieldAt(size_t offset)
    {
        return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset);
    }
};

void MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_StartPathInterruptedState()
{
    const size_t componentOffset = 0xd0;
    const size_t contextOffset = 0x148;
    const size_t vectorOffset = 0x170;
    const size_t modeOffset = 0x1a8;
    const size_t activeComponentOffset = 0x1d8;

    Component& component = FieldAt<Component>(componentOffset);
    PathFollowerStateKeepLastDirection_Init_float(&component, &FieldAt<VectorParameters>(vectorOffset), 0.0f,
                  &FieldAt<ComponentContext>(contextOffset));
    FieldAt<Component*>(activeComponentOffset) = &component;
    FieldAt<uint32_t>(modeOffset) = 9;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartPathInterruptedState

// @f4 0x142508ae0  bspathfinding/MovementAgentPathFollowerStandard.cpp:1116
namespace ns_MovementAgentPathFollowerStandard_StartWaitForPathUpdateState {
struct MovementAgentPathFollowerStandard;

struct PathFollowerStateKeepLastDirection
{
	char data[0x78];
};

struct CheckStoppedMovingFunctor
{
	char data[0x28];
};

struct NiPoint3A
{
	char data[0x38];
};

struct MovementAgentPathFollowerStandard
{
	char pad00[0xd0];
	PathFollowerStateKeepLastDirection KeepLastDirectionState;
	CheckStoppedMovingFunctor StoppedMovingFunctor;
	NiPoint3A LastMovementEuler;
	unsigned int eState;
	char pad1ac[0x2c];
	void* pCurrentState;
    void StartWaitForPathUpdateState();
};

unsigned __int64 PathFollowerStateKeepLastDirection_Init_float(void*, void*, float, void*);

void MovementAgentPathFollowerStandard::StartWaitForPathUpdateState()
{
	unsigned __int64 k1482 = PathFollowerStateKeepLastDirection_Init_float(&KeepLastDirectionState, &LastMovementEuler, 0.0f, &StoppedMovingFunctor);
	unsigned __int64 v0 = k1482;
	pCurrentState = &KeepLastDirectionState;
	eState = 0xb;
}
}   // namespace ns_MovementAgentPathFollowerStandard_StartWaitForPathUpdateState

// @f4 0x142508b70  bspathfinding/MovementAgentPathFollowerStandard.cpp:1087
extern "C" void PathFollowerStateFollowPathToParameter_Init_PathFollowerStateFollowToParameter(void* self);

extern "C" void MovementAgentPathFollowerStandard_StartMovingOnPathAfterRotation(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t value = 0xD;
    if (*reinterpret_cast<uint32_t*>(p + 0x1A8) == 0x10) {
        value = 4;
    }
    void* ptr = p + 0x90;
    *reinterpret_cast<uint32_t*>(p + 0x1A8) = value;
    PathFollowerStateFollowPathToParameter_Init_PathFollowerStateFollowToParameter(ptr);
    *reinterpret_cast<void**>(p + 0x1D8) = ptr;
}

// @f4 0x14250a100  bspathfinding/MovementAgentPathFollowerStandard.cpp:2291
namespace ns_MovementAgentPathFollowerStandard_ShouldRotateAtGoal {
extern uint8_t IMovementQueryState_TypeString;

struct IMovementQueryState {
    virtual void unk00();
    virtual void* QFaceTarget();
};

struct IMovementControllerRegisterInterface {
    virtual void unk00();
    virtual void RegisterInterface();
    virtual void unk10();
    virtual IMovementQueryState* unk18(void* arg);
};

struct IMovementState {
    virtual void unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual bool DoCanRotate();
};

struct SubObjectB {
    virtual void unk00();
    virtual void GetAgentType();
    virtual void GetAgentSaveType();
    virtual void GetPipelineStageInterface();
    virtual void RegisterWithController();
    virtual void GetDebugRenderingInterface();
    virtual void Activate();
    virtual void Init();
    virtual void Kill();
    virtual void Deactivate();
    virtual bool UnregisterWithController();
};

struct MovementAgentPathFollowerStandard {
    uint64_t unk00;
    uint64_t unk08;
    IMovementState* pMovementState;
    uint64_t unk18;
    uint64_t unk20;
    SubObjectB unk28;
    uint8_t Activate[0x168];
    IMovementControllerRegisterInterface* pRegisterInterface;
    bool ShouldRotateAtGoal();
};

float MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(MovementAgentPathFollowerStandard* obj);
bool BSPathingFaceTarget_HasFaceTarget(void* arg);

bool MovementAgentPathFollowerStandard::ShouldRotateAtGoal()
{
    if (pMovementState->DoCanRotate()) {
        IMovementControllerRegisterInterface* holder = pRegisterInterface;
        IMovementQueryState* item = 0;
        bool flag = holder != 0 && (item = holder->unk18(&IMovementQueryState_TypeString)) != 0 &&
                    BSPathingFaceTarget_HasFaceTarget(item->QFaceTarget());
        float value = MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal(this);
        bool positive = value > 0.0f;
        if (unk28.UnregisterWithController() && !positive && !flag)
            return true;
        return false;
    }
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_ShouldRotateAtGoal

// @f4 0x14250a6e0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2808
namespace ns_MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount {};

class MovementMessage;

class BSPathingSolution {
public:
    BSPathingNode* GetLastNode() {
        const uint32_t uiSize = NodeArray.size;
        return uiSize ? &NodeArray[uiSize - 1] : nullptr;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    uint32_t uiUnknown80;
    uint32_t uiUnknown84;
    uint32_t uiUnknown88;
    uint32_t uiUnknown8C;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> NodeArray;
    uint32_t uiUnknownA8;
    bool bUnknownAC;
};

class BSPathingRequest {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    BSNavmeshInfo* pUnknown20;
    void* pUnknown28;
    BSPathingCell* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    BSNavmeshInfo* pUnknown68;
    void* pUnknown70;
    BSPathingCell* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    float fUnknown90;
};

class PathIdleData;
class hknpSphereShape;
class MovementAgentPathFollowerStandard {
public:
    enum PATH_FOLLOWER_STATE {
    };

    virtual void VirtualSlot00();

    static bool IsStateWithGoalSpeed(PATH_FOLLOWER_STATE aeState) {
        return aeState == 1 || aeState == 2 || aeState == 3 || aeState == 4 || aeState == 6 || aeState == 7 ||
               aeState == 8 || aeState == 13 || aeState == 15 || aeState == 16 || aeState == 17;
    }

private:
    float GetCurrentNormalizedSpeedAtGoal() const;

    void* pUnknown08;
    IMovementState* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    PathIdleData* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    ICheckEndReachedFunctor* pUnknownB0;
    PathIdleData* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    ICheckEndReachedFunctor* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    hknpSphereShape* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    float fLastParameter;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    void* Lock;
    PATH_FOLLOWER_STATE eState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
};

// src: PC_PDB_2019 0x14250a6e0
float MovementAgentPathFollowerStandard::GetCurrentNormalizedSpeedAtGoal() const {
    if (IsStateWithGoalSpeed(eState) && spPath && spPath->NodeArray.size != 0) {
        BSPathingNode* pLastNode = spPath->GetLastNode();
        if (pLastNode && (spPath->bUnknownAC || spPath->uiUnknown8C != spPath->uiUnknown80 - 1 ||
                          pLastNode->IsTeleportDoorNode())) {
            return 0.0f;
        }
        return spRequest->fUnknown90;
    }
    return 0.0f;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetCurrentNormalizedSpeedAtGoal

// @f4 0x14250a940  bspathfinding/MovementAgentPathFollowerStandard.cpp:2936
namespace ns_MovementAgentPathFollowerStandard_PlayActionAtNode {

// src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSPathingSolution;
class IMovementState;
class IMovementMessageInterface;

// src: PDB 1.10.155
struct IPathFollowerAction
{
    void** __vftable;               // 0x00
};

class MovementMessage;
struct PathFollowerStateUpdateData;

// src: PDB 1.10.155
class BSPathingNode
{
public:
    char pad_0x00[0x10];
    const void* pNavMesh;           // 0x10
    char pad_0x18[0x10];
    unsigned __int16 usTriangle;    // 0x28
    char pad_0x2a[0x1e];

    bool GetActionAtNode(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arMessage) const;
};

// src: PDB 1.10.155
struct BSPathingSolution
{
    void** __vftable;               // 0x00
    char pad_0x08[0x88];
    BSPathingNode* pBuffer;         // 0x90
    unsigned __int64 capacity;      // 0x98
    unsigned int iSize;             // 0xa0
};

// src: PDB 1.10.155
class MovementMessage
{
public:
    void** __vftable;               // 0x00
    long uiRefCount;                // 0x08
};

// src: PDB 1.10.155
struct PathFollowerActionExecuteData
{
    float fNextParameter;           // 0x00
};


// src: PDB 1.10.155
class IMovementState : public IMovementInterface
{
public:
    virtual unsigned int DoGetNumericID() const = 0;                             // 01
    virtual void DoGetPathingLocation(BSPathingLocation& arPathingLocation) = 0; // 02
};

// src: PDB 1.10.155
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface() = 0;                        // 00
    virtual bool RegisterInterface(const BSFixedString* acsTypeString, IMovementInterface* apInterface) = 0; // 01
    virtual IMovementInterface* GetInterface(const BSFixedString* acsTypeString) = 0; // 02
    virtual IMovementMessageInterface* GetInterface_2(const BSFixedString* acsTypeString) = 0; // 03
};

// src: PDB 1.10.155
class IMovementMessageInterface : public IMovementInterface
{
public:
    virtual void UnusedSlot() = 0;                                              // 01
    virtual void SendMessage(BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>& arMessage) = 0; // 02
};

// src: PDB 1.10.155
class MovementAgentPathFollowerStandard
{
public:
    char pad_0x00[0x10];
    IMovementState* pMovementState;                             // 0x10
    char pad_0x18[0x178];
    float fLastParameter;                                       // 0x190
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x198
    char pad_0x1a0[0x18];
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath; // 0x1b8

    void PlayActionAtNode(const PathFollowerStateUpdateData& arUpdateData, unsigned int auiNodeIndex);
};

extern unsigned char IMovementMessageInterface_TypeString[]; // IMovementMessageInterface::TypeString
extern void BSPathingLocation_ctor(BSPathingLocation* self);   // BSPathingLocation::BSPathingLocation
extern void BSPathingLocation_dtor(BSPathingLocation* self);   // BSPathingLocation::~BSPathingLocation

// MovementAgentPathFollowerStandard::PlayActionAtNode  // src: PC_PDB_2019 0x14250a940
void MovementAgentPathFollowerStandard::PlayActionAtNode(const PathFollowerStateUpdateData& arUpdateData,
                                                         unsigned int auiNodeIndex)
{
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spactionAtNode;
    spactionAtNode.pPtr = nullptr;

    {
        BSPathingLocation location;
        BSPathingLocation_ctor(&location);
        PathFollowerActionExecuteData executeData;

        pMovementState->DoGetPathingLocation(location);

        BSPathingNode* const pBufferLocal = spPath.pPtr->pBuffer;
        (void)pBufferLocal;
        if (pBufferLocal[auiNodeIndex].GetActionAtNode(spactionAtNode)) {
            if (spPath.pPtr->pBuffer[auiNodeIndex].pNavMesh == location.pNavMesh ||
                (spPath.pPtr->pBuffer[auiNodeIndex].usTriangle == 0xffff && location.usTriangle == 0xffff)) {
                IMovementControllerRegisterInterface* pRegisterInterface = this->pRegisterInterface;
                if (pRegisterInterface != nullptr) {
                    IMovementMessageInterface* pInterface = pRegisterInterface->GetInterface_2(
                        (const BSFixedString*)IMovementMessageInterface_TypeString);
                    if (pInterface != nullptr) {
                        IPathFollowerAction* pAction = (IPathFollowerAction*)((void*(__fastcall*)(MovementMessage*))
                            spactionAtNode.pPtr->__vftable[6])(spactionAtNode.pPtr);
                        if (pAction != nullptr) {
                            void** pActionVtable = pAction->__vftable;
                            executeData.fNextParameter = 0.0f;
                            if (((bool(__fastcall*)(IPathFollowerAction*, const PathFollowerStateUpdateData&,
                                                    PathFollowerActionExecuteData*))pActionVtable[3])(
                                    pAction, arUpdateData, &executeData)) {
                                BSPathingSolution* pPath = spPath.pPtr;
                                fLastParameter = executeData.fNextParameter;
                                float maxParameter = (float)(pPath->iSize - 1);
                                if (executeData.fNextParameter > maxParameter)
                                    fLastParameter = maxParameter;
                            }
                        }
                        pInterface->SendMessage(spactionAtNode);
                    }
                }
            }
        }
        BSPathingLocation_dtor(&location);
    }

    MovementMessage* pMessage = spactionAtNode.pPtr;
    if (pMessage != nullptr && _InterlockedDecrement(&pMessage->uiRefCount) == 0)
        ((void(__fastcall*)(MovementMessage*, int))pMessage->__vftable[0])(pMessage, 1);
}
}   // namespace ns_MovementAgentPathFollowerStandard_PlayActionAtNode

// @f4 0x14250aad0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2985
namespace ns_MovementAgentPathFollowerStandard_OnPlayIdleResult {
struct MovementAgentPathFollowerStandard;

struct MovementAgentPathFollowerStandard
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void PathFollowerStatePlayIdle_OnPlayIdleResult(void*);

void MovementAgentPathFollowerStandard_OnPlayIdleResult(MovementAgentPathFollowerStandard* apArg1)
{
    PathFollowerStatePlayIdle_OnPlayIdleResult(&apArg1->m18);
}
}   // namespace ns_MovementAgentPathFollowerStandard_OnPlayIdleResult

// @f4 0x14250aae0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2595
namespace ns_MovementAgentPathFollowerStandard_SelectIdleResultIncRef {
// The counted object's header sits at a fixed distance before the part this sees.
struct RefCounted {
    long     count;    // 0x00
    uint32_t unk04;    // 0x04
    uint64_t unk08;    // 0x08
    uint64_t unk10;    // 0x10
    uint64_t unk18;    // 0x18
    uint64_t unk20;    // 0x20
    uint64_t unk28;    // 0x28
    uint8_t  owner;    // 0x30
};

void MovementAgentPathFollowerStandard_SelectIdleResultIncRef(uint8_t* ownerTail)
{
    RefCounted* object = (RefCounted*)(ownerTail - 0x30);
    _InterlockedIncrement(&object->count);
}
}   // namespace ns_MovementAgentPathFollowerStandard_SelectIdleResultIncRef

// @f4 0x14250aaf0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2602
namespace ns_MovementAgentPathFollowerStandard_SelectIdleResultDecRef {
typedef volatile long atomic_long;
extern "C" long _InterlockedDecrement(atomic_long* target);

// src: RTTI
struct MovementAgentPathFollowerStandard {
    // Virtual slot 3: atomically decrement a counter in the enclosing object.
    long SelectIdleResultDecRef();
};

long MovementAgentPathFollowerStandard::SelectIdleResultDecRef() {
    return _InterlockedDecrement((atomic_long*)(this - 0x30));
}
}   // namespace ns_MovementAgentPathFollowerStandard_SelectIdleResultDecRef

// @f4 0x14250ab10  bspathfinding/MovementAgentPathFollowerStandard.cpp:1461
namespace ns_MovementAgentPathFollowerStandard_IsUsingDetailedPath {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct BSPathingSolution
{
    uint8_t unknown000[0xa0];
    uint32_t CurrentPathingNodes_iSize;
};

struct MovementAgentPathFollowerStandard
{
    uint8_t unknown000[0x1a8];
    uint32_t eState;
    uint8_t unknown1ac[0x0c];
    BSPathingSolution* spPath_pPtr;
    bool IsUsingDetailedPath() const;
};

bool MovementAgentPathFollowerStandard::IsUsingDetailedPath() const
{
    uint32_t state = eState;
    if (state == 1 || state == 2 || state == 3 || state == 4 ||
        state == 6 || state == 7 || state == 8 || state == 13 ||
        state == 15 || state == 16 || state == 17)
    {
        if (spPath_pPtr != NULL && spPath_pPtr->CurrentPathingNodes_iSize != 0)
            return true;
    }
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_IsUsingDetailedPath

// @f4 0x14250ab50  bspathfinding/MovementAgentPathFollowerStandard.cpp:1572
namespace ns_MovementAgentPathFollowerStandard_GetCurrentGoalFaceTarget {

// Face target of a pathing goal.
struct BSPathingFaceTarget {
    enum FACE_TARGET_TYPE {
        FACE_TARGET_NONE = 0,
        FACE_TARGET_ANGLE = 1
    };

    FACE_TARGET_TYPE eType;  // +0x00
    NiPoint3 Point;          // +0x04
    float fAngle;            // +0x10
    float fAngleToleranceCCW;  // +0x14
    float fAngleToleranceCW;   // +0x18
};

// Interface that reports a heading for a teleport door.
class BSPathingDoor {
public:
    virtual void v00();
    virtual void GetType();
    virtual void GetNumericID();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsOpen();
    virtual void IsClosed();
    virtual void IsOpening();
    virtual void IsClosing();
    virtual void GetThisSideDoorLoc();
    virtual void GetOtherSideDoorLoc();
    virtual bool GetDoorHeading(float& arHeading) const;  // +0x60
};

struct BSPathingDoorData {
    uint64_t unk0;
    uint64_t unk8;
    BSPathingDoor* pDoor;  // +0x10
};

// One node of a path (0x48 bytes).
class BSPathingNode {
public:
    bool IsTeleportDoorNode() const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t Location_pNavMesh;
    uint64_t Location_pNavMeshes;
    uint64_t Location_spCell_pPtr;
    uint64_t unk28;
    BSPathingDoorData* pDoorData;  // +0x30
    NiPoint3 Direction;            // +0x38
    uint32_t unk44;
};

class BSPathingSolution {
public:
    const BSPathingNode* GetLastNode() const {
        if (uiNodeCount == 0) {
            return 0;
        }
        return &pNodes[uiNodeCount - 1];
    }

    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint32_t uiSegmentCount;    // +0x80
    uint32_t unk84;
    uint32_t iFirstLoadedVirtualNodeIndex;
    uint32_t uiCurrentSegment;  // +0x8c
    BSPathingNode* pNodes;      // +0x90
    uint32_t uiNodeCapacity;    // +0x98
    uint32_t unk9c;
    uint32_t uiNodeCount;       // +0xa0
    uint32_t unka4;
    uint32_t fGoalRadius;
    bool bComplete;             // +0xac
};

class BSPathingGoal {
public:
    void ExtractFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const;
};

class BSPathingRequest {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t unk38;
    uint64_t unk40;
    BSPathingGoal Goal;      // +0x48
    uint8_t unk49;
    uint8_t unk4a;
    uint8_t unk4b;
    uint32_t Goal_TargetPoint_y;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t Goal_Location_uiFlags;
    uint8_t ucGoalFlags;     // +0x83
};

namespace MovementUtils {
    float ComputeHeadingFromVector(const NiPoint3& arVector);
}

extern float fTeleportNodeAngleToleranceSC_uValue_str;
extern float DEG_TO_RAD_MovementAgentPathFollowerStandard;
extern NiPoint3 NiPoint3_ZERO;

class MovementAgentPathFollowerStandard {
public:
    enum PATH_FOLLOWER_STATE {
        STATE_0 = 0
    };

    bool GetCurrentGoalFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const;

    uint64_t unk0;
    uint64_t unk8;
    uint64_t pMovementState;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PlayIdleState_spIdleData_pPtr;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t FollowPathToParameterState_pEndReachedFunctor;
    uint64_t FollowPathToParameterState_spAnimationAtEndParameter_pPtr;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t KeepLastDirectionState_pCheckEndReachedFunctor;
    uint64_t unk100;
    uint64_t ShortcutState_hCastResult_ullData;
    uint64_t ShortcutState_spCastShape_m_pntr;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t StoppedMovingFunctor;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t pRegisterInterface;
    uint64_t unk1a0;
    PATH_FOLLOWER_STATE eState;   // +0x1a8
    BSPathingRequest* spRequest;  // +0x1b0
    BSPathingSolution* spPath;    // +0x1b8
};

// src: PC_PDB_2019 0x14250ab50
bool MovementAgentPathFollowerStandard::GetCurrentGoalFaceTarget(BSPathingFaceTarget& arOutFaceTarget) const
{
    if (eState == 1 || eState == 2 || eState == 3 || eState == 4 || eState == 6 || eState == 7 || eState == 8 ||
        eState == 13 || eState == 15 || eState == 16 || eState == 17) {
        if (spPath && spPath->uiNodeCount != 0) {
            const BSPathingNode* pNode = spPath->GetLastNode();
            if (pNode && (spPath->bComplete ||
                          (spPath->uiCurrentSegment != spPath->uiSegmentCount - 1 && pNode->IsTeleportDoorNode()))) {
                arOutFaceTarget.eType = BSPathingFaceTarget::FACE_TARGET_ANGLE;
                if (pNode->IsTeleportDoorNode() && pNode->pDoorData &&
                    pNode->pDoorData->pDoor->GetDoorHeading(arOutFaceTarget.fAngle)) {
                    arOutFaceTarget.fAngle += 3.1415927f;
                } else {
                    arOutFaceTarget.fAngle = MovementUtils::ComputeHeadingFromVector(pNode->Direction);
                }
                arOutFaceTarget.fAngleToleranceCCW = arOutFaceTarget.fAngleToleranceCW = DEG_TO_RAD_MovementAgentPathFollowerStandard * fTeleportNodeAngleToleranceSC_uValue_str;
                arOutFaceTarget.Point.x = NiPoint3_ZERO.x;
                arOutFaceTarget.Point.y = NiPoint3_ZERO.y;
                arOutFaceTarget.Point.z = NiPoint3_ZERO.z;
                return true;
            }
        }
    }

    if (spRequest && (spRequest->ucGoalFlags & 0xc)) {
        spRequest->Goal.ExtractFaceTarget(arOutFaceTarget);
        return true;
    }
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetCurrentGoalFaceTarget

// @f4 0x14250acf0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3040
namespace ns_MovementAgentPathFollowerStandard_SetNextActionParameter {
struct Entry
{
    char pad[0x30];
    void* handle;
    char pad2[0x48 - 0x38];
};

struct BSPathingSolution
{
    char pad[0x90];
    Entry* entries;
    char pad2[0xa0 - 0x98];
    uint32_t count;
};

class MovementAgentPathFollowerStandard
{
public:
    void MovementAgentPathFollowerStandard_SetNextActionParameter();

    char pad[0x1b8];
    BSPathingSolution* list;
    char pad2[0x1e0 - 0x1c0];
    uint32_t fPointOnRadiusParameter;
    float fNextActionParameter;
    uint32_t fNextActionSpeed;
    uint32_t uiNextNodeWithAction;
};

void MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_SetNextActionParameter()
{
    uint32_t found = 0xffffffff;
    uint32_t i = uiNextNodeWithAction + 1;
    while (i < list->count && found == 0xffffffff)
    {
        if (*(void**)((char*)list->entries + (uint64_t)i * 0x48 + 0x30))
            found = i;
        ++i;
    }
    uiNextNodeWithAction = found;
    if (list && found < list->count - 1)
        fNextActionParameter = (float)found;
    else
        *(uint32_t*)&fNextActionParameter = fPointOnRadiusParameter;
}
}   // namespace ns_MovementAgentPathFollowerStandard_SetNextActionParameter

// @f4 0x14250ad80  bspathfinding/MovementAgentPathFollowerStandard.cpp:3057
struct Node {
    char unused0[0x30];
    void* marker;
    char unused38[0x10];
};

// Returns the index of the first path node after `index` that has a marker (+0x30), or -1.
int MovementAgentPathFollowerStandard_GetNextNodeWithAction(const char* follower, uint32_t index)
{
    const char* path = *reinterpret_cast<const char* const*>(follower + 0x1B8);
    uint32_t count = *reinterpret_cast<const uint32_t*>(path + 0xA0);
    int found = -1;
    for (uint32_t i = index + 1; i < count && found == -1; ++i) {
        if ((*reinterpret_cast<const Node* const*>(path + 0x90))[i].marker) {
            found = i;
        }
    }
    return found;
}

// @f4 0x14250add0  bspathfinding/MovementAgentPathFollowerStandard.cpp:3070
namespace ns_MovementAgentPathFollowerStandard_FlushStoredIdle {
extern "C" void* IMovementSelectIdle_TypeString;
extern "C" void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(void* self);

class IMovementControllerRegisterInterface;
class PathIdleData;
struct MovementAgentPathFollowerStandard {
    uint8_t unk00[0x198];
    IMovementControllerRegisterInterface* pRegisterInterface;
    uint8_t unk1a0[0x20];
    PathIdleData* spStoredIdle;
};

extern "C" void MovementAgentPathFollowerStandard_FlushStoredIdle(MovementAgentPathFollowerStandard* self)
{
    void* p = self->pRegisterInterface;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn18)(void*, void*);
        void* r = reinterpret_cast<Fn18>(vt[3])(p, &IMovementSelectIdle_TypeString);
        if (r != nullptr) {
            typedef void (__fastcall *Fn28)(void*);
            reinterpret_cast<IMovementSelectIdle*>(r)->FlushIdle();
        }
    }
    void* q = self->spStoredIdle;
    if (q != nullptr) {
        self->spStoredIdle = nullptr;
        BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(q);
    }
}
}   // namespace ns_MovementAgentPathFollowerStandard_FlushStoredIdle

// @f4 0x14250ae30  bspathfinding/MovementAgentPathFollowerStandard.cpp:1902
namespace ns_MovementAgentPathFollowerStandard_GetDistanceToParameterImpl {
// src: PC_PDB_2019 0x14250ae30

class BSPathingSolution {
public:
    char pad00[0xa0];
    uint32_t detailedNodesCount;

    float ComputeDistanceBetweenParameters(float afFrom, float afTo) const;
};

class MovementAgentPathFollowerStandard {
private:
    char pad00[0x190];
    float fLastParameter;
    char pad194[0x14];
    uint32_t eState;
    BSPathingRequest* pad1b0;
    BSPathingSolution* spPath;

    bool IsUsingDetailedPath() const {
        uint32_t s = (eState <= 17 ? eState : 0);
        return ((s == 1 || s == 2 || s == 3 || s == 4 || s == 6 ||
                 s == 7 || s == 8 || s == 13 || s == 15 || s == 16 || s == 17) &&
                spPath && spPath->detailedNodesCount != 0);
    }

    bool GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const;
};

bool MovementAgentPathFollowerStandard::GetDistanceToParameterImpl(float afParameter, float& arfRetDistance) const
{
    if (IsUsingDetailedPath()) {
        if (!(fLastParameter >= afParameter)) {
            arfRetDistance = spPath->ComputeDistanceBetweenParameters(fLastParameter, afParameter);
        } else {
            arfRetDistance = 0.0f;
        }
        return true;
    }
    return false;
}
}   // namespace ns_MovementAgentPathFollowerStandard_GetDistanceToParameterImpl

// @f4 0x14250afe0  bscore/bstarrayalg.h:197
int32_t Find_ICheckEndReachedFunctor_ArrayEqualFunctor_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x14250b030  bscore/bstarrayalg.h:220
namespace ns_Find_ICheckEndReachedFunctor_BSScrapArrayAllocator_BSTArray {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_ICheckEndReachedFunctor_BSScrapArrayAllocator_BSTArray(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_ICheckEndReachedFunctor_BSScrapArrayAllocator_BSTArray

// @f4 0x14250b0a0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_NiPoint3A {
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Transfer(void* value);
    bool Read(uint32_t* point);
};

// Passes the three 32-bit values of the point through the stream's second virtual function; answers true.
bool BSPathingStreamRead::Read(uint32_t* arRetVal)
{
    Transfer(arRetVal);
    Transfer(arRetVal + 1);
    Transfer(arRetVal + 2);
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_NiPoint3A

// @f4 0x14250b0e0  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_CANNED_TURN_STATE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct BSPathingStreamRead {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
    void* ReadEnum(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead::ReadEnum(uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_CANNED_TURN_STATE

// @f4 0x14250b100  bspathfinding/bspathingstream.h:142
namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentPathFollowerStandard_PATH_FOLLOWER_STATE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct BSPathingStreamRead {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
    void* ReadEnum(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead::ReadEnum(uint32_t* areRetValue)
{
    uint32_t ivalue;
    void* status = GetValue(&ivalue);
    *areRetValue = ivalue;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentPathFollowerStandard_PATH_FOLLOWER_STATE

// @f4 0x14250b130  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_NiPoint3A {
struct BSPathingStreamWrite
{
    void** vtable;
};

typedef void (*BSPathingStreamWrite_Write_NiPoint3_VFunc)(void*, float);

extern "C" bool BSPathingStreamWrite_Write_NiPoint3A(BSPathingStreamWrite* self, float* arVal)
{
    BSPathingStreamWrite_Write_NiPoint3_VFunc fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, arVal[0]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, arVal[1]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(self->vtable[1]);
    fn(self, arVal[2]);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_NiPoint3A

// @f4 0x14250b190  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_MovementAgentPathFollowerStandard {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgentPathFollowerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentPathFollowerStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementAgentPathFollowerStandard

// @f4 0x14250b1e0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_MovementAgentPathFollowerStandard {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerStandard;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementAgentPathFollowerStandard

// @f4 0x14250b230  bspathfinding/MovementAgent.h:166
namespace ns_AutoRegisterMovementAgentCreator_MovementAgentPathFollowerStandard_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementAgentPathFollowerStandard;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementAgentPathFollowerStandard;

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementAgentPathFollowerStandard_ctor(CreatorObject* object, void* arIdentifier, bool aucSaveType)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementAgentPathFollowerStandard;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, arIdentifier, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementAgentPathFollowerStandard;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementAgentPathFollowerStandard_ctor

// @f4 0x14250b2a0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ICheckEndReachedFunctor_ctor {
class ICheckEndReachedFunctor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ICheckEndReachedFunctor*>: a BSTArray<ICheckEndReachedFunctor*, BSScrapArrayAllocator>.
class ICheckEndReachedFunctorPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ICheckEndReachedFunctorPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ICheckEndReachedFunctorPtrScrapArray* ICheckEndReachedFunctorPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(ICheckEndReachedFunctor*));
    return this;
}
}   // namespace ns_BSScrapArray_ICheckEndReachedFunctor_ctor

// @f4 0x14250b310  bscore/BSTArray.inl:56
namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_ctor {
class ICheckEndReachedFunctor;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ICheckEndReachedFunctor*, BSScrapArrayAllocator>
class ICheckEndReachedFunctorPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ICheckEndReachedFunctorPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ICheckEndReachedFunctorPtrScrapBSTArray* ICheckEndReachedFunctorPtrScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(ICheckEndReachedFunctor*));
    return this;
}
}   // namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_ctor

// @f4 0x14250b390  bssystem/BSTSmartPointer.h:116
extern "C" {
    void BSTSmartPointer_ctor_IMovementPlayIdleResult_BSTSmartPointerIntrusiveRefCount_Callee(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSTSmartPointer_ctor_IMovementPlayIdleResult_BSTSmartPointerIntrusiveRefCount(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {

        void** vtable = *(void***)value;
        void (*func)(void*) = (void (*)(void*))vtable[2];
        func(value);
    }
    return self;
}

// @f4 0x14250b3d0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2408
namespace ns_CheckEndReachedFunctorMapper_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, unsigned int count, unsigned int elemSize);
extern "C" unsigned int BSTArrayBase_AddUninitialized(void* self, void* functor, unsigned int count, unsigned int elemSize);
extern "C" char CheckEndReachedFunctorMapper_vftable[];
extern "C" char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct Functor {
    void* m_vtable;
    void* m_owner;
    Functor(void* owner, const char* vt) : m_vtable((void*)vt), m_owner(owner) {}
};

struct Mapper {
    char m_data[0x100];

    // src: PC_PDB_2019 0x14250b3d0
    Mapper(const void* apFirst, const void* apSecond, const void* apThird);
};

// src: PC_PDB_2019 0x14250b3d0
Mapper::Mapper(const void* apFirst, const void* apSecond, const void* apThird) {
    const void* first = apFirst;
    const void* second = apSecond;
    const void* third = apThird;
    char* self = (char*)this;
    char* arr = self + 8;
    *(void**)self = CheckEndReachedFunctorMapper_vftable;
    *(void**)(arr + 0) = 0;
    *(void**)(arr + 8) = 0;
    *(int*)(arr + 0x10) = 0;
    BSTArrayBase_ctor(arr + 0x18);

    const char* vt = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    {
        Functor f(arr, vt);
        BSTArrayBase_InitialReserve(arr + 0x18, &f, 3, 8);
    }
    {
        Functor f(arr, vt);
        unsigned int idx = BSTArrayBase_AddUninitialized(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)first;
        }
    }
    {
        Functor f(arr, vt);
        unsigned int idx = BSTArrayBase_AddUninitialized(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)second;
        }
    }
    {
        Functor f(arr, vt);
        unsigned int idx = BSTArrayBase_AddUninitialized(arr + 0x18, &f, *(unsigned int*)(arr + 0x10), 8);
        if (idx != 0xffffffffu) {
            void** slot = *(void***)(arr + 8) + idx;
            if (slot) *slot = (void*)third;
        }
    }
}
}   // namespace ns_CheckEndReachedFunctorMapper_ctor

// @f4 0x14250b620
namespace ns_BSScrapArray_ICheckEndReachedFunctor_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_ICheckEndReachedFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_ICheckEndReachedFunctor_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_ICheckEndReachedFunctor_dtor

// @f4 0x14250b650  bscore/BSTArray.inl:155
namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_dtor

// @f4 0x14250b690  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_PathIdleData_BSTSmartPointerIntrusiveRefCount_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    volatile long refCount;
    uint8_t unk04[0x16c];
    uint8_t unk170[0x8];
};

extern "C" void BSTSmartPointer_PathIdleData_BSTSmartPointerIntrusiveRefCount_dtor(Cls** self)
{
    Cls* obj = *self;
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BSFixedString_dtor(obj->unk170);
    MovementCorrection_dtor(obj->unk04);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
}
}   // namespace ns_BSTSmartPointer_PathIdleData_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x14250b700  bspathfinding/MovementAgentPathFollowerStandard.cpp:2416
namespace ns_CheckEndReachedFunctorMapper_dtor {
extern char CheckEndReachedFunctorMapper_vftable[];

void BSScrapArrayAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void ICheckEndReachedFunctorMapper_dtor(void*);

struct CheckEndReachedFunctorMapperItems : public BSScrapArrayAllocator
{
    uint32_t size;

    ~CheckEndReachedFunctorMapperItems()
    {
        if (this->data != 0) {
            BSScrapArrayAllocator_Deallocate(this);
            this->size = 0;
        }
        BSTArrayBase_dtor(&this->size);
    }
};

class CheckEndReachedFunctorMapper
{
public:
    void* vftable;
    CheckEndReachedFunctorMapperItems items;

    void CheckEndReachedFunctorMapper_dtor();
};

void CheckEndReachedFunctorMapper::CheckEndReachedFunctorMapper_dtor()
{
    ((void**)this)[0] = (void*)&CheckEndReachedFunctorMapper_vftable;
    this->items.~CheckEndReachedFunctorMapperItems();
    ICheckEndReachedFunctorMapper_dtor(this);
}
}   // namespace ns_CheckEndReachedFunctorMapper_dtor

// @f4 0x14250b770
namespace ns_PathFollowerStateUpdateData_dtor {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct BSPathingRequest {
    uint8_t unk00[8];
    volatile long refCount;
};

struct PathFollowerStateUpdateData {
    uint8_t unk00[0x20];
    BSPathingRequest* spRequest;
    uint8_t unk28[1];
};

extern "C" void PathFollowerStateUpdateData_dtor(PathFollowerStateUpdateData* self)
{
    RefCounted* rdi = *reinterpret_cast<RefCounted**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            BSPathingSolution_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    BSPathingRequest* rcx = self->spRequest;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace ns_PathFollowerStateUpdateData_dtor

// @f4 0x14250b7f0
namespace ns_PathIdleData_dtor {
// src: reasoned name
struct MovementCorrection {
    char unknown000[1];
};

struct BSFixedString {
    char unknown000[1];
};

// An object with members at +0x4 and +0x170.  src: reasoned name
struct PathIdleData {
    char unknown000[0x4];
    MovementCorrection Correction;
    char unknown005[0x16b];
    BSFixedString IdleData_DynamicAnimationFilename;

    void PathIdleData_dtor();
};

void BSFixedString_dtor(BSFixedString* second);
void MovementCorrection_dtor(MovementCorrection* first);

// Tears the members down, last first.
void PathIdleData::PathIdleData_dtor()
{
    BSFixedString_dtor(&IdleData_DynamicAnimationFilename);
    MovementCorrection_dtor(&Correction);
}
}   // namespace ns_PathIdleData_dtor

// @f4 0x14250b820  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_MovementAgentPathFollowerStandard {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_MovementAgentPathFollowerStandard(RefPtr* self, RefObject* apRhs)
{
    RefObject* previous = self->object;
    if (apRhs != previous)
    {
        if (apRhs != NULL)
            _InterlockedIncrement(&apRhs->refCount);
        self->object = apRhs;
        BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(previous);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_MovementAgentPathFollowerStandard

// @f4 0x14250b950
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard

// @f4 0x14250b9a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerStandard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);


template<class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
    IBSTCreator* AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerStandard(uint32_t deleteFlags);
};

template<>
IBSTCreator<MovementAgent>* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerStandard(uint32_t deleteFlags)
{
    this->IBSTCreator::~IBSTCreator();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentPathFollowerStandard

// @f4 0x14250b9f0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentPathFollowerStandard

// @f4 0x14250ba40

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentPathFollowerStandard_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x14250ba90
namespace ns_CheckEndReachedFunctorMapper_scalar_deleting_dtor {
extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    void MemoryManager_Deallocate(char*, void*, bool);
    void BSTArrayBase_dtor(void*);
    void BSScrapArrayAllocator_Deallocate(void*);
    void ICheckEndReachedFunctorMapper_dtor(void*);
    extern char CheckEndReachedFunctorMapper_vftable[];
}

typedef struct {
    void* scrapHeap;
    void* data;
    unsigned int capacity;
    char pad[4];
} Alloc;

typedef struct {
    void* vptr;
    Alloc alloc;
    unsigned int size;
} Obj;

// src: PC_PDB_2019 0x14250ba90
void* CheckEndReachedFunctorMapper_scalar_deleting_destructor(Obj* obj, unsigned int flags)
{
    void** pv = &obj->vptr;
    unsigned int* pSize = &obj->size;
    *pv = CheckEndReachedFunctorMapper_vftable;
    if (obj->alloc.data != 0) {
        BSScrapArrayAllocator_Deallocate(&obj->alloc);
        *pSize = 0;
    }
    BSTArrayBase_dtor(pSize);
    ICheckEndReachedFunctorMapper_dtor(obj);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, false);
    }
    return obj;
}
}   // namespace ns_CheckEndReachedFunctorMapper_scalar_deleting_dtor

// @f4 0x14250bb20
namespace ns_CheckGoalReachedFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ICheckEndReachedFunctor_dtor(void* object);

// src: RTTI (CheckGoalReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckGoalReachedFunctor
{
public:
	virtual ~CheckGoalReachedFunctor() { ICheckEndReachedFunctor_dtor(this); }

	void* CheckGoalReachedFunctor_scalar_deleting_dtor(unsigned int flags);
};

void* CheckGoalReachedFunctor::CheckGoalReachedFunctor_scalar_deleting_dtor(unsigned int flags)
{
	this->CheckGoalReachedFunctor::~CheckGoalReachedFunctor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CheckGoalReachedFunctor_scalar_deleting_dtor

// @f4 0x14250bb80
namespace ns_CheckParameterReachedFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ICheckEndReachedFunctor_dtor(void* object);

// src: RTTI (CheckParameterReachedFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckParameterReachedFunctor
{
public:
	virtual ~CheckParameterReachedFunctor() { ICheckEndReachedFunctor_dtor(this); }

	void* CheckParameterReachedFunctor_scalar_deleting_dtor(unsigned int flags);
};

void* CheckParameterReachedFunctor::CheckParameterReachedFunctor_scalar_deleting_dtor(unsigned int flags)
{
	this->CheckParameterReachedFunctor::~CheckParameterReachedFunctor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CheckParameterReachedFunctor_scalar_deleting_dtor

// @f4 0x14250bbe0
namespace ns_CheckStoppedMovingFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ICheckEndReachedFunctor_dtor(void* object);

// src: RTTI (CheckStoppedMovingFunctor, vtable slot 0 is its scalar deleting destructor)
class CheckStoppedMovingFunctor
{
public:
	virtual ~CheckStoppedMovingFunctor() { ICheckEndReachedFunctor_dtor(this); }

	void* CheckStoppedMovingFunctor_scalar_deleting_dtor(unsigned int flags);
};

void* CheckStoppedMovingFunctor::CheckStoppedMovingFunctor_scalar_deleting_dtor(unsigned int flags)
{
	this->CheckStoppedMovingFunctor::~CheckStoppedMovingFunctor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CheckStoppedMovingFunctor_scalar_deleting_dtor

// @f4 0x14250bc40
namespace ns_ICheckEndReachedFunctorMapper_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void ICheckEndReachedFunctorMapper_dtor(void*, int);

void* ICheckEndReachedFunctorMapper_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ICheckEndReachedFunctorMapper_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ICheckEndReachedFunctorMapper_scalar_deleting_dtor

// @f4 0x14250bca0
namespace ns_IMovementPlannerAgent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPipelineStageInterface_dtor(void*, int);

void* IMovementPlannerAgent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IPipelineStageInterface_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IMovementPlannerAgent_scalar_deleting_dtor

// @f4 0x14250bd00
namespace ns_IMovementQueryPathFollowing_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryPathFollowing, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryPathFollowing
{
public:
	virtual ~IMovementQueryPathFollowing() { IMovementInterface_dtor(this); }

	void* IMovementQueryPathFollowing_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryPathFollowing::IMovementQueryPathFollowing_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryPathFollowing::~IMovementQueryPathFollowing();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryPathFollowing_scalar_deleting_dtor

// @f4 0x14250bd60
namespace ns_IMovementSetPathFollowing_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetPathFollowing, vtable slot 0 is its scalar deleting destructor)
class IMovementSetPathFollowing
{
public:
	virtual ~IMovementSetPathFollowing() { IMovementInterface_dtor(this); }

	void* IMovementSetPathFollowing_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementSetPathFollowing::IMovementSetPathFollowing_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementSetPathFollowing::~IMovementSetPathFollowing();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementSetPathFollowing_scalar_deleting_dtor

// @f4 0x14250bdc0
namespace ns_IMovementQueryPathFollowing_INodeVisitor_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t IMovementQueryPathFollowing_INodeVisitor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* IMovementQueryPathFollowing_INodeVisitor_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = IMovementQueryPathFollowing_INodeVisitor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_IMovementQueryPathFollowing_INodeVisitor_scalar_deleting_dtor

// @f4 0x14250be10
namespace ns_IPathFollowerAction_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Path-follower action interface.  src: RTTI
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction() {}

    IPathFollowerAction* IPathFollowerAction_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: tears down the interface and frees the object when asked to.
IPathFollowerAction* IPathFollowerAction::IPathFollowerAction_scalar_deleting_dtor(uint32_t flags)
{
    this->IPathFollowerAction::~IPathFollowerAction();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_IPathFollowerAction_scalar_deleting_dtor

// @f4 0x14250be60
namespace ns_MovementAgentPathFollowerStandard_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class MovementAgentPathFollowerStandard
{
public:
    MovementAgentPathFollowerStandard* MovementAgentPathFollowerStandard_scalar_deleting_dtor(uint32_t flags);
};

void MovementAgentPathFollowerStandard_dtor(MovementAgentPathFollowerStandard* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
MovementAgentPathFollowerStandard* MovementAgentPathFollowerStandard::MovementAgentPathFollowerStandard_scalar_deleting_dtor(uint32_t flags)
{
    MovementAgentPathFollowerStandard_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_MovementAgentPathFollowerStandard_scalar_deleting_dtor

// @f4 0x14250bec0
namespace ns_PathIdleData_scalar_deleting_dtor {
// BSFixedString_dtor releases a tracked form handle held by an object.
extern "C" void BSFixedString_dtor(void* form);
// MovementCorrection_dtor tears down the subobject stored just after the header.
extern "C" void MovementCorrection_dtor(void* subobject);
extern "C" void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
extern "C" void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

// ReleaseSubobjectsAndFree: tears down the two owned subobjects of a tracked
// allocation and, when the caller requests it, returns that allocation to the
// global block manager.  // src: reasoned name
void* ReleaseSubobjectsAndFree(void* object, uint32_t flags)
{
    char* self = static_cast<char*>(object);
    BSFixedString_dtor(self + 0x170);
    MovementCorrection_dtor(self + 4);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PathIdleData_scalar_deleting_dtor

// @f4 0x14250bf40  bscore/BSTArray.inl:584
namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_Add

// @f4 0x14250bfa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_AddUninitialized {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14250bfe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_Clear

// @f4 0x14250c060  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_MovementAgentPathFollowerStandard_MovementAgent_Create {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentPathFollowerStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementAgentPathFollowerStandard_ctor(void* memory);  // MovementAgentPathFollowerStandard's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentPathFollowerStandard on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentPathFollowerStandard, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x200, 0, false);
    if (memory) {
        return MovementAgentPathFollowerStandard_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementAgentPathFollowerStandard_MovementAgent_Create

// @f4 0x14250c0b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_MovementAgentPathFollowerStandard(void*, MovementAgent* product)
{
    delete product;
}
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14250c0d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_DestructItems

// @f4 0x14250c0e0  bspathfinding/MovementAgentPathFollowerStandard.cpp:2427
namespace ns_CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex {
struct ICheckEndReachedFunctor;
// CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex: entry a_index of the pointer array at +0x10, or null when a_index is not below the count at +0x20.
// src: reasoned (name unknown)
struct CheckEndReachedFunctorMapper {
    uint64_t unk00;  // 00
    uint64_t FunctorsA_pScrapHeap;  // 08
    void**   FunctorsA_pBuffer;  // 10
    uint32_t FunctorsA_uiAllocSize;  // 18
    uint32_t unk1C;  // 1C
    uint32_t FunctorsA_iSize;  // 20

    void* CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex(uint32_t a_index);
};

void* CheckEndReachedFunctorMapper::CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex(uint32_t auiIndex)
{
    return auiIndex < FunctorsA_iSize ? FunctorsA_pBuffer[auiIndex] : 0;
}
}   // namespace ns_CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorFromIndex

// @f4 0x14250c100  bspathfinding/MovementAgentPathFollowerStandard.cpp:2421
namespace ns_CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorIndex {
struct ICheckEndReachedFunctor;
struct CheckEndReachedFunctorMapper;

// src: RTTI (slot 1 of the anonymous-namespace CheckEndReachedFunctorMapper's vtable); the function's name is not
// known. Returns the index of the key in the mapper's pointer table (+0x10, count at +0x20), or -1.
int CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorIndex(CheckEndReachedFunctorMapper* object, const ICheckEndReachedFunctor* apFunctor)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    uint32_t count = *reinterpret_cast<const uint32_t*>(bytes + 0x20);
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i) {
        if ((*reinterpret_cast<void* const* const*>(bytes + 0x10))[i] == apFunctor) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_CheckEndReachedFunctorMapper_GetCheckEndReachedFunctorIndex

// @f4 0x14250c140  bspathfinding/BSPathingRequest.h:154
float BSPathingRequest_GetGoalZDelta(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x88);
}

// @f4 0x14250c150  bspathfinding/BSPathingNode.h:197
namespace ns_BSPathingNode_HasActionAtNode {
class MovementMessage;
struct BSPathingNode
{
    bool BSPathingNode_HasActionAtNode() const;

    uint8_t unk00[0x30];
    MovementMessage* spActionAtNode; // 0x30
};

// Compares the field with zero.
bool BSPathingNode::BSPathingNode_HasActionAtNode() const
{
    return spActionAtNode != NULL;
}
}   // namespace ns_BSPathingNode_HasActionAtNode

// @f4 0x14250c160  bscore/BSTArray.inl:1486
namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_ICheckEndReachedFunctor_BSScrapArrayAllocator_InitialReserve

// @f4 0x14250c220  bspathfinding/bspathingstreamhelper.h:339
namespace ns_BSPathingStream_Trait_NiPoint3A_Read {
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Hands each of the point's three 32-bit values to the stream's second virtual function in turn; answers true.
bool BSPathingStream_Trait_NiPoint3A_Read(BSPathingStreamRead* arStream, uint32_t* arRetVal)
{
    arStream->Transfer(arRetVal);
    arStream->Transfer(arRetVal + 1);
    arStream->Transfer(arRetVal + 2);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_NiPoint3A_Read

// @f4 0x14250c260  bspathfinding/IMovementQueryPathFollowing.h:167
namespace ns_IMovementQueryPathFollowing_RecalculateNextActionNode {
class IMovementQueryPathFollowing;

void IMovementQueryPathFollowing_RecalculateNextActionNode(IMovementQueryPathFollowing*)
{
}
}   // namespace ns_IMovementQueryPathFollowing_RecalculateNextActionNode

// @f4 0x14250c270  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathIdleData_Release {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MovementCorrection_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct PathIdleData {
    volatile long refCount;
    uint8_t unk04[0x16c];
    uint8_t unk170[0x8];
};

extern "C" void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(PathIdleData* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->refCount) == 0) {
        BSFixedString_dtor(apPtr->unk170);
        MovementCorrection_dtor(const_cast<long*>(&apPtr->refCount) + 1);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathIdleData_Release

// @f4 0x14250c2e0  bspathfinding/bspathingstreamhelper.h:332
namespace ns_BSPathingStream_Trait_NiPoint3A_Write {
struct BSPathingStreamWrite
{
    void** vtable;
};

typedef void (*BSPathingStreamWrite_Write_NiPoint3_VFunc)(void*, float);

extern "C" bool BSPathingStream_Trait_NiPoint3A_Write(BSPathingStreamWrite* arStream, float* arVal)
{
    BSPathingStreamWrite_Write_NiPoint3_VFunc fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(arStream->vtable[1]);
    fn(arStream, arVal[0]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(arStream->vtable[1]);
    fn(arStream, arVal[1]);
    fn = reinterpret_cast<BSPathingStreamWrite_Write_NiPoint3_VFunc>(arStream->vtable[1]);
    fn(arStream, arVal[2]);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_NiPoint3A_Write

// @f4 0x142b3ad00  bspathfinding/MovementAgentPathFollowerStandard.cpp:255
namespace ns_init_IMovementQueryPathFollowing_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryPathFollowing_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementQueryPathFollowing_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryPathFollowingFixedString()
{
    BSFixedString_ctor_char(&IMovementQueryPathFollowing_TypeString, "IMovementQueryPathFollowing");
    atexit_atonexit(atexit_IMovementQueryPathFollowing_TypeString);
}
}   // namespace ns_init_IMovementQueryPathFollowing_TypeString

// @f4 0x142b3ad30  bspathfinding/MovementAgentPathFollowerStandard.cpp:254
class BSFixedString;

extern BSFixedString IMovementSetPathFollowing_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IMovementSetPathFollowing_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetPathFollowingFixedString()
{
    BSFixedString_ctor_char(&IMovementSetPathFollowing_TypeString, "IMovementSetPathFollowing");
    atexit_atonexit(atexit_IMovementSetPathFollowing_TypeString);
}

// @f4 0x142b3ad60  bscore/bscoremath.h:53
namespace ns_init_DEG_120_MovementAgentPathFollowerStandard {
extern float DEG_1_MovementAgentPathFollowerStandard;
extern float real_42f00000;
extern float DEG_120_MovementAgentPathFollowerStandard;

void init_DEG_120_MovementAgentPathFollowerStandard()
{
	DEG_120_MovementAgentPathFollowerStandard = real_42f00000 * DEG_1_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_DEG_120_MovementAgentPathFollowerStandard

// @f4 0x142b3ad80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MovementAgentPathFollowerStandard {
extern float DEG_1_MovementAgentPathFollowerStandard;
extern float real_41700000;
extern float DEG_15_MovementAgentPathFollowerStandard;

void init_DEG_15_MovementAgentPathFollowerStandard()
{
	DEG_15_MovementAgentPathFollowerStandard = real_41700000 * DEG_1_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_DEG_15_MovementAgentPathFollowerStandard

// @f4 0x142b3ada0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MovementAgentPathFollowerStandard {
extern float DEG_TO_RAD_MovementAgentPathFollowerStandard;
extern float DEG_1_MovementAgentPathFollowerStandard;

void init_DEG_1_MovementAgentPathFollowerStandard()
{
    DEG_1_MovementAgentPathFollowerStandard = DEG_TO_RAD_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_DEG_1_MovementAgentPathFollowerStandard

// @f4 0x142b3adc0  bscore/bscoremath.h:48
namespace ns_init_DEG_30_MovementAgentPathFollowerStandard {
extern float DEG_1_MovementAgentPathFollowerStandard;
extern float real_41f00000;
extern float DEG_30_MovementAgentPathFollowerStandard;

void init_DEG_30_MovementAgentPathFollowerStandard()
{
	DEG_30_MovementAgentPathFollowerStandard = real_41f00000 * DEG_1_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_DEG_30_MovementAgentPathFollowerStandard

// @f4 0x142b3ade0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_MovementAgentPathFollowerStandard {
extern float DEG_1_MovementAgentPathFollowerStandard;
extern float real_43b40000;
extern float DEG_360_MovementAgentPathFollowerStandard;

void init_DEG_360_MovementAgentPathFollowerStandard()
{
	DEG_360_MovementAgentPathFollowerStandard = real_43b40000 * DEG_1_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_DEG_360_MovementAgentPathFollowerStandard

// @f4 0x142b3ae00  bspathfinding/MovementAgentPathFollowerStandard.cpp:77
namespace ns_init_MaxAllowableStrafingAngleErrorSC {
extern float DEG_30_MovementAgentPathFollowerStandard;
extern float MaxAllowableStrafingAngleErrorSC;

void init_MaxAllowableStrafingAngleErrorSC()
{
    MaxAllowableStrafingAngleErrorSC = DEG_30_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_MaxAllowableStrafingAngleErrorSC

// @f4 0x142b3ae20  bspathfinding/MovementAgentPathFollowerStandard.cpp:78
namespace ns_init_MaxAngleToConsiderFacingPathWhileMovingSC {
extern float DEG_120_MovementAgentPathFollowerStandard;
extern float MaxAngleToConsiderFacingPathWhileMovingSC;

void init_MaxAngleToConsiderFacingPathWhileMovingSC()
{
    MaxAngleToConsiderFacingPathWhileMovingSC = DEG_120_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_MaxAngleToConsiderFacingPathWhileMovingSC

// @f4 0x142b3af60  bspathfinding/MovementAgentPathFollowerStandard.cpp:75
namespace ns_init_bShouldTryPathEndIdlesS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bShouldTryPathEndIdlesS;   // INISetting "bShouldTryPathEndIdles:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bShouldTryPathEndIdlesS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShouldTryPathEndIdles:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bShouldTryPathEndIdles:Pathfinding" (the key of the setting at bShouldTryPathEndIdlesS)
void InitINISetting_bShouldTryPathEndIdles_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bShouldTryPathEndIdlesS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bShouldTryPathEndIdlesS);
}
}   // namespace ns_init_bShouldTryPathEndIdlesS

// @f4 0x142b3afc0  bspathfinding/MovementAgentPathFollowerStandard.cpp:74
namespace ns_init_bShouldTurnBackToPathDuringFollowS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bShouldTurnBackToPathDuringFollowS;   // INISetting "bShouldTurnBackToPathDuringFollow:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bShouldTurnBackToPathDuringFollowS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bShouldTurnBackToPathDuringFollow:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bShouldTurnBackToPathDuringFollow:Pathfinding" (the key of the setting at bShouldTurnBackToPathDuringFollowS)
void InitINISetting_bShouldTurnBackToPathDuringFollow_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bShouldTurnBackToPathDuringFollowS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bShouldTurnBackToPathDuringFollowS);
}
}   // namespace ns_init_bShouldTurnBackToPathDuringFollowS

// @f4 0x142b3b090  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard {
extern float DEG_15_MovementAgentPathFollowerStandard;
extern float fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard()
{
    fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard = DEG_15_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentPathFollowerStandard

// @f4 0x142b3b270  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentPathFollowerStandard {
extern float DEG_1_MovementAgentPathFollowerStandard;
extern float fSmallAngleS_MovementAgentPathFollowerStandard;

void init_Movement_Constants_fSmallAngleS_MovementAgentPathFollowerStandard()
{
    fSmallAngleS_MovementAgentPathFollowerStandard = DEG_1_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentPathFollowerStandard

// @f4 0x142b3b290  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAgentPathFollowerStandard {
extern float DEG_1_MovementAgentPathFollowerStandard;
extern float fSmallAngleSpeedS_MovementAgentPathFollowerStandard;

void init_Movement_Constants_fSmallAngleSpeedS_MovementAgentPathFollowerStandard()
{
    fSmallAngleSpeedS_MovementAgentPathFollowerStandard = DEG_1_MovementAgentPathFollowerStandard;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAgentPathFollowerStandard

// @f4 0x142c02820
namespace ns_atexit_IMovementQueryPathFollowing_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryPathFollowing_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryPathFollowing_TypeString() { BSFixedString_dtor(&IMovementQueryPathFollowing_TypeString); }
}   // namespace ns_atexit_IMovementQueryPathFollowing_TypeString

// @f4 0x142c02830
namespace ns_atexit_IMovementSetPathFollowing_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetPathFollowing_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementSetPathFollowing_TypeString() { BSFixedString_dtor(&IMovementSetPathFollowing_TypeString); }
}   // namespace ns_atexit_IMovementSetPathFollowing_TypeString

// @f4 0x142c02840
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementAgentPathFollowerStandard;

void atexit_autoRegisterMovementAgentPathFollowerStandard()
{
    autoRegisterMovementAgentPathFollowerStandard = &IBSTCreator_MovementAgent_vftable;
}

// @f4 0x142c02850


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bShouldTryPathEndIdlesS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bShouldTryPathEndIdles:Pathfinding" (the key of the setting at bShouldTryPathEndIdlesS)
void DestroyINISetting_bShouldTryPathEndIdles_Pathfinding()
{
	bShouldTryPathEndIdlesS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bShouldTryPathEndIdlesS));
	Setting_dtor(&bShouldTryPathEndIdlesS);
}

// @f4 0x142c02890
namespace ns_atexit_bShouldTurnBackToPathDuringFollowS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bShouldTurnBackToPathDuringFollowS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bShouldTurnBackToPathDuringFollow:Pathfinding" (the key of the setting at bShouldTurnBackToPathDuringFollowS)
void DestroyINISetting_bShouldTurnBackToPathDuringFollow_Pathfinding()
{
	bShouldTurnBackToPathDuringFollowS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bShouldTurnBackToPathDuringFollowS));
	Setting_dtor(&bShouldTurnBackToPathDuringFollowS);
}
}   // namespace ns_atexit_bShouldTurnBackToPathDuringFollowS

// @f4 0x142c028d0
namespace ns_atexit_fAvoidanceDistanceRadiusMultS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAvoidanceDistanceRadiusMultS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAvoidanceDistanceRadiusMult:Pathfinding" (the key of the setting at fAvoidanceDistanceRadiusMultS)
void DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding()
{
	fAvoidanceDistanceRadiusMultS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAvoidanceDistanceRadiusMultS));
	Setting_dtor(&fAvoidanceDistanceRadiusMultS);
}
}   // namespace ns_atexit_fAvoidanceDistanceRadiusMultS

// @f4 0x142c02950
namespace ns_atexit_fPathEndIdlePickLocationDistanceMultS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPathEndIdlePickLocationDistanceMultS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPathEndIdlePickLocationDistanceMult:Pathfinding" (the key of the setting at fPathEndIdlePickLocationDistanceMultS)
void DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding()
{
	fPathEndIdlePickLocationDistanceMultS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPathEndIdlePickLocationDistanceMultS));
	Setting_dtor(&fPathEndIdlePickLocationDistanceMultS);
}
}   // namespace ns_atexit_fPathEndIdlePickLocationDistanceMultS

// @f4 0x142c02a50
namespace ns_atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementAgentPathFollowerStandard;
void BSFixedString_dtor(void *object);

void atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementAgentPathFollowerStandard); }
}   // namespace ns_atexit_MovementAgentPathFollowerStandard_QClassAgentType_typeString
