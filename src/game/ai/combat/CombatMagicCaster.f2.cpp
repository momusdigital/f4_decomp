// Functions of game/ai/combat/CombatMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <stdint.h>
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "shared/BGSEquipIndex.h"
#include "types/BGSAttackData.h"
#include "types/CombatInventory.h"
#include "types/EffectItem.h"
#include "enums/BSContainer.h"

// @f4 0x141055760  game/ai/combat/CombatMagicCaster.cpp:952
namespace ns_CombatMagicCasterWard_CheckStopCast {
// Reference-counted handle base embedded in references at +0x20.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// Strong reference produced by a handle lookup.
struct RefPointer
{
    TESObjectREFR* object;

    void Release()
    {
        if (object) {
            BSHandleRefObject* handleObject = object;
            if ((_InterlockedDecrement(&handleObject->refCount) & 0x3FF) == 0) {
                handleObject->DeleteThis();
            }
        }
    }
};

// Target reference resolved either from a cached pointer or from its handle.
struct TargetRef
{
    RefPointer locked;       // 00
    TESObjectREFR* ref;      // 08
    TESObjectREFR* cached;   // 10
    uint32_t handle;         // 18
};

// Game setting: vtable, value, name.
struct Setting
{
    const void* const* vtable;
    union
    {
        float f;
        uint32_t u;
    } value;
    const char* name;
};

// Only the target handle (+0x68) and the cached target pointer (+0x178) are used here.
struct CombatController
{
    uint32_t GetTargetHandle() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x68); }
    TESObjectREFR* GetTarget() const { return *reinterpret_cast<TESObjectREFR* const*>(reinterpret_cast<const char*>(this) + 0x178); }
};

// Lazily created singleton returned by BSTSingletonImplicit_ActorValue_QInstance.
struct ReferenceHolder
{
    void* unk00;
    TESObjectREFR* reference;  // 08
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;  // the empty handle
extern Setting fCombatMagicWardMagickaCastLimit;
extern Setting fCombatMagicWardCooldownTime;
extern float AITimer_fTimer;

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, RefPointer* out);
ReferenceHolder* BSTSingletonImplicit_ActorValue_QInstance();
float Actor_GetActorValuePercentage(TESObjectREFR* ref, TESObjectREFR* other);

// Countdown that is stopped while its duration is -FLT_MAX.
struct AITimer
{
    float fStartTime;  // 00
    float fTargetTime;   // 04

    bool IsStarted() const { return fTargetTime > -FLT_MAX; }
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float now, float length)
    {
        fStartTime = now;
        fTargetTime = length;
    }
    void Stop()
    {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};

class CombatMagicCasterWard
{
public:
    virtual ~CombatMagicCasterWard();

    bool CheckForHostileTarget(CombatController* controller, bool flag);
    bool CheckForIncomingProjectile(CombatController* controller);
    bool CheckStopCast(CombatController* controller);

    uint64_t unk08;
    uint64_t spMagicItem_m_pObject;
    uint64_t pMagic;
    AITimer timer;  // 20
};

// Returns true when Actor_GetActorValuePercentage for the target is below the first setting, or when the delay timer has run out
// while CheckForHostileTarget and CheckForIncomingProjectile both fail. Either of those succeeding stops the timer; a stopped timer is
// started with the second setting's value.
bool CombatMagicCasterWard::CheckStopCast(CombatController* controller)
{
    bool result = false;
    uint32_t targetHandle = controller->GetTargetHandle();
    TESObjectREFR* cached = controller->GetTarget();
    const uint32_t* handle = cached ? &BSUntypedPointerHandle_21_5_hNull : &targetHandle;

    TargetRef spattacker;
    spattacker.cached = cached;
    spattacker.handle = *handle;
    spattacker.locked.object = 0;
    if (spattacker.handle) {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&spattacker.handle, &spattacker.locked);
        spattacker.ref = spattacker.locked.object;
    } else {
        spattacker.ref = spattacker.cached;
    }
    TESObjectREFR* lockedObject = spattacker.locked.object;
    TESObjectREFR* ref = spattacker.ref;

    TESObjectREFR* other = BSTSingletonImplicit_ActorValue_QInstance()->reference;
    float threshold = fCombatMagicWardMagickaCastLimit.value.f;
    if (Actor_GetActorValuePercentage(ref, other) < threshold) {
        result = true;
    } else if (!timer.IsStarted() || timer.IsExpired()) {
        if (CheckForHostileTarget(controller, true) || CheckForIncomingProjectile(controller)) {
            timer.Stop();
        } else if (timer.IsStarted()) {
            result = true;
        } else {
            timer.Start(AITimer_fTimer, fCombatMagicWardCooldownTime.value.f);
        }
    }

    RefPointer locked = {lockedObject};
    locked.Release();
    return result;
}
}   // namespace ns_CombatMagicCasterWard_CheckStopCast

// @f4 0x1410559c0  game/ai/combat/CombatMagicCaster.cpp:1028
namespace ns_CombatMagicCasterWard_CheckForHostileTarget {
class Actor;


template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = nullptr;
    }
  }
  NiPointer &operator=(const NiPointer &arOther) {
    return *this = arOther.m_pObject;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw()
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class MagicItem;
class CheckForHostileCasterFunctor {
public:
  float distanceSquared;
  bool alreadyCast;
  bool hostile;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - sizeof(TESObjectREFR)];
  unsigned nMoveAndLifeState : 25;
  unsigned nMeleeAttackState : 3;
  char combatState[0x380 - 0x134];
  ActorHandle hCurrentCombatTarget;
  bool IsPointInAimCone(const NiPoint3 &, float) const throw();
  bool IsMeleeAttacking() const throw();
  const NiPointer<BGSAttackData> &GetCurrentAttackData() const throw();
  bool IsRangedAttacking(BGSEquipIndex) const throw();
  float GetAimHeading() const throw();
  bool IsCasting(MagicItem *) throw();
  template <class F> void ForEachMagicCaster(F &) throw();
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *actor, ActorHandle handle) throw()
      : pDirect(actor), hActor(actor ? BSUntypedPointerHandle_21_5_hNull : handle) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &source) throw() {
    if (source.hActor.iBits) {
      ActorManager::GetSmartPointer(source.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = source.pDirect;
  }
  ActorRef(ActorHandle handle) throw() {
    ActorManager::GetSmartPointer(handle, spHeld);
    pActor = spHeld;
  }
  operator Actor *() const throw() { return pActor; }
  Actor *operator->() const { return pActor; }
};
class CombatTarget {
public:
  ActorHandle hActor;
  char combatTargetState[0xcc];
};
class CombatGroup {
public:
  char groupState[8];
  struct TargetList : BSTArrayHeapAllocator, BSTArrayBase {
    const CombatTarget &operator[](unsigned i) const {
      return static_cast<CombatTarget *>(data)[i];
    }
  } TargetArray;
};
class CombatController {
public:
  char behaviorState[0x40];
  CombatGroup *pCombatGroup;
  char handleState[0x20];
  ActorHandle hAttacker;
  char cachedState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &) throw();
  static bool IsTargetWithinStrikeAngle(Actor *, TESObjectREFR *,
                                        BGSAttackData *, float, float *,
                                        bool) throw();
  static bool CheckFiringArc(const NiPoint3 &, const NiPoint3 &, float,
                             float) throw();
};
extern float CombatUtilities_CalculateMeleeAttackRange(Actor *, TESObjectREFR *) throw();
struct RangedAttackVisitor {};
extern int Actor_ForEachAttackState_lambda_86de5762(Actor *, RangedAttackVisitor &) throw();
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern float fCombatMaximumProjectileRange_uValue_str, DEG_90_CombatMagicCaster, fCombatRangedBowProjectileFiringArc_uValue_str, DEG_1_CombatMagicCaster,
    fCombatMagicProjectileFiringArc_uValue_str;
class CombatMagicCasterWard {
protected:
  bool CheckForHostileTarget(const CombatController *apCombatController,
                             bool abAlreadyCast) const throw();
};
inline bool IsStartingRangedAttack(Actor *actor) {
  RangedAttackVisitor visitor = {};
  return Actor_ForEachAttackState_lambda_86de5762(actor, visitor) == 0;
}
inline float Square(float range) { return range * range; }
// src: PC_PDB_2019 0x1410559c0
bool CombatMagicCasterWard::CheckForHostileTarget(
    const CombatController *apCombatController, bool abAlreadyCast) const
    throw() {
  ActorHandle attacker = apCombatController->hAttacker;
  ActorRef spattacker(
      ActorSource(apCombatController->spCachedAttacker, attacker));
  const NiPoint3 &position = spattacker->data.Location;
  CombatGroup *group = apCombatController->pCombatGroup;
  bool hostile = false;
  for (unsigned i = 0; i < group->TargetArray.size && !hostile; ++i) {
    ActorRef sptarget(group->TargetArray[i].hActor);
    if (sptarget && (sptarget->hCurrentCombatTarget.iBits == attacker.iBits ||
                     sptarget == TESObjectREFR_pPlayerRefr)) {
      float distanceSquared =
          CombatUtilities::CalculateDistanceSquared(sptarget, position);
      if (distanceSquared <= fCombatMaximumProjectileRange_uValue_str * fCombatMaximumProjectileRange_uValue_str &&
          spattacker->IsPointInAimCone(sptarget->data.Location, DEG_90_CombatMagicCaster)) {
        if (sptarget->IsMeleeAttacking() &&
            (abAlreadyCast || sptarget->nMeleeAttackState == 1) &&
            CombatUtilities::IsTargetWithinStrikeAngle(
                sptarget, spattacker, sptarget->GetCurrentAttackData(), 1.0f, 0,
                false) &&
            distanceSquared < Square(CombatUtilities_CalculateMeleeAttackRange(sptarget, spattacker))) {
          hostile = true;
        } else if (sptarget->IsRangedAttacking(BGSEquipIndex_INVALID) &&
                   (abAlreadyCast || IsStartingRangedAttack(sptarget)) &&
                   CombatUtilities::CheckFiringArc(
                       sptarget->data.Location, position, sptarget->GetAimHeading(),
                       DEG_1_CombatMagicCaster * fCombatRangedBowProjectileFiringArc_uValue_str)) {
          hostile = true;
        } else if (sptarget->IsCasting(0) &&
                   CombatUtilities::CheckFiringArc(
                       sptarget->data.Location, position, sptarget->GetAimHeading(),
                       fCombatMagicProjectileFiringArc_uValue_str * DEG_1_CombatMagicCaster)) {
          CheckForHostileCasterFunctor functor = {distanceSquared,
                                                  abAlreadyCast, false};
          sptarget->ForEachMagicCaster(functor);
          hostile = functor.hostile;
        }
      }
    }
  }
  return hostile;
}
}   // namespace ns_CombatMagicCasterWard_CheckForHostileTarget

// @f4 0x141056350  game/ai/combat/CombatMagicCaster.cpp:1226
namespace ns_CombatMagicCasterRestore_NotifyStopCast {
class CombatController;
extern float AITimer_fTimer;  // the current game time, in seconds

// src: reasoned layout: the caster's actor (slot 105 reports its state; 2 is the one restoring applies to)
class MagicItem {
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Slot078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Slot082();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Slot094();
    virtual void Slot095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual int GetCastingType();  // slot 105
};

// src: reasoned layout from this function: the restore rate at +0x44
struct CombatInventoryItemMagic {
    uint8_t unk00[0x44];
    float fMagnitude;  // 44
};

// src: RTTI (.?AVCombatMagicCasterRestore@@); fields from this function
struct CombatMagicCasterRestore {
    void* vtable;
    void* unk08;
    CombatInventoryItemMagic* spMagicItem;      // 10
    MagicItem* pMagic;    // 18
    float fCastStartTimeStamp;                   // 20 (-FLT_MAX when not running)
    float fTotalMagnitude;                    // 24
};

void CombatMagicCasterRestore_CheckTotalMagnitude(CombatMagicCasterRestore* restore, void* target, float amount);  // applies what was restored

// src: RTTI (slot 12 of CombatMagicCasterRestore's vtable); the function's name is not known. When running and the
// actor is in state 2, adds the time since the start times the rate to the restored amount, applies it, and stops.
void CombatMagicCasterRestore_NotifyStopCast(CombatMagicCasterRestore* restore, void* apCombatController)
{
    if (restore->fCastStartTimeStamp != -FLT_MAX && restore->pMagic->GetCastingType() == 2) {
        restore->fTotalMagnitude += (AITimer_fTimer - restore->fCastStartTimeStamp) * restore->spMagicItem->fMagnitude;
        CombatMagicCasterRestore_CheckTotalMagnitude(restore, apCombatController, 0.0f);
        restore->fCastStartTimeStamp = -FLT_MAX;
    }
}
}   // namespace ns_CombatMagicCasterRestore_NotifyStopCast

// @f4 0x141057490  game/ai/combat/CombatMagicCaster.cpp:1560
namespace ns_CombatMagicCasterCloak_CheckShouldEquip {
class TESObjectCELL;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x30];
  EffectItem *pEffectItem;
  float fDuration;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};
class CombatUtilities {
public:
  static float CalculateDesiredAttackRange(Actor *apAttacker,
                                           TESObjectREFR *apTarget) throw();
};
extern float fCombatMagicTacticalDuration_uValue_str, fCombatMagicCloakDistanceMin_uValue_str, fMagicUnitsPerFoot_uValue_str;
class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget,
                               const MagicItem *apMagic) throw();
};
class CombatMagicCasterCloak : public CombatMagicCaster {
public:
  static bool
  CheckShouldEquip(const CombatController *apCombatController,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};
// src: PC_PDB_2019 0x141057490
bool CombatMagicCasterCloak::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing()) {
    ActorRef spattacker(apCombatController->Attacker());
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem())) {
      float scale = fMagicUnitsPerFoot_uValue_str;
      float range =
          apMagicItem->pEffectItem->GetMagnitude() * scale + fCombatMagicCloakDistanceMin_uValue_str;
      if (range > apCombatController->pCombatInventory->fEffectiveDistanceMin)
        result = true;
      else if (apMagicItem->fDuration >= fCombatMagicTacticalDuration_uValue_str) {
        ActorRef sptarget(apCombatController->Target());
        if (CombatUtilities::CalculateDesiredAttackRange(
                sptarget.actor, spattacker.actor) < range)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace ns_CombatMagicCasterCloak_CheckShouldEquip

// @f4 0x141058840  game/ai/combat/CombatMagicCaster.cpp:152
extern float fCombatMagicTacticalDuration_uValue_str;

uint32_t CombatMagicCasterTargetEffect_GetCategory(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const float value41 = *reinterpret_cast<const float*>(value1 + 0x40);
    const float value91 = fCombatMagicTacticalDuration_uValue_str;
    if (value41 >= value91) {
        return 4;
    } else {
        if (value41 != _mm_cvtss_f32(_mm_setzero_ps())) {
            return 5;
        } else {
            return 4;
        }
    }
}

// @f4 0x1410599e0  game/ai/combat/CombatMagicCaster.cpp:159
namespace ns_CombatMagicCasterScript_GetCategory {
extern float fCombatMagicTacticalDuration_uValue_str; // the threshold

struct CombatInventoryItemMagic
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 0 when the data's value (0x10) is below the threshold, else 4.
struct CombatMagicCasterScript
{
    int32_t CombatMagicCasterScript_GetCategory() const;

    uint8_t             unk00[0x10];
    CombatInventoryItemMagic* spMagicItem; // 0x10
};

int32_t CombatMagicCasterScript::CombatMagicCasterScript_GetCategory() const
{
    int32_t result = 0;
    if (fCombatMagicTacticalDuration_uValue_str <= spMagicItem->value)
        result = 4;
    return result;
}
}   // namespace ns_CombatMagicCasterScript_GetCategory

// @f4 0x141059f10  game/ai/combat/CombatMagicCaster.cpp:715
namespace ns_CombatMagicCaster_lambda_3e443665_operator_call {
struct Actor;
struct Target;
struct Group;
struct HandleList;

float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor* actor, Target* target);
bool CombatMagicCaster_CheckTargetValid_Actor(Group* group, Actor* actor, void* data);
bool MagicCaster_RunExplosionLOSPick(Target* target, Actor* actor);
uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
void BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console(HandleList* list, uint32_t* handle);

struct SearchOrigin {
    uint64_t unk00;
    Actor* self;
};

struct NearbyCollector {
    uint32_t CombatMagicCaster_lambda_3e443665_operator_call(Actor* actor);

    SearchOrigin* origin;
    Target* target;
    float* radius;
    Group** group;
    void** data;
    bool* checkDetection;
    HandleList* results;
};

// Collects actors near the target that pass the group and detection checks.
uint32_t NearbyCollector::CombatMagicCaster_lambda_3e443665_operator_call(Actor* arTarget) {
    if (arTarget != origin->self) {
        float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(arTarget, target);
        if (distance < *radius * *radius) {
            if (CombatMagicCaster_CheckTargetValid_Actor(*group, arTarget, *data)) {
                if (!*checkDetection || MagicCaster_RunExplosionLOSPick(target, arTarget)) {
                    uint32_t handle;
                    BSTArray_Add_BSPointerHandle_Actor_BSUntypedPointerHandle_TESScriptFunctions_Console(results, Actor_GetActorHandle(arTarget, &handle));
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatMagicCaster_lambda_3e443665_operator_call

// @f4 0x14107f550  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterScript {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicTacticalDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold fCombatMagicTacticalDuration_uValue_str is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterScript(CombatMagicItemView* item)
{
    return fCombatMagicTacticalDuration_uValue_str <= item->value ? 4 : 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterScript

// @f4 0x14107f5b0  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect {
extern "C" {
    extern float fCombatMagicTacticalDuration_uValue_str;
}

struct CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target* self)
{
    float val = self->value;

    if (val < fCombatMagicTacticalDuration_uValue_str)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect

// @f4 0x14107f740  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterScript {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicTacticalDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold fCombatMagicTacticalDuration_uValue_str is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterScript(CombatMagicItemView* item)
{
    return fCombatMagicTacticalDuration_uValue_str <= item->value ? 4 : 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterScript

// @f4 0x14107f7a0  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterTargetEffect {
extern "C" {
    extern float fCombatMagicTacticalDuration_uValue_str;
}

struct CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target* self)
{
    float val = self->value;

    if (val < fCombatMagicTacticalDuration_uValue_str)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemPotion_CombatMagicCasterTargetEffect

// @f4 0x14107f930  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterScript {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicTacticalDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold fCombatMagicTacticalDuration_uValue_str is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterScript(CombatMagicItemView* item)
{
    return fCombatMagicTacticalDuration_uValue_str <= item->value ? 4 : 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterScript

// @f4 0x14107f990  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterTargetEffect {
extern "C" {
    extern float fCombatMagicTacticalDuration_uValue_str;
}

struct CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target* self)
{
    float val = self->value;

    if (val < fCombatMagicTacticalDuration_uValue_str)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemScroll_CombatMagicCasterTargetEffect

// @f4 0x14107fb20  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterScript {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float fCombatMagicTacticalDuration_uValue_str;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold fCombatMagicTacticalDuration_uValue_str is above the item's +0x40 value, else 4.
uint32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterScript(CombatMagicItemView* item)
{
    return fCombatMagicTacticalDuration_uValue_str <= item->value ? 4 : 0;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterScript

// @f4 0x14107fb80  game/ai/combat/CombatInventoryItem.h:453
namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterTargetEffect {
extern "C" {
    extern float fCombatMagicTacticalDuration_uValue_str;
}

struct CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterTargetEffect(CombatInventoryItemMagicT_GetCategory_CombatInventoryItemMagic_CombatMagicCasterTargetEffect_Target* self)
{
    float val = self->value;

    if (val < fCombatMagicTacticalDuration_uValue_str)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace ns_CombatInventoryItemMagicT_GetCategory_CombatInventoryItemStaff_CombatMagicCasterTargetEffect
