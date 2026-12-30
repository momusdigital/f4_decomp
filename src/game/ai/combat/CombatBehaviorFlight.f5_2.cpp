// Functions of game/ai/combat/CombatBehaviorFlight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/HandleManager.h"

// @f4 0x141150d00  game/ai/combat/CombatBehaviorFlight.cpp:862
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, size_t aSize,
                           unsigned auiAlignment, bool abAlignmentRequired);

struct CombatPathFlag {
  __int64 iFlags;
  CombatPathFlag(__int64 f) : iFlags(f) {}
};
template <class T> class CombatFlagsT {
public:
  T flags;
  template <class F> CombatFlagsT(const F &f) : flags(f.iFlags) {}
};
template <class T> class IntrusivePtr {
public:
  T *ptr;
  IntrusivePtr() : ptr(0) {}
  IntrusivePtr(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRefCount();
  }
  IntrusivePtr(const IntrusivePtr &o) : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~IntrusivePtr() {
    if (ptr) {
      if (!_InterlockedDecrement(&ptr->refCount))
        ptr->DeleteThis();
    }
  }
  IntrusivePtr &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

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
class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState* pCombatState;
  struct Style {
    char combatParameters[0x1b4];
    float minHoverRange, maxHoverRange;
  };
  Style *pCombatStyle;
  char steering[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};

class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  void SetFailed(bool);
  void Ascend();
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

extern unsigned CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount, CombatBehaviorTrackedFlightAction_uiActiveCount;
extern Actor *pPlayer_2;
extern bool Actor_GetInjured(const Actor *);
extern void Actor_FindClosestLandingZones(Actor *, const NiPoint3 &, TESObjectREFR *&,
                          TESObjectREFR *&);
extern TESObjectREFR *Actor_FindClosestLandingZone(Actor *, const NiPoint3 &, bool, bool);
extern bool TESObjectREFR_IsDragonCrashMarker(const TESObjectREFR *);
class CombatPath : public NiRefObject {
public:
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Start();
};
class CombatDisableActionController : public NiRefObject {
public:
  void *actionState;
  CombatDisableActionController(Actor *);
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate((MemoryManager *)MemoryManager_Instance_cbuffer, size, 0, false);
  }
};
extern CombatPath *CombatPathUtilities_CreateLandingPath(Actor *, TESObjectREFR *, int,
                                 CombatFlagsT<__int64>);
class CombatBehaviorLand {
public:
  IntrusivePtr<CombatPath> spPath;
  IntrusivePtr<CombatDisableActionController> spDisableActionController;
  float fDistance;
  void Enter();
};
struct AlignedPosition {
  union {
    __m128 vector;
    struct {
      float x, y, z, w;
    };
  };
  AlignedPosition(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
static inline float distanceSquared2D(const TESObjectREFR *marker,
                                      AlignedPosition position) {
  __m128 delta = _mm_sub_ps(marker->position, position.vector);
  return delta.m128_f32[0] * delta.m128_f32[0] +
         delta.m128_f32[1] * delta.m128_f32[1];
}
// src: PC_PDB_2019 0x141150d00
void CombatBehaviorLand::Enter() {
  if (CombatBehaviorTrackedFlightAction_CombatBehaviorLand_uiActiveCount <= 1 && CombatBehaviorTrackedFlightAction_uiActiveCount <= 1) {
    CombatController *c = CombatBehaviorController_pCurrentThread->pController->pCombatController;
    ActorRef spattacker(
        ActorSource(c->spCachedAttacker, ActorHandle(c->hAttacker)));
    bool injured = Actor_GetInjured(spattacker.actor);
    const NiPoint3 &position =
        injured ? pPlayer_2->location : spattacker.actor->location;
    TESObjectREFR *marker = 0;
    if (fDistance != FLT_MAX && injured) {
      TESObjectREFR *pclosestLandMarker = 0;
      TESObjectREFR *pclosestCrashMarker = 0;
      Actor_FindClosestLandingZones(spattacker.actor, position, pclosestLandMarker,
                    pclosestCrashMarker);
      if (pclosestCrashMarker &&
          distanceSquared2D(pclosestCrashMarker, position) <
              fDistance * fDistance)
        marker = pclosestCrashMarker;
      else if (pclosestLandMarker &&
               distanceSquared2D(pclosestLandMarker, position) <
                   fDistance * fDistance)
        marker = pclosestLandMarker;
    } else {
      TESObjectREFR *closest =
          Actor_FindClosestLandingZone(spattacker.actor, position, true, injured);
      if (closest &&
          distanceSquared2D(closest, position) < fDistance * fDistance)
        marker = closest;
    }
    if (marker) {

      int type = TESObjectREFR_IsDragonCrashMarker(marker) ? 2 : 0;
      spPath = CombatPathUtilities_CreateLandingPath(spattacker.actor, marker, type, CombatPathFlag(5));
      spPath.ptr->Start();
      spDisableActionController =
          new CombatDisableActionController(spattacker.actor);
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *t = CombatBehaviorController_pCurrentThread;
    t->SetFailed(true);
    t->Ascend();
  }
}
