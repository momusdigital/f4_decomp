#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include <math.h>
#include "shared/CombatBehaviorStack.h"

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

class CombatAimController;
// The aim pointer assignment stays out of line and returns the destination.
extern void *NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement(void *self, CombatAimController *apObject);
extern bool Actor_IsPathing(Actor const *self);
// The actor fills the path pointer through the second argument.
extern bool Actor_GetCurrentPathingRequest(Actor const *self, void *aspRetPathingSolution);
extern const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> &Actor_QMovementControllerNPC(Actor const *self);
extern unsigned char Actor_GetMobilityCrippled(Actor const *self);
extern void *operator_new(unsigned __int64 aSize);

template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T f) : Flags(f) {}
};

class CombatThreat : public NiRefObject {
public:
  unsigned pad10;
  unsigned hRef;
  NiPoint3 location;
  char pad24[0x24];
  float fStartTime;
  float fEndTime;
  unsigned char flags;
  void GetThreatHeading(NiPoint3 &arThreatHeading) const;
  bool CheckCollision(Actor *apActor, const NiPoint3 &arLocation, float afStartTime, float afEndTime) const;
};

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  CombatFlagsT<char> Flags;
  explicit Shape(unsigned char type) : usID(0), ucType(type), Flags(0) {}
};
class Capsule : public Shape {
public:
  NiPoint3 p0, p1;
  float r0, r1;
  Capsule();
};
template <class T> class SweptShape : public Shape {
public:
  T shape;
  NiPoint3 sweep;
  SweptShape();
};
void CreateMovingCapsule(Actor *apActor, const NiPoint3 &arVector, SweptShape<Capsule> &arMovingCapsule);
}
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Capsule, CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern NiPoint3 NiPoint3_ZERO;
inline CombatMathUtilities::Capsule::Capsule() : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), p0(NiPoint3_ZERO), p1(NiPoint3_ZERO), r0(0), r1(0) {}
template <class T> inline CombatMathUtilities::SweptShape<T>::SweptShape() : Shape(CombatMathUtilities_ShapeT_uiShapeType_Capsule), sweep(NiPoint3_ZERO) {}

class CombatThreatMap {
public:
  float CalculateThreatScore(Actor *apActor, const CombatMathUtilities::Shape &arShape, float afStartTime,
                             float afEndTime, const CombatThreat *apIgnoreThreat) const;
};
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef, const NiPoint3 &arLocation);
};
class BSUtilities {
public:
  static void RotateVector(const NiPoint3 &arVector, float afAngle, NiPoint3 &arRotatedVector, unsigned int auiAxis);
};

class ActionInput {
public:
  struct Data {
    int i;
    Data(int v) : i(v) {}
  };
};
class CombatAnimation {
public:
  enum ANIM { ANIM_EVADE = 0x1e };
  CombatAnimation(Actor *apActor, ANIM aeAnim, ActionInput::Data aData);
  ~CombatAnimation();
  bool FindAnimation();
  bool Execute();
  bool GetLocationForDistance(float afDistance, float &arfTime, NiPoint3 &arLocation);
  char data[0x88];
};

struct CombatPathData {
  char pad[0x90];
  float fSpeed;
};
class CombatPath {
public:
  enum SPEED { SPEED_5 = 5 };
  enum DIRECTION { DIRECTION_2 = 2, DIRECTION_3 = 3 };
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void v8();
  virtual void v9();
  virtual void GetPathDistance();
  virtual void CheckFinalPathSegment();
  virtual void CalculatePathLocation();
  virtual void v13();
  virtual void v14();
  virtual void SetSpeeds(float, float);
  virtual void GetPathRequest();
  virtual CombatPathData *GetData();
  static float CalculateSpeed(Actor *apActor, SPEED aeSpeed, DIRECTION aeDirection);
  static float GetNormalizedSpeed(SPEED aeSpeed);
  void SetSpeed(float f) { GetData()->fSpeed = f; }
};
class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *apActor, const NiPoint3 &arDestination, float afRadius,
                                        CombatFlagsT<__int64> aParameters);
  static CombatPath *CreateAnimatedPath(Actor *apActor, const NiPoint3 &arDestination,
                                        CombatFlagsT<__int64> aParameters);
};
class CombatTargetLocation;
// NiPointer<CombatPath>::operator= is folded with the CombatTargetLocation instance at this address
extern void *NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(void *self, CombatTargetLocation *apObject);

struct CombatState {
  char targetInformation[0x7c];
  float fThreatValue;
};
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  NiPointer<Actor> spCachedAttacker, spCachedTarget;
  bool CheckStraightPath(NiPoint3 &arLocation, float afSpeed, float afMinDistance, CombatFlagsT<int> aFlags) const;
};
class CombatAimController {
public:
  enum PRIORITY { PRIORITY_1 = 1 };
  CombatAimController(CombatController *apController, PRIORITY aePriority);
  void SetAim(const NiPoint3 &arAimLocation);
  static void *operator new(size_t s) { return operator_new(s); }
  char data[0x40];
};

struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct ObjectPtr {
  BehaviorFrames *pThread;
  unsigned uiStackIndex;
  unsigned depth;
};
struct CombatBehaviorContextAvoidThreat {
  NiPointer<CombatThreat> spThreat;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x128];
  ObjectPtr current;
  char pad[0x158 - 0x128 - sizeof(ObjectPtr)];
  CombatBehaviorController *pController;
  ObjectPtr GetCurrent() const { return current; }
  CombatBehaviorContextAvoidThreat *GetContext() const {
    ObjectPtr cur = GetCurrent();
    BehaviorFrames *frames = cur.pThread;
    BehaviorFrame *entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<CombatBehaviorContextAvoidThreat *>(frames->stack.pBuffer +
                                                                entries[cur.uiStackIndex].stackOffset);
  }
  void SetFailed(bool abFailed);
  void Ascend();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

// the listing releases spcurrentPath through vtable slot 0 with edx = 1 (deleting destructor), count at +8
class BSPathingSolution {
public:
  virtual ~BSPathingSolution();
  volatile long refCount;
  char pad[0x4c];
  NiPoint3 destination;
};
template <class T> class SmartPtr {
public:
  T *pPtr;
  SmartPtr() : pPtr(0) {}
  ~SmartPtr() {
    T *p = pPtr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  SmartPtr &operator=(const SmartPtr &o) {
    T *old = pPtr;
    T *p = o.pPtr;
    if (p != old) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      pPtr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
};

class IMovementQueryPathFollowing {
public:
  virtual void v0();
  virtual void QLastGoalReached();
  virtual void QLastPathInterrupted();
  virtual void QCurrentPathParameter();
  virtual void IsPathing();
  virtual void IsMoving();
  virtual void GetCurrentRequest();
  virtual void GetCurrentPath();
  virtual void GetCurrentGoalAndRadius();
  virtual void GetDistanceToCurrentGoal();
  virtual void HasCurrentGoalAngle();
  virtual void CalculateAnticipatedLocation();
  virtual void CalculateAnticipatedLocationAndDirection();
  virtual void CalculateMaximumSpeedToFollowPath();
  virtual void v14();
  virtual void v15();
  virtual void FindClosestPointOnPath();
  virtual void GetDistanceToParameter();
  virtual void GetDistanceToStoppingPoint();
  virtual void GetStoppingPoint();
  virtual void GetNextAction();
  virtual void GetNumNodesRemaining();
  virtual const NiPoint3 *GetTarget();
};
class MovementControllerNPC {
public:
  virtual void v0();
  virtual void RegisterInterface();
  virtual void v2();
  virtual IMovementQueryPathFollowing *GetInterface(const BSFixedString &arName);
};
extern const BSFixedString IMovementQueryPathFollowing_TypeString;

extern Setting fCombatEvadeDistance;
extern Setting fCombatEvadeThreatAngle;
extern Setting fCombatEvadeMinDistanceMult;
extern float fCombatEvadeMinPathDistance_uValue_str;
extern float fCombatEvadeReactionTime_uValue_str;
extern float fCombatEvadeAnimationDistanceOffset_uValue_str;
extern float fCombatEvadeAnticipateThreatTime_uValue_str;
extern float fCombatEvadeAcceptableThreatScoreMult_uValue_str;
extern float fCombatEvadeAccelerationMult_uValue_str;
extern float fCombatEvadeDecelerationMult_uValue_str;
extern const float CombatPath_DEFAULT_RADIUS;
extern float DEG_1_CombatBehaviorAvoidThreat, AITimer_fTimer;
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const int eEvadeAlternateSideArray[2];

class CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatPath> spPath;
  SmartPtr<BSPathingSolution> spInterruptedPath;
};
class CombatBehaviorEvadeThreat : public CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatAimController> spAimController;
  void Enter();
};

static inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

static inline NiPoint3 MovementDelta(const NiPoint3 &goal, const NiPoint3 &start) {
  NiPoint3 delta;
  delta.y = goal.y - start.y;
  delta.x = goal.x - start.x;
  delta.z = goal.z - start.z;
  return delta;
}

// src: PC_PDB_2019 0x1410e0b20
void CombatBehaviorEvadeThreat::Enter() {
  CombatBehaviorContextAvoidThreat *context = CombatBehaviorController_pCurrentThread->GetContext();
  if (context->spThreat) {
    float fThreatScore = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->fThreatValue;
    CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, ActorHandleCopy(state->hAttacker)));
    Actor *attacker = spattacker.actor;
    if (Actor_IsPathing(attacker)) {
      SmartPtr<BSPathingSolution> spcurrentPath;
      Actor_GetCurrentPathingRequest(attacker, &spcurrentPath);
      IMovementQueryPathFollowing *query =
          Actor_QMovementControllerNPC(attacker).pPtr->GetInterface(IMovementQueryPathFollowing_TypeString);
      if (query) {
        const NiPoint3 *target = query->GetTarget();
        if (target) {
          float fDistance = fCombatEvadeMinPathDistance_uValue_str;
          if (CombatUtilities::CalculateDistanceSquared(attacker, spcurrentPath->destination) >
              fDistance * fDistance) {
            NiPoint3 threatHeading;
            context->spThreat->GetThreatHeading(threatHeading);
            NiPoint3 movementVector = MovementDelta(*target, attacker->data.Location);
            float fLength = movementVector.Length();
            if (fLength > 1e-06f) {
              float fRecip = 1.0f / fLength;
              movementVector = movementVector * fRecip;
            } else {
              movementVector.x = 0.0f;
              movementVector.y = 0.0f;
              movementVector.z = 0.0f;
            }
            float fDot = threatHeading.Dot(movementVector);
            if (fabsf(fDot) > cosf(fCombatEvadeThreatAngle.Float() * DEG_1_CombatBehaviorAvoidThreat)) {
              bool bTowards = fDot > 0.0f;
              CombatThreat *threat = context->spThreat;
              if ((threat->flags & 1) || threat->fStartTime - AITimer_fTimer > fCombatEvadeReactionTime_uValue_str ||
                  threat->fEndTime - AITimer_fTimer < 0.0f ||
                  !threat->CheckCollision(attacker, attacker->data.Location, 0.0f, fCombatEvadeReactionTime_uValue_str)) {
                int iSide = Cross(threatHeading, NiPoint3_UNIT_Z).Dot(attacker->data.Location - context->spThreat->location) > 0.0f;
                int iBest = 2;
                NiPoint3 leftMovementVector;
                BSUtilities::RotateVector(movementVector, -(fCombatEvadeThreatAngle.Float() * DEG_1_CombatBehaviorAvoidThreat), leftMovementVector, 2);
                NiPoint3 rightMovementVector;
                BSUtilities::RotateVector(movementVector, fCombatEvadeThreatAngle.Float() * DEG_1_CombatBehaviorAvoidThreat, rightMovementVector, 2);
                const NiPoint3 &location = attacker->data.Location;
                NiPoint3 evadeLocationArray[2] = {fCombatEvadeDistance.Float() * leftMovementVector + location,
                                                  fCombatEvadeDistance.Float() * rightMovementVector + location};
                float fminDistanceArray[2] = {fCombatEvadeMinDistanceMult.Float() * fCombatEvadeDistance.Float(),
                                              fCombatEvadeMinDistanceMult.Float() * fCombatEvadeDistance.Float()};
                CombatAnimation evadeAnimationArray[2] = {
                    CombatAnimation(attacker, CombatAnimation::ANIM_EVADE, 0),
                    CombatAnimation(attacker, CombatAnimation::ANIM_EVADE, 1)};
                bool bCrippled = Actor_GetMobilityCrippled(attacker) != 0;
                float fBestScore = 3.402823466e+38f;
                for (unsigned i = 0; i < 2; ++i) {
                  int iIndex = !i ? iSide : eEvadeAlternateSideArray[iSide];
                  float fevadeAnimationTime = 0.0f;
                  if (!bTowards && !bCrippled) {
                    CombatAnimation &anim = evadeAnimationArray[iIndex];
                    if (anim.FindAnimation() &&
                        anim.GetLocationForDistance(fCombatEvadeAnimationDistanceOffset_uValue_str, fevadeAnimationTime, evadeLocationArray[iIndex]))
                      fminDistanceArray[iIndex] = -1.0f;
                  }
                  CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
                  float fMinDistance = fminDistanceArray[iIndex];
                  if (controller->CheckStraightPath(
                          evadeLocationArray[iIndex], fMinDistance, -1.0f, 0) &&
                      !context->spThreat->CheckCollision(attacker, evadeLocationArray[iIndex], 0.0f, fCombatEvadeAnticipateThreatTime_uValue_str)) {
                    NiPoint3 vec = evadeLocationArray[iIndex] - attacker->data.Location;
                    float fTime;
                    if (fMinDistance < 0.0f)
                      fTime = fevadeAnimationTime;
                    else
                      fTime = vec.Length() /
                              CombatPath::CalculateSpeed(attacker, CombatPath::SPEED_5,
                                                         iIndex == 1 ? CombatPath::DIRECTION_2 : CombatPath::DIRECTION_3);
                    CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> movingActorCapsule;
                    CombatMathUtilities::CreateMovingCapsule(attacker, vec, movingActorCapsule);
                    float fScore = BSTSingletonSDMBase_pinstanceS_CombatThreatMap->CalculateThreatScore(
                        attacker, movingActorCapsule, 0.0f, fTime,
                        (context->spThreat->flags & 1) ? context->spThreat : NiPointer<CombatThreat>(0));
                    if (fScore < fBestScore && fScore <= fCombatEvadeAcceptableThreatScoreMult_uValue_str * fThreatScore) {
                      fBestScore = fScore;
                      iBest = iIndex;
                      if (fScore <= 0.0f)
                        break;
                    }
                  }
                }
                if (iBest < 2) {
                  if (fminDistanceArray[iBest] >= 0.0f) {
                    NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath,
                                  reinterpret_cast<CombatTargetLocation *>(CombatPathUtilities::CreateStraightPath(
                                      attacker, evadeLocationArray[iBest], CombatPath_DEFAULT_RADIUS, 5)));
                    spPath->SetSpeeds(fCombatEvadeAccelerationMult_uValue_str, fCombatEvadeDecelerationMult_uValue_str);
                    spPath->SetSpeed(CombatPath::GetNormalizedSpeed(CombatPath::SPEED_5));
                    spPath->Start();
                  } else if (evadeAnimationArray[iBest].Execute()) {
                    NiPointer_CombatPath_operator_assign_CombatBehaviorChargingMovement_2(&spPath,
                                  reinterpret_cast<CombatTargetLocation *>(CombatPathUtilities::CreateAnimatedPath(
                                      attacker, evadeLocationArray[iBest], 0)));
                  }
                  if (spPath) {
                    NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement(&spAimController, new CombatAimController(CombatBehaviorController_pCurrentThread->pController->pCombatController,
                                                              CombatAimController::PRIORITY_1));
                    spAimController->SetAim(context->spThreat->location);
                    spInterruptedPath = spcurrentPath;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  if (!spPath) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
