#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "BSPathingLocation.h"
#include "TESObjectREFR.h"
#include "shared/BGSDefaultObjectManager.h"
#include "types/BGSAction.h"

class TESIdleForm;

class ActionInput {
public:
  enum ACTIONPRIORITY { Immediate = 0, Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);

public:
  virtual ~ActionInput();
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
  BSFixedString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};

extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

class ActorMediator {
public:
  bool DoAction(BGSActionData &);
};
extern ActorMediator *BSTSingletonSDMBase_pinstanceS_ActorMediator;
extern Actor *pPlayer_2;

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}

  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Set(T *value) {
    if (m_pObject != value) {
      T *old = m_pObject;
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle &handle,
                   NiPointer<TESObjectREFR> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<TESObjectREFR *>(entry.spPointer.m_pObject));
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (static_cast<unsigned>(out.m_pObject->BSHandleRefObject::GetRefCount()) >>
         11) != index) {
      out.Set(0);
    }
  } else
    out.Set(0);
  return out.m_pObject != 0;
}
// GetOccupiedFurniture returns the handle in caller storage passed after the
// process.
extern ObjectHandle *AIProcess_GetCurrentFurniture(const AIProcess *, ObjectHandle *);
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  virtual unsigned GetType() const;
  long uiRefCount;
};

extern const float real_7f7fffff;
class BSPathingGoal {
public:
  float GetZAngle(const NiPoint3 &arLocation, float afOnFailureValue) const;
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float Heading() const { return GetZAngle(Location.Location, real_7f7fffff); }
};

extern unsigned PathingRequestFlyLand_GetClassType();

struct TESIdleForm {
  char actionRecord[0x50];
  BSFixedString animEvent;
};

class PathingRequestFlyLand : public BSPathingRequest {
public:
  char requestState[0x48 - 0x10];
  BSPathingGoal Goal;
  char landingState[0x148 - 0x48 - sizeof(BSPathingGoal)];
  TESIdleForm *pLandAction;
  char approachState[0x164 - 0x150];
  NiPoint3 TargetLocation;
};

template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
      delete p;
  }
  T *operator->() const { return pObject; }
  operator T *() const { return pObject; }
  T *pObject;
};

class ActorMover {
public:
  bool GetCurrentRequest(
      BSTSmartPointer<BSPathingRequest> &aspRetPathingRequest) const;
};

enum FLY_STATE { Grounded = 0, Landing = 4 };
// The shared classes expose the fields. These calls pass the object in their
// first argument.
extern bool Actor_SetFlyState(Actor *, FLY_STATE);
extern ActorMover *Actor_GetCurrentActorMover(const Actor *);
extern bool Actor_IsBeingRiddenBy(const Actor *, Actor *);
extern void Actor_SetupGraphTweener(Actor *, const NiPoint3 &, const NiPoint3 &);
extern void AIProcess_SetupAnimationForSitSleep(AIProcess *, Actor &, TESObjectREFR *);
extern void TESObjectREFR_SetAngleOnReference(TESObjectREFR *, const NiPoint3 &);
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR *, const NiPoint3 &);
extern void VertibirdMenu_OnEndFastTravel();

// The actor arrives first and the Boolean second. Actor has no declaration for
// this method in the shared class.
// src: PC_PDB_2019 0x140dac8e0
void StopFlight(Actor *actor, bool abImmediate) {
  Actor &self = *actor;
  ObjectHandle handle;
  Actor_SetFlyState(&self, abImmediate ? Grounded : Landing);
  BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  TESActionData actionData(ActionInput::Immediate, &self, defaults.objects[78],
                           0, ActionInput::Data(0.0f));
  BSTSmartPointer<BSPathingRequest> sprequest;
  Actor_GetCurrentActorMover(actor)->GetCurrentRequest(sprequest);
  if (sprequest && sprequest->GetType() == PathingRequestFlyLand_GetClassType()) {
    PathingRequestFlyLand *landing =
        static_cast<PathingRequestFlyLand *>(sprequest.pObject);
    if (landing->pLandAction)
      actionData.AnimEvent = landing->pLandAction->animEvent;
    PathingRequestFlyLand *current =
        static_cast<PathingRequestFlyLand *>(sprequest.pObject);
    float heading = (current->Goal.Location.uiClientData & 12) == 4
                        ? current->Goal.Heading()
                        : self.data.Angle.z;
    Actor_SetupGraphTweener(actor, landing->TargetLocation, NiPoint3(0, 0, heading));
    AIProcess *process = self.pCurrentProcess;
    if (process) {
      const ObjectHandle *ref = AIProcess_GetCurrentFurniture(process, &handle);
      NiPointer<TESObjectREFR> spfurniture;
      BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*ref, spfurniture);
      TESObjectREFR *furniture = spfurniture.m_pObject;
      if (furniture) {
        AIProcess_SetupAnimationForSitSleep(process, self, furniture);
        if ((landing->Goal.Location.uiClientData & 12) == 4) {
          TESObjectREFR_SetAngleOnReference(actor, NiPoint3(0, 0, landing->Goal.Heading()));
          TESObjectREFR_SetLocationOnReference(actor, landing->Goal.Location.Location);
        }
      }
    }
  }
  BSTSingletonSDMBase_pinstanceS_ActorMediator->DoAction(actionData);
  if (Actor_IsBeingRiddenBy(actor, pPlayer_2))
    VertibirdMenu_OnEndFastTravel();
}
