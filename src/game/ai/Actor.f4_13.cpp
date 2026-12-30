// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "shared/BGSDefaultObjectManager.h"
#include "BSTEventSource.h"
#include "ActorState.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"

// @f4 0x140dbe530  game/ai/Actor.cpp:36630
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Actor_ProcessEvent_bhkNonSupportContactEvent {
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class TESObjectREFR;

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();

enum BSEventNotifyControl { kContinue };
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class NiAVObject;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x110 - 0x30];
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *) throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *target) : ptr(target) {
    if (ptr)
      ptr->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) { Attach(rhs.ptr); }
  void Attach(T *object) {
    if (object)
      object->IncRefCount();
    ptr = object;
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class hknpBSWorld;
struct hknpBodyId {
  unsigned value;
};
class bhkNPCollisionObject {
public:
  char collisionData[16];
  NiAVObject *target;
  NiAVObject *GetTarget() const { return target; }
  static bhkNPCollisionObject *Getbhk(const hknpBSWorld *,
                                      const hknpBodyId &) throw();
};
class bhkNonSupportContactEvent {
public:
  hkVector4f m_contactPoint;
  hknpBodyId m_obstacleId;
  const hknpBSWorld *m_pWorld;
};
extern const __m128 hkVector4fComparison_maskToComparison_4_Actor, hkVector4fComparison_maskToComparison_8_Actor, hkVector4fComparison_maskToComparison_16_Actor;
extern float fHk2BSScaleSC_Actor;
inline float MaskedComponent(const __m128 &mask, __m128 v) {
  __m128 a = _mm_and_ps(mask, v);
  __m128 b = _mm_or_ps(_mm_shuffle_ps(a, a, 0x4e), a);
  __m128 c = _mm_or_ps(_mm_shuffle_ps(b, b, 0xb1), b);
  return _mm_cvtss_f32(c);
}
template <class T> class CombatEventT {};
class CombatNonSupportContactEvent
    : public CombatEventT<CombatNonSupportContactEvent> {
public:
  NiPoint3 ContactPoint;
  NiPointer<TESObjectREFR> spObstacle;
  CombatNonSupportContactEvent(const NiPoint3 &direction,
                               NiPointer<TESObjectREFR> ref)
      : ContactPoint(direction.x, direction.y, direction.z), spObstacle(ref) {}
};
class CombatEventSource {
public:
  template <class T> bool Notify(T &event) throw() {
    return NotifyInternal(event);
  }

protected:
  template <class T> bool NotifyInternal(T &) throw();
};
class CombatController : public CombatEventSource {};
class BSTransformDeltaEvent;
class bhkCharacterMoveFinishEvent;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent> {
  char actorData[0x328 - 0x160];
  CombatController *pCombatController;

protected:
  virtual BSEventNotifyControl
  ProcessEvent(const bhkNonSupportContactEvent &,
               BSTEventSource<bhkNonSupportContactEvent> *);
};

// src: PC_PDB_2019 0x140dbe530
BSEventNotifyControl
Actor::ProcessEvent(const bhkNonSupportContactEvent &arEventC,
                    BSTEventSource<bhkNonSupportContactEvent> *) {
  if (pCombatController) {
    const __m128 contact = arEventC.m_contactPoint.m_quad;
    NiPoint3 ContactPoint;
    ContactPoint.x = MaskedComponent(hkVector4fComparison_maskToComparison_4_Actor, contact) * fHk2BSScaleSC_Actor;
    ContactPoint.y = MaskedComponent(hkVector4fComparison_maskToComparison_8_Actor, contact) * fHk2BSScaleSC_Actor;
    ContactPoint.z = MaskedComponent(hkVector4fComparison_maskToComparison_16_Actor, contact) * fHk2BSScaleSC_Actor;
    bhkNPCollisionObject *collision =
        bhkNPCollisionObject::Getbhk(arEventC.m_pWorld, arEventC.m_obstacleId);
    NiAVObject *target = collision ? collision->GetTarget() : 0;
    NiPointer<TESObjectREFR> ref(target ? FindReferenceFor3D(target) : 0);
    const CombatNonSupportContactEvent event(ContactPoint, ref);
    pCombatController->Notify(event);
  }
  BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  TESActionData actionData(ActionInput::Normal, this, defaults.objects[137], 0,
                           ActionInput::Data(0));
  actionData.DoIt();
  return kContinue;
}
}   // namespace ns_Actor_ProcessEvent_bhkNonSupportContactEvent
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
