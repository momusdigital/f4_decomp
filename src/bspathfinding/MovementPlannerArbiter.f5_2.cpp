// Functions of bspathfinding/MovementPlannerArbiter in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPoint3A.h"
#include "BSIntrusiveRefCounted.h"
#include "IMovementState.h"
#include <math.h>
#include <new>
#include "types/IMovementParameters.h"
#include "types/ScrapHeap.h"
#include "types/MovementArbiter.h"
#include "types/IMovementPlannerSetArbitration.h"

// @f4 0x14253b9f0  bspathfinding/MovementPlannerArbiter.cpp:433
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

extern NiPoint3 NiPoint3_INFINITY_POINT3;

class MovementVector {
public:
  __declspec(align(16)) NiPoint3A Angle;
  float fSpeed;
  MovementVector() : Angle(NiPoint3::ZERO), fSpeed(0.0f) {}
  MovementVector(const NiPoint3 &arAngle, float afSpeed) : Angle(arAngle), fSpeed(afSpeed) {}
  MovementVector(const MovementVector &arRhs) { Angle = arRhs.Angle; fSpeed = arRhs.fSpeed; }
  void Set(const NiPoint3 &arAngle, float afSpeed) {
    Angle = arAngle;
    fSpeed = afSpeed;
  }
};

template <class T> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !old->DecRef())
      delete old;
  }
  void Reset() {
    T *old = ptr;
    if (old) {
      ptr = 0;
      if (!old->DecRef())
        delete old;
    }
  }
};

template <class T> struct WeightedModifier {
  float fWeight;
  T Value;
  WeightedModifier() : fWeight(0.0f) {}
};

struct MovementHandlerUpdateDataSmallDelta {
  char updateData[0x40];
  char updateDataTail[0x40];
  MovementVector Translation;
  NiPoint3 Angle;
  bool bHasPosition;
  float fPositionX, fPositionY;
  bool bPositionFlag;
  bool bHasHeading;
  float fHeadingA, fHeadingB;
  unsigned uiTime;
  float fAcceleration;
  float fDeceleration;
  NiPoint3 MaxRotationSpeed;
  float fAngleAcceleration;
};
struct MovementPlannerUpdateDataSmallDelta {
  unsigned uiTime;
};

struct __declspec(align(16)) MovementPlannerAgentReturnDataSmallDelta {
  WeightedModifier<MovementVector> Translation;
  WeightedModifier<NiPoint3> Angle;
  WeightedModifier<BSTSmartPointer<IMovementParameters> > Parameters;
  MovementHandlerUpdateDataSmallDelta *pUpdateData;
  void *pUpdateDataTail;
  float fPositionX, fPositionY;
  float fHeadingA, fHeadingB;
  bool bHasPosition;
  bool bPositionFlag;
  bool bHasHeading;
  MovementPlannerAgentReturnDataSmallDelta(MovementHandlerUpdateDataSmallDelta &arData) {
    pUpdateData = &arData;
    pUpdateDataTail = arData.updateDataTail;
    fPositionX = 0;
    fPositionY = 0;
    fHeadingA = 0;
    fHeadingB = 0;
    bHasPosition = false;
    bPositionFlag = false;
    bHasHeading = false;
  }
};

namespace MovementUtils {
void ComputeDirectionFromEulerAngles(const NiPoint3 &aAngles, NiPoint3 &arOutDirection);
}
static inline void GetVector(const MovementVector &v, NiPoint3 &direction) {
  if (v.fSpeed > 0.0f) {
    MovementUtils::ComputeDirectionFromEulerAngles(v.Angle, direction);
    direction.x *= v.fSpeed;
    direction.y *= v.fSpeed;
    direction.z *= v.fSpeed;
  } else {
    direction = NiPoint3::ZERO;
  }
}

extern const void *BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern const void *VisitReturnData_vftable_BSTSmartPointer[];
extern const void *VisitReturnData_vftable_MovementVector[];
extern const void *VisitReturnData_vftable_NiPoint3[];
extern const void *WeightedModifierVisitor_NiPoint3_vftable[];
extern const void *WeightedModifierVisitor_MovementVector_vftable[];
extern const void *WeightedModifierVisitor_vftable[];

class BSTAlignedScrapArrayAllocatorBase {
public:
  ScrapHeap* allocator;
  void *data;
  uint32_t capacity;
  void Deallocate();
};
extern void BSTAlignedScrapArrayAllocatorBase_ctor(BSTAlignedScrapArrayAllocatorBase *self);
extern void BSTAlignedScrapArrayAllocatorBase_dtor(BSTAlignedScrapArrayAllocatorBase *self);
extern void BSTArrayBase_ctor(BSTArrayBase *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
struct AlignedScrapFunctor {
  const void *const *vtable;
  BSTAlignedScrapArrayAllocatorBase *allocator;
};

template <class T>
class BSTAlignedScrapArray : public BSTAlignedScrapArrayAllocatorBase, public BSTArrayBase {
public:
  __forceinline explicit BSTAlignedScrapArray(unsigned count) {
    BSTAlignedScrapArrayAllocatorBase_ctor(this);
    BSTArrayBase_ctor(this);
    AlignedScrapFunctor functor;
    functor.vtable = BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable;
    functor.allocator = this;
    InitialReserve(reinterpret_cast<IAllocatorFunctor &>(functor), count, sizeof(T));
  }
  __forceinline ~BSTAlignedScrapArray() {
    if (data) {
      T *element = static_cast<T *>(data);
      const unsigned total = size;
      for (unsigned i = 0; i < total; ++i)
        element[i].~T();
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTAlignedScrapArrayAllocatorBase_dtor(this);
  }
  template <class A> __forceinline void Add(A &arg) {
    AlignedScrapFunctor functor;
    functor.vtable = BSTAlignedScrapArrayAllocator_AllocatorFunctor_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff)
      new (&static_cast<T *>(data)[index]) T(arg);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
typedef BSTAlignedScrapArray<MovementPlannerAgentReturnDataSmallDelta> ReturnDataArray;

template <class T> struct VisitReturnData {
  const void *const *vtable;
  ReturnDataArray *pArray;
  int iCurrent;
  unsigned uiOffset;
  VisitReturnData(const void *const *apVtable, ReturnDataArray &arArray, unsigned auiOffset)
      : vtable(apVtable), pArray(&arArray), iCurrent(-1), uiOffset(auiOffset) {}
};

template <class T> class MovementArbitrationScheme {
public:
  virtual ~MovementArbitrationScheme();
  virtual bool Arbitrate(VisitReturnData<T> &arVisitor, T &arResult);
};

class IMovementPlannerAgent {
public:
  virtual ~IMovementPlannerAgent();
  virtual void GetPlannerAgentType();
  virtual void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arUpdateData,
                                MovementPlannerAgentReturnDataSmallDelta &arReturnData);
};
class IMovementAgentDataTracker {
public:
  virtual void vf0();
  virtual void Track(IMovementPlannerAgent *apAgent,
                     MovementPlannerAgentReturnDataSmallDelta &arReturnData);
};
class IMovementQueryPathFollowing {
public:
  virtual void vf0(); virtual void QLastGoalReached(); virtual void QLastPathInterrupted(); virtual void QCurrentPathParameter();
  virtual void IsPathing(); virtual void IsMoving(); virtual void GetCurrentRequest(); virtual void GetCurrentPath();
  virtual void GetCurrentGoalAndRadius(); virtual void GetDistanceToCurrentGoal(); virtual void HasCurrentGoalAngle(); virtual void CalculateAnticipatedLocation();
  virtual void CalculateAnticipatedLocationAndDirection(); virtual void CalculateMaximumSpeedToFollowPath(); virtual void vf14(); virtual void vf15();
  virtual void FindClosestPointOnPath(); virtual void GetDistanceToParameter(); virtual void GetDistanceToStoppingPoint(); virtual void GetStoppingPoint();
  virtual void GetNextAction(); virtual void GetNumNodesRemaining(); virtual void GetNextNode(); virtual void GetLastNode();
  virtual void GetLastNodeIndex(); virtual void IterateOverNextNodes();
  virtual bool GetPathTangent(NiPoint3 &arTangent);
};
struct InterfaceID { char id; };
extern InterfaceID IMovementQueryPathFollowing_TypeString;
class IMovementControllerRegisterInterface {
public:
  virtual void vf0(); virtual void RegisterInterface(); virtual void vf2();
  virtual IMovementQueryPathFollowing *QueryInterface(const InterfaceID &arID);
};

// The three calls use slots 4, 19 and 22, whose argument types are absent from the interface.
struct MovementStateQueries {
  void (*beforeAngles[4])();
  void (*GetEulerAngles)(const IMovementState *, NiPoint3 &);
  void (*beforeParameters[14])();
  const IMovementParameters *(*GetDefaultParameters)(const IMovementState *);
  void (*beforePath[2])();
  bool (*IsPathFollowing)(const IMovementState *);
};
static inline const MovementStateQueries &Queries(const IMovementState *state) {
  return **reinterpret_cast<const MovementStateQueries *const *>(state);
}
// Slot-independent state operations take the receiver as their first argument.
extern float IMovementState_DenormalizeSpeed(const IMovementState *state, float afSpeed);
extern void IMovementState_GetDirectionVector(const IMovementState *state, NiPoint3 &arRetVector, bool abHeadingOnly);
extern void ComputeAccelerationDeceleration(const IMovementState &arState, const IMovementParameters &arParameters,
                          const MovementVector &arDesiredMovementVector, float &arfOutAcceleration,
                          float &arfOutDeceleration, float &arfOutAngleAcceleration);
extern void ComputeRotationSpeed(const IMovementState &arState, const IMovementParameters &arParameters,
                          const MovementVector &arDesiredMovementVector, NiPoint3 &arOutMaxRotationSpeed);

// The heading call receives X before Y and completes before the speed is cleared.
extern "C" float atan2f_2(float y, float x);
static inline void ComputeEulerAngles(const NiPoint3 &arDirection, NiPoint3 &arAngles) {
  arAngles.x = -atan2f(arDirection.z, sqrtf(arDirection.y * arDirection.y + arDirection.x * arDirection.x));
  arAngles.y = 0.0f;
  arAngles.z = atan2f_2(arDirection.x, arDirection.y);
}

class MovementPlannerArbiter : public MovementArbiter, public IMovementPlannerSetArbitration {
  struct StateData {
    unsigned uiFlags;
    bool bInitialized;
  } State;
  unsigned MyID;
  BSTArray<IMovementPlannerAgent *, BSTArrayHeapAllocator> pAgentsA;
  MovementArbitrationScheme<MovementVector> *spTranslationArbitrationScheme;
  MovementArbitrationScheme<NiPoint3> *spAngleArbitrationScheme;
  MovementArbitrationScheme<BSTSmartPointer<IMovementParameters> > *spParametersArbitrationScheme;
  IMovementControllerRegisterInterface *pRegisterInterface;
  IMovementAgentDataTracker *pDataTracker;

  void ModifyTranslationForObstacles(MovementHandlerUpdateDataSmallDelta &arRetUpdateData,
                                     const MovementVector &arPathVector);
  void UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arUpdateData,
                        MovementHandlerUpdateDataSmallDelta &arRetUpdateData);
};

// src: PC_PDB_2019 0x14253b9f0
void MovementPlannerArbiter::UpdateSmallDelta(const MovementPlannerUpdateDataSmallDelta &arUpdateData,
                                              MovementHandlerUpdateDataSmallDelta &arRetUpdateData) {
  const unsigned count = pAgentsA.size;
  if (count) {
    ReturnDataArray returnData(count);
    for (unsigned i = 0; i < count; ++i) {
      returnData.Add(arRetUpdateData);
      IMovementPlannerAgent *agent = static_cast<IMovementPlannerAgent **>(pAgentsA.data)[i];
      agent->UpdateSmallDelta(arUpdateData, returnData[i]);
      pDataTracker->Track(agent, returnData[i]);
      const WeightedModifier<MovementVector> &translation = returnData[i].Translation;
      if (translation.fWeight != 0.0f) {
        NiPoint3 vec;
        GetVector(translation.Value, vec);
        vec *= returnData[i].Translation.fWeight;
      }
    }
    arRetUpdateData.uiTime = arUpdateData.uiTime;
    if (State.bInitialized) {
      BSTSmartPointer<IMovementParameters> spparameters;
      VisitReturnData<BSTSmartPointer<IMovementParameters> > parametersVisitor(VisitReturnData_vftable_BSTSmartPointer, returnData, 0x40);
      if (spParametersArbitrationScheme &&
          !spParametersArbitrationScheme->Arbitrate(parametersVisitor, spparameters))
        spparameters.Reset();
      MovementVector normalizedTranslation(NiPoint3::ZERO, 0.0f);
      VisitReturnData<MovementVector> translationVisitor(VisitReturnData_vftable_MovementVector, returnData, 0);
      bool noTranslation = !spTranslationArbitrationScheme ||
                            !spTranslationArbitrationScheme->Arbitrate(translationVisitor, normalizedTranslation);
      VisitReturnData<NiPoint3> angleVisitor(VisitReturnData_vftable_NiPoint3, returnData, 0x30);
      if (!spAngleArbitrationScheme ||
          !spAngleArbitrationScheme->Arbitrate(angleVisitor, arRetUpdateData.Angle))
        Queries(pMovementState).GetEulerAngles(pMovementState, arRetUpdateData.Angle);
      if (noTranslation)
        normalizedTranslation.Set(arRetUpdateData.Angle, 0.0f);
      arRetUpdateData.Translation.Set(normalizedTranslation.Angle, IMovementState_DenormalizeSpeed(pMovementState, normalizedTranslation.fSpeed));
      ComputeAccelerationDeceleration(*pMovementState,
                    spparameters.ptr ? *spparameters.ptr : *Queries(pMovementState).GetDefaultParameters(pMovementState),
                    arRetUpdateData.Translation, arRetUpdateData.fAcceleration,
                    arRetUpdateData.fDeceleration, arRetUpdateData.fAngleAcceleration);
      ComputeRotationSpeed(*pMovementState,
                    spparameters.ptr ? *spparameters.ptr : *Queries(pMovementState).GetDefaultParameters(pMovementState),
                    arRetUpdateData.Translation, arRetUpdateData.MaxRotationSpeed);
      if (Queries(pMovementState).IsPathFollowing(pMovementState)) {
        MovementVector pathVector = arRetUpdateData.Translation;
        if (pRegisterInterface) {
          IMovementQueryPathFollowing *path = pRegisterInterface->QueryInterface(IMovementQueryPathFollowing_TypeString);
          NiPoint3A pathTangent;
          if (path && path->GetPathTangent(pathTangent))
            ComputeEulerAngles(pathTangent, pathVector.Angle);
        }
        ModifyTranslationForObstacles(arRetUpdateData, pathVector);
      }
      if (arRetUpdateData.Angle == NiPoint3_INFINITY_POINT3)
        arRetUpdateData.Angle = arRetUpdateData.Translation.Angle;
      for (unsigned i = 0; i < count; ++i) {
        if (returnData[i].bHasPosition) {
          arRetUpdateData.bHasPosition = returnData[i].bHasPosition;
          arRetUpdateData.fPositionX = returnData[i].fPositionX;
          arRetUpdateData.fPositionY = returnData[i].fPositionY;
          arRetUpdateData.bPositionFlag = returnData[i].bPositionFlag;
        }
        if (returnData[i].bHasHeading) {
          arRetUpdateData.bHasHeading = returnData[i].bHasHeading;
          arRetUpdateData.fHeadingA = returnData[i].fHeadingA;
          arRetUpdateData.fHeadingB = returnData[i].fHeadingB;
        }
      }
      angleVisitor.vtable = WeightedModifierVisitor_NiPoint3_vftable;
      translationVisitor.vtable = WeightedModifierVisitor_MovementVector_vftable;
      parametersVisitor.vtable = WeightedModifierVisitor_vftable;
    } else {
      NiPoint3 vec;
      Queries(pMovementState).GetEulerAngles(pMovementState, vec);
      arRetUpdateData.Translation.Set(vec, 0.0f);
      arRetUpdateData.Angle.x = vec.x;
      arRetUpdateData.Angle.y = vec.y;
      arRetUpdateData.Angle.z = vec.z;
      const auto *accelerationParams = Queries(pMovementState).GetDefaultParameters(pMovementState);
      ComputeAccelerationDeceleration(*pMovementState, *accelerationParams,
                    arRetUpdateData.Translation, arRetUpdateData.fAcceleration,
                    arRetUpdateData.fDeceleration, arRetUpdateData.fAngleAcceleration);
      const auto *rotationParams = Queries(pMovementState).GetDefaultParameters(pMovementState);
      ComputeRotationSpeed(*pMovementState, *rotationParams,
                    arRetUpdateData.Translation, arRetUpdateData.MaxRotationSpeed);
      State.bInitialized = true;
    }
  } else {
    arRetUpdateData.uiTime = arUpdateData.uiTime;
    NiPoint3 direction;
    IMovementState_GetDirectionVector(pMovementState, direction, true);
    NiPoint3 &eulerAngles = arRetUpdateData.Translation.Angle;
    eulerAngles.x = -atan2f(direction.z, sqrtf(direction.y * direction.y + direction.x * direction.x));
    eulerAngles.y = 0.0f;
    const float heading = atan2f_2(direction.x, direction.y);
    arRetUpdateData.Translation.fSpeed = 0.0f;
    eulerAngles.z = heading;
    NiPoint3 vec;
    Queries(pMovementState).GetEulerAngles(pMovementState, vec);
    arRetUpdateData.Angle.x = vec.x;
    arRetUpdateData.Angle.y = vec.y;
    arRetUpdateData.Angle.z = vec.z;
  }
}
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
