// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include <type_traits>
#include "Actor.h"
#include "NiPointer.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiAVObject.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BSInputEventUser.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSAction.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSAttackData.h"
#include "shared/BGSDefaultObjectManager.h"
#include "types/TBO_InstanceData.h"
#include "types/ButtonEvent.h"
#include "types/BGSEquipSlot.h"
#include "types/PlayerControls.h"
#include "enums/INPUT_EVENT_TYPE.h"

// @f4 0x140f42a90  game/ai/movement/PlayerControls.cpp:2775


extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

bool BSInputEnableManager_UserEventEnabled(void* settings, int id);
bool BSInputEnableManager_OtherEventEnabled(void* settings, int id);

class Part
{
public:
    virtual void Unused();
    virtual void Destroy();
    uint32_t refCount;
};

class Sub
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused0A();
    virtual void Unused0B();
    virtual void Unused0C();
    virtual void Unused0D();
    virtual void Unused0E();
    virtual void Unused0F();
    virtual void Unused10();
    virtual bool GetFlag(uint32_t id, uint8_t* value);
};

class EntryBase
{
public:
    virtual void Unused();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Part part;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class Entry : public EntryBase, public Sub
{
public:
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint32_t unk130;
    uint32_t flags;
};

struct Globals
{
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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint32_t limit;
};

extern Globals* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

bool PlayerCamera_GetCameraTarget(void* source, Entry** out);

struct EntryRef
{
    EntryRef() : ptr(0) {}
    ~EntryRef()
    {
        if (ptr) {
            Part* part = &ptr->part;
            if (((uint32_t)_InterlockedExchangeAdd((long*)&part->refCount, -1) - 1 & 0x3ff) == 0)
                part->Destroy();
        }
    }
    Entry* ptr;
};

bool PlayerControls::QAllowChangePOV() const
{
    EntryRef entry;
    uint8_t flag = 0;
    if (!BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0x20))
        return false;
    if (!BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 8))
        return false;
    if (PlayerCamera_GetCameraTarget(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &entry.ptr)) {
        if (!(((entry.ptr->flags >> 14) & 0xf) - 6 & 0xfffffffd))
            return false;
        if (entry.ptr->GetFlag(0x12, &flag) && flag)
            return false;
    }
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->limit > 0)
        return false;
    return true;
}


// @f4 0x140f42fe0  game/ai/movement/PlayerControls.cpp:2420
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace ns_PlayerControls_DoAction {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class ActionQueue;
class TESIdleForm;
class TESAmmo;
enum DEFAULT_OBJECT {
  LeftAttack = 33,
  RightAttack = 37,
  DualAttack = 41,
  Activate = 43,
  LeftPowerAttack = 58,
  RightPowerAttack,
  DualPowerAttack,
  RightSyncAttack = 62,
  Reload = 108,
  Melee = 112,
  FireSingle,
  FireCharge,
  FireChargeHold,
  FireAuto,
  FireEmpty,
  BeginLoopingActivate = 374,
  EndLoopingActivate
};
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *, Data);

public:
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  NiPointer<TESObjectREFR> spRef, spTargetRef;
  BGSAction *pAction;
  ACTIONPRIORITY ePriority;
  Data ActionData;
  void SetTargetRef(TESObjectREFR *);
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
  void ClearAnimEvent();
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *actor, BGSAction *action,
                TESObjectREFR *target, Data data)
      : ActionInput(priority, actor, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *actor, BGSAction *action,
                TESObjectREFR *target, Data data)
      : BGSActionData(priority, actor, action, target, data) {}
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {
    char attackSounds[0x18];
    BGSSoundDescriptorForm *pAttackFailSound;
    char weaponStats[0xe0];
    unsigned uiFlags;
    bool isAutomatic() const { return ((uiFlags >> 3) & 1) != 0; }
    char attackProperties[0x23];
    unsigned char eType;
  };
  struct Data : public InstanceData {};
  char formComponents[0x198 - sizeof(TESForm)];
  Data WeaponData;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = spInstanceData;
    if (instance && !instance->DecRef())
      delete instance;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  T *object() const { return static_cast<T *>(pObject); }
  typename T::InstanceData *instanceData() const {
    return static_cast<typename T::InstanceData *>(spInstanceData);
  }
  BGSObjectInstanceT(TESForm *form, TBO_InstanceData *data) : BGSObjectInstance(form, data) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
class ViewCasterBase {
public:
  ReferenceHandle QActivatePickRef() const;
};
class PlayerCharacter : public Actor {
public:
  void OnPlayerAction(DEFAULT_OBJECT, TESActionData *);
};
extern PlayerCharacter *pPlayer_2;
extern ActorHandle hPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern char const str_empty[];
inline const BSFixedString &BSShaderDataEmptyPath() {
  static BSFixedString empty(str_empty);
  return empty;
}
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void SendHUDMessage_OnPlayerReloaded();
extern float Actor_GetAttackReach(const Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
extern Actor *CombatUtilities_GetFacingTarget(Actor *, float, BGSAttackData *);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle &, NiPointer<TESObjectREFR> &);
class PickReference : public NiPointer<TESObjectREFR> {
public:
  explicit PickReference(const ReferenceHandle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
};
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and result by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

extern bool AIProcess_CurrentlyLoadingWeaponSet(const AIProcess *); // AIProcess::CurrentlyLoadingWeaponSet
extern bool Actor_GetControllingActor_NiPointer(Actor *, NiPointer<Actor> &);
// The small result class uses a caller-supplied return slot between the actor
// and the weapon.
extern BGSEquipIndex *Actor_GetWeaponEquipIndex(const Actor *, BGSEquipIndex *,
                                    const BGSObjectInstanceT<TESObjectWEAP> &);
// The weapon instance is constructed in the second argument, before the
// equipment index.
extern BGSObjectInstanceT<TESObjectWEAP> *
Actor_GetCurrentWeapon(const Actor *, BGSObjectInstanceT<TESObjectWEAP> *, BGSEquipIndex);
// GetCurrentWeapon constructs the nontrivial result in caller-owned storage.
class EquippedWeapon {
  typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
  std::aligned_storage<sizeof(Weapon), __alignof(Weapon)>::type storage;
  Weapon *slot() { return reinterpret_cast<Weapon *>(&storage); }

public:
  EquippedWeapon(const Actor *actor, BGSEquipIndex index) { Actor_GetCurrentWeapon(actor, slot(), index); }
  ~EquippedWeapon() { slot()->~Weapon(); }
  const BGSObjectInstanceT<TESObjectWEAP> &get() const {
    return *reinterpret_cast<const Weapon *>(&storage);
  }
};
extern TESAmmo *Actor_GetCurrentAmmo(const Actor *, BGSEquipIndex);
extern unsigned Actor_GetCurrentAmmoCount(const Actor *, BGSEquipIndex);
extern void BGSAudio_PlayOneShot_BGSSoundDescriptorForm(const BGSSoundDescriptorForm *, unsigned, const NiPoint3 *, NiAVObject *);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
enum DIALOGUE_SUBTYPE : int;
extern void Actor_HeavyBreath(Actor *, DIALOGUE_SUBTYPE, bool);

class PlayerControls {
public:
  char handlers[0x1c0];
  BSTArray<ActorHandle, BSTArrayHeapAllocator> ActionInterestedActorA;
  BSSpinLock ActorArraySpinLock;
  bool DoAction(DEFAULT_OBJECT, ActionInput::ACTIONPRIORITY);
};

// src: PC_PDB_2019 0x140f42fe0
bool PlayerControls::DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority) {
  BGSAction *form = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[aeAction];
  TESObjectREFR *target = 0;
  bool needsWeapon = false, firing = false;
  switch (aeAction) {
  case Reload:
    SendHUDMessage_OnPlayerReloaded();
    break;
  case FireSingle:
  case FireCharge:
  case FireChargeHold:
  case FireAuto:
    firing = true;
    // Firing also needs the equipped weapon and facing target.
  case LeftAttack:
  case RightAttack:
  case DualAttack:
  case LeftPowerAttack:
  case RightPowerAttack:
  case DualPowerAttack:
  case RightSyncAttack:
  case Melee: {
    needsWeapon = true;
    EquippedWeapon equipped(pPlayer_2, BGSEquipIndex_DEFAULT);
    const auto &weapon = equipped.get();
    Actor *player = pPlayer_2;
    target = CombatUtilities_GetFacingTarget(player, Actor_GetAttackReach(player, weapon), 0);
    break;
  }
  case Activate:
  case BeginLoopingActivate:
  case EndLoopingActivate: {
    const PickReference sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
    target = sppickRef;
    break;
  }
  }
  bool result = false;
  BSAutoLock<BSSpinLock> guard(ActorArraySpinLock);
  for (unsigned i = 0; i < ActionInterestedActorA.size; ++i) {
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(static_cast<ActorHandle *>(ActionInterestedActorA.data)[i], spactor);
    const bool ready =
        !spactor || !spactor->pCurrentProcess || !AIProcess_CurrentlyLoadingWeaponSet(spactor->pCurrentProcess);
    TESActionData actionData(aePriority, spactor, form, target, 0.0f);
    bool acted = (!needsWeapon || ready) && actionData.DoIt();
    if (!acted && target && ready) {
      actionData.ClearAnimEvent();
      actionData.uiFlags &= ~3u;
      actionData.SetTargetRef(0);
      actionData.TargetAnimEvent = BSShaderDataEmptyPath();
      acted = actionData.DoIt();
    }
    if (acted && static_cast<ActorHandle *>(ActionInterestedActorA.data)[i] == hPlayer_2) {
      pPlayer_2->OnPlayerAction(aeAction, &actionData);
      result = true;
    } else if (!acted) {
      NiPointer<Actor> spControllingActor;
      if (Actor_GetControllingActor_NiPointer(pPlayer_2, spControllingActor)) {
        BGSEquipIndex weaponEquipIndex;
        Actor_GetWeaponEquipIndex(spControllingActor, &weaponEquipIndex,
                      BGSObjectInstanceT<TESObjectWEAP>(0, 0));
        EquippedWeapon equipped(spControllingActor, weaponEquipIndex);
        const auto &weapon = equipped.get();
        if (firing && ready && weapon.object() && weapon.object()->WeaponData.eType == 9 &&
            !(weapon.instanceData() ? weapon.instanceData()->isAutomatic()
                                    : weapon.object()->WeaponData.isAutomatic())) {
          TESAmmo *ammo = Actor_GetCurrentAmmo(spControllingActor, weaponEquipIndex);
          unsigned count = Actor_GetCurrentAmmoCount(spControllingActor, weaponEquipIndex);
          if (ammo) {
            if (!count)
              DoAction(Reload, ActionInput::Normal);
          } else {
            DoAction(FireEmpty, ActionInput::Normal);
            BGSAudio_PlayOneShot_BGSSoundDescriptorForm(weapon.instanceData() ? weapon.instanceData()->pAttackFailSound
                                                : weapon.object()->WeaponData.pAttackFailSound,
                          0, 0, 0);
          }
        } else {
          Actor *rider = spControllingActor;
          const ActorValueInfo &points = *BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
          if (!(rider->GetActorValue(points) > 0.0f))
            Actor_HeavyBreath(spControllingActor, static_cast<DIALOGUE_SUBTYPE>(110), false);
        }
      }
    }
  }
  return result;
}
}   // namespace ns_PlayerControls_DoAction
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")

// @f4 0x140f43620  game/ai/movement/PlayerControls.cpp:401
namespace ns_PlayerControls_ForceReleaseHeldStateHandlers {

extern unsigned int BSFixedString_QEmptyString_local_static_guard;   // the first-use flags of the empty string below
extern BSFixedString BSFixedString_QEmptyString_empty;  // "empty"; src: PC_PDB_2019 data names
extern const char str_empty[];   // ""
void __cdecl atexit_BSFixedString_QEmptyString_empty();        // destroys it at exit

// The shared empty string, made on first use.
inline const BSFixedString& QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

extern unsigned int UserEvents_QForceRelease_local_static_guard;   // the first-use flags of the name below
extern BSFixedString UserEvents_QForceRelease_ForceReleaseStr;  // ForceReleaseStr ("ForceRelease"); src: PC_PDB_2019 data names
extern const char str_ForceRelease[];   // "ForceRelease"
void __cdecl atexit_UserEvents_QForceRelease_ForceReleaseStr();        // destroys it at exit

// src: modding community (InputEvent, IDEvent, ButtonEvent layouts)
class InputEvent
{
public:
    InputEvent() : eDevice(-1), iDeviceID(0), eEventType(7), pNext(0), uiTimeCode(-1), eHandled(0) {}
    virtual ~InputEvent() {}

    int eDevice;              // 0x08
    int iDeviceID;            // 0x0c
    int eEventType;           // 0x10
    InputEvent* pNext;        // 0x18
    int uiTimeCode;           // 0x20
    int eHandled;             // 0x24
};

class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(QEmptyString()) {}

    BSFixedString strUserEvent;   // 0x28
};

class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : uiIDCode(-1), bDisabled(false), fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = 0; }

    int uiIDCode;             // 0x30
    bool bDisabled;           // 0x34
    float fValue;             // 0x38
    float fHeldDownSecs;      // 0x3c
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;   // guards the held-state handler list

// src: PC_PDB_2019 (PlayerInputHandler, HeldStateHandler); slot 8 takes a button event and slot 11 sets the held state (names assumed)
class PlayerInputHandler
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void OnButtonEvent(const ButtonEvent* apEvent);
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void UpdateHeldStateActive(bool abActive);

    char cHandlerData08[0x18];
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    bool bUnknown20;
    bool bHeldStateActive;   // 0x21
};

// The engine's dynamic array over the shared allocator and base.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T* iterator;
    iterator begin() { return size == 0 ? 0 : static_cast<T*>(Allocator::data); }
    iterator end() { return size == 0 ? 0 : static_cast<T*>(Allocator::data) + size; }
};

// src: PC_PDB_2019 (PlayerControls layout)
class PlayerControls
{
public:
    void ForceReleaseHeldStateHandlers();

    char cControlsData[0x90];
    BSTArray<PlayerInputHandler*> HandlersA;          // 0x90
    BSTArray<HeldStateHandler*> HeldStateHandlersA;   // 0xa8
};

// Releases every held-state handler that is still held.
// src: PC_PDB_2019 0x140f43620
void PlayerControls::ForceReleaseHeldStateHandlers()
{
    ButtonEvent releaseEvent;
    if (!(UserEvents_QForceRelease_local_static_guard & 1))
    {
        UserEvents_QForceRelease_local_static_guard |= 1;
        new (&UserEvents_QForceRelease_ForceReleaseStr) BSFixedString(str_ForceRelease);
        atexit(atexit_UserEvents_QForceRelease_ForceReleaseStr);
    }
    releaseEvent.strUserEvent = UserEvents_QForceRelease_ForceReleaseStr;
    BSAutoReadLock kLock(&nsPlayerControls_HeldStateHandlerArrayLock);
    for (BSTArray<HeldStateHandler*>::iterator it = HeldStateHandlersA.begin(), itEnd = HeldStateHandlersA.end(); it != itEnd; ++it)
    {
        HeldStateHandler* pHandler = *it;
        if (pHandler->bHeldStateActive)
        {
            pHandler->OnButtonEvent(&releaseEvent);
            releaseEvent.eHandled = ::InputEvent::HR_HANDLED_CONTINUE;
            pHandler->UpdateHeldStateActive(false);
            pHandler->bHeldStateActive = false;
        }
    }
}
}   // namespace ns_PlayerControls_ForceReleaseHeldStateHandlers

// @f4 0x140f43d60  game/ai/movement/PlayerControls.cpp:2665
namespace ns_PlayerControls_UnregisterActor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct PlayerControls {
    void PlayerControls_UnregisterActor(const uint32_t* handle);

    uint8_t unk00[0x1c0];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t unk1d4;
    BSSpinLock lock;
};

// Removes handle from the list under the lock.
void PlayerControls::PlayerControls_UnregisterActor(const uint32_t* arHandle) {
    BSAutoLock locker(&lock);
    int32_t found = -1;
    uint32_t count = base.size;
    for (uint32_t i = 0; i < count; ++i) {
        if (found != -1) {
            break;
        }
        if (static_cast<uint32_t*>(allocator.data)[i] == *arHandle) {
            found = i;
        }
    }
    if (found != -1) {
        if (count == 1) {
            if (allocator.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(allocator.data, found, found + 1, count - found - 1, sizeof(uint32_t));
            --base.size;
        }
    }
}
}   // namespace ns_PlayerControls_UnregisterActor

// @f4 0x140f446c0  game/ai/movement/PlayerControls.cpp:421
namespace ns_PlayerControls_NotifyHandlers {
// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class InputEvent
{
public:
    enum HANDLED_RESULT { kUnhandled = 0, kContinue = 1, kStop = 2 };

    virtual ~InputEvent();

    uint32_t eDevice;
    int _DeviceID;
    uint32_t eEventType;   // 0 = button event
    InputEvent* pNext;
    uint32_t uiTimeCode;
    HANDLED_RESULT eHandled;
};


class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void UnknownVirtual10();   // placeholders: slots this function does not use
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();

    void HandleInputEvent(const InputEvent* apEvent);

    bool bInputEventHandlingEnabled;   // name is a guess
};

class PlayerInputHandler : public BSInputEventUser
{
public:
    virtual void UnknownVirtual48();   // placeholder: not used here

    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    virtual void UpdateHeldStateActive(const ButtonEvent* apEvent);   // name is a guess
    virtual void SetHeldStateActive(bool abFlag);                     // name is a guess

    bool bHeldStateActive;      // name is a guess
    bool bTriggerReleaseEvent;  // name is a guess
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

// The game's free Find helper (out-of-line copies such as 0x1409eec70): index of the first slot equal to arItem, or -1.
template <class T, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& arArray, const U& arItem)
{
    uint32_t uiIndex = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.size && uiIndex == uint32_t(-1); ++i)
    {
        if (arArray.GetData()[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

class MovementHandler;
class LookHandler;
class SprintHandler;
class ReadyWeaponHandler;
class AutoMoveHandler;
class ToggleRunHandler;
class ActivateHandler;
class JumpHandler;
class AttackBlockHandler;
class RunHandler;
class SneakHandler;
class TogglePOVHandler;
class MeleeThrowHandler;
class GrabRotationHandler;
class PlayerControls
{
public:
protected:
    void NotifyHandlers(InputEvent const* apEvent);
public:

    uint64_t uiUnknown00;   // base classes and Data, not used here
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
    BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator> HandlersA;
    BSTArray<HeldStateHandler*, BSTArrayHeapAllocator> HeldStateHandlersA;
    uint32_t uiTopGraphPoint[3];   // real arrays in the source (pdb layout)
    float pfGraphPointsA[3][10][2];
    uint32_t uiUnknown1BC;  // padding
    uint64_t uiUnknown1C0;  // ActionInterestedActorA, not used here
    uint64_t uiUnknown1C8;
    uint64_t uiUnknown1D0;
    BSSpinLock ActorArraySpinLock;
    MovementHandler* pMovementHandler;
    LookHandler* pLookHandler;
    SprintHandler* pSprintHandler;
    ReadyWeaponHandler* pReadyWeaponHandler;
    AutoMoveHandler* pAutoMoveHandler;
    ToggleRunHandler* pToggleRunHandler;
    ActivateHandler* pActivateHandler;
    JumpHandler* pJumpHandler;
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    SneakHandler* pSneakHandler;
    TogglePOVHandler* pTogglePOVHandler;
    MeleeThrowHandler* pMeleeThrowHandler;
    GrabRotationHandler* pGrabRotationHandler;
    bool bNotifyingHandlers;
    bool bBlockPlayerInput;
    float CameraAutoRotationX;
    float CameraAutoRotationY;
};

extern BSReadWriteLock nsPlayerControls_HandlerArrayLock;   // lock over the handler list (file-static in the source)
extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;   // lock over the held-state handler list (file-static in the source)

// src: PC_PDB_2019 0x140f446c0
void PlayerControls::NotifyHandlers(InputEvent const* apEvent)
{
    MemoryContextScope kContext(0x66);
    bNotifyingHandlers = true;
    nsPlayerControls_HandlerArrayLock.LockForRead();
    for (BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>::iterator it = HandlersA.begin();
         apEvent->eHandled != InputEvent::kStop && it != HandlersA.end(); ++it)
    {
        (*it)->HandleInputEvent(apEvent);
        if ((*it)->ShouldHandleEvent(apEvent) && apEvent->eEventType == IET_BUTTON)
        {
            nsPlayerControls_HeldStateHandlerArrayLock.LockForRead();
            if (Find(HeldStateHandlersA, *it) != uint32_t(-1))
            {
                static_cast<HeldStateHandler*>(*it)->UpdateHeldStateActive(reinterpret_cast<const ButtonEvent*>(apEvent));
                static_cast<HeldStateHandler*>(*it)->bTriggerReleaseEvent = false;
            }
            nsPlayerControls_HeldStateHandlerArrayLock.UnlockRead();
        }
    }
    bNotifyingHandlers = false;
    nsPlayerControls_HandlerArrayLock.UnlockRead();
}
}   // namespace ns_PlayerControls_NotifyHandlers

// @f4 0x140f44b50  game/ai/movement/PlayerControls.cpp:607
namespace ns_PlayerControls_GetControllerOutput {
// Movement output for one frame (PC_PDB_2019 layout).
struct MovementData
{
    NiPoint3A MovementRotation;   // 0x00
    NiPoint3A RotationSpeed;      // 0x10
    float fMovementSpeed;         // 0x20
};

struct PlayerControlsMovementData : public MovementData
{
    NiPoint3A TargetAngle_WS;   // 0x30
};

class TESCamera;


class BSIntrusiveRefCounted
{
public:
    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }
    long iRefCount;   // 0x00
};

class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
public:
    TESCamera* pCamera;   // 0x18
    unsigned int uiID;    // 0x20
};

class ThirdPersonState : public TESCameraState
{
public:
    unsigned char unknown_0028[0xf4 - 0x28];   // 0x28: not needed here
    float fCurrentYaw;                          // 0xf4
};

// Reference policy of BSTSmartPointer: the object counts its own references.
template <class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject) { if (apObject->DecRef() == 0) delete apObject; }
};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { if (arOther.pPtr) RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { if (pPtr) RefManager<T>::Release(pPtr); }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;   // 0x00
};

class NiNode;
class TESCamera
{
public:
    virtual ~TESCamera();
    float RotationInput[2];     // 0x08
    float TranslationInput[3];  // 0x10
    float fZoomInput;           // 0x1c
    NiNode* spCameraRoot;         // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
    bool bEnabled;              // 0x30
    BSTSmartPointer<TESCameraState> QCameraState() const { return spCurrentState; }
};

class PlayerCamera : public TESCamera
{
public:
    // The third-person family of camera states starts at ID 8.
    bool IsInThirdPerson() const { return spCurrentState.pPtr ? spCurrentState.pPtr->uiID >= 8 : false; }
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // PlayerCamera singleton (pinstanceS)

// The movement-state interface inside Actor (at ActorState): only the slot called here is named.
class ActorMovementStateSlots
{
public:
    virtual void unresolved_vfunc_0();
    virtual unsigned int DoGetNumericID();
    virtual void DoGetPathingLocation(void* apLocation);
    virtual void DoGetLocation(NiPoint3& arLocation);
    virtual void DoGetEulerAngles(NiPoint3& arAngles);
};

// Actor's own virtual table up to ShouldPivotToFaceCamera; the shared Actor.h declares no virtual functions.
class ActorSlots
{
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
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual void unresolved_vfunc_275();
    virtual void unresolved_vfunc_276();
    virtual bool ShouldPivotToFaceCamera();   // +0x8a8
};

class IMovementPlayerControls
{
public:
    virtual ~IMovementPlayerControls();
    virtual void GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData) = 0;
};

// The part of PlayerControls in front of its IMovementPlayerControls base (0x30 bytes: the input receiver and four event sinks).
class PlayerControlsHeader
{
public:
    virtual void unresolved_vfunc_0();
    void* unknown_08[5];   // 0x08
};

class PlayerControls : public PlayerControlsHeader, public IMovementPlayerControls
{
protected:
    virtual void GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData);
private:
    void CalculateCameraLockedMovement(const Actor& arActor, PlayerControlsMovementData& arData);
    void CalculateScreenSpaceMovement(const Actor& arActor, PlayerControlsMovementData& arData);
};

void BSWrap(float& arValue, float afMin, float afMax);
TESForm* TESForm_GetFormByNumericID(unsigned int aiFormID);          // TESForm::GetFormByNumericID
bool Actor_UseScreenSpaceMovement(const Actor* apActor);               // Actor::UseScreenSpaceMovement
unsigned char Actor_GetMobilityCrippled(const Actor* apActor);      // Actor::GetMobilityCrippled
extern const float real_40490fdb;   // upper bound of the wrapped yaw
extern const float real_c0490fdb;   // lower bound of the wrapped yaw
extern float fPlayerMobilityOneLegCrippledSpeedMult_uValue_str;         // speed multiplier with one crippled leg
extern float fPlayerMobilityBothLegsCrippledSpeedMult_uValue_str;         // speed multiplier with both legs crippled

// src: PC_PDB_2019 0x140f44b50
void PlayerControls::GetControllerOutput(unsigned int aeNumericID, PlayerControlsMovementData& arNormalizedOutputData)
{
    TESForm* pForm = TESForm_GetFormByNumericID(aeNumericID);
    Actor* pActor = pForm ? (pForm->cFormType == 0x41 ? static_cast<Actor*>(pForm) : 0) : 0;
    if (pActor)
    {
        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsInThirdPerson() && Actor_UseScreenSpaceMovement(pActor))
        {
            CalculateScreenSpaceMovement(*pActor, arNormalizedOutputData);
        }
        else
        {
            CalculateCameraLockedMovement(*pActor, arNormalizedOutputData);
            if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->IsInThirdPerson() && reinterpret_cast<ActorSlots*>(pActor)->ShouldPivotToFaceCamera())
            {
                // Turn the movement by the difference between the camera yaw and the actor's heading.
                NiPoint3 currentOrientation_WS;
                reinterpret_cast<ActorMovementStateSlots*>(static_cast<ActorState*>(pActor))->DoGetEulerAngles(currentOrientation_WS);
                ThirdPersonState* pThirdPerson;
                {
                    BSTSmartPointer<TESCameraState> spState(BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraState());
                    pThirdPerson = spState ? static_cast<ThirdPersonState*>(spState.get()) : 0;
                }
                float fCameraYaw = pThirdPerson->fCurrentYaw;
                float fWrapMax = real_40490fdb;
                float fWrapMin = real_c0490fdb;
                float& rfAngle = arNormalizedOutputData.MovementRotation.z;
                rfAngle += fCameraYaw - currentOrientation_WS.z;
                BSWrap(rfAngle, fWrapMin, fWrapMax);
            }
        }

        // Crippled legs slow the actor down.
        unsigned char eMobilityCrippled = Actor_GetMobilityCrippled(pActor);
        if (eMobilityCrippled)
        {
            float fSpeedMultiplier = eMobilityCrippled == 1 ? fPlayerMobilityOneLegCrippledSpeedMult_uValue_str : fPlayerMobilityBothLegsCrippledSpeedMult_uValue_str;
            arNormalizedOutputData.fMovementSpeed *= fSpeedMultiplier;
        }
    }
}
}   // namespace ns_PlayerControls_GetControllerOutput

// @f4 0x140f44cc0  game/ai/movement/PlayerControls.cpp:2526
namespace ns_PlayerControls_RegisterHandlers {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct MemoryAutoTag {
    uint32_t prev;
    __forceinline MemoryAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    __forceinline ~MemoryAutoTag() {
        etMemContextS = prev;
    }
};

class MemoryManager {
protected:
    static void UpdateInitState(char* instanceBuf, unsigned int* initState);
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
    static __forceinline MemoryManager* GetSingleton();
};

extern "C" char MemoryManager_Instance_cbuffer[1];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

__forceinline MemoryManager* MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

static __forceinline void* MemoryManager_Alloc(size_t size) {
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
}

struct PlayerControlsData {
    uint8_t unk00[0x4c];
};

class BSInputEventUser {
public:
    bool InputEventHandlingEnabled;

    virtual ~BSInputEventUser();
    __forceinline BSInputEventUser(bool enabled) : InputEventHandlingEnabled(enabled) {}

    static __forceinline void* operator new(size_t size) {
        return MemoryManager_Alloc(size);
    }
    static __forceinline void operator delete(void*) {}
};

class PlayerInputHandler : public BSInputEventUser {
public:
    PlayerControlsData& rData;
    bool InQuickContainer;

    __forceinline PlayerInputHandler(PlayerControlsData& data)
        : BSInputEventUser(true), rData(data), InQuickContainer(false) {}
};

class HeldStateHandler : public PlayerInputHandler {
public:
    bool bHeldStateActive;
    bool bTriggerReleaseEvent;

    __forceinline HeldStateHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bHeldStateActive(false), bTriggerReleaseEvent(false) {}
};

struct MovementHandler : public PlayerInputHandler {
    virtual ~MovementHandler();
    __forceinline MovementHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct LookHandler : public PlayerInputHandler {
    float fThumbstickMaxedSec;
    virtual ~LookHandler();
    __forceinline LookHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), fThumbstickMaxedSec(0.0f) {}
};

struct SprintHandler : public HeldStateHandler {
    virtual ~SprintHandler();
    __forceinline SprintHandler(PlayerControlsData& data) : HeldStateHandler(data) {}
};

struct ReadyWeaponHandler : public PlayerInputHandler {
    bool bActionTaken;
    virtual ~ReadyWeaponHandler();
    __forceinline ReadyWeaponHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bActionTaken(false) {}
};

struct AutoMoveHandler : public PlayerInputHandler {
    virtual ~AutoMoveHandler();
    __forceinline AutoMoveHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct ToggleRunHandler : public PlayerInputHandler {
    virtual ~ToggleRunHandler();
    __forceinline ToggleRunHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct BSTSmartPointer {
    void* pObject;
    __forceinline BSTSmartPointer() : pObject(0) {}
};

struct ActivateHandler : public HeldStateHandler {
    BSTSmartPointer spInputLayer;
    bool bPressRegistered;
    bool bButtonHoldDebounceGrab;
    bool bButtonHoldDebounceExitPowerArmor;
    bool bHeldButtonActionSuccess;
    bool bProcessingLoopingActivate;
    virtual ~ActivateHandler();
    __forceinline ActivateHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          spInputLayer() {
        bPressRegistered = false;
        bButtonHoldDebounceGrab = false;
        bButtonHoldDebounceExitPowerArmor = false;
        bHeldButtonActionSuccess = false;
        bProcessingLoopingActivate = false;
    }
};

struct JumpHandler : public PlayerInputHandler {
    bool bDebounceAlternateExit;
    virtual ~JumpHandler();
    __forceinline JumpHandler(PlayerControlsData& data)
        : PlayerInputHandler(data), bDebounceAlternateExit(false) {}
};

struct AttackBlockHandler : public HeldStateHandler {
    uint8_t unk28[0x58];
    AttackBlockHandler(PlayerControlsData& data);
};

struct RunHandler : public HeldStateHandler {
    bool buttonPressed;
    virtual ~RunHandler();
    __forceinline RunHandler(PlayerControlsData& data)
        : HeldStateHandler(data), buttonPressed(false) {}
};

struct SneakHandler : public PlayerInputHandler {
    virtual ~SneakHandler();
    __forceinline SneakHandler(PlayerControlsData& data) : PlayerInputHandler(data) {}
};

struct TogglePOVHandler : public HeldStateHandler {
    BSTSmartPointer spInputLayer;
    bool bPressRegistered;
    bool NearbyWorkshop;
    virtual ~TogglePOVHandler();
    __forceinline TogglePOVHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          spInputLayer() {
        bPressRegistered = false;
        NearbyWorkshop = false;
    }
};

struct MeleeThrowHandler : public HeldStateHandler {
    bool bButtonHoldDebounce;
    bool bPressRegistered;
    bool bQueueThrow;
    virtual ~MeleeThrowHandler();
    __forceinline MeleeThrowHandler(PlayerControlsData& data)
        : HeldStateHandler(data),
          bButtonHoldDebounce(false),
          bPressRegistered(false),
          bQueueThrow(false) {}
};

struct GrabRotationHandler : public HeldStateHandler {
    unsigned char ucCurrentGrabRotAxis;
    virtual ~GrabRotationHandler();
    __forceinline GrabRotationHandler(PlayerControlsData& data)
        : HeldStateHandler(data), ucCurrentGrabRotAxis(0) {}
};

class PlayerControls {
public:
    uint8_t unk00[0x44];
    PlayerControlsData Data;
    uint8_t unk90[0x150];
    MovementHandler* pMovementHandler;
    LookHandler* pLookHandler;
    SprintHandler* pSprintHandler;
    ReadyWeaponHandler* pReadyWeaponHandler;
    AutoMoveHandler* pAutoMoveHandler;
    ToggleRunHandler* pToggleRunHandler;
    ActivateHandler* pActivateHandler;
    JumpHandler* pJumpHandler;
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    SneakHandler* pSneakHandler;
    TogglePOVHandler* pTogglePOVHandler;
    MeleeThrowHandler* pMeleeThrowHandler;
    GrabRotationHandler* pGrabRotationHandler;

private:
    void RegisterHandlers();
    void RegisterHandler(PlayerInputHandler* handler, bool held);
};

// src: PC_PDB_2019 0x140f44cc0
void PlayerControls::RegisterHandlers() {
    MemoryAutoTag tag(0x56);
    pMovementHandler = new MovementHandler(Data);
    pLookHandler = new LookHandler(Data);
    pSprintHandler = new SprintHandler(Data);
    pReadyWeaponHandler = new ReadyWeaponHandler(Data);
    pAutoMoveHandler = new AutoMoveHandler(Data);
    pToggleRunHandler = new ToggleRunHandler(Data);
    pActivateHandler = new ActivateHandler(Data);
    pJumpHandler = new JumpHandler(Data);
    pAttackHandler = new AttackBlockHandler(Data);
    pRunHandler = new RunHandler(Data);
    pSneakHandler = new SneakHandler(Data);
    pTogglePOVHandler = new TogglePOVHandler(Data);
    pMeleeThrowHandler = new MeleeThrowHandler(Data);
    pGrabRotationHandler = new GrabRotationHandler(Data);

    RegisterHandler(pMovementHandler, false);
    RegisterHandler(pLookHandler, false);
    RegisterHandler(pReadyWeaponHandler, false);
    RegisterHandler(pAutoMoveHandler, false);
    RegisterHandler(pToggleRunHandler, false);
    RegisterHandler(pActivateHandler, true);
    RegisterHandler(pJumpHandler, false);
    RegisterHandler(pSprintHandler, true);
    RegisterHandler(pGrabRotationHandler, true);
    RegisterHandler(pAttackHandler, true);
    RegisterHandler(pRunHandler, true);
    RegisterHandler(pSneakHandler, false);
    RegisterHandler(pTogglePOVHandler, true);
    RegisterHandler(pMeleeThrowHandler, true);
}
}   // namespace ns_PlayerControls_RegisterHandlers

// @f4 0x140f45760  game/ai/movement/PlayerControls.cpp:2633
namespace ns_PlayerControls_UnregisterHandler {

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

// The engine's dynamic array over the shared allocator and base.  src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    template <class K>
    uint32_t GetItemIndex(const K& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (PlayerInputHandler, HeldStateHandler)
class PlayerInputHandler
{
public:
    virtual ~PlayerInputHandler();
};

class HeldStateHandler : public PlayerInputHandler
{
};

extern BSReadWriteLock nsPlayerControls_HandlerArrayLock;   // guards the handler list
extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;   // guards the held-state handler list

// src: PC_PDB_2019 (PlayerControls layout)
class PlayerControls
{
private:
    void UnregisterHandler(PlayerInputHandler* apHandler);

public:
    char cControlsData[0x90];
    BSTArray<PlayerInputHandler*> HandlersA;               // 0x90
    BSTArray<HeldStateHandler*> HeldStateHandlersA;        // 0xa8
};

// Removes an input handler from the handler lists it is in.
// src: PC_PDB_2019 0x140f45760
void PlayerControls::UnregisterHandler(PlayerInputHandler* apHandler)
{
    const uint32_t uiIndex = HandlersA.GetItemIndex(apHandler);
    const uint32_t uiHeldIndex = HeldStateHandlersA.GetItemIndex(apHandler);
    if (uiIndex != (uint32_t)-1)
    {
        BSAutoWriteLock kLock(&nsPlayerControls_HandlerArrayLock);
        HandlersA.RemoveFast(uiIndex);
    }
    if (uiHeldIndex != (uint32_t)-1)
    {
        BSAutoWriteLock kLock(&nsPlayerControls_HeldStateHandlerArrayLock);
        HeldStateHandlersA.RemoveFast(uiHeldIndex);
    }
}
}   // namespace ns_PlayerControls_UnregisterHandler

// @f4 0x140f46280  game/ai/movement/PlayerControls.cpp:1507
namespace ns_PlayerControls_lambda_3d28f62d_operator_call {
// src: PC_PDB_2019 0x140f46280


// Raised when a tutorial message is shown.
class TutorialEvent {
public:
    TutorialEvent(const BSFixedString& aText) : text(aText), target(0) {}

    BSFixedString text;      // +0x00
    uintptr_t target;        // +0x08
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& event);
};

enum GUN_STATE : int {
    GUN_STATE_IRONSIGHTS = 6
};

enum DEFAULT_OBJECT : int {
    DEFAULT_OBJECT_ATTACK = 0x21
};

namespace ActionInput {
enum ACTIONPRIORITY : int {
    PRIORITY_NORMAL = 2
};
}

class Actor {
public:
    bool ChangeGunState(GUN_STATE state);

    uint8_t unknown000[0x134];
    uint32_t flags;          // +0x134, bit 4: in iron sights
};

class PlayerCharacter : public Actor {
public:
    bool CanEnterIronSights();
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT object, ActionInput::ACTIONPRIORITY priority);
};

// What the game loads so the interface can raise tutorial events.
class UI {
public:
    uint8_t unknown000[0x120];
    BSTEventSource<TutorialEvent> tutorialEvents;   // +0x120
};

// The pending power-attack delays of a weapon.
struct PowerAttackDelayState {
    uint8_t unknown000[0x38];
    int32_t initialized;                                            // +0x38
    const SettingT<INISettingCollection>* initialDelay;             // +0x40
    const SettingT<INISettingCollection>* subsequentDelay;          // +0x48
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern PlayerCharacter* pPlayer_2;

extern SettingT<INISettingCollection> fInitialPowerAttackDelay_G;
extern SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G;

// The handler that toggles iron sights and arms the power-attack delays.
struct PlayerControlsActionHandler {
    bool* pCondition;                        // +0x00
    PowerAttackDelayState* pDelayState;      // +0x08

    void operator()();
};

void PlayerControlsActionHandler::operator()()
{
    if (*pCondition) {
        if (pPlayer_2->CanEnterIronSights()) {
            if (pPlayer_2->ChangeGunState(GUN_STATE_IRONSIGHTS)) {
                BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->tutorialEvents.Notify(TutorialEvent(BSFixedString("IronSightsEntered")));
            }
        }
    } else {
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(DEFAULT_OBJECT_ATTACK, ActionInput::PRIORITY_NORMAL);
        const bool inIronSights = (pPlayer_2->flags >> 4) & 1;
        if (!inIronSights) {
            if (!pDelayState->initialized) {
                pDelayState->initialDelay = &fInitialPowerAttackDelay_G;
                pDelayState->subsequentDelay = &fSubsequentPowerAttackDelay_G;
                pDelayState->initialized = 1;
            }
        }
    }
}
}   // namespace ns_PlayerControls_lambda_3d28f62d_operator_call

// @f4 0x140f46390  game/ai/movement/PlayerControls.cpp:2334
namespace ns_PlayerControls_lambda_77ee99e2_operator_call {
// src: PDB 1.10.155
struct TESObjectWEAP;

class TBO_InstanceData
{
public:
	virtual void FUN_dtr_TBO_InstanceData(int a_delete);  // vtable slot 0

	volatile long refCount;  // 08
};

// src: PDB 1.10.155
struct BGSObjectInstance
{
	BGSObjectInstance() {}
	BGSObjectInstance(TESObjectWEAP* a_object, TBO_InstanceData* a_instance);
	BGSObjectInstance(const BGSObjectInstance& a_other);
	~BGSObjectInstance();
	BGSObjectInstance& operator=(const BGSObjectInstance& a_other);

	TESObjectWEAP* pObject;            // 00
	TBO_InstanceData* spInstanceData;  // 08
};

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* a_this, TESObjectWEAP* a_object, TBO_InstanceData* a_instance);
void BGSObjectInstance_ctor(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);
BGSObjectInstance* BGSObjectInstance_operator_assign(BGSObjectInstance* a_this, const BGSObjectInstance* a_other);

inline BGSObjectInstance::BGSObjectInstance(TESObjectWEAP* a_object, TBO_InstanceData* a_instance)
{
	BGSObjectInstance_ctor_TESForm(this, a_object, a_instance);
}

inline BGSObjectInstance::BGSObjectInstance(const BGSObjectInstance& a_other)
{
	BGSObjectInstance_ctor(this, &a_other);
}

inline BGSObjectInstance::~BGSObjectInstance()
{
	TBO_InstanceData* data = spInstanceData;
	if (data != nullptr && _InterlockedDecrement(&data->refCount) == 0)
		data->FUN_dtr_TBO_InstanceData(1);
}

inline BGSObjectInstance& BGSObjectInstance::operator=(const BGSObjectInstance& a_other)
{
	BGSObjectInstance_operator_assign(this, &a_other);
	return *this;
}

// src: PDB 1.10.155
struct EquippedWeapon
{
	BGSObjectInstance item;  // 00
	BGSEquipSlot* equipSlot;         // 10
	void* data;              // 20
};

// src: PDB 1.10.155 (TESObjectWEAP::InstanceData::eType)
struct TESObjectWEAP
{
	unsigned char unk000[0x2CF];
	unsigned char eType;
};

// src: PC_PDB_2019 0x140f46390
struct ThrowWeaponCapture
{
	BGSObjectInstance* thrownWeapon;  // 00
};

// src: PC_PDB_2019 0x140f46390
unsigned int PlayerControls_lambda_77ee99e2_operator_call(ThrowWeaponCapture* a_self, const EquippedWeapon& arEquippedWeapon)
{
	unsigned int result = 0;
	unsigned char type = arEquippedWeapon.item.pObject->eType;
	*a_self->thrownWeapon = (unsigned char)(type - 10) <= 1
		? BGSObjectInstance(arEquippedWeapon.item)
		: BGSObjectInstance(nullptr, nullptr);
	result = a_self->thrownWeapon->pObject == nullptr;
	return result;
}
}   // namespace ns_PlayerControls_lambda_77ee99e2_operator_call

// @f4 0x140f4baf0  game/ai/movement/PlayerControls.cpp:1172
namespace ns_AttackBlockHandler_PerFrameUpdate {
struct Event;
struct AttackBlockHandler;
struct BSFixedString;

struct TBO_InstanceData
{
    virtual void unk00(int flags);

    long uiRefCount;
};

struct HandleGuard
{
    void* object;
    TBO_InstanceData* owner;

    ~HandleGuard()
    {
        TBO_InstanceData* held = owner;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0)
            held->unk00(1);
    }
};

struct BSFixedString
{
    void* pData;
};

struct Event
{
    void* vtable;
    int32_t field08;
    int32_t field0c;
    int32_t field10;
    uint64_t field18;
    uint32_t field20;
    int32_t field24;
    BSFixedString name;
    int32_t field30;
    uint8_t field34;
    uint64_t field38;
};

struct AttackBlockHandler
{
    virtual void unk00();
    virtual bool ShouldHandleEvent(Event* event);

    uint8_t unknown08[0x48];
    float fAttackTimer;
    uint8_t unknown54[0x20];
    uint8_t bRightAttackQueued;
    uint8_t bRightAttackPrevFrame;
    uint8_t bSetAttackTimer;
    uint8_t bCheckPostMeleeActions;
    uint8_t bCheckPostThrowActions;
};

extern void* pPlayer_2;
extern uint32_t BGSEquipIndex_DEFAULT;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char str_empty;
extern char atexit_BSFixedString_QEmptyString_empty;

extern "C" {
extern char IDEvent_vftable[];
extern char ButtonEvent_vftable[];

void AttackBlockHandler_UpdateAttackTimer(AttackBlockHandler* object);
void Actor_GetEquippedItem(void* context, HandleGuard* handle, uint32_t mode);
bool Actor_GetGraphSprinting(void* context);
uint16_t BGSEquipType_GetEquipTypeID(void* object);
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);
void atexit_atonexit(char* data);
uint64_t UserEvents_QPrimaryAttack();
void BSFixedString_operator_assign(BSFixedString* name, uint64_t eventId);
void AttackBlockHandler_DoRightAttack(AttackBlockHandler* object);
void BSFixedString_dtor(BSFixedString* string);
uint8_t Actor_IsMeleeAttacking(void* context);
uint8_t AttackBlockHandler_IsPlayerThrowingWeapon(AttackBlockHandler* object);
}

void AttackBlockHandler_PerFrameUpdate(AttackBlockHandler* object)
{
    object->bRightAttackPrevFrame = 0;
    AttackBlockHandler_UpdateAttackTimer(object);

    HandleGuard rightHandObject;
    Actor_GetEquippedItem(pPlayer_2, &rightHandObject, BGSEquipIndex_DEFAULT);

    int invalidIndex = -1;
    if (object->bRightAttackQueued && 0.0f >= object->fAttackTimer)
    {
        if (!Actor_GetGraphSprinting(pPlayer_2) || BGSEquipType_GetEquipTypeID(rightHandObject.object) != 9)
        {
            Event attackEvent;
            void* ideVtable = &IDEvent_vftable;
            uint64_t zero = 0;
            attackEvent.vtable = ideVtable;
            attackEvent.field08 = invalidIndex;
            attackEvent.field0c = static_cast<int32_t>(zero);
            attackEvent.field10 = 7;
            attackEvent.field18 = zero;
            attackEvent.field20 = 0xFFFFFFFFu;
            attackEvent.field24 = static_cast<int32_t>(zero);

            uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
            if ((flags & 1) == 0)
            {
                BSFixedString_QEmptyString_local_static_guard = flags | 1;
                BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
                atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
            }
            BSFixedString_ctor_2(&attackEvent.name, &BSFixedString_QEmptyString_empty);

            void* buttonVtable = &ButtonEvent_vftable;
            attackEvent.field30 = invalidIndex;
            attackEvent.vtable = buttonVtable;
            attackEvent.field34 = static_cast<uint8_t>(zero);
            attackEvent.field38 = zero;
            attackEvent.field10 = static_cast<int32_t>(zero);

            uint64_t eventId = UserEvents_QPrimaryAttack();
            BSFixedString_operator_assign(&attackEvent.name, eventId);
            if (object->ShouldHandleEvent(&attackEvent))
                AttackBlockHandler_DoRightAttack(object);
            object->bRightAttackQueued = 0;
            BSFixedString_dtor(&attackEvent.name);
        }
    }

    object->bCheckPostMeleeActions = Actor_IsMeleeAttacking(pPlayer_2);
    object->bCheckPostThrowActions = AttackBlockHandler_IsPlayerThrowingWeapon(object);
}
}   // namespace ns_AttackBlockHandler_PerFrameUpdate

// @f4 0x140f4bd00  game/ai/movement/PlayerControls.cpp:1239
namespace ns_AttackBlockHandler_PerformDualAttackCheck {
struct TBO_InstanceData
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;
};

struct Item
{
    void* handle;
};

struct Result
{
    ~Result() throw()
    {
        TBO_InstanceData* o = owner;
        if (o && _InterlockedDecrement(&o->refCount) == 0)
            o->Destroy(1);
    }
    Item* item;
    TBO_InstanceData* owner;
};

extern void* pPlayer_2;

Item** Actor_GetEquippedItem(void* manager, Result* out, int flag);
int16_t BGSEquipType_GetEquipTypeID(Item* item);
bool Actor_GetCanDualCast(void* manager);

class AttackBlockHandler
{
public:
    bool AttackBlockHandler_PerformDualAttackCheck();

    char pad00[0x28];
    void* uiDualAttackStartTime;      // 0x28
};

bool AttackBlockHandler::AttackBlockHandler_PerformDualAttackCheck()
{
    int a;
    {
        Result first;
        a = BGSEquipType_GetEquipTypeID(*Actor_GetEquippedItem(pPlayer_2, &first, 1));
    }
    int b;
    {
        Result second;
        b = BGSEquipType_GetEquipTypeID(*Actor_GetEquippedItem(pPlayer_2, &second, 0));
    }
    if (Actor_GetCanDualCast(pPlayer_2) || ((uint32_t)(a + 1) <= 7 && (uint32_t)(b + 1) <= 7) || uiDualAttackStartTime)
        return true;
    return false;
}
}   // namespace ns_AttackBlockHandler_PerformDualAttackCheck

// @f4 0x142ab0470  game/ai/movement/PlayerControls.cpp:135
namespace ns_init_bForceFirstPersonLerpGraph_G {
// src: PC_PDB_2019 0x142ab0470: bForceFirstPersonLerpGraph_G. One definition, two functions: its dynamic initializer 0x142ab0470 and its atexit
// destructor 0x142be5a20.
SettingT<INISettingCollection> bForceFirstPersonLerpGraph_G("bForceFirstPersonLerpGraph:Controls", false);
}   // namespace ns_init_bForceFirstPersonLerpGraph_G

// @f4 0x142ab04d0  game/ai/movement/PlayerControls.cpp:91
namespace ns_init_bGamePadRumble_G {
// src: PC_PDB_2019 0x142ab04d0: bGamePadRumble_G. One definition, two functions: its dynamic initializer 0x142ab04d0 and its atexit
// destructor 0x142be5a60.
SettingT<INIPrefSettingCollection> bGamePadRumble_G("bGamePadRumble:Controls", true);
}   // namespace ns_init_bGamePadRumble_G

// @f4 0x142ab0530  game/ai/movement/PlayerControls.cpp:92
namespace ns_init_bInvertYValues_G {
// src: PC_PDB_2019 0x142ab0530: bInvertYValues_G. One definition, two functions: its dynamic initializer 0x142ab0530 and its atexit
// destructor 0x142be5aa0.
SettingT<INIPrefSettingCollection> bInvertYValues_G("bInvertYValues:Controls", false);
}   // namespace ns_init_bInvertYValues_G

// @f4 0x142ab0600  game/ai/movement/PlayerControls.cpp:150
namespace ns_init_fAttackQueueThresholdSec {
// src: PC_PDB_2019 0x142ab0600: fAttackQueueThresholdSec. One definition, two functions: its dynamic initializer 0x142ab0600 and its atexit
// destructor 0x142be5c10.
SettingT<INISettingCollection> fAttackQueueThresholdSec("fAttackQueueThresholdSec:Controls", 0.1667f);
}   // namespace ns_init_fAttackQueueThresholdSec

// @f4 0x142ab1600  game/ai/movement/PlayerControls.cpp:452
namespace ns_init_uPlayerControlScheme {
// src: PC_PDB_2019 0x142ab1600: uPlayerControlScheme. One definition, two functions: its dynamic initializer 0x142ab1600 and its atexit
// destructor 0x142be64f0.
SettingT<INISettingCollection> uPlayerControlScheme("uPlayerControlScheme:Controls", 0u);
}   // namespace ns_init_uPlayerControlScheme

// @f4 0x142be58e0
// src: PC_PDB_2019 0x142ab0310: FirstToThirdPersonAngularScalarSC. One definition, two functions: its dynamic initializer 0x142ab0310 and its atexit
// destructor 0x142be58e0.
SettingT<INISettingCollection> FirstToThirdPersonAngularScalarSC("fFirstToThirdPersonAngularScalar:Controls", 4.0f);

// @f4 0x142be5930
// src: PC_PDB_2019 0x142ab03a0: MaxAngleToConsiderFullInputSC. One definition, two functions: its dynamic initializer 0x142ab03a0 and its atexit
// destructor 0x142be5930.
SettingT<INISettingCollection> MaxAngleToConsiderFullInputSC("fMaxAngleToConsiderFullInput:Controls", 60.0f);

// @f4 0x142be5a20
// src: PC_PDB_2019 0x142ab0470: bForceFirstPersonLerpGraph_G. One definition, two functions: its dynamic initializer 0x142ab0470 and its atexit
// destructor 0x142be5a20.
SettingT<INISettingCollection> bForceFirstPersonLerpGraph_G("bForceFirstPersonLerpGraph:Controls", false);

// @f4 0x142be5a60
namespace ns_atexit_bGamePadRumble_G {
// src: PC_PDB_2019 0x142ab04d0: bGamePadRumble_G. One definition, two functions: its dynamic initializer 0x142ab04d0 and its atexit
// destructor 0x142be5a60.
SettingT<INIPrefSettingCollection> bGamePadRumble_G("bGamePadRumble:Controls", true);
}   // namespace ns_atexit_bGamePadRumble_G

// @f4 0x142be5aa0
namespace ns_atexit_bInvertYValues_G {
// src: PC_PDB_2019 0x142ab0530: bInvertYValues_G. One definition, two functions: its dynamic initializer 0x142ab0530 and its atexit
// destructor 0x142be5aa0.
SettingT<INIPrefSettingCollection> bInvertYValues_G("bInvertYValues:Controls", false);
}   // namespace ns_atexit_bInvertYValues_G

// @f4 0x142be5bd0
// src: PC_PDB_2019 0x142ab0590: fAlternateFurnitureExitDelayS. One definition, two functions: its dynamic initializer 0x142ab0590 and its atexit
// destructor 0x142be5bd0.
SettingT<INISettingCollection> fAlternateFurnitureExitDelayS("fAlternateFurnitureExitDelay:Controls", 0.4f);

// @f4 0x142be5c10
namespace ns_atexit_fAttackQueueThresholdSec {
// src: PC_PDB_2019 0x142ab0600: fAttackQueueThresholdSec. One definition, two functions: its dynamic initializer 0x142ab0600 and its atexit
// destructor 0x142be5c10.
SettingT<INISettingCollection> fAttackQueueThresholdSec("fAttackQueueThresholdSec:Controls", 0.1667f);
}   // namespace ns_atexit_fAttackQueueThresholdSec

// @f4 0x142be5c50
// src: PC_PDB_2019 0x142ab0690: fDualCastChordTime. One definition, two functions: its dynamic initializer 0x142ab0690 and its atexit
// destructor 0x142be5c50.
SettingT<INISettingCollection> fDualCastChordTime("fDualCastChordTime:Controls", 0.05f);

// @f4 0x142be5c90
// src: PC_PDB_2019 0x142ab0700: fEnterWorkshopDelay. One definition, two functions: its dynamic initializer 0x142ab0700 and its atexit
// destructor 0x142be5c90.
SettingT<INISettingCollection> fEnterWorkshopDelay("fEnterWorkshopDelay:Controls", 1.5f);

// @f4 0x142be5d50
// src: PC_PDB_2019 0x142ab0860: fGamepadLookAccelPitchMult. One definition, two functions: its dynamic initializer 0x142ab0860 and its atexit
// destructor 0x142be5d50.
SettingT<INISettingCollection> fGamepadLookAccelPitchMult("fGamepadLookAccelPitchMult:Controls", 3.0f);

// @f4 0x142be5d90
// src: PC_PDB_2019 0x142ab08d0: fGamepadLookAccelSec. One definition, two functions: its dynamic initializer 0x142ab08d0 and its atexit
// destructor 0x142be5d90.
SettingT<INISettingCollection> fGamepadLookAccelSec("fGamepadLookAccelSec:Controls", 1.1f);

// @f4 0x142be5dd0
// src: PC_PDB_2019 0x142ab0940: fGamepadLookAccelYawMult. One definition, two functions: its dynamic initializer 0x142ab0940 and its atexit
// destructor 0x142be5dd0.
SettingT<INISettingCollection> fGamepadLookAccelYawMult("fGamepadLookAccelYawMult:Controls", 3.0f);

// @f4 0x142be5e10
// src: PC_PDB_2019 0x142ab09b0: fGamepadLookMaxRotationSpring. One definition, two functions: its dynamic initializer 0x142ab09b0 and its atexit
// destructor 0x142be5e10.
SettingT<INISettingCollection> fGamepadLookMaxRotationSpring("fGamepadLookMaxRotationSpring:Controls", 20.0f);

// @f4 0x142be5e50
// src: PC_PDB_2019 0x142ab0a20: fGamepadLookMultExponent. One definition, two functions: its dynamic initializer 0x142ab0a20 and its atexit
// destructor 0x142be5e50.
SettingT<INISettingCollection> fGamepadLookMultExponent("fGamepadLookMultExponent:Controls", 0.0f);

// @f4 0x142be5e90
// src: PC_PDB_2019 0x142ab0a90: fHorseHeadingMovementMult_G. One definition, two functions: its dynamic initializer 0x142ab0a90 and its atexit
// destructor 0x142be5e90.
SettingT<INISettingCollection> fHorseHeadingMovementMult_G("fHorseHeadingMovementMult:Controls", 0.75f);

// @f4 0x142be5ed0
namespace ns_atexit_fInitialPowerAttackDelay_G {
// src: PC_PDB_2019 0x142ab0b00: fInitialPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b00 and its atexit
// destructor 0x142be5ed0.
SettingT<INISettingCollection> fInitialPowerAttackDelay_G("fInitialPowerAttackDelay:Controls", 0.3f);
}   // namespace ns_atexit_fInitialPowerAttackDelay_G

// @f4 0x142be5f10
// src: PC_PDB_2019 0x142ab0b70: fInitialPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab0b70 and its atexit
// destructor 0x142be5f10.
SettingT<INISettingCollection> fInitialPowerBashDelay_G("fInitialPowerBashDelay:Controls", 0.3f);

// @f4 0x142be5f50
// src: PC_PDB_2019 0x142ab0be0: fLookCurveSensitivityThreshold_G. One definition, two functions: its dynamic initializer 0x142ab0be0 and its atexit
// destructor 0x142be5f50.
SettingT<INISettingCollection> fLookCurveSensitivityThreshold_G("fLookCurveSensitivityThreshold:Controls", 0.1f);

// @f4 0x142be5f90
// src: PC_PDB_2019 0x142ab0c50: fLookGraphCoefficient1. One definition, two functions: its dynamic initializer 0x142ab0c50 and its atexit
// destructor 0x142be5f90.
SettingT<INISettingCollection> fLookGraphCoefficient1("fLookGraphCoefficient1:Controls", 0.115141f);

// @f4 0x142be5fd0
// src: PC_PDB_2019 0x142ab0cc0: fLookGraphCoefficient2. One definition, two functions: its dynamic initializer 0x142ab0cc0 and its atexit
// destructor 0x142be5fd0.
SettingT<INISettingCollection> fLookGraphCoefficient2("fLookGraphCoefficient2:Controls", -0.382666f);

// @f4 0x142be6010
// src: PC_PDB_2019 0x142ab0d30: fLookGraphCoefficient3. One definition, two functions: its dynamic initializer 0x142ab0d30 and its atexit
// destructor 0x142be6010.
SettingT<INISettingCollection> fLookGraphCoefficient3("fLookGraphCoefficient3:Controls", 2.02865f);

// @f4 0x142be6050
// src: PC_PDB_2019 0x142ab0da0: fLookGraphCoefficient4. One definition, two functions: its dynamic initializer 0x142ab0da0 and its atexit
// destructor 0x142be6050.
SettingT<INISettingCollection> fLookGraphCoefficient4("fLookGraphCoefficient4:Controls", -0.754499f);

// @f4 0x142be6090
// src: PC_PDB_2019 0x142ab0e10: fLookSnapToAxisStrength_G. One definition, two functions: its dynamic initializer 0x142ab0e10 and its atexit
// destructor 0x142be6090.
SettingT<INISettingCollection> fLookSnapToAxisStrength_G("fLookSnapToAxisStrength:Controls", 0.15f);

// @f4 0x142be60d0
// src: PC_PDB_2019 0x142ab0ec0: fMouseHeadingNormalizeMax. One definition, two functions: its dynamic initializer 0x142ab0ec0 and its atexit
// destructor 0x142be60d0.
SettingT<INISettingCollection> fMouseHeadingNormalizeMax("fMouseHeadingNormalizeMax:Controls", 20.0f);

// @f4 0x142be6110
// src: PC_PDB_2019 0x142ab0f30: fMouseHeadingSensitivityDefault. One definition, two functions: its dynamic initializer 0x142ab0f30 and its atexit
// destructor 0x142be6110.
SettingT<INISettingCollection> fMouseHeadingSensitivityDefault("fMouseHeadingSensitivityDefault:Controls", 0.03f);

// @f4 0x142be6190
// src: PC_PDB_2019 0x142ab1010: fMouseHeadingXScale. One definition, two functions: its dynamic initializer 0x142ab1010 and its atexit
// destructor 0x142be6190.
SettingT<INISettingCollection> fMouseHeadingXScale("fMouseHeadingXScale:Controls", 0.021f);

// @f4 0x142be61d0
// src: PC_PDB_2019 0x142ab1080: fMouseHeadingYScale. One definition, two functions: its dynamic initializer 0x142ab1080 and its atexit
// destructor 0x142be61d0.
SettingT<INISettingCollection> fMouseHeadingYScale("fMouseHeadingYScale:Controls", 0.021f);

// @f4 0x142be6210
// src: PC_PDB_2019 0x142ab10f0: fMovementAxisDeadzone_G. One definition, two functions: its dynamic initializer 0x142ab10f0 and its atexit
// destructor 0x142be6210.
SettingT<INISettingCollection> fMovementAxisDeadzone_G("fMovementAxisDeadzone:Controls", 0.0f);

// @f4 0x142be6250
// src: PC_PDB_2019 0x142ab1160: fPowerArmorExitDelay. One definition, two functions: its dynamic initializer 0x142ab1160 and its atexit
// destructor 0x142be6250.
SettingT<INISettingCollection> fPowerArmorExitDelay("fPowerArmorExitDelay:Controls", 0.4f);

// @f4 0x142be6290
// src: PC_PDB_2019 0x142ab11d0: fReloadReadyDelay. One definition, two functions: its dynamic initializer 0x142ab11d0 and its atexit
// destructor 0x142be6290.
SettingT<INISettingCollection> fReloadReadyDelay("fReloadReadyDelay:Controls", 0.4f);

// @f4 0x142be62d0
// src: PC_PDB_2019 0x142ab1240: fReverseDirThreshold_G. One definition, two functions: its dynamic initializer 0x142ab1240 and its atexit
// destructor 0x142be62d0.
SettingT<INISettingCollection> fReverseDirThreshold_G("fReverseDirThreshold:Controls", 0.3f);

// @f4 0x142be6310
namespace ns_atexit_fSubsequentPowerAttackDelay_G {
// src: PC_PDB_2019 0x142ab12f0: fSubsequentPowerAttackDelay_G. One definition, two functions: its dynamic initializer 0x142ab12f0 and its atexit
// destructor 0x142be6310.
SettingT<INISettingCollection> fSubsequentPowerAttackDelay_G("fSubsequentPowerAttackDelay:Controls", 2.0f);
}   // namespace ns_atexit_fSubsequentPowerAttackDelay_G

// @f4 0x142be6350
// src: PC_PDB_2019 0x142ab1360: fSubsequentPowerBashDelay_G. One definition, two functions: its dynamic initializer 0x142ab1360 and its atexit
// destructor 0x142be6350.
SettingT<INISettingCollection> fSubsequentPowerBashDelay_G("fSubsequentPowerBashDelay:Controls", 2.0f);

// @f4 0x142be6390
// src: PC_PDB_2019 0x142ab13d0: fThrowDelay_G. One definition, two functions: its dynamic initializer 0x142ab13d0 and its atexit
// destructor 0x142be6390.
SettingT<INISettingCollection> fThrowDelay_G("fThrowDelay:Controls", 0.3f);

// @f4 0x142be63d0
// src: PC_PDB_2019 0x142ab1440: fTogglePOVDelay. One definition, two functions: its dynamic initializer 0x142ab1440 and its atexit
// destructor 0x142be63d0.
SettingT<INISettingCollection> fTogglePOVDelay("fTogglePOVDelay:Controls", 0.0f);

// @f4 0x142be6410
// src: PC_PDB_2019 0x142ab14b0: fTriggerLatchEngagePercent. One definition, two functions: its dynamic initializer 0x142ab14b0 and its atexit
// destructor 0x142be6410.
SettingT<INISettingCollection> fTriggerLatchEngagePercent("fTriggerLatchEngagePercent:Controls", 0.33f);

// @f4 0x142be6450
// src: PC_PDB_2019 0x142ab1520: fTriggerLatchReleasePercent. One definition, two functions: its dynamic initializer 0x142ab1520 and its atexit
// destructor 0x142be6450.
SettingT<INISettingCollection> fTriggerLatchReleasePercent("fTriggerLatchReleasePercent:Controls", 0.15f);

// @f4 0x142be6490
// src: PC_PDB_2019 0x142ab1590: fZKeyDelay. One definition, two functions: its dynamic initializer 0x142ab1590 and its atexit
// destructor 0x142be6490.
SettingT<INISettingCollection> fZKeyDelay("fZKeyDelay:Controls", 0.2f);

// @f4 0x142be64f0
namespace ns_atexit_uPlayerControlScheme {
// src: PC_PDB_2019 0x142ab1600: uPlayerControlScheme. One definition, two functions: its dynamic initializer 0x142ab1600 and its atexit
// destructor 0x142be64f0.
SettingT<INISettingCollection> uPlayerControlScheme("uPlayerControlScheme:Controls", 0u);
}   // namespace ns_atexit_uPlayerControlScheme
