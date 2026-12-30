// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include <new>
#include "shared/CombatPathController.h"
#include "types/CombatGroup.h"

// @f4 0x141199a10  game/ai/combat/CombatBehaviorSearch.cpp:1273
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_CombatBehaviorSearchTakeCover_Update {
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS

static inline bool inCover(const Actor &state) {
  return state.nStance - 2u <= 3;
}
static inline bool exitingCover(const ActorState *state) {
  return (state->nStance - 2u <= 3) && ((state->nGunState - 6u) & ~2u) == 0;
}
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  T *operator->() const { return ptr; }
  NiPointer &operator=(T *p) {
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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out = static_cast<Actor *>(entry.object);
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
      out = 0;
    }
  } else
    out = 0;
  return out.ptr != 0;
}

// A by-value copy gives the selected handle its own storage.
struct ActorHandleCopy {
  ActorHandle id;
  ActorHandleCopy(const ActorHandle &h) : id(h) {}
  ActorHandleCopy(const ActorHandleCopy &h) : id(h.id) {}
};
extern const ActorHandleCopy BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandleCopy handle;
  ActorSource(ActorHandleCopy h, Actor *ptr)
      : direct(ptr), handle(!ptr ? h : BSUntypedPointerHandle_21_5_hNull) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.id.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.id, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController {
public:
  char state[0x40];
  CombatGroup *pCombatGroup;
  char state2[0x68 - 0x48];
  ActorHandle hAttacker, hTarget;
  char updateState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
  CombatController *GetCombatController() const {
    return pController->pCombatController;
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
public:
  ActorHandle actorHandle;
  unsigned eState;
  int eLastState;
  bool moving() const {
    return eState == 1 || eState == 3 || eState == 7 || eState == 9;
  }
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual void Update();
  virtual void Queue();
  virtual void Repath();
};
class CombatCoverSearchResult : public NiRefObject {};
class CombatCoverLocation {
public:
  char location[0xac];
  unsigned flags;
  bool test(unsigned bit) const { return (flags >> bit) & 1; }
};
extern void *operator_new(size_t);
class CombatAimController {};
class CombatCoverSearch;
class CombatEnterCoverPathController : public CombatPathController {
  char controllerData[0x40];

public:
  void *operator new(size_t size) { return operator_new(size); }
  CombatEnterCoverPathController(CombatCoverLocation *, float, float, float,
                                 float);
};
struct CommandOptions {
  unsigned bits;
  CommandOptions(unsigned flags) : bits(flags) {}
};
class CombatDisableAimController : public CombatAimController {
  char controllerData[0x40];

public:
  void *operator new(size_t size) { return operator_new(size); }
  CombatDisableAimController(void *, unsigned, CommandOptions);
};

extern bool CombatCoverSearchResult_GetResult(CombatCoverSearchResult *,
                          NiPointer<CombatCoverLocation> &);
extern void CombatEnterCoverPathController_SetDisableAimController(CombatEnterCoverPathController *,
                          CombatAimController *);
extern void CombatPath_AddPathController(CombatPath *, CombatPathController *);
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);
extern bool CombatCoverActorUtilities_StartAttackFromCover(Actor *);
extern float BSRandom_Float(float, float);
extern float AITimer_fTimer, fCombatSearchTakeCoverWaitTimeMin_uValue_str, fCombatSearchTakeCoverWaitTimeMax_uValue_str, fCombatSearchTakeCoverPeekTimeMin_uValue_str,
    fCombatSearchTakeCoverPeekTimeMax_uValue_str;
extern const float real_ff7fffff;
class CombatBehaviorSearchTakeCover {
public:
  NiPointer<CombatPath> spPath;
  NiPointer<CombatCoverSearch> spCoverSearch;
  NiPointer<CombatCoverSearchResult> spCoverSearchResult;
  NiPointer<CombatCoverLocation> spCoverLocation;
  NiPointer<CombatAimController> spAimController;
  AITimer WaitTimer;
  void Update();
};
// src: PC_PDB_2019 0x141199a10
void CombatBehaviorSearchTakeCover::Update() {
  if (spPath.ptr) {
    spPath->Update();
    CombatPath *path = spPath.ptr;
    if (path->eState == 6) {
      CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
      CombatBehaviorThread_SetFailed(thread, true);
      CombatBehaviorThread_Ascend(thread);
      return;
    }
    if (spCoverSearchResult.ptr &&
        (path->eLastState == 1 || path->eLastState == 7) && !spPath->moving()) {
      CombatCoverSearchResult_GetResult(spCoverSearchResult.ptr, spCoverLocation);
      spCoverSearchResult = 0;
      CombatEnterCoverPathController *cover =
          new CombatEnterCoverPathController(spCoverLocation.ptr, real_ff7fffff,
                                             real_ff7fffff, real_ff7fffff,
                                             real_ff7fffff);
      CombatDisableAimController *aim = new CombatDisableAimController(
          CombatBehaviorController_pCurrentThread->GetCombatController(), 6, 0x80000000);
      CombatEnterCoverPathController_SetDisableAimController(cover, aim);
      CombatPath_AddPathController(spPath.ptr, cover);
      spPath->Repath();
    } else if (path->eState == 5) {
      float wait = BSRandom_Float(fCombatSearchTakeCoverWaitTimeMin_uValue_str, fCombatSearchTakeCoverWaitTimeMax_uValue_str);
      if (!spCoverLocation->test(10) && !spCoverLocation->test(11))
        wait += BSRandom_Float(fCombatSearchTakeCoverPeekTimeMin_uValue_str, fCombatSearchTakeCoverPeekTimeMax_uValue_str);
      WaitTimer.fStartTime = AITimer_fTimer;
      WaitTimer.fTargetTime = wait;
      spPath = 0;
    }
  } else if (AITimer_fTimer - WaitTimer.fStartTime >= WaitTimer.fTargetTime) {
    CombatController *controller = CombatBehaviorController_pCurrentThread->GetCombatController();
    ActorRef spattacker(
        ActorSource(controller->hAttacker, controller->spCachedAttacker));
    Actor *actor = spattacker.actor;

    if (inCover(*actor) && !exitingCover(actor) && spCoverLocation->test(11) &&
        CombatCoverActorUtilities_StartAttackFromCover(actor)) {
      float wait = BSRandom_Float(fCombatSearchTakeCoverPeekTimeMin_uValue_str, fCombatSearchTakeCoverPeekTimeMax_uValue_str);
      WaitTimer.fStartTime = AITimer_fTimer;
      WaitTimer.fTargetTime = wait;
    } else
      CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
  }
}
}   // namespace ns_CombatBehaviorSearchTakeCover_Update
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
