// Functions of bspathfinding/PathFollowerStateTurnToAngle in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <atomic>
#include <float.h>
#include <intrin.h>
#include "NiPoint3A.h"
#include "IMovementState.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "shared/DispatchObject.h"
#include "shared/BSPathingSolution.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingFaceTarget.h"
#include "types/MovementTweenerAgentOutputData.h"

// @f4 0x142569f40  bspathfinding/PathFollowerStateTurnToAngle.cpp:32
namespace ns_PathFollowerStateTurnToAngle_ctor {
extern const NiPoint3 NiPoint3_INFINITY_POINT3;


class IPathFollowerState
{
public:
    IPathFollowerState() throw();
    virtual ~IPathFollowerState();
};

struct BSPathingFaceTarget
{
    BSPathingFaceTarget() throw()
        : eType(0)
        , Direction(NiPoint3_INFINITY_POINT3)
    {
        fAngle = 0.0f;
        fMin = FLT_MAX;
        fMax = FLT_MAX;
    }

    uint32_t eType;     // 0x00
    NiPoint3 Direction; // 0x04
    float fAngle;       // 0x10
    float fMin;         // 0x14
    float fMax;         // 0x18
};

// src: RTTI
class PathFollowerStateTurnToAngle : public IPathFollowerState
{
public:
    PathFollowerStateTurnToAngle() throw();
    virtual ~PathFollowerStateTurnToAngle();

    BSPathingFaceTarget FaceTarget;     // 0x08
};

// src: PC_PDB_2019 0x142569f40
PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle() throw()
{
}
}   // namespace ns_PathFollowerStateTurnToAngle_ctor

// @f4 0x142569fb0  bspathfinding/PathFollowerStateTurnToAngle.cpp:38
extern const char PathFollowerStateTurnToAngle_vftable[];
void IPathFollowerState_dtor(DispatchObject* self);

void PathFollowerStateTurnToAngle_dtor(DispatchObject* self)
{
    self->dispatch = PathFollowerStateTurnToAngle_vftable;
    IPathFollowerState_dtor(self);
}

// @f4 0x142569fd0  bspathfinding/PathFollowerStateTurnToAngle.cpp:45
// Copies the seven 32-bit values of the source record into the target from offset 0x8 on.
void PathFollowerStateTurnToAngle_Init(char* target, const uint32_t* source)
{
    uint32_t* fields = reinterpret_cast<uint32_t*>(target + 8);
    fields[0] = source[0];
    fields[4] = source[4];
    fields[1] = source[1];
    fields[2] = source[2];
    fields[3] = source[3];
    fields[5] = source[5];
    fields[6] = source[6];
}

// @f4 0x14256a000  bspathfinding/PathFollowerStateTurnToAngle.cpp:57
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PathFollowerStateTurnToAngle_Update {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

template <> class BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> {
public:
  IMovementParameters *value;
  BSTSmartPointer(const BSTSmartPointer &rhs) : value(rhs.value) {
    if (value)
      _InterlockedIncrement(reinterpret_cast<long *>(&value->uiRefCount));
  }
  void reset() {
    if (value) {
      IMovementParameters *old = value;
      value = 0;
      if (!_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
        delete old;
    }
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &p) {
    IMovementParameters *old = value;
    if (p.value != old) {
      if (p.value)
        _InterlockedIncrement(reinterpret_cast<long *>(&p.value->uiRefCount));
      value = p.value;
      if (old && !_InterlockedDecrement(reinterpret_cast<long *>(&old->uiRefCount)))
        delete old;
    }
    return *this;
  }
};
typedef BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> ParameterRef;

class BSPathingRequest {
public:
  unsigned char requestBase[16];
  unsigned char Start[56];
  BSPathingGoal Goal;
  unsigned char Restrictions[24], SearchParameters[16];
  unsigned char ActorAttributes[32], ActorAvoidanceParameters[32];
  ParameterRef spDefaultParameters;
};
// The state interface omits these two nonvirtual methods from its declaration.
extern bool IMovementState_RequestedMoving(const IMovementState *self);
extern float IMovementState_DenormalizeSpeed(const IMovementState *self, float fSpeed);
class IMovementQueryState : public IMovementInterface {
public:
  virtual const BSPathingFaceTarget *GetFaceTarget() const;
  virtual bool IsFaceTargetDone() const;
};
class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void RegisterInterface();
  virtual void UnregisterInterface();
  virtual IMovementQueryState *GetInterfaceByName(const BSFixedString &name);
};
extern const BSFixedString IMovementQueryState_TypeString;

struct __declspec(align(16)) PathFollowerStateUpdateData {
  NiPoint3A CurrentLocation, CurrentEuler;
  const BSPathingRequest *spRequest;
  const BSPathingSolution *spPath;
  const IMovementState &rMovementState;
  IMovementControllerRegisterInterface *pRegisterInterface;
  const NiPoint3A &rCurrentPointOnPath;
  float fCurrentParameter, fDistanceToGoal, fTimeDelta;
};
struct __declspec(align(16)) MovementVector {
  MovementVector() {}
  MovementVector(const NiPoint3 &e, float s) : EulerAngles(e), fSpeed(s) {}
  const MovementVector &operator=(const MovementVector &source) {
    _mm_store_ps(&EulerAngles.x, _mm_load_ps(&source.EulerAngles.x));
    fSpeed = source.fSpeed;
    return *this;
  }
  NiPoint3A EulerAngles;
  float fSpeed;
};
template <class T> struct WeightedModifier {
  WeightedModifier() {}
  WeightedModifier(const T &v, float w) : fWeight(w), Value(v) {}
  float fWeight;
  T Value;
};
template <> struct WeightedModifier<ParameterRef> {
  float fWeight;
  ParameterRef Value;
  WeightedModifier(const ParameterRef &p, float weight) : fWeight(weight), Value(p) {}
};
class MovementPlannerAgentReturnDataSmallDelta {
public:
  WeightedModifier<MovementVector> Translation;
  WeightedModifier<NiPoint3> Angle;
  WeightedModifier<ParameterRef> spParameters;
  void *rMovingSphereObstacles, *rPolygonObstacles;
  float fPredictedGoalPathingDistance, fPredictedGoalSpeedAtGoal, fDistanceUntilAction, fRequestedSpeedAtAction;
  bool bValidGoalData, bPredictedGoalSoftGoalRadius, bValidActionData;
};

class IPathFollowerState {
public:
  enum PATH_FOLLOWER_STATE_RESULT { PFSR_CONTINUE = 0, PFSR_FINISHED = 1 };
  virtual ~IPathFollowerState();
};
class PathFollowerStateTurnToAngle : public IPathFollowerState {
public:
  virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &arData,
                                            MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                            MovementTweenerAgentOutputData &);
  BSPathingFaceTarget FaceTarget;
};

// src: PC_PDB_2019 0x14256a000
IPathFollowerState::PATH_FOLLOWER_STATE_RESULT
PathFollowerStateTurnToAngle::Update(const PathFollowerStateUpdateData &arData,
                                     MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                     MovementTweenerAgentOutputData &) {
  PATH_FOLLOWER_STATE_RESULT result = PFSR_CONTINUE;
  IMovementQueryState *pInterface = arData.pRegisterInterface
      ? arData.pRegisterInterface->GetInterfaceByName(IMovementQueryState_TypeString) : 0;
  if ((pInterface && !pInterface->IsFaceTargetDone()) || FaceTarget.IsWithinTolerance(arData.rMovementState))
    result = PFSR_FINISHED;
  else {
    NiPoint3 targetAngle = arData.CurrentEuler;
    if (!IMovementState_RequestedMoving(&arData.rMovementState))
      FaceTarget.ComputeTargetAngle(arData.rMovementState, targetAngle);
    MovementVector desired(targetAngle, 0);
    WeightedModifier<MovementVector> command;
    arReturnPlannerData.Angle.fWeight = .5f;
    arReturnPlannerData.Angle.Value.z = targetAngle.z;
    command.fWeight = 1.0f;
    arReturnPlannerData.Angle.Value.x = targetAngle.x;
    arReturnPlannerData.Angle.Value.y = targetAngle.y;
    command.Value = desired;
    arReturnPlannerData.Translation = command;
    arReturnPlannerData.bValidGoalData = true;
    arReturnPlannerData.fPredictedGoalPathingDistance = arData.fDistanceToGoal;
    arReturnPlannerData.fPredictedGoalSpeedAtGoal =
        IMovementState_DenormalizeSpeed(&arData.rMovementState, arData.spRequest->Goal.fNormalizedSpeedAtGoal);
    arReturnPlannerData.bPredictedGoalSoftGoalRadius = (arData.spRequest->Goal.Location.uiClientData & 3) == 1;
    WeightedModifier<ParameterRef> weighted(arData.spRequest->spDefaultParameters, 1.f);
    arReturnPlannerData.spParameters.fWeight = weighted.fWeight;
    arReturnPlannerData.spParameters.Value = weighted.Value;
    weighted.Value.reset();
  }
  return result;
}
}   // namespace ns_PathFollowerStateTurnToAngle_Update
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14256a1e0  bspathfinding/PathFollowerStateTurnToAngle.cpp:105
namespace ns_PathFollowerStateTurnToAngle_SaveGame {
struct PathFollowerStateTurnToAngle;

struct PathFollowerStateTurnToAngle
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSPathingFaceTarget_Write(void*);

void PathFollowerStateTurnToAngle_SaveGame(PathFollowerStateTurnToAngle* apArg1)
{
    BSPathingFaceTarget_Write(&apArg1->m8);
}
}   // namespace ns_PathFollowerStateTurnToAngle_SaveGame

// @f4 0x14256a1f0  bspathfinding/PathFollowerStateTurnToAngle.cpp:115
namespace ns_PathFollowerStateTurnToAngle_LoadGame {
struct PathFollowerStateTurnToAngle;

struct PathFollowerStateTurnToAngle
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSPathingFaceTarget_Read(void*);

void PathFollowerStateTurnToAngle_LoadGame(PathFollowerStateTurnToAngle* apArg1)
{
    BSPathingFaceTarget_Read(&apArg1->m8);
}
}   // namespace ns_PathFollowerStateTurnToAngle_LoadGame

// @f4 0x14256a200  bspathfinding/bspathingstream.h:122
// src: reasoned name

void BSPathingFaceTarget_Read(void*, void*);

bool BSPathingStreamRead_Read_BSPathingFaceTarget(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Read(rdx, rcx);
    return 1;
}

// @f4 0x14256a220  bspathfinding/bspathingstream.h:215
// src: reasoned name

void BSPathingFaceTarget_Write(void*, void*);

bool BSPathingStreamWrite_Write_BSPathingFaceTarget(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Write(rdx, rcx);
    return 1;
}

// @f4 0x14256a240
namespace ns_PathFollowerStateTurnToAngle_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IPathFollowerState_dtor(void* object);

// src: RTTI (PathFollowerStateTurnToAngle, vtable slot 0 is its scalar deleting destructor)
class PathFollowerStateTurnToAngle
{
public:
	virtual ~PathFollowerStateTurnToAngle() { IPathFollowerState_dtor(this); }

	void* PathFollowerStateTurnToAngle_scalar_deleting_dtor(unsigned int flags);
};

void* PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle_scalar_deleting_dtor(unsigned int flags)
{
	this->PathFollowerStateTurnToAngle::~PathFollowerStateTurnToAngle();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PathFollowerStateTurnToAngle_scalar_deleting_dtor

// @f4 0x14256a2a0  bspathfinding/bspathingstream.h:69
// src: reasoned name

void BSPathingFaceTarget_Read(void*, void*);

bool BSPathingStream_Trait_BSPathingFaceTarget_Read(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Read(rdx, rcx);
    return 1;
}

// @f4 0x14256a2c0  bspathfinding/bspathingstream.h:64
// src: reasoned name

void BSPathingFaceTarget_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingFaceTarget_Write(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Write(rdx, rcx);
    return 1;
}

// @f4 0x142b40aa0  bscore/bscoremath.h:47
extern float DEG_1_PathFollowerStateTurnToAngle;
extern float DEG_15_PathFollowerStateTurnToAngle;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateTurnToAngle()
{
    DEG_15_PathFollowerStateTurnToAngle = DEG_1_PathFollowerStateTurnToAngle * 15.0f;
}

// @f4 0x142b40ac0  bscore/bscoremath.h:44
extern "C" float DEG_TO_RAD_PathFollowerStateTurnToAngle;
extern "C" float DEG_1_PathFollowerStateTurnToAngle;

void init_DEG_1_PathFollowerStateTurnToAngle()
{
    float val = DEG_TO_RAD_PathFollowerStateTurnToAngle;
    DEG_1_PathFollowerStateTurnToAngle = val;
}

// @f4 0x142b40ae0  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathFollowerStateTurnToAngle;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateTurnToAngle = DEG_15_PathFollowerStateTurnToAngle;
}

// @f4 0x142b40b00  bspathfinding/MovementDefines.h:205
extern "C" float DEG_1_PathFollowerStateTurnToAngle;
extern "C" float fSmallAngleS_PathFollowerStateTurnToAngle;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateTurnToAngle()
{
    float val = DEG_1_PathFollowerStateTurnToAngle;
    fSmallAngleS_PathFollowerStateTurnToAngle = val;
}

// @f4 0x142b40b20  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathFollowerStateTurnToAngle;
extern float fSmallAngleSpeedS_PathFollowerStateTurnToAngle;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateTurnToAngle()
{
    fSmallAngleSpeedS_PathFollowerStateTurnToAngle = DEG_1_PathFollowerStateTurnToAngle;
}
