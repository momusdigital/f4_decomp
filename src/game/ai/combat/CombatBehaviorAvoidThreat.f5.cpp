// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "Setting.h"
#include <math.h>
#include "BSPathingLocation.h"
#include <float.h>
#include "shared/CombatBehaviorStack.h"

// @f4 0x1410e1810  game/ai/combat/CombatBehaviorAvoidThreat.cpp:494
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorDodgeThreat_Enter {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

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

extern bool Actor_IsPathing(Actor const *self);
extern bool Actor_GetCurrentPathingRequest(Actor const *self, void *aspRetPathingSolution);
extern void Actor_StopMoving(Actor *self, float afDeceleration);
extern float Actor_GetWidth(Actor const *self);
extern unsigned char Actor_GetMobilityCrippled(Actor const *self);

namespace BSRandom {
unsigned int UnsignedInt();
}

template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T f) : Flags(f) {}
};

class CombatObjectBase {
public:
  static unsigned int GenerateClassType(const char *apClassName);
};

class CombatObject : public NiRefObject {
public:
  virtual unsigned int GetClassType() const;
};

class CombatThreat : public CombatObject {
public:
  unsigned pad10;
  ObjectRefHandle hRef;
  NiPoint3 location;
  char pad24[0x0c];
  float fRadius;
  char pad34[0x14];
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
  float CalculateThreatScore(Actor *apActor, const NiPoint3 &arLocation, float afStartTime,
                             float afEndTime, const CombatThreat *apIgnoreThreat) const;
  float CalculateThreatScore(Actor *apActor, const CombatMathUtilities::Shape &arShape, float afStartTime,
                             float afEndTime, const CombatThreat *apIgnoreThreat) const;
};
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

class ActionInput {
public:
  struct Data {
    int i;
    Data(int v) : i(v) {}
  };
};

class CombatAnimation {
public:
  enum ANIM { ANIM_DODGE = 0x1f };
  CombatAnimation(Actor *apActor, ANIM aeAnim, ActionInput::Data aData);
  ~CombatAnimation();
  bool FindAnimation();
  bool Execute();
  bool GetLocationForDistance(float afDistance, float &arfTime, NiPoint3 &arLocation);
  char data[0x88];
};

class CombatPath : public NiRefObject {
public:
  enum SPEED { SPEED_5 = 5 };
  enum DIRECTION { DIRECTION_1 = 1, DIRECTION_2 = 2, DIRECTION_3 = 3 };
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
  static float CalculateSpeed(Actor *apActor, SPEED aeSpeed, DIRECTION aeDirection);
};

class CombatPathUtilities {
public:
  static CombatPath *CreateStraightPath(Actor *apActor, const NiPoint3 &arDestination, float afRadius,
                                        CombatFlagsT<__int64> aParameters);
  static CombatPath *CreateAnimatedPath(Actor *apActor, const NiPoint3 &arDestination,
                                        CombatFlagsT<__int64> aParameters);
};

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
  bool ChooseBestMovementDirection(const NiPoint3 &arDir1, const NiPoint3 &arDir2, float afWeight) const;
  void AddCombatObject(CombatObject *apObject);
};

class CombatAimController : public CombatObject {
public:
  enum PRIORITY { PRIORITY_1 = 1 };
  CombatAimController(CombatController *apController, PRIORITY aePriority);
  void SetAim(const NiPoint3 &arAimLocation);
  static void *operator new(size_t s) { return MemoryManager::Instance().Allocate(s, 0, false); }
  char data[0x40 - sizeof(CombatObject)];
};

class CombatViewController : public CombatObject {
public:
  enum PRIORITY { PRIORITY_4 = 4 };
  char viewState[0x20];
};

class CombatViewControllerGlance : public CombatViewController {
public:
  ObjectRefHandle hRef;
  AITimer Timer;
  static void *operator new(size_t s) { return MemoryManager::Instance().Allocate(s, 0, false); }
};
extern CombatViewControllerGlance *CombatViewControllerGlance_ctor(void *, CombatController *,
                                                 CombatViewController::PRIORITY, const ObjectRefHandle &,
                                                 float, float);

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

class BSPathingSolution {
public:
  virtual ~BSPathingSolution();
  volatile long refCount;
};
template <class T> class SmartPtr {
public:
  T *pPtr;
  SmartPtr() : pPtr(0) {}
  static T *Acquire(T *apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
    return apObject;
  }
  static void Release(T *apObject) {
    if (apObject && !_InterlockedDecrement(&apObject->refCount))
      delete apObject;
  }
  ~SmartPtr() { Release(pPtr); }
  SmartPtr &operator=(const SmartPtr &o) {
    T *old = pPtr;
    if (o.pPtr != old) {
      pPtr = Acquire(o.pPtr);
      Release(old);
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
};

extern float fCombatDodgeAccelerationMult_uValue_str;
extern float fCombatDodgeDecelerationMult_uValue_str;
extern float fCombatDodgeAnticipateThreatTime_uValue_str;
extern float fCombatDodgeReactionTime_uValue_str;
extern float fCombatDodgeMovingReactionTime_uValue_str;
extern Setting fCombatDodgeBufferDistance;
extern float fCombatDodgeAcceptableThreatScoreMult_uValue_str;
extern float fCombatDodgeAnimationDistanceOffset_uValue_str;
extern float fCombatDodgeWaitTime_uValue_str;
extern float fCombatDodgeGlanceTime_uValue_str;
extern const float CombatPath_DEFAULT_RADIUS;
extern const float real_7f7fffff;
extern float AITimer_fTimer;
extern unsigned int CombatThreatProjectile_GetClassType_uiclassType, CombatThreatProjectile_GetClassType_local_static_guard;
extern unsigned int CombatThreatLOF_GetClassType_uiclassType, CombatThreatLOF_GetClassType_local_static_guard;

static const int eDodgeAlternateSideArray[2] = {1, 0};
static const CombatPath::DIRECTION eDodgePathDirectionArray[3] = {
    CombatPath::DIRECTION_3, CombatPath::DIRECTION_2, CombatPath::DIRECTION_1};

static inline unsigned int GetCombatThreatLOFType() {
  if (!(CombatThreatLOF_GetClassType_local_static_guard & 1)) {
    CombatThreatLOF_GetClassType_local_static_guard |= 1;
    CombatThreatLOF_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatLOF");
  }
  return CombatThreatLOF_GetClassType_uiclassType;
}

static inline unsigned int GetCombatThreatProjectileType() {
  if (!(CombatThreatProjectile_GetClassType_local_static_guard & 1)) {
    CombatThreatProjectile_GetClassType_local_static_guard |= 1;
    CombatThreatProjectile_GetClassType_uiclassType = CombatObjectBase::GenerateClassType("CombatThreatProjectile");
  }
  return CombatThreatProjectile_GetClassType_uiclassType;
}

static inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// Q14: thin inline wrappers keep threatHeading < NiPoint3::UNIT_Z < delta in c2's symbol-key table for Cross()
static inline float CalcShapeThreat(const CombatThreatMap *apMap, Actor *apActor,
                                    const CombatMathUtilities::Shape &arShape, float afStart, float afEnd,
                                    const CombatThreat *apIgnore) {
  return apMap->CalculateThreatScore(apActor, arShape, afStart, afEnd, apIgnore);
}
static inline float CalcDodgeSpeed(Actor *apActor, CombatPath::SPEED aeSpeed, CombatPath::DIRECTION aeDir) {
  return CombatPath::CalculateSpeed(apActor, aeSpeed, aeDir);
}
static inline bool CheckDodgeStraightPath(const CombatController *apController, NiPoint3 &arLoc,
                                          float afSpeed, float afMinDist) {
  return apController->CheckStraightPath(arLoc, afSpeed, afMinDist, 0);
}
static inline bool ChooseBestDir(const CombatController *apController, const NiPoint3 &arDir1,
                                 const NiPoint3 &arDir2, float afWeight) {
  return apController->ChooseBestMovementDirection(arDir1, arDir2, afWeight);
}
static inline float CalcPointThreat(const CombatThreatMap *apMap, Actor *apActor, const NiPoint3 &arLoc,
                                    float afStart, float afEnd, const CombatThreat *apIgnore) {
  return apMap->CalculateThreatScore(apActor, arLoc, afStart, afEnd, apIgnore);
}
static inline bool CheckThreatCollision(const CombatThreat *apThreat, Actor *apActor, const NiPoint3 &arLoc,
                                        float afStart, float afEnd) {
  return apThreat->CheckCollision(apActor, arLoc, afStart, afEnd);
}

// Q14: reading Z via const reference and evaluating Y, Z, X keeps location.x/y as lhs on X/Y,
// scaled.z as lhs on Z, and sets Color priority for xmm7/xmm8/xmm9
static inline float PointZ(const NiPoint3 &arPt) { return arPt.z; }
static inline NiPoint3 AddDodgeOffset(const NiPoint3 &arBase, const NiPoint3 &arDir, float afDist) {
  NiPoint3 kScaled = arDir * afDist;
  float fY = arBase.y + kScaled.y;
  float fZ = arBase.z + PointZ(kScaled);
  float fX = arBase.x + kScaled.x;
  return NiPoint3(fX, fY, fZ);
}

static inline float MaxFloat(float a, float b) { return a > b ? a : b; }

// Q14: local copies keep fStartTime loaded before fTargetTime
static inline void StartTimer(AITimer &arTimer, float afLength) {
  float fStart = AITimer_fTimer;
  float fTarget = afLength;
  arTimer.fStartTime = fStart;
  arTimer.fTargetTime = fTarget;
}

class CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatPath> spPath;
  SmartPtr<BSPathingSolution> spInterruptedPath;
};

class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase {
public:
  NiPointer<CombatAimController> spAimController;
  AITimer WaitTimer;
  AITimer CheckThreatTimer;
  void Enter();
};

// src: PC_PDB_2019 0x1410e1810
void CombatBehaviorDodgeThreat::Enter() {
  CombatBehaviorContextAvoidThreat *context = CombatBehaviorController_pCurrentThread->GetContext();
  bool bSuccess;
  if (context->spThreat) {
    float fThreatScore = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->fThreatValue;
    CombatController *state = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(ActorSource(state->spCachedAttacker, ActorHandleCopy(state->hAttacker)));
    Actor *attacker = spattacker.actor;
    SmartPtr<BSPathingSolution> spcurrentPath;
    if (Actor_IsPathing(attacker) &&
        (Actor_GetCurrentPathingRequest(attacker, &spcurrentPath),
         CalcPointThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, attacker, attacker->data.Location, 0.0f, fCombatDodgeAnticipateThreatTime_uValue_str, 0) <= 0.0f)) {
      float fStopDecel = fCombatDodgeDecelerationMult_uValue_str;
      Actor_StopMoving(attacker, fStopDecel);
      spInterruptedPath = spcurrentPath;
      bSuccess = true;
    } else {
      const NiPoint3 &location = attacker->data.Location;
      float fCheckTime = spcurrentPath != 0 ? fCombatDodgeMovingReactionTime_uValue_str : fCombatDodgeReactionTime_uValue_str;
      CombatThreat *threat = context->spThreat;
      if ((threat->flags & 1) != 0 || threat->fStartTime - AITimer_fTimer > fCheckTime ||
          threat->fEndTime - AITimer_fTimer < 0.0f ||
          !CheckThreatCollision(threat, attacker, location, 0.0f, fCheckTime)) {
        NiPoint3 threatHeading;
        context->spThreat->GetThreatHeading(threatHeading);
        NiPoint3 leftVector = Cross(threatHeading, NiPoint3::UNIT_Z);
        NiPoint3 delta = location - context->spThreat->location;
        delta.z = 0.0f;
        float fDistSq = delta.SqrXYLength();
        float fHeadingDot = delta.Dot(threatHeading);
        float fProj = fDistSq / fHeadingDot;
        float fSideSq = fProj * fProj - fDistSq;
        float fSideOffset = sqrtf(fSideSq > 0.0f ? fSideSq : 0.0f);
        float fSideSign = Cross(delta, NiPoint3::UNIT_Z).Dot(threatHeading);
        if (fSideSign < 0.0f)
          fSideOffset = -fSideOffset;

        float fActorWidth = Actor_GetWidth(attacker);
        float fHalfWidth = fActorWidth * 0.5f;
        int bChooseRight;
        if (fabsf(fSideOffset) <= fHalfWidth)
          bChooseRight = ChooseBestDir(CombatBehaviorController_pCurrentThread->pController->pCombatController, leftVector, -leftVector, 0.5f);
        else
          bChooseRight = fSideOffset < 0.0f;
        int iSide = bChooseRight ? 1 : 0;

        unsigned int uiAnimFlags =
            static_cast<unsigned int>(context->spThreat->GetClassType() == GetCombatThreatLOFType()) << 8;
        float fThreatRadius = context->spThreat->fRadius;
        float fminDistanceArray[3] = {
            MaxFloat(fThreatRadius - fSideOffset + fActorWidth, fHalfWidth),
            MaxFloat(fThreatRadius + fSideOffset + fActorWidth, fHalfWidth),
            real_7f7fffff};

        NiPoint3 dodgeLocationArray[3] = {
            location - leftVector * (fminDistanceArray[0] + fCombatDodgeBufferDistance.Float()),
            AddDodgeOffset(location, leftVector, fminDistanceArray[1] + fCombatDodgeBufferDistance.Float()),
            NiPoint3::ZERO};

        CombatAnimation dodgeAnimationArray[3] = {
            CombatAnimation(attacker, CombatAnimation::ANIM_DODGE, uiAnimFlags | 0),
            CombatAnimation(attacker, CombatAnimation::ANIM_DODGE, uiAnimFlags | 1),
            CombatAnimation(attacker, CombatAnimation::ANIM_DODGE, uiAnimFlags | 2)};

        bool bCrippled = Actor_GetMobilityCrippled(attacker) != 0;
        int iBest = 3;
        float fBestScore = real_7f7fffff;
        bool bBackFirst = BSRandom::UnsignedInt() < 0x7fffffffu;
        int edodgeDirectionArray[3] = {
            bBackFirst ? 2 : iSide,
            bBackFirst ? iSide : eDodgeAlternateSideArray[iSide],
            bBackFirst ? eDodgeAlternateSideArray[iSide] : 2};

        for (unsigned int i = 0; i < 3; ++i) {
          int iIndex = edodgeDirectionArray[i];
          float fdodgeAnimationTime = 0.0f;
          if (!bCrippled) {
            CombatAnimation &anim = dodgeAnimationArray[iIndex];
            if (anim.FindAnimation() &&
                anim.GetLocationForDistance(fCombatDodgeAnimationDistanceOffset_uValue_str, fdodgeAnimationTime, dodgeLocationArray[iIndex]))
              fminDistanceArray[iIndex] = -1.0f;
          }
          float fMinDistance = fminDistanceArray[iIndex];
          if (fMinDistance < real_7f7fffff) {
            CombatController *controller = CombatBehaviorController_pCurrentThread->pController->pCombatController;
            if (CheckDodgeStraightPath(controller, dodgeLocationArray[iIndex], fMinDistance, -1.0f) &&
                !CheckThreatCollision(context->spThreat, attacker, dodgeLocationArray[iIndex], 0.0f, fCombatDodgeAnticipateThreatTime_uValue_str)) {
              NiPoint3 vec = dodgeLocationArray[iIndex] - location;
              float fTime;
              if (fMinDistance < 0.0f)
                fTime = fdodgeAnimationTime;
              else {
                float fMoveDist = vec.Length();
                float fDodgeSpeed = CalcDodgeSpeed(attacker, CombatPath::SPEED_5, eDodgePathDirectionArray[iIndex]);
                fTime = fMoveDist / fDodgeSpeed;
              }
              CombatMathUtilities::SweptShape<CombatMathUtilities::Capsule> movingActorCapsule;
              CombatMathUtilities::CreateMovingCapsule(attacker, vec, movingActorCapsule);
              float fScore = CalcShapeThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, attacker, movingActorCapsule, 0.0f, fTime,
                                             (context->spThreat->flags & 1) != 0 ? context->spThreat
                                                                                 : NiPointer<CombatThreat>(0));
              if (fScore < fBestScore && fScore <= fCombatDodgeAcceptableThreatScoreMult_uValue_str * fThreatScore) {
                if (fTime < fCombatDodgeAnticipateThreatTime_uValue_str)
                  fScore += CalcPointThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, attacker, dodgeLocationArray[iIndex], 0.0f, fCombatDodgeAnticipateThreatTime_uValue_str, 0);
                if (fScore < fBestScore && fScore <= fCombatDodgeAcceptableThreatScoreMult_uValue_str * fThreatScore) {
                  fBestScore = fScore;
                  iBest = iIndex;
                  if (fScore <= 0.0f)
                    break;
                }
              }
            }
          }
        }

        if (iBest < 3) {
          if (fminDistanceArray[iBest] >= 0.0f) {
            spPath = CombatPathUtilities::CreateStraightPath(attacker, dodgeLocationArray[iBest], CombatPath_DEFAULT_RADIUS, 5);
            float fAccel = fCombatDodgeAccelerationMult_uValue_str;
            float fDecel = fCombatDodgeDecelerationMult_uValue_str;
            spPath->SetSpeeds(fAccel, fDecel);
            spPath->Start();
          } else if (dodgeAnimationArray[iBest].Execute()) {
            spPath = CombatPathUtilities::CreateAnimatedPath(attacker, dodgeLocationArray[iBest], 0);
          }
          if (spPath) {
            spAimController = new CombatAimController(CombatBehaviorController_pCurrentThread->pController->pCombatController,
                                                      CombatAimController::PRIORITY_1);
            const NiPoint3 &aimTarget = context->spThreat->location;
            spAimController->SetAim(aimTarget);
            if (context->spThreat->GetClassType() == GetCombatThreatProjectileType()) {
              void *mem = CombatViewControllerGlance::operator new(sizeof(CombatViewControllerGlance));
              CombatBehaviorController_pCurrentThread->pController->pCombatController->AddCombatObject(
                  mem ? CombatViewControllerGlance_ctor(mem, CombatBehaviorController_pCurrentThread->pController->pCombatController,
                                      CombatViewController::PRIORITY_4,
                                      ObjectRefHandle(context->spThreat->hRef), 0.0f, fCombatDodgeGlanceTime_uValue_str)
                      : 0);
            }
            spInterruptedPath = spcurrentPath;
            bSuccess = true;
          } else {
            bSuccess = false;
          }
        } else {
          bSuccess = false;
        }
      } else {
        bSuccess = false;
      }
    }
    float fWaitDuration = fCombatDodgeWaitTime_uValue_str;
    StartTimer(WaitTimer, fWaitDuration);
  } else {
    bSuccess = false;
  }
  if (!bSuccess) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorDodgeThreat_Enter
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1410e30d0  game/ai/combat/CombatBehaviorAvoidThreat.cpp:854
namespace ns_CombatBehaviorAvoidThreat_Update {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// The handle is read through the first pointer and the owned actor is written through the second.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out = 0;
    return out != 0;
}
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_21_5_hNull : h).iBits; }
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

extern float TESObjectREFR_GetHealth(const TESObjectREFR *);
extern float Actor_GetRadius(const Actor *);
extern void BSPathingLocation_ctor(BSPathingLocation *);
extern void BSPathingLocation_dtor(BSPathingLocation *);
// The location is constructed before resolving the attacker and destroyed on both exits.
struct EndLocation : BSPathingLocation {
    EndLocation() { BSPathingLocation_ctor(this); }
    ~EndLocation() { BSPathingLocation_dtor(this); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The scoring and glance calls pass the address of a separate handle copy.
template <class Handle> struct HandleArgument : Handle {
    template <class H> HandleArgument(const H &h) { this->iBits = h.iBits; }
    HandleArgument(const HandleArgument &h) { this->iBits = h.iBits; }
};

struct CombatThreat {
    char objectData[0x14];
    ReferenceHandle hThreatRef;
    NiPoint3 ThreatLocation, ThreatAngle;
    float fRadius, fDamage;
};
struct CombatBehaviorContextAvoidThreat {
    CombatThreat *spThreat;
};
class CombatState;
class CombatController {
  public:
    char behaviorState[0x48];
    CombatState* pCombatState;
    char steering[0x18];
    ActorHandle hAttacker, hTarget;
    char actorState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
    char state[0x68];
    CombatController *pCombatController;
};

struct CombatBehaviorThread {
    char stackAndExecutionState[0x158];
    CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);

struct CombatPath : NiRefObject {
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    bool CanResumePath() const { return eState != 1 && eState != 3 && eState != 7 && eState != 9; }
    virtual void Update();
    virtual void Start();
    virtual void Resume();
    virtual void Slot8();
    virtual bool GetEndLocation(BSPathingLocation &);
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Slot13();
    virtual void SetSpeed(int);
    unsigned hActor, eState, eLastState;
};
struct CombatAimController : NiRefObject {
    char aimState[0x40 - 16];
};
struct CommandOptions {
    unsigned value;
    CommandOptions(unsigned v) : value(v) {}
};
extern void *operator_new(size_t);
class CombatDisableAimController : public CombatAimController {
  public:
    // The constructor takes an untyped owner, a 32-bit priority and the options by value.
    CombatDisableAimController(void *owner, unsigned priority, CommandOptions options);
    static void *operator new(size_t n) { return operator_new(n); }
};
struct CombatObject : NiRefObject {};
struct CombatViewControllerGlance : CombatObject {
    static __forceinline void *Allocate() {
        return MemoryManager::Instance().Allocate(sizeof(CombatViewControllerGlance), 0, false);
    }
    char viewState[64 - sizeof(CombatObject)];
};
// The glance constructor receives storage first and a separate handle copy after the priority.
extern CombatViewControllerGlance *CombatViewControllerGlance_ctor(void *, CombatController *, int,
                                                 HandleArgument<ReferenceHandle>, float, float);
// Assignment returns the destination smart pointer by reference.
extern NiPointer<CombatAimController> &NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement(NiPointer<CombatAimController> *, CombatAimController *);
extern void CombatAimController_Start(CombatAimController *);
extern void CombatPath_Restart(CombatPath *);
extern bool CombatPath_QBuildingFailed(const CombatPath *);
extern void CombatPath_Stop(CombatPath *);
extern float CombatPath_GetPathDistance_CombatBehaviorChargingMovement(const CombatPath *);
class CombatDialogueManager;
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern bool CombatDialogueManager_StartDialogue_CombatController(const CombatDialogueManager *, CombatController *, int, int, bool, float);
extern void CombatController_ClearStance(CombatController *);
extern float BSRandom_Float0To1();
class CombatBehaviorAvoidThreat;
// Both context lookups pass the action itself as the base subobject.
extern CombatBehaviorContextAvoidThreat *CombatBehaviorContextChild_GetContext_CombatBehaviorContextAvoidThreat(const CombatBehaviorAvoidThreat *);
extern void CombatController_AddCombatObject(CombatController *, CombatObject *);
class CombatThreatMap;
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;
extern float CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(const CombatThreatMap *, Actor *, const NiPoint3 &, float, float,
                           const CombatThreat *);
// The first score call passes a stack copy of the actor handle by address.
extern float CombatThreatMap_CalculateThreatScore_BSPointerHandle(const CombatThreatMap *, HandleArgument<ActorHandle>, const NiPoint3 &, float,
                           float, float, float);
extern float AITimer_fTimer;
extern const float real_ff7fffff, real_bf800000;
extern float fCombatAvoidThreatThreatScorePercentage_uValue_str, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, fCombatAvoidThreatCheckThreatTime_uValue_str, fCombatAvoidThreatSprintChance_uValue_str, fCombatAvoidThreatSprintHealthPercentage_uValue_str, fCombatAvoidThreatSprintMinDistance_uValue_str,
    fCombatAvoidThreatGlanceTime_uValue_str, fCombatAvoidThreatCheckThreatInitialTime_uValue_str, fCombatAvoidThreatWaitTime_uValue_str, fCombatAvoidThreatSprintStopDistance_uValue_str;
static inline CombatController *Controller() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
struct ThreatCheck {
    const CombatThreatMap *map;
    float Score(Actor *attacker, const HandleArgument<ActorHandle> &attackerHandle) const {
        return CombatThreatMap_CalculateThreatScore_BSPointerHandle(map, attackerHandle, attacker->data.Location, Actor_GetRadius(attacker),
                             TESObjectREFR_GetHealth(attacker), 0, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str);
    }
};
struct CombatTimer : AITimer {
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = AITimer_fTimer;
        fTargetTime = t;
    }
    void Clear() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
struct CombatBehaviorAvoidThreatBase {
    NiPointer<CombatPath> spPath;
    NiPointer<CombatPath> spInterruptedPath;
};
class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase {
  public:
    NiPointer<CombatAimController> spAimController;
    CombatTimer WaitTimer, CheckThreatTimer;
    float fThreatScore;
    void Update();
    static void Finish(bool failed) {
        CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(thread, failed);
        CombatBehaviorThread_Ascend(thread);
    }
    bool ShouldRestart(Actor *actor, const NiPoint3 &location) const {
        float factor = fCombatAvoidThreatThreatScorePercentage_uValue_str;
        return CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, actor, location, 0, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, 0) >= fThreatScore * factor;
    }
    void ClearAim() {
        if (spAimController)
            spAimController = 0;
    }
};
// src: PC_PDB_2019 0x1410e30d0
void CombatBehaviorAvoidThreat::Update() {
    if (WaitTimer.fTargetTime > real_ff7fffff) {
        if (WaitTimer.Elapsed() || CheckThreatTimer.Elapsed()) {
            CombatController *controller = Controller();
            ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
            Actor *attacker = spattacker.actor;

            ThreatCheck check = {BSTSingletonSDMBase_pinstanceS_CombatThreatMap};
            float thresholdFactor = fCombatAvoidThreatThreatScorePercentage_uValue_str;
            HandleArgument<ActorHandle> attackerHandle(Controller()->hAttacker);
            if (check.Score(attacker, attackerHandle) >= thresholdFactor * fThreatScore) {
                CombatPath_Restart(spPath);
                WaitTimer.Clear();
            } else if (WaitTimer.Elapsed()) {
                CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
            }
            CheckThreatTimer.Start(fCombatAvoidThreatCheckThreatTime_uValue_str);
        }
        return;
    }
    spPath->Update();
    if (spPath->eState == 6) {
        bool failed = CombatPath_QBuildingFailed(spPath);
        Finish(failed);
    } else if (spPath->eLastState == 7 && spPath->CanResumePath()) {
        CombatDialogueManager_StartDialogue_CombatController(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, Controller(), 3, 31, false, real_bf800000);
        CombatController_ClearStance(Controller());
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        float chance = fCombatAvoidThreatSprintChance_uValue_str;
        if (BSRandom_Float0To1() <= chance) {
            CombatThreat *threat = CombatBehaviorContextChild_GetContext_CombatBehaviorContextAvoidThreat(this)->spThreat;
            float damageFactor = fCombatAvoidThreatSprintHealthPercentage_uValue_str;
            float damage = threat->fDamage;
            if (damage > TESObjectREFR_GetHealth(attacker) * damageFactor) {
                float minDistance = fCombatAvoidThreatSprintMinDistance_uValue_str;
                if (CombatPath_GetPathDistance_CombatBehaviorChargingMovement(spPath) > minDistance) {
                    NiPointer_CombatAimController_operator_assign_CombatBehaviorChargingMovement(&spAimController,
                                  new CombatDisableAimController(Controller(), 6, 0x80000000u));
                    CombatAimController_Start(spAimController);
                    spPath->SetSpeed(7);
                }
            }
        }
        CombatBehaviorContextAvoidThreat *context = CombatBehaviorContextChild_GetContext_CombatBehaviorContextAvoidThreat(this);
        void *memory = CombatViewControllerGlance::Allocate();
        CombatController_AddCombatObject(Controller(),
                      memory
                          ? CombatViewControllerGlance_ctor(memory, Controller(), 4,
                                          context->spThreat
                                              ? HandleArgument<ReferenceHandle>(context->spThreat->hThreatRef)
                                              : HandleArgument<ReferenceHandle>(BSUntypedPointerHandle_21_5_hNull),
                                          0, fCombatAvoidThreatGlanceTime_uValue_str)
                          : 0);
        spPath->Resume();
        CheckThreatTimer.Start(fCombatAvoidThreatCheckThreatInitialTime_uValue_str);
    } else if (spPath->eState == 5) {
        ClearAim();
        WaitTimer.Start(fCombatAvoidThreatWaitTime_uValue_str);
    } else if (spPath->eState == 2 && CheckThreatTimer.Elapsed()) {
        EndLocation endLocation;
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        if (!spAimController &&
            CombatThreatMap_CalculateThreatScore_NiPoint3_CombatThreat(BSTSingletonSDMBase_pinstanceS_CombatThreatMap, attacker, attacker->data.Location, 0, fCombatAvoidThreatCalculateThreatScoreTime_uValue_str, 0) <= 0) {
            CombatPath_Stop(spPath);
        } else {
            if (spPath->GetEndLocation(endLocation) && ShouldRestart(attacker, endLocation.Location)) {
                CombatPath_Restart(spPath);
            } else if (spAimController) {
                float minDistance = fCombatAvoidThreatSprintStopDistance_uValue_str;
                if (CombatPath_GetPathDistance_CombatBehaviorChargingMovement(spPath) < minDistance)
                    ClearAim();
            }
        }
        CheckThreatTimer.Start(fCombatAvoidThreatCheckThreatTime_uValue_str);
    }
}
}   // namespace ns_CombatBehaviorAvoidThreat_Update
