// Functions of game/ai/combat/CombatAimController in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <math.h>
#include "Actor.h"
#include "Setting.h"
#include "shared/ActorStance.h"
#include "shared/BGSEquipIndex.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "shared/CombatTargetPtrProxy.h"
#include "shared/BGSSaveGameBuffer.h"
#include "TESObjectREFR.h"
#include "types/TESObjectCELL.h"
#include "types/CombatController.h"

// @f4 0x140fef740  game/ai/combat/CombatAimController.cpp:238
namespace ns_CombatAimController_HasTargetLOS_float {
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
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
};
class DetectionState;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                        DETECTION_PRIORITY aePriority) throw();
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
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
  ActorSource() throw() : direct(0), handle(0) {}
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatTargetPtr {
public:
  NiPointer<TESObjectREFR> held;
  TESObjectREFR *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
};
struct AITimeStamp {
  float value;
  float get() const { return value; }
};
class DetectionState {
public:
  char stateData[0x10];
  NiPoint3 location;
  char moreData[0x24];
  AITimeStamp fTime;
  char moreData2[0xc];
  unsigned flags;
  bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct CombatState {
  char infoData[0x27];
  bool bTarget360LOS;
  char infoData2[0x8];
  NiPoint3 lastSeenLocation;
  char moreData[0xc];
  AITimeStamp fTargetLastSeenTimeStamp;
};
extern float AITimer_fTimer;
struct CombatController {
  char controllerData[0x48];
  CombatState *pTargetInfo;
  char moreData[0x18];
  ActorHandle hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const throw();
  ActorSource GetAttacker() const throw() {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             pCombatController->hAttacker)
               : ActorSource();
  }
  static bool IsRecent(AITimeStamp t, float afTime) throw() { return !(AITimer_fTimer - t.get() > afTime); }
  bool HasTargetLOS(float afTime) const;
};
// src: PC_PDB_2019 0x140fef740
bool CombatAimController::HasTargetLOS(float afTime) const {
  bool good = false;
  if (hTarget && !(pCombatController && pCombatController->hTarget == hTarget)) {
    ActorRef spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    if (spattacker.actor && sptarget.ref) {
      DetectionState *state =
          spattacker.actor->RequestDetectionState(sptarget.pActor, DETECTION_PRIORITY_HIGH);
      good = !sptarget.pActor || (state && (state->GetFlag(3) || IsRecent(state->fTime, afTime)));
    }
  } else {
    CombatState *info = pCombatController->pTargetInfo;
    good = info->bTarget360LOS || IsRecent(info->fTargetLastSeenTimeStamp, afTime);
  }
  return good;
}
}   // namespace ns_CombatAimController_HasTargetLOS_float

// @f4 0x140fefe10  game/ai/combat/CombatAimController.cpp:312
namespace ns_CombatAimController_IsTargetSeen {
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
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
};
class DetectionState;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                        DETECTION_PRIORITY aePriority) throw();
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
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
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
  ActorSource() throw() : direct(0), handle(0) {}
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class CombatTargetPtr {
public:
  NiPointer<TESObjectREFR> held;
  TESObjectREFR *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &) throw();
};
struct AITimeStamp {
  float value;
  float get() const { return value; }
};
class DetectionState {
public:
  char stateData[0x10];
  NiPoint3 location;
  char moreData[0x24];
  AITimeStamp fTime;
  char moreData2[0xc];
  unsigned flags;
};
struct CombatState {
  char infoData[0x27];
  bool bTarget360LOS;
  char infoData2[0x8];
  NiPoint3 lastSeenLocation;
  char moreData[0xc];
  AITimeStamp fTargetLastSeenTimeStamp;
};
extern float AITimer_fTimer;
extern float fCombatAimLastSeenLocationTimeLimit_uValue_str;
struct CombatController {
  char controllerData[0x48];
  CombatState *pTargetInfo;
  char moreData[0x18];
  ActorHandle hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const throw();
  ActorSource GetAttacker() const throw() {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             pCombatController->hAttacker)
               : ActorSource();
  }
  static bool IsRecent(AITimeStamp t) throw() { return AITimer_fTimer - t.get() < fCombatAimLastSeenLocationTimeLimit_uValue_str; }
  bool IsTargetSeen() const;
};
// src: PC_PDB_2019 0x140fefe10
bool CombatAimController::IsTargetSeen() const {
  bool seen;
  if (hTarget && !(pCombatController && pCombatController->hTarget == hTarget)) {
    ActorRef spattacker(GetAttacker());
    CombatTargetPtr sptarget(GetTarget());
    DetectionState *state = 0;
    if (spattacker.actor && sptarget.ref)
      state = spattacker.actor->RequestDetectionState(sptarget.pActor, DETECTION_PRIORITY_HIGH);
    seen = !sptarget.pActor || (state && IsRecent(state->fTime));
  } else {
    seen = IsRecent(pCombatController->pTargetInfo->fTargetLastSeenTimeStamp);
  }
  return seen;
}
}   // namespace ns_CombatAimController_IsTargetSeen

// @f4 0x140feffe0  game/ai/combat/CombatAimController.cpp:330
namespace ns_CombatAimController_GetTargetLastSeenLocation {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  NiRefObject handle;
};
class DetectionState;
enum DETECTION_PRIORITY { DETECTION_PRIORITY_LOW = 0, DETECTION_PRIORITY_HIGH = 3 };
class Actor : public TESObjectREFR {
public:
  DetectionState *RequestDetectionState(Actor *apTarget,
                                        DETECTION_PRIORITY aePriority);
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
};
struct AITimeStamp {
  float fTimeStamp;
  float get() const { return fTimeStamp; }
};
class DetectionState {
public:
  char stateData[0x10];
  NiPoint3 location;
  char moreData[0x24];
  AITimeStamp fTime;
};
struct CombatState {
  char infoData[0x30];
  NiPoint3 lastSeenLocation;
  char moreData[0xc];
  AITimeStamp fTargetLastSeenTimeStamp;
};
struct CombatController {
  char controllerData[0x48];
  CombatState *pTargetInfo;
  char moreData[0x18];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
extern float AITimer_fTimer;
extern const float fCombatAimLastSeenLocationTimeLimit_uValue_str;
class CombatAimController {
public:
  static bool IsRecent(AITimeStamp t) { return AITimer_fTimer - t.get() < fCombatAimLastSeenLocationTimeLimit_uValue_str; }
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  unsigned Flags;
  float UpdateTimer[2];
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
  bool GetTargetLastSeenLocation(NiPoint3 &arLocation) const;
};
// src: PC_PDB_2019 0x140feffe0
bool CombatAimController::GetTargetLastSeenLocation(NiPoint3 &arLocation) const {
  bool good = false;
  if (!hTarget || (pCombatController && pCombatController->hTarget == hTarget)) {
    CombatState *info = pCombatController->pTargetInfo;
    if (IsRecent(info->fTargetLastSeenTimeStamp)) {
      arLocation = info->lastSeenLocation;
      good = true;
    }
  } else {
    ActorRef spattacker(GetAttacker());
    Actor *held = spattacker.held;
    Actor *attacker = spattacker.actor;
    {
    CombatTargetPtr sptarget(GetTarget());
    if (attacker && sptarget.ref) {
      DetectionState *state =
          attacker->RequestDetectionState(sptarget.pActor, DETECTION_PRIORITY_HIGH);
      if (!sptarget.pActor || (state && IsRecent(state->fTime))) {
        const NiPoint3 &loc = state ? state->location
                                    : *(NiPoint3 *)((char *)sptarget.ref + 0xd0);
        arLocation = loc;
        good = true;
      }
    }
    if (sptarget.held) {
      sptarget.held->handle.release();
      held = spattacker.held;
    }
    }
    if (held)
      held->handle.release();
  }
  return good;
}
}   // namespace ns_CombatAimController_GetTargetLastSeenLocation

// @f4 0x140ff1420  game/ai/combat/CombatAimController.cpp:676
namespace ns_CombatMeleeAimController_Update {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void destroy();
  volatile long count;
  void release() {
    if (!(_InterlockedDecrement(&count) & 0x3ff))
      destroy();
  }
};
class TESObjectREFR {
public:
  char formData[0x20];
  NiRefObject handle;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x43c - sizeof(TESObjectREFR)];
  unsigned actorFlags;
};
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const unsigned &, Actor *&);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource() : direct(0), handle(0) {}
  ActorSource(const ActorSource &s) : direct(s.direct), handle(s.handle) {}
  ActorSource(Actor *a, const ActorHandle &h)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};

struct ActorRef {
  Actor *held;
  Actor *actor;
  ActorRef(const ActorSource &source) : held(0) {
    if (source.handle) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle.value, held);
      actor = held;
    } else
      actor = source.direct;
  }
};

class CombatTargetPtr {
public:
  TESObjectREFR *held, *ref;
  Actor *pActor;
  CombatTargetPtr(const CombatTargetPtrProxy &);
  void release() {
    if (held)
      held->handle.release();
  }
};
struct CombatController {
  char controllerData[0x50];
  struct Inventory {
    char data[0x1bc];
    float reach;
  } *pInventory;
  char state[0x10];
  unsigned hAttacker;
  unsigned hTarget;
  char targetData[0x108];
  Actor *spCachedAttacker;
};
struct CombatFlags {
  unsigned bits;
  bool test(unsigned bit) const { return ((bits >> bit) & 1) != 0; }
  void set(unsigned bit, bool value) {
    if (value)
      bits |= 1u << bit;
    else
      bits &= ~(1u << bit);
  }
};
extern float AITimer_fTimer;
class CombatAimController {
public:
  virtual bool CheckAim(float);
  unsigned references, controllerID;
  CombatController *pCombatController;
  NiPoint3 AimLocation;
  unsigned hTarget, ePriority, eCurrentPriority, uiOwnerID;
  CombatFlags Flags;
  struct Timer {
    float startTime, targetTime;
    void Start(float time) {
      startTime = AITimer_fTimer;
      targetTime = time;
    }
  } UpdateTimer;
  bool HasTargetLOS() const;
  CombatTargetPtrProxy GetTarget() const;
  ActorSource GetAttacker() const {
    return pCombatController
               ? ActorSource(pCombatController->spCachedAttacker,
                             ActorHandle(pCombatController->hAttacker))
               : ActorSource();
  }
};

extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(TESObjectREFR const *, TESObjectREFR const *);
extern ActorHandle hPlayer_2;
extern float fCombatAimMeleeHighPriorityPlayerUpdateTime_uValue_str, fCombatAimMeleeHighPriorityUpdateTime_uValue_str, fCombatAimMeleeUpdateTime_uValue_str, AITimer_fTimer;
class CombatTrackTargetAimController : public CombatAimController {
public:
  virtual void Update();
  char trackingState[8];
};
class CombatMeleeAimController : public CombatTrackTargetAimController {
public:
  virtual void Update();
  float fMinDistance;
};
// src: PC_PDB_2019 0x140ff1420
void CombatMeleeAimController::Update() {
  Flags.set(0, false);
  eCurrentPriority = ePriority;
  if (HasTargetLOS()) {
    CombatTrackTargetAimController::Update();
    if (Flags.test(0) && !Flags.test(14)) {
      ActorRef spattacker(GetAttacker());
      Actor *attacker = spattacker.actor;
      Actor *held = spattacker.held;
      {
        CombatTargetPtr sptarget(GetTarget());
        float reach = pCombatController->pInventory->reach + fMinDistance;
        eCurrentPriority =
            (!((unsigned char)(attacker->actorFlags >> 20) & 1) &&
             CombatUtilities_CalculateDistanceSquared_TESObjectREFR(attacker, sptarget.ref) < reach * reach)
                ? 5
                : ePriority;
        if (sptarget.held) {
          sptarget.held->handle.release();
          held = spattacker.held;
        }
      }
      if (held)
        held->handle.release();
    }
  }
  float duration;
  if (eCurrentPriority == 5) {
    const ActorHandle target =
        hTarget ? ActorHandle(hTarget)
                : ActorHandle(pCombatController
                                  ? ActorHandle(pCombatController->hTarget)
                                  : ActorHandle(BSUntypedPointerHandle_21_5_hNull));
    duration =
        target.value == hPlayer_2.value ? fCombatAimMeleeHighPriorityPlayerUpdateTime_uValue_str : fCombatAimMeleeHighPriorityUpdateTime_uValue_str;
  } else
    duration = fCombatAimMeleeUpdateTime_uValue_str;
  UpdateTimer.Start(duration);
}
}   // namespace ns_CombatMeleeAimController_Update

// @f4 0x140ff29f0  game/ai/combat/CombatAimController.cpp:966
namespace ns_CombatProjectileAimController_CheckExactAim_Actor {


class BGSEquipIndex
{
public:
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;  // 0x00 name is a guess
};

// Projectile record data; field names are guesses.
class BGSProjectileData
{
public:
    unsigned int uiFlags;  // 0xC0 in BGSProjectile
    float fGravity;        // 0xC4 in BGSProjectile
};

class BGSProjectile
{
public:
    bool IsFlag17Set() const { return (data.uiFlags >> 17) & 1; }  // flag meaning unknown

    virtual ~BGSProjectile();

    uint64_t uiUnknown08;  // 0x08 meaning unknown
    uint64_t uiUnknown10;  // 0x10 meaning unknown
    uint64_t uiUnknown18;  // 0x18 meaning unknown
    uint64_t uiUnknown20;  // 0x20 meaning unknown
    uint64_t uiUnknown28;  // 0x28 meaning unknown
    uint64_t uiUnknown30;  // 0x30 meaning unknown
    uint64_t uiUnknown38;  // 0x38 meaning unknown
    uint64_t uiUnknown40;  // 0x40 meaning unknown
    uint64_t uiUnknown48;  // 0x48 meaning unknown
    uint64_t uiUnknown50;  // 0x50 meaning unknown
    uint64_t uiUnknown58;  // 0x58 meaning unknown
    uint64_t uiUnknown60;  // 0x60 meaning unknown
    uint64_t uiUnknown68;  // 0x68 meaning unknown
    uint64_t uiUnknown70;  // 0x70 meaning unknown
    uint64_t uiUnknown78;  // 0x78 meaning unknown
    uint64_t uiUnknown80;  // 0x80 meaning unknown
    uint64_t uiUnknown88;  // 0x88 meaning unknown
    uint64_t uiUnknown90;  // 0x90 meaning unknown
    uint64_t uiUnknown98;  // 0x98 meaning unknown
    uint64_t uiUnknownA0;  // 0xA0 meaning unknown
    uint64_t uiUnknownA8;  // 0xA8 meaning unknown
    uint64_t uiUnknownB0;  // 0xB0 meaning unknown
    uint64_t uiUnknownB8;  // 0xB8 meaning unknown
    BGSProjectileData data;  // 0xC0
};


extern float AITimer_fTimer;  // current AI time (guess)
extern float CombatUtilities_fWorldGravity;  // gravity scale setting value (guess)


class CombatAimControllerBase
{
public:
    virtual ~CombatAimControllerBase();
    virtual void UnknownVirtual08();  // placeholder, not used here
    virtual void UnknownVirtual10();  // placeholder, not used here
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void UnknownVirtual20();  // placeholder, not used here

    unsigned int uiUnknown08;  // 0x08 meaning unknown
};

class CombatAimController : public CombatAimControllerBase
{
public:
    virtual void UnknownVirtual28();  // placeholder, not used here
    virtual void UnknownVirtual30();  // placeholder, not used here
    virtual void UnknownVirtual38();  // placeholder, not used here
    virtual void UnknownVirtual40();  // placeholder, not used here
    virtual void UnknownVirtual48();  // placeholder, not used here
    virtual bool CheckAim(float afMaxAngle);
    virtual void UnknownVirtual58();  // placeholder, not used here
    virtual void UnknownVirtual60();  // placeholder, not used here
    virtual void Update();

    CombatController* pCombatController;  // 0x10
    NiPoint3 AimLocation;                 // 0x18
    unsigned int hTarget;                 // 0x24
    int ePriority;                        // 0x28
    int eCurrentPriority;                 // 0x2C
    unsigned int uiOwnerID;               // 0x30
    int Flags;                            // 0x34
    AITimer UpdateTimer;                  // 0x38
};

class CombatProjectileAimController : public CombatAimController
{
public:
    bool CheckExactAim(Actor& arAttacker, TESObjectREFR& arTarget, const ActorStance& arStance,
                       const NiPoint3& arLocation, const NiPoint3& arRotation, const NiPoint3& arTargetAimLocation);
    bool CheckProjectileAim(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arFireLocation,
                            const NiPoint3& arAimLocation, const NiPoint3& arTargetAimLocation) const;
    static bool CalculateFireLocation(const Actor* apAttacker, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                                      const NiPoint3& arLocation, const NiPoint3& arRotation,
                                      const NiPoint3& arTargetAimLocation, NiPoint3& arFireLocation);

    BGSProjectile* pProjectile;        // 0x40
    float fProjectileSpeed;            // 0x48
    float fProjectileRadius;           // 0x4C
    float fProjectileDelay;            // 0x50
    NiPoint3 AnticipatedLocation;      // 0x54
    NiPoint3 AnticipatedRotation;      // 0x60
    float fAnticipatedAimAngleX;       // 0x6C NiPoint2 AnticipatedAimAngles
    float fAnticipatedAimAngleY;       // 0x70
    NiPoint3 AnticipatedFireLocation;  // 0x74
};

class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc);
};

// src: PC_PDB_2019 0x140ff29f0
bool CombatProjectileAimController::CheckExactAim(Actor& arAttacker, TESObjectREFR& arTarget,
                                                  const ActorStance& arStance, const NiPoint3& arLocation,
                                                  const NiPoint3& arRotation, const NiPoint3& arTargetAimLocation)
{
    if (AITimer_fTimer > UpdateTimer.fStartTime)
        Update();

    NiPoint3 fireLocation;
    // Only the low byte of the owner ID is used as the equip index.
    CalculateFireLocation(&arAttacker, BGSEquipIndex(static_cast<unsigned char>(uiOwnerID)), arStance, arLocation,
                          arRotation, arTargetAimLocation, fireLocation);

    NiPoint3 aimLocation;
    aimLocation = arTargetAimLocation;
    if (pProjectile && fProjectileSpeed < FLT_MAX)
    {
        float fGravity = (pProjectile->IsFlag17Set() ? 1.0f : pProjectile->data.fGravity) * CombatUtilities_fWorldGravity;
        if (fGravity > 0.0f)
        {
            float fDeltaX = aimLocation.x - fireLocation.x;
            float fDeltaY = aimLocation.y - fireLocation.y;
            float fDeltaZ = aimLocation.z - fireLocation.z;
            float fDistance = sqrtf(fDeltaX * fDeltaX + fDeltaY * fDeltaY);
            float fAngle = CombatUtilities::FindAngleOfProjectile(fDistance, fDeltaZ, fProjectileSpeed, fGravity,
                                                                  false);
            aimLocation.z = tanf(fAngle) * fDistance + AnticipatedFireLocation.z;
        }
    }

    return CheckProjectileAim(&arAttacker, &arTarget, fireLocation, aimLocation, arTargetAimLocation);
}
}   // namespace ns_CombatProjectileAimController_CheckExactAim_Actor

// @f4 0x140ff2b70  game/ai/combat/CombatAimController.cpp:990
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatProjectileAimController_CheckProjectileAim {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

enum { kActorReference = 65 };

inline bool HasFormFlag(const TESForm &form, unsigned bit) { return ((form.iFormFlags >> bit) & 1) != 0; }
inline float SqrLength(const NiPoint3 &point) { return point.Dot(point); }

class BGSProjectile;
class BGSExplosion;
class CombatAimController {
  public:
    char controllerState[52];
    unsigned Flags;
    bool HasFlag(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
    char UpdateTimer[8];
};
class CombatProjectileAimController : public CombatAimController {
  public:
    BGSProjectile *pProjectile;
    float fProjectileSpeed, fProjectileRadius;
    bool CheckProjectileAim(Actor *, TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &) const;
};

extern SettingT<GameSettingCollection> fCombatAimProjectileSuppressiveFireHitFraction,
    fCombatAimProjectileDestructibleMinDistance, fCombatAimProjectileDestructibleExplosionMinDamage,
    fCombatAimProjectileDestructibleMaxDamage;
extern bool CombatUtilities_CalculateProjectileLOS(class Actor *apActor, class BGSProjectile *apProjectile, float afProjectileSpeed,
                          class NiPoint3 const &arStartLocation, class NiPoint3 const &arTargetedPoint,
                          class NiPoint3 *apHitLocation, class TESObjectREFR **apRefHit,
                          float *apDistanceFraction);
extern bool Actor_IsInCombatWithActor(Actor const *self, class Actor *apActor);
extern bool MagicCaster_RunExplosionLOSPick(class NiPoint3 const &arLocation, class Actor *apTarget);
extern bool CombatAimController_IsTargetSeen(CombatAimController const *self);
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(class TESObjectREFR const *apRef, class NiPoint3 const &arLocation);
extern float BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_TESObjectREFR(class TESObjectREFR *apRef, float afRequiredRadius, float afRequiredDamage,
                           class BGSExplosion **apOutExplosion);

// src: PC_PDB_2019 0x140ff2b70
bool CombatProjectileAimController::CheckProjectileAim(Actor *apAttacker, TESObjectREFR *apTarget,
                                                       const NiPoint3 &arFireLocation,
                                                       const NiPoint3 &arAimLocation,
                                                       const NiPoint3 &arTargetLocation) const {
    TESObjectREFR *phitRef = 0;
    float fhitFraction = 0.0f;
    NiPoint3 hitLocation = NiPoint3::ZERO;
    bool clear = true;
    if (!CombatUtilities_CalculateProjectileLOS(apAttacker, pProjectile, fProjectileSpeed, arFireLocation, arAimLocation, &hitLocation,
                       &phitRef, &fhitFraction)) {
        clear = false;
        Actor *hitActor = 0;
        if (phitRef)
            hitActor = phitRef->cFormType == kActorReference ? static_cast<Actor *>(phitRef) : 0;
        Actor *targetActor = 0;
        if (apTarget)
            targetActor = apTarget->cFormType == kActorReference ? static_cast<Actor *>(apTarget) : 0;
        if (phitRef && (phitRef == apTarget ||
                        (HasFlag(2) && targetActor && hitActor && Actor_IsInCombatWithActor(apAttacker, hitActor)))) {
            clear = true;
        } else if (targetActor && !hitActor && fProjectileRadius > 0.0f &&
                   SqrLength(hitLocation - arTargetLocation) < fProjectileRadius * fProjectileRadius) {
            NiPoint3 modifiedHitLocation = hitLocation - (hitLocation - arFireLocation) * 0.0001f;
            if (MagicCaster_RunExplosionLOSPick(modifiedHitLocation, targetActor))
                clear = true;
        }
        if (!clear && !hitActor) {
            if ((Flags & 0x3000) && fhitFraction > fCombatAimProjectileSuppressiveFireHitFraction.Float() &&
                !CombatAimController_IsTargetSeen(this)) {
                clear = true;
            } else if (phitRef && HasFormFlag(*phitRef, 24) && !HasFormFlag(*phitRef, 23)) {
                if (CombatUtilities_CalculateDistanceSquared_NiPoint3(phitRef, arFireLocation) >
                    fCombatAimProjectileDestructibleMinDistance.Float() *
                        fCombatAimProjectileDestructibleMinDistance.Float()) {
                    float requiredDamage = fCombatAimProjectileDestructibleExplosionMinDamage.Float();
                    float distance = sqrtf(CombatUtilities_CalculateDistanceSquared_NiPoint3(phitRef, arTargetLocation));
                    if (fCombatAimProjectileDestructibleMaxDamage.Float() >
                        BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_TESObjectREFR(phitRef, distance, requiredDamage, 0))
                        clear = true;
                }
            }
        }
    }
    return clear;
}
}   // namespace ns_CombatProjectileAimController_CheckProjectileAim
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140ff2e80  game/ai/combat/CombatAimController.cpp:1310
namespace ns_CombatProjectileAimController_CalculateFireLocation_BGSEquipIndex {

extern const NiPoint2 NiPoint2_ZERO;   // NiPoint2::ZERO
extern const float real_7f7fffff;



class CombatUtilities {
public:
    static void GetAimAnglesFromVector(const NiPoint3& arVector, float& arHeading, float& arPitch);
    static void GetAimAnglesFromVector(const NiPoint3& arVector, const NiPoint3& arRotation, float& arHeading, float& arPitch);
};

namespace ActorUtils {
void ApplyActorRotation(const NiPoint3& arRotation, NiPoint3& arPoint);
}

class CombatProjectileAimController {
public:
    static bool CalculateFireLocation(const Actor* apActor, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                                      const NiPoint3& arActorLocation, const NiPoint3& arActorRotation,
                                      const NiPoint3& arAimLocation, NiPoint3& arFireLocation);
    static bool CalculateFireLocationOffset(const Actor* apActor, BGSEquipIndex aEquipIndex, const ActorStance& arStance,
                                            const NiPoint2& arAimAngles, NiPoint3& arFireLocationOffset);
};

// src: PC_PDB_2019 0x140ff2e80
bool CombatProjectileAimController::CalculateFireLocation(const Actor* apActor, BGSEquipIndex aEquipIndex,
                                                          const ActorStance& arStance, const NiPoint3& arActorLocation,
                                                          const NiPoint3& arActorRotation, const NiPoint3& arAimLocation,
                                                          NiPoint3& arFireLocation)
{
    NiPoint3 aimVec = arAimLocation - arActorLocation;
    aimVec.z -= apActor->GetStanceLookingHeight(arStance);
    NiPoint2 aimAngles = NiPoint2_ZERO;
    NiPoint3 actorRotation = arActorRotation;
    if (actorRotation.z == real_7f7fffff)
        CombatUtilities::GetAimAnglesFromVector(aimVec, actorRotation.z, aimAngles.y);
    else
        CombatUtilities::GetAimAnglesFromVector(aimVec, actorRotation, aimAngles.x, aimAngles.y);
    bool bresult = CalculateFireLocationOffset(apActor, aEquipIndex, arStance, aimAngles, arFireLocation);
    ActorUtils::ApplyActorRotation(actorRotation, arFireLocation);
    arFireLocation += arActorLocation;
    return bresult;
}
}   // namespace ns_CombatProjectileAimController_CalculateFireLocation_BGSEquipIndex

// @f4 0x140ff41f0  game/ai/combat/CombatAimController.cpp:1147
namespace ns_CombatProjectileAimController_CalculateAimLocation_TESObjectREFR {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    NiPoint3 d = {x - p.x, y - p.y, z - p.z};
    return d;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float lengthXY() const { return sqrtf(x * x + y * y); }
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct BGSProjectile {
  char formData[0xc0];
  unsigned flags;
  float Data_fGravity;
  bool unitScale() const { return ((flags >> 17) & 1) != 0; }
};
struct CombatProjectileAimController {
  char controllerState[0x34];
  unsigned flags;
  char forms[8];
  BGSProjectile *pProjectile;
  float speed, interval, delay;
  char settings[0x20];
  NiPoint3 AnticipatedFireLocation;
  char targetState[0x28];
  float fFireTime;
  bool usesOwnDelay() const { return ((flags >> 10) & 1) != 0; }
};
struct CombatTarget;
extern const float real_7f7fffff;
extern float appTimer_fDelta, CombatUtilities_fWorldGravity, fCombatAimDeltaThreshold_uValue_str;
extern unsigned iCombatAimMaxIterations_uValue_str;
extern float CombatUtilities_FindAngleOfProjectile(float, float, float, float, bool);
extern float CombatUtilities_ComputeProjectileTime_float(float, float, float);
extern void CombatUtilities_CalculateAnticipatedLocation(CombatTarget *, float, NiPoint3 &);
void CombatProjectileAimController_CalculateAimLocation(CombatProjectileAimController *state, const NiPoint3 &arFireLocation,
                   CombatTarget *arTarget, const NiPoint3 &arTargetLocationOffset, bool abAnticipateTargetLocation,
                   NiPoint3 &arTargetLocation, NiPoint3 &arAimLocation, float &arfImpactTime) {
  arTargetLocation += arTargetLocationOffset;
  arAimLocation = arTargetLocation;
  float delay = state->fFireTime + state->delay +
                (state->usesOwnDelay() ? 0.0f : appTimer_fDelta);
  float scale =
      state->pProjectile && state->speed < real_7f7fffff
          ? (state->pProjectile->unitScale() ? 1.0f : state->pProjectile->Data_fGravity) *
                CombatUtilities_fWorldGravity
          : 0.0f;
  NiPoint3 delta = arTargetLocation - arFireLocation;
  if (abAnticipateTargetLocation && (state->speed < real_7f7fffff || delay > fCombatAimDeltaThreshold_uValue_str)) {
    float previous = 0.0f, adjustment = 0.0f;
    for (unsigned i = 0; i < iCombatAimMaxIterations_uValue_str; ++i) {
      float t = delay;
      if (scale > 0.0f) {
        float xy = delta.lengthXY();
        adjustment = CombatUtilities_FindAngleOfProjectile(xy, delta.z, state->speed, scale, false);
        t += CombatUtilities_ComputeProjectileTime_float(xy, adjustment, state->speed);
      } else {
        t +=
            state->speed < real_7f7fffff ? delta.length() / state->speed : 0.0f;
      }

      if (fabsf(t - previous) < fCombatAimDeltaThreshold_uValue_str)
        break;
      CombatUtilities_CalculateAnticipatedLocation(arTarget, t, arTargetLocation);
      arTargetLocation += arTargetLocationOffset;
      delta = arTargetLocation - arFireLocation;
      previous = t;
    }
    arfImpactTime = previous - state->delay;
    arAimLocation = arTargetLocation;
    arAimLocation.z = adjustment != 0.0f
                   ? state->AnticipatedFireLocation.z +
                         (arTargetLocation - state->AnticipatedFireLocation).lengthXY() * tanf(adjustment)
                   : arAimLocation.z;
  } else if (scale > 0.0f) {
    float xy = delta.lengthXY();
    float adjustment = CombatUtilities_FindAngleOfProjectile(xy, delta.z, state->speed, scale, false);
    arAimLocation.z = state->AnticipatedFireLocation.z + xy * tanf(adjustment);
    arfImpactTime = CombatUtilities_ComputeProjectileTime_float(xy, adjustment, state->speed);
  } else {
    arfImpactTime = state->speed < real_7f7fffff ? delta.length() / state->speed : 0.0f;
  }
}
}   // namespace ns_CombatProjectileAimController_CalculateAimLocation_TESObjectREFR

// @f4 0x140ff45c0  game/ai/combat/CombatAimController.cpp:1202
namespace ns_CombatProjectileAimController_CalculateAimLocation_NiPoint3 {
// src: PC_PDB_2019 0x140ff45c0
// CombatProjectileAimController::CalculateAimLocation (Game/AI/Combat/CombatAimController.cpp): aims at the target,
// raised for the projectile's arc when the projectile is affected by gravity.

extern float CombatUtilities_fWorldGravity;   // gravity scale applied to projectile gravity

// src: PC_PDB_2019 (BGSProjectile, reduced)
class BGSProjectile
{
public:
    bool IgnoresGravity() const { return (uiFlags >> 17) & 1; }   // reasoned: gravity reads as 1 when set

    float GetGravity() const
    {
        return IgnoresGravity() ? 1.0f : fGravity;
    }

    char unk00[0xC0];
    unsigned int uiFlags;   // C0
    float fGravity;         // C4
};

// src: PC_PDB_2019 (CombatUtilities)
class CombatUtilities
{
public:
    static float FindAngleOfProjectile(float afDistance, float afHeight, float afSpeed, float afGravity, bool abHighArc);
};

// src: PC_PDB_2019 (CombatProjectileAimController, reduced)
class CombatProjectileAimController
{
public:
    void CalculateAimLocation(const NiPoint3& arFireLocation, const NiPoint3& arTargetAimLocation, NiPoint3& arAimLocation);

    char unk00[0x40];
    BGSProjectile* pProjectile;           // 40
    float fProjectileSpeed;               // 48
    float fProjectileRadius;              // 4C
    float fProjectileDelay;               // 50
    NiPoint3 AnticipatedLocation;         // 54
    NiPoint3 AnticipatedRotation;         // 60
    float AnticipatedAimAngles[2];        // 6C
    NiPoint3 AnticipatedFireLocation;     // 74
};

void CombatProjectileAimController::CalculateAimLocation(const NiPoint3& arFireLocation, const NiPoint3& arTargetAimLocation, NiPoint3& arAimLocation)
{
    arAimLocation = arTargetAimLocation;
    if (!pProjectile || fProjectileSpeed >= FLT_MAX)
        return;
    float fGravity = pProjectile->GetGravity() * CombatUtilities_fWorldGravity;
    if (fGravity > 0.0f)
    {
        float fDeltaX = arTargetAimLocation.x - arFireLocation.x;
        float fDeltaY = arTargetAimLocation.y - arFireLocation.y;
        float fDeltaZ = arTargetAimLocation.z - arFireLocation.z;
        float fDistance = sqrtf(fDeltaY * fDeltaY + fDeltaX * fDeltaX);
        float fAngle = CombatUtilities::FindAngleOfProjectile(fDistance, fDeltaZ, fProjectileSpeed, fGravity, false);
        arAimLocation.z = tanf(fAngle) * fDistance + AnticipatedFireLocation.z;
    }
}
}   // namespace ns_CombatProjectileAimController_CalculateAimLocation_NiPoint3

// @f4 0x140ff6400  game/ai/combat/CombatUtilities.h:139
namespace ns_CombatUtilities_CalculateDistance_TESObjectREFR_NiPoint3 {
class SquaredLengthSource;

// src: reasoned layout from this function: the owner (the source first)
struct SquaredLengthOwner {
    SquaredLengthSource* source;   // 00
};

float CombatUtilities_CalculateDistanceSquared_NiPoint3(SquaredLengthSource* source);   // a squared length

// src: the function's name is not known. Returns the square root of CombatUtilities_CalculateDistanceSquared_NiPoint3 for the owner's source.
float CombatUtilities_CalculateDistance_TESObjectREFR_NiPoint3(SquaredLengthOwner* arArg1)
{
    return sqrtf(CombatUtilities_CalculateDistanceSquared_NiPoint3(arArg1->source));
}
}   // namespace ns_CombatUtilities_CalculateDistance_TESObjectREFR_NiPoint3
