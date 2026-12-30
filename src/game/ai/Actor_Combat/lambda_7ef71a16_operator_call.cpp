#include "BSFixedString.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "types/BGSAction.h"
#include "enums/ATTACK_STATE_ENUM.h"
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { BSFixedString_ctor(this); }
  ~ActionEventName() throw() { BSFixedString_dtor(this); }
};
class TESIdleForm;

class BGSEquipIndex { public: unsigned index; };
class ActionInput {
public:
  enum ACTIONPRIORITY { Immediate = 0, Queued = 1, Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(BGSEquipIndex index) : u(index.index) {}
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

class BGSDefaultObjectManager : public TESForm {
public:
  BGSAction *pObjectArray[394];
};
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();


extern BSFixedString *BSFixedString_ctor_char(BSFixedString *, const char *);
extern BSFixedString &BSFixedString_operator_assign_2(BSFixedString *, BSFixedString &&);
extern BSFixedString &BSFixedString_operator_assign(BSFixedString *, const BSFixedString &);
extern BSFixedString FixedStrings_strAttackStopEvent;
class TESObjectWEAP {
public:
  struct InstanceData {
    char parameters[0x110];
    unsigned uiFlags;
    bool Releases() const { return (uiFlags & (1u << 15)) != 0; }
    char stats[0x137-0x114];
    signed char eType;
  };
  char components[0x198];
  InstanceData WeaponData;
};
struct WeaponInstance {
  TESObjectWEAP *pObject;
  TESObjectWEAP::InstanceData *spInstanceData;
  __forceinline bool ReleasesAttack() const {
    if (!pObject || (unsigned)(pObject->WeaponData.eType + 1) > 7) return false;
    return spInstanceData ? spInstanceData->Releases() : pObject->WeaponData.Releases();
  }
};
struct ActorCombatMethods {
  void *beforeGet3D[161];
  void *(*Get3D)(Actor *, bool);
  void *beforeUpdate[76];
  void (*UpdateAttack)(Actor *, void *, BGSEquipIndex);
};
inline const ActorCombatMethods &CombatMethods(Actor *actor) {
  return **reinterpret_cast<ActorCombatMethods **>(actor);
}
extern void Actor_SetAttackState(Actor *, BGSEquipIndex, int);
struct lambda_7ef71a16ea91ad4a432ce65b65d322a3 {
  Actor *actor;
  unsigned operator()(int aeAttackState, const WeaponInstance &arWeapon, BGSEquipIndex aEquipIndex) const;
};
// src: PC_PDB_2019 0x140e08330
unsigned lambda_7ef71a16ea91ad4a432ce65b65d322a3::operator()(int aeAttackState,
    const WeaponInstance &arWeapon, BGSEquipIndex aEquipIndex) const {
  switch (aeAttackState) {
  case 9:
  case 10:
  case 15:
  case 16: {
    TESActionData actionData(ActionInput::Normal, actor,
        BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pObjectArray[40], 0, ActionInput::Data(aEquipIndex));
    actionData.DoIt();
    break;
  }
  default: {
    ActionEventName eventString;
    BGSAction *action;
    if (arWeapon.ReleasesAttack()) {
      action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pObjectArray[39];
      BSFixedString release;
      BSFixedString_operator_assign_2(&eventString, static_cast<BSFixedString &&>(*BSFixedString_ctor_char(&release, "attackRelease")));
      BSFixedString_dtor(&release);
    } else {
      action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pObjectArray[53];
      BSFixedString_operator_assign(&eventString, FixedStrings_strAttackStopEvent);
    }
    TESActionData actionData(ActionInput::Queued, actor, action, 0, ActionInput::Data(0.0f));
    BSFixedString_operator_assign(&actionData.AnimEvent, eventString);
    actionData.DoIt();
  }
  }
  Actor_SetAttackState(actor, aEquipIndex, ATTACK_STATE_NONE);
  if ((unsigned)(aeAttackState - 8) <= 3)
    CombatMethods(actor).UpdateAttack(actor, CombatMethods(actor).Get3D(actor, false), aEquipIndex);
  return 1;
}
