#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};

class MagicTarget;
class Actor;
struct RefMethods {
  void *formAndReference[125];
  MagicTarget *(*GetMagicTarget)(TESObjectREFR *);
  void *modelMethods[14];
  class NiAVObject *(*Get3D)(TESObjectREFR *);
  void *otherMethods[51];
  bool (*IsDead)(TESObjectREFR *, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  RefMethods *Methods() { return *reinterpret_cast<RefMethods **>(this); }
  MagicTarget *GetMagicTarget() throw() {
    return Methods()->GetMagicTarget(this);
  }
  bool IsDead(bool arg) throw() { return Methods()->IsDead(this, arg); }
  bool Has3D() throw() { return Methods()->Get3D(this) != 0; }
  float GetScale() const;
  float GetDistanceFromReference(const TESObjectREFR *, bool, bool) const;
};
class Actor : public TESObjectREFR {
public:
  float GetReach() const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->m_uiRefCount);
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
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
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(data)[i];
  }
};
class ProcessLists {
public:
  char processState[0x40];
  BSTArray<ActorHandle> highActorHandles;
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
extern const float real_7f7fffff;
class CombatUtilities {
public:
  static float CalculateMeleeDistanceSquared(const Actor *, const Actor *);
  static float GetAttackerTargetExtents(const Actor *, const Actor *);
  static bool IsTargetWithinStrikeAngle(Actor *, TESObjectREFR *,
                                        class BGSAttackData *, float, float *,
                                        bool);
  static Actor *GetFacingTarget(Actor *, float, class BGSAttackData *);
};
extern const float fCombatDistance_uValue_str, real_3f800000;
#include <math.h>
class MagicCaster {
public:
  virtual ~MagicCaster();
  virtual void vpadA0();
  virtual void vpadA1();
  virtual void vpadA2();
  virtual void StartCast();
  virtual void vpadB0();
  virtual void vpadB1();
  virtual void vpadB2();
  virtual void vpadB3();
  virtual void vpadB4();
  virtual void vpadB5();
  virtual void vpadB6();
  virtual void vpadB7();
  virtual Actor *GetCasterAsActor();
  virtual TESObjectREFR *GetCasterObjectReference(Actor **);
  BSTArray<class BSSoundHandle> hSounds;
  RefHandle hDesiredTarget;
  class MagicItem *pCurrentSpell;
  virtual MagicTarget *FindTouchTarget() throw();

private:
  // @f4-second-body 0x140c684e0
  void CheckPotentialTouchTarget(Actor *target, Actor **closest,
                                 float *closestDelta) throw() {
    Actor *actor = 0;
    TESObjectREFR *reference = GetCasterObjectReference(&actor);
    float reach = actor ? actor->GetReach() * actor->GetScale() : fCombatDistance_uValue_str;
    float distance;
    if (actor) {
      Actor *attacker = actor;
      float squared =
          CombatUtilities::CalculateMeleeDistanceSquared(attacker, target);
      float extents =
          CombatUtilities::GetAttackerTargetExtents(attacker, target);
      float separation = sqrtf(squared - extents);
      distance = separation > 0 ? separation : 0;
    } else
      distance = reference->GetDistanceFromReference(target, false, false);
    if (!(distance > reach)) {
      float delta = real_7f7fffff;
      if ((!actor || CombatUtilities::IsTargetWithinStrikeAngle(
                         actor, target, 0, real_3f800000, &delta, false)) &&
          !(delta > *closestDelta)) {
        *closestDelta = delta;
        *closest = target;
      }
    }
  }
};
// src: PC_PDB_2019 0x140c634e0
MagicTarget *MagicCaster::FindTouchTarget() throw() {
  Actor *caster = GetCasterAsActor();
  MagicTarget *result = 0;
  RefHandle handle = hDesiredTarget;
  NiPointer<TESObjectREFR> spdesiredTarget;
  BSPointerHandleManagerInterface<
      TESObjectREFR, HandleManager>::GetSmartPointer(handle, spdesiredTarget);
  if (spdesiredTarget.ptr)
    result = spdesiredTarget.ptr->GetMagicTarget();
  else if (caster && caster == TESObjectREFR_pPlayerRefr) {
    Actor *player = pPlayer_2;
    float reach = player->GetReach() * player->GetScale();
    Actor *target = CombatUtilities::GetFacingTarget(pPlayer_2, reach, 0);
    if (target)
      result = target->GetMagicTarget();
  } else {
    Actor *pclosestTarget = 0;
    float fclosestDelta = real_7f7fffff;
    CheckPotentialTouchTarget(pPlayer_2, &pclosestTarget, &fclosestDelta);
    for (unsigned i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorHandles.size; ++i) {
      NiPointer<Actor> sptargetActor;
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorHandles[i], sptargetActor);
      Actor *actor = sptargetActor.ptr;
      if (actor && actor != caster && !actor->IsDead(false) && actor->Has3D())
        CheckPotentialTouchTarget(actor, &pclosestTarget, &fclosestDelta);
    }
    if (pclosestTarget)
      result = pclosestTarget->GetMagicTarget();
  }
  return result;
}
