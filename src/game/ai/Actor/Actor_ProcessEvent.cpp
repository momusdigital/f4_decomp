#include "hkPlanarPrelude.h"
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "NiTransform.h"
#include <intrin.h>
#include <math.h>
#include <xmmintrin.h>

class VATS;

extern const __m128 DirectX_g_XMInfinity;  // Positive infinity in each lane

static __forceinline __m128 SqrLengthV(__m128 direction) {
  __m128 squares = _mm_mul_ps(direction, direction);
  __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
  squares = _mm_add_ss(squares, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  squares = _mm_add_ss(squares, yz);
  squares = _mm_shuffle_ps(squares, squares, 0);
  return squares;
}

static __forceinline void Scale(NiPoint3A &point, float factor) {
  _mm_store_ps(&point.x, _mm_mul_ps(_mm_load_ps(&point.x), _mm_set1_ps(factor)));
}
static __forceinline NiPoint3A Scaled(const NiPoint3A &point, float factor) {
  return _mm_mul_ps(_mm_load_ps(&point.x), _mm_set1_ps(factor));
}

class NiQuaternion {
public:
  NiQuaternion(const hkQuaternionf &q) {
    m_fX = q.m_vec.m_quad.m128_f32[0];
    m_fY = q.m_vec.m_quad.m128_f32[1];
    m_fZ = q.m_vec.m_quad.m128_f32[2];
    m_fW = q.m_vec.m_quad.m128_f32[3];
  }
  float m_fW, m_fX, m_fY, m_fZ;
};
class BSTransformDeltaEvent {
public:
  const NiTransform nimTransformC;
  const hkQsTransformf StartTransformC;
  const hkQsTransformf EndTransformC;
};

struct __declspec(align(16)) MovementData {
  MovementData() : fMovementSpeed(0.0f) {
    static_cast<NiPoint3 &>(MovementRotation) = NiPoint3::ZERO;
    static_cast<NiPoint3 &>(RotationSpeed) = NiPoint3::ZERO;
  }
  __declspec(align(16)) NiPoint3A MovementRotation;
  __declspec(align(16)) NiPoint3A RotationSpeed;
  float fMovementSpeed;
};
struct MovementTweenerOutputData {
  MovementTweenerOutputData() : Velocity(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO) {}
  NiPoint3 Velocity;
  NiPoint3 RotationSpeed;
};
struct __declspec(align(16)) ActorMovementData {
  MovementData HandlerData;
  MovementTweenerOutputData TweenerData;
};

class bhkCharacterController {
public:
  unsigned char pad_0000[0x300];
  unsigned int iFlags;
  bool Flag(unsigned int bit) const { return (iFlags >> bit) & 1; }
  unsigned char pad_0304[0x334 - 0x304];
  float fPitchAngle;
  float fRollAngle;
};
enum PROCESS_TYPE { PROCESS_TYPE_HIGH = 0 };
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long uiRefCount;
};
class AnimationGraphManagerPtr {
public:
  AnimationGraphManagerPtr() : pPtr(0) {}
  ~AnimationGraphManagerPtr() {
    BSAnimationGraphManager *object = pPtr;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
      delete object;
  }
  BSAnimationGraphManager *pPtr;
};
namespace RagdollSystemUtils {
struct HasRagdollFunctor {
  HasRagdollFunctor() : bHasRagdoll(false) {}
  bool bHasRagdoll;
};
}
extern void BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(BSAnimationGraphManager *self, RagdollSystemUtils::HasRagdollFunctor &arFunctor);

// Slots 4 and 17 supply the graph manager and the Boolean variable reader.
class GraphAccess {
public:
  virtual ~GraphAccess();
  virtual void NotifyAnimationGraphImpl();
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationStateImpl();
  virtual bool GetAnimationGraphManagerImpl(AnimationGraphManagerPtr &arspOut) const;
  virtual void SetAnimationGraphManagerImpl();
  virtual void PopulateGraphNodesToTarget();
  virtual void ConstructAnimationGraph();
  virtual void InitializeAnimationGraphVariables();
  virtual void SetupAnimEventSinks();
  virtual void DoFailedToLoadGraph();
  virtual void CreateAnimationChannels();
  virtual void PostCreateAnimationGraphManager();
  virtual void PostChangeAnimationManager();
  virtual void ShouldUpdateAnimation();
  virtual void GetGraphVariableCacheSize();
  virtual void Slot16();
  virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool &arOut) const;
  template <class Functor> void ForEachAnimationGraph(Functor &arFunctor) const {
    AnimationGraphManagerPtr spmanager;
    if (GetAnimationGraphManagerImpl(spmanager))
      BSAnimationGraphManager_ForEachAnimationGraph_HasRagdollFunctor(spmanager.pPtr, arFunctor);
  }
  bool GetGraphVariableBool(unsigned int aGraphVarId) const {
    bool bvalue = false;
    GetGraphVariableImpl(aGraphVarId, bvalue);
    return bvalue;
  }
};

class IMovementMotionDrivenControl : public IMovementInterface {
public:
  virtual void SetAnimationDriven();
  virtual void SetMotionDriven();
  virtual void SetAnimationDrivenAllowRotation();
  virtual void GetMotionDriven();
  virtual bool IsNonMotionDriven() const;
  virtual bool IsAllowingRotation() const;
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void RegisterInterface();
  virtual void Slot2();
  virtual IMovementMotionDrivenControl *GetInterfaceByName(const BSFixedString &arName);
};

enum BSEventNotifyControl { kContinue };
extern float VATS_GetUpdateMult(VATS const *self, class TESObjectREFR const *apUpdatingRef);
extern bhkCharacterController *AIProcess_GetCharController(AIProcess *self);
extern void NiQuaternion_ToRotation(NiQuaternion const *self, NiMatrix3 &rot);
extern void AIProcess_SetAnimationGraphDelta(AIProcess *self, NiPoint3 const &arAnimDelta, float afTimeDelta);
extern void AIProcess_SetAnimationGraphAngleMod(AIProcess *self, NiPoint3 const &arAnimAngleMod);
extern void AIProcess_SetAnimationHeadingMod(AIProcess *self, float afAnimationHeadingMod);
extern void AIProcess_SetAnimationPitchMod(AIProcess *self, float afAnimationPitchMod);
extern void AIProcess_SetAnimationRollMod(AIProcess *self, float afAnimationRollMod);
extern float TESObjectREFR_GetScale(TESObjectREFR const *self);
extern void bhkCharacterController_SetPosition_NiPoint3(bhkCharacterController *self, NiPoint3 const &arPos);
extern void TESObjectREFR_SetAngleOnReferenceZ(TESObjectREFR *self, float afz);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *self, NiPoint3 const &arPoint);
extern void bhkCharacterController_GetPosition_NiPoint3(bhkCharacterController const *self, NiPoint3 &arPos);
extern bool AIProcess_GetMovementOutputData(AIProcess const *self, ActorMovementData &arOutOutputData);
extern void MovementUtils_ComputeDirectionFromEulerAngles(NiPoint3 const &aAngles, NiPoint3 &arOutDirection);
extern void AIProcess_SetAnimationSpeed(AIProcess *self, float afSpeedC);

// Movement callbacks occupy slots 173 and 293 of the primary table.
struct ActorMethods {
  void *beforeMoveDelta[173];
  void (*ApplyMovementDelta)(Actor *, float, const NiPoint3A &, const NiPoint3 &);
  void *beforeModifyDelta[293 - 174];
  void (*ModifyMovementDelta)(Actor *, float, NiPoint3A &, NiPoint3 &);
};

static inline bhkCharacterController *GetCharController(const Actor &actor) {
  return actor.pCurrentProcess ? AIProcess_GetCharController(actor.pCurrentProcess) : 0;
}
static inline int GetProcessLevel(const Actor &actor) {
  return actor.pCurrentProcess ? actor.pCurrentProcess->ucProcessLevel : -1;
}
static inline void ActorLocation(const Actor &actor, NiPoint3 &arOut) {
  arOut.x = actor.data.Location.x;
  arOut.y = actor.data.Location.y;
  arOut.z = actor.data.Location.z;
}
static inline ActorMethods *Methods(Actor &actor) {
  return *reinterpret_cast<ActorMethods **>(&actor);
}

extern bool Actor_GetTransformFromGraph(Actor const *self);
extern bool Actor_ShouldBeRagdolled(Actor const *self);
extern NiPoint3 &Actor_GetActorRotation(Actor const *self, NiPoint3 &arRotation);
extern void Actor_AdjustSpeedToSyncToFurnitureEntry(Actor *self, float &arfSpeedToAdjust);
extern void StoreMovementDeltaDerivedInfoOnProcess(Actor const &arActor, float afTimeDelta, NiPoint3 const &arMoveDelta,
                          NiPoint3 const &arAngleDelta);

extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;
extern BSFixedString IMovementMotionDrivenControl_TypeString;
extern Actor *TESObjectREFR_pPlayerRefr;
extern float BSTimer_fGlobalTimeMultiplier;
extern float fSmallVectorSqrLengthS_Actor;

// The transform event enters through the sink at 0x140. Its virtual callback
// is missing from the shared sink, so declare the dispatch prefix separately.
class TransformSink : public BSTEventSink<BSTransformDeltaEvent> {
public:
  virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent &, BSTEventSource<BSTransformDeltaEvent> *) = 0;
};
// Preserve the reference base order through the graph holder. Slot 4
// has no signature in the shared declaration.
class ReferenceDispatch : public TESForm, public BSHandleRefObject,
                          public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                          public BSTEventSink<BSAnimationGraphEvent>,
                          public BSTEventSink<BGSInventoryListEvent::Event>, public GraphAccess {
  unsigned char pad_0050[sizeof(TESObjectREFR) - 0x50];
};
class ActorTransformSink : public ReferenceDispatch, public MagicTarget, public ActorState,
                           public BSTEventSink<BSMovementDataChangedEvent>, public TransformSink {
  Actor *AsActor() { return reinterpret_cast<Actor *>(this); }
protected:
  virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent &arEventC,
                                            BSTEventSource<BSTransformDeltaEvent> *source);
};

// Actor::ProcessEvent overrides the secondary sink. The incoming receiver
// points to that base, so the override must use the same base order.
// src: PC_PDB_2019 0x140dbd750
BSEventNotifyControl ActorTransformSink::ProcessEvent(const BSTransformDeltaEvent &arEventC,
                                                      BSTEventSource<BSTransformDeltaEvent> *__formal) {
  NiPoint3 niprotation;
  arEventC.nimTransformC.m_Rotate.ToEulerAnglesZXY(niprotation.z, niprotation.x, niprotation.y);
  __declspec(align(16)) NiPoint3A delta(NiPoint3::ZERO);
  const float fsecondsDelta = appTimer_fDelta;
  const float ftimeDelta = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS, AsActor()) * fsecondsDelta;
  if (fabsf(arEventC.nimTransformC.m_Translate.x) > 1000.0f || fabsf(arEventC.nimTransformC.m_Translate.y) > 1000.0f ||
      fabsf(arEventC.nimTransformC.m_Translate.z) > 1000.0f)
    delta = NiPoint3::UNIT_Z;
  bhkCharacterController *pcontroller = GetCharController(*AsActor());
  if (GetProcessLevel(*AsActor()) == PROCESS_TYPE_HIGH) {
    float fpitch = 0.0f;
    float froll = 0.0f;
    const unsigned int flyState = nFlyState;
    if (flyState != 0 && flyState != 5) {
      NiQuaternion startQuat(arEventC.StartTransformC.m_rotation);
      NiQuaternion endQuat(arEventC.EndTransformC.m_rotation);
      NiMatrix3 startRot;
      NiQuaternion_ToRotation(&startQuat, startRot);
      NiMatrix3 endRot;
      NiQuaternion_ToRotation(&endQuat, endRot);
      NiPoint3 startAngles;
      startRot.ToEulerAnglesZXY(startAngles.z, startAngles.x, startAngles.y);
      NiPoint3 endAngles;
      endRot.ToEulerAnglesZXY(endAngles.z, endAngles.x, endAngles.y);
      niprotation.z = endAngles.z - startAngles.z;
      niprotation.y = endAngles.y - startAngles.y;
      niprotation.x = endAngles.x - startAngles.x;
      fpitch = niprotation.x;
      froll = niprotation.y;
    }
    delta = arEventC.nimTransformC.m_Translate;
    AIProcess_SetAnimationGraphDelta(AsActor()->pCurrentProcess, delta, ftimeDelta);
    if (pcontroller && pcontroller->Flag(17)) {
      AIProcess_SetAnimationGraphAngleMod(AsActor()->pCurrentProcess, niprotation);
      pcontroller->iFlags |= 0x40;
    } else {
      AIProcess_SetAnimationHeadingMod(AsActor()->pCurrentProcess, niprotation.z);
      AIProcess_SetAnimationPitchMod(AsActor()->pCurrentProcess, fpitch);
      AIProcess_SetAnimationRollMod(AsActor()->pCurrentProcess, froll);
    }
  }
  IMovementMotionDrivenControl *pmotionControl = AsActor()->spMovementController.pPtr->GetInterfaceByName(IMovementMotionDrivenControl_TypeString);
  const bool bgraphDrivenRotation = Actor_GetTransformFromGraph(AsActor());
  AnimationGraphManagerPtr spanimGraphMgr;
  RagdollSystemUtils::HasRagdollFunctor hasRagdollFunc;
  ForEachAnimationGraph(hasRagdollFunc);
  bool bsupportedDeathAnim = false;
  if (Actor_ShouldBeRagdolled(AsActor()) && hasRagdollFunc.bHasRagdoll && GetAnimationGraphManagerImpl(spanimGraphMgr) &&
      !(GetGraphVariableImpl(0x21, bsupportedDeathAnim) && bsupportedDeathAnim)) {
    NiTransform curTransf;
    curTransf.m_fScale = 1.0f;
    NiPoint3 actorRotation;
    Actor_GetActorRotation(AsActor(), actorRotation);
    curTransf.m_Rotate.FromEulerAnglesZXY(actorRotation.z, actorRotation.x, actorRotation.y);
    ActorLocation(*AsActor(), curTransf.m_Translate);
    curTransf.m_fScale = TESObjectREFR_GetScale(AsActor());
    NiTransform newTransf = curTransf * arEventC.nimTransformC;
    NiPoint3 newRotEuler;
    newTransf.m_Rotate.ToEulerAnglesZXY(newRotEuler.z, newRotEuler.x, newRotEuler.y);
    if (pcontroller) {
      bhkCharacterController_SetPosition_NiPoint3(pcontroller, newTransf.m_Translate);
      pcontroller->fPitchAngle = newRotEuler.x;
      pcontroller->fRollAngle = newRotEuler.y;
    }
    TESObjectREFR_SetAngleOnReferenceZ(AsActor(), newRotEuler.z);
    TESObjectREFR_SetLocationOnReference(AsActor(), newTransf.m_Translate);
  } else if (bgraphDrivenRotation && pmotionControl) {
    if (nKnockState == 6 && pcontroller) {
      NiPoint3 pos;
      bhkCharacterController_GetPosition_NiPoint3(pcontroller, pos);
      TESObjectREFR_SetLocationOnReference(AsActor(), pos);
    }
    // Each normalization updates delta and returns its previous length.
    // Keep the masks local. The last pass can consume the zero vector.
    {
      __m128 direction = _mm_load_ps(&delta.x);
      __m128 squares = SqrLengthV(direction);
      __m128 length = _mm_sqrt_ps(squares);
      __m128 mask = _mm_cmpneq_ps(_mm_setzero_ps(), length);
      squares = _mm_cmpneq_ps(DirectX_g_XMInfinity, length);
      __m128 unit = _mm_div_ps(direction, length);
      unit = _mm_and_ps(unit, mask);
      length = _mm_and_ps(length, squares);
      unit = _mm_and_ps(unit, squares);
      _mm_store_ps(&delta.x, unit);
      Scale(delta, _mm_cvtss_f32(length) * TESObjectREFR_GetScale(AsActor()));
    }
    ActorMovementData moveData;
    if (AsActor()->pCurrentProcess)
      AIProcess_GetMovementOutputData(AsActor()->pCurrentProcess, moveData);
    const bool ballowRotation = pmotionControl->IsAllowingRotation();
    NiPoint3 handlerDelta;
    MovementUtils_ComputeDirectionFromEulerAngles(moveData.HandlerData.MovementRotation, handlerDelta);
    handlerDelta *= moveData.HandlerData.fMovementSpeed * ftimeDelta;
    __declspec(align(16)) NiPoint3A rotationDelta = Scaled(moveData.HandlerData.RotationSpeed, ftimeDelta);
    const bool bnonMotionDriven = pmotionControl->IsNonMotionDriven();
    bool bgraphVariable = false;
    GetGraphVariableImpl(6, bgraphVariable);
    if (!bnonMotionDriven && !bgraphVariable) {
      niprotation.x = rotationDelta.x;
      niprotation.y = rotationDelta.y;
      niprotation.z = rotationDelta.z;
    } else if (ballowRotation) {
      niprotation += rotationDelta;
    } else if (AsActor() == TESObjectREFR_pPlayerRefr) {
      niprotation.x += rotationDelta.x;
    }
    float fspeed;
    if (ftimeDelta > 0.0f) {
      __m128 direction = _mm_load_ps(&delta.x);
      __m128 squares = SqrLengthV(direction);
      __m128 length = _mm_sqrt_ps(squares);
      __m128 mask = _mm_cmpneq_ps(_mm_setzero_ps(), length);
      squares = _mm_cmpneq_ps(DirectX_g_XMInfinity, length);
      __m128 unit = _mm_div_ps(direction, length);
      unit = _mm_and_ps(unit, mask);
      length = _mm_and_ps(length, squares);
      unit = _mm_and_ps(unit, squares);
      _mm_store_ps(&delta.x, unit);
      fspeed = _mm_cvtss_f32(length) / ftimeDelta;
    } else {
      fspeed = 0.0f;
    }
    Actor_AdjustSpeedToSyncToFurnitureEntry(AsActor(), fspeed);
    bool bupdatedAnimationDriven = false;
    Scale(delta, fspeed * ftimeDelta);
    if ((GetGraphVariableImpl(1, bupdatedAnimationDriven) && bupdatedAnimationDriven) ||
        (GetGraphVariableImpl(0, bupdatedAnimationDriven) && bupdatedAnimationDriven) ||
        (GetGraphVariableImpl(7, bupdatedAnimationDriven) && bupdatedAnimationDriven) || GetGraphVariableBool(8))
      StoreMovementDeltaDerivedInfoOnProcess(*AsActor(), ftimeDelta, delta, niprotation);
    Methods(*AsActor())->ModifyMovementDelta(AsActor(), ftimeDelta, delta, niprotation);
    static_cast<NiPoint3 &>(delta) += moveData.TweenerData.Velocity * ftimeDelta;
    niprotation += moveData.TweenerData.RotationSpeed * ftimeDelta;
    if (_mm_cvtss_f32(SqrLengthV(delta)) < fSmallVectorSqrLengthS_Actor * BSTimer_fGlobalTimeMultiplier)
      delta = NiPoint3::ZERO;
    Methods(*AsActor())->ApplyMovementDelta(AsActor(), ftimeDelta, delta, niprotation);
    if (AsActor()->pCurrentProcess) {
      float fanimationSpeed;
      if (ftimeDelta > 0.0f) {
        __m128 direction = _mm_load_ps(&delta.x);
        __m128 squares = SqrLengthV(direction);
        __m128 length = _mm_sqrt_ps(squares);
        __m128 mask = _mm_cmpneq_ps(_mm_setzero_ps(), length);
        squares = _mm_cmpneq_ps(DirectX_g_XMInfinity, length);
        __m128 unit = _mm_div_ps(direction, length);
        unit = _mm_and_ps(unit, mask);
        length = _mm_and_ps(length, squares);
        unit = _mm_and_ps(unit, squares);
        _mm_store_ps(&delta.x, unit);
        fanimationSpeed = _mm_cvtss_f32(length) / ftimeDelta;
      } else {
        fanimationSpeed = 0.0f;
      }
      AIProcess_SetAnimationSpeed(AsActor()->pCurrentProcess, fanimationSpeed);
    }
  }
  return kContinue;
}
