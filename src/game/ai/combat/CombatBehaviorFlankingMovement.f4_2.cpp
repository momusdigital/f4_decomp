// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include <xmmintrin.h>
#include "shared/HandleManager.h"

// @f4 0x1411175a0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:159
namespace ns_CombatBehaviorContextFlankingMovement_CheckShouldDistract {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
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
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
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
  ActorSource(Actor *ptr, ActorHandle h)
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class Actor;
class CombatGroup {
public:
  char groupState[0x30];
  unsigned int uiMemberCount;
};
extern Actor *CombatGroup_FindMemberEngagingActor(const CombatGroup *self, Actor *apTarget,
                            Actor *apIgnoreMember) throw();
class CombatBehaviorController;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char groupState[0x20];
  ActorHandle hAttacker, hTarget;
  char cacheState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
inline CombatController *CurrentController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}
class CombatUtilities {
public:
  static bool IsActorFightingTarget(Actor *apActor, Actor *apTarget) throw();
};
class CombatAIFormulas {
public:
  static float CalcDistractChance(Actor *apActor, Actor *apTarget) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
class CombatTargetLocation;
class CombatBehaviorContextFlankingMovement {
public:
  NiPointer<CombatTargetLocation> spTargetLocation;
  bool CheckShouldDistract() const;
};
// src: PC_PDB_2019 0x1411175a0
bool CombatBehaviorContextFlankingMovement::CheckShouldDistract() const {
  bool distract = false;
  CombatController *c = CurrentController();
  CombatGroup *group = c->pCombatGroup;
  if (group->uiMemberCount > 1) {
    ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, c->hTarget));
    if (CombatUtilities::IsActorFightingTarget(sptarget.actor, spattacker.actor) &&
        CombatGroup_FindMemberEngagingActor(group, sptarget.actor, spattacker.actor))
      distract = CombatAIFormulas::CalcDistractChance(spattacker.actor, sptarget.actor) >=
                 BSRandom::Float0To1();
  }
  return distract;
}
}   // namespace ns_CombatBehaviorContextFlankingMovement_CheckShouldDistract
