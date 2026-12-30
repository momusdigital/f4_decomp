// Functions of game/ai/combat/CombatController in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <string.h>
#include "shared/HandleManager.h"
#include "shared/CombatInventory.h"
#include "shared/CombatState.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "shared/BSTArrayIterator.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatBlackboard.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/CombatGroup.h"
#include "types/BSPathingAvoidNode.h"

// @f4 0x14089d760  game/ai/combat/CombatController.cpp:331
namespace ns_CombatController_ChangeProcessLevel {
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
class TaskQueueInterface;
enum PROCESS_TYPE { PROCESS_HIGH };
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController *pBehaviorController;
  ActorHandle hAttacker, hTarget;
  char updateState[0x20];
  float fLowMovementDelta;
  char cacheState[0x178 - 0x94];
  Actor *spCachedAttacker, *spCachedTarget;
  void ChangeProcessLevel(PROCESS_TYPE, PROCESS_TYPE);
};

extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern float fCombatChangeProcessFaceTargetDistance_uValue_str;
extern void CombatState_ChangeProcessLevel(CombatState *self, int aeOldLevel, int aeNewLevel);
extern void CombatGroup_ChangeMemberProcessLevel(CombatGroup const *self, class Actor *apMember,
                          int aeOldLevel, int aeNewLevel);
extern void CombatBehaviorController_Abort(CombatBehaviorController *self);
extern void CombatController_StartBehaviorController(CombatController *self);
extern int Actor_GetProcessLevel(Actor const *self);
extern float NiPoint3_GetZAngleFromVector(NiPoint3 const *self);
extern void TaskQueueInterface_QueueActorSetPosition(TaskQueueInterface *self, class Actor *apActor,
                          class TESObjectCELL *apCell,
                          class NiPoint3 const &aLocation, float afHeading,
                          bool abUpdatePitchRoll, bool aUpdate3dPosition);
// src: PC_PDB_2019 0x14089d760
void CombatController::ChangeProcessLevel(PROCESS_TYPE aeOldLevel,
                                          PROCESS_TYPE aeNewLevel) {
  ActorRef spattacker(ActorSource(spCachedAttacker, hAttacker));
  Actor *attacker = spattacker.actor;
  CombatState_ChangeProcessLevel(pCombatState, aeOldLevel, aeNewLevel);
  CombatGroup_ChangeMemberProcessLevel(pCombatGroup, attacker, aeOldLevel, aeNewLevel);
  if (aeOldLevel == PROCESS_HIGH || aeNewLevel == PROCESS_HIGH) {
    CombatBehaviorController_Abort(pBehaviorController);
    CombatController_StartBehaviorController(this);
    fLowMovementDelta = -1.0f;
  }
  ActorRef sptarget(ActorSource(spCachedTarget, hTarget));
  Actor *target = sptarget.actor;
  if (aeNewLevel == PROCESS_HIGH && target &&
      Actor_GetProcessLevel(target) == PROCESS_HIGH) {
    __m128 delta = _mm_sub_ps(target->position, attacker->position);
    NiPoint3 targetVec = {delta.m128_f32[0], delta.m128_f32[1],
                          delta.m128_f32[2]};
    if ((targetVec.x != 0 || targetVec.y != 0) &&
        targetVec.y * targetVec.y + targetVec.x * targetVec.x +
                targetVec.z * targetVec.z <
            fCombatChangeProcessFaceTargetDistance_uValue_str * fCombatChangeProcessFaceTargetDistance_uValue_str) {
      TESObjectCELL *cell = attacker->parentCell;
      TaskQueueInterface *queue = TaskQueueInterface_pInstance;
      float heading = NiPoint3_GetZAngleFromVector(&targetVec);
      TaskQueueInterface_QueueActorSetPosition(queue, attacker, cell, attacker->location, heading, false,
                    false);
    }
  }
  sptarget.held.Set(0);
  spattacker.held.Set(0);
}
}   // namespace ns_CombatController_ChangeProcessLevel

// @f4 0x1408a1450  game/ai/combat/CombatController.cpp:1563
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatController_CheckStraightPath {
// src: PC_PDB_2019 0x1408a1450
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
class Actor;
class TESWorldSpace;
class Pathing;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
template<int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : handle(rhs.handle) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;

    bool IsValid() const { return handle.handle != 0; }
};

typedef BSPointerHandle<Actor> ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;



struct BSHandleEntry {
    uint32_t handle;
    uint32_t pad04;
    BSHandleRefObject* object;
};


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    void Release() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* ptr) {
        if (m_pObject != ptr) {
            if (ptr) {
                ptr->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = ptr;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    ActorHandle handle;

    CombatHandlePtrProxy(T* cached, const ActorHandle& fallback)
        : pObject(cached)
        , handle(cached ? BSUntypedPointerHandle_21_5_hNull : fallback) {}
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& out);
};

static __forceinline float UnitizeGetLengthCustom(NiPoint3& v) {
    float fSq = v.x * v.x;
    fSq += v.y * v.y;
    fSq += v.z * v.z;
    float fLen = sqrtf(fSq);
    if (fLen > 1e-06f) {
        float fRecip = 1.0f / fLen;
        v.x *= fRecip;
        v.y *= fRecip;
        v.z *= fRecip;
        return fLen;
    }
    v.x = 0.0f; v.y = 0.0f; v.z = 0.0f;
    return 0.0f;
}
static __forceinline float SqrLength(const NiPoint3& a) {
    return a.x * a.x + a.y * a.y + a.z * a.z;
}
class TESObjectREFR {
public:
    TESWorldSpace* GetWorldspace();

    uint64_t unk00[4];
    BSHandleRefObject refCount; // +0x20 (size 0x10)
    uint64_t unk30[20];
    NiPoint3 location; // +0xd0
    uint64_t unkE0[10];
    uint32_t actorStateFlags; // +0x130
};

class Actor : public TESObjectREFR {
public:
    float GetFlightRadius() const;

    void IncRefCount() {
        refCount.IncRefCount();
    }
    void DecRefCount() {
        refCount.DecRefCount();
    }
};

template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const CombatHandlePtrProxy<T>& proxy) : spObject() {
        if (proxy.handle.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(proxy.handle, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = proxy.pObject;
        }
    }
    void Release() { spObject.Release(); }

    T* const& GetPtr() const { return pObject; }
    operator T*() const { return GetPtr(); }
    T* operator->() const { return GetPtr(); }
};

class BSPathingLocation {
public:
    void BSPathingLocation_ctor_NiPoint3(const NiPoint3&, const BSPathingLocation&);
    void BSPathingLocation_dtor();
    BSPathingLocation& operator=(const BSPathingLocation& rhs);

    NiPoint3 location;
    uint32_t pad0C;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell_pPtr;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t flags; // +0x2b
    uint32_t pad2C;
};

class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor* actor);
};

class CombatArea {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool CheckStraightLine(const NiPoint3&, NiPoint3&);
};
class CombatCluster {
public:
    bool CheckStraightLine(const NiPoint3&, NiPoint3&) const;
};
class CombatGroup {
public:
    const CombatCluster* GetMemberCluster(Actor&) const;
};
class CombatUtilities {
public:
    static bool CheckStraightPath(TESObjectREFR*, const NiPoint3&, NiPoint3&, float, float);
};
class BSPathing {
public:
    bool GetNavMeshZForLocation(BSPathingLocation&, float&);
};
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern unsigned iCombatPathingStraightPathIntervalMaxCount_uValue_str;
extern float fCombatPathingStraightPathIntervalDistance_uValue_str;
template<class T> class CombatFlagsT {
public:
    T flags[1];
};
class CombatState;
class CombatInventory;
class CombatController {
public:
    uint64_t eventSource[8];
    CombatGroup* group;
    CombatState* state;
    CombatInventory* inventory;
    CombatBlackboard* blackboard;
    CombatBehaviorController* behavior;
    ActorHandle attacker;
    ActorHandle target;
    uint64_t combatStateAndControllers[17];
    CombatArea* activeArea;
    uint64_t targetSelectionAndCache[15];
    Actor* cachedAttacker;
    ActorHandle GetAttackerHandle() const { return attacker; }
    bool CheckLocation(const NiPoint3&, float, CombatFlagsT<int>) const;
    bool CheckStraightPath(NiPoint3&, float, float, CombatFlagsT<int>) const;
};
bool CombatController::CheckStraightPath(NiPoint3& arLocation, float afSpeed, float afMinDistance, CombatFlagsT<int> aFlags) const {
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(cachedAttacker, GetAttackerHandle()));
    bool success;
    const NiPoint3& start = spattacker->location;
    if (activeArea && !activeArea->CheckStraightLine(start, arLocation)) {
        if (afMinDistance < 0 || SqrLength(start - arLocation) < afMinDistance * afMinDistance) {
            success = false;
            goto finished;
        }
    }
    if ((static_cast<unsigned char>(unsigned(aFlags.flags[0]) >> 5) & 1) != 0) {
        const CombatCluster* cluster = group->GetMemberCluster(*spattacker);
        if (cluster && !cluster->CheckStraightLine(start, arLocation)) {
            if (afMinDistance < 0 || SqrLength(start - arLocation) < afMinDistance * afMinDistance) {
                success = false;
                goto finished;
            }
        }
    }
    success = CombatUtilities::CheckStraightPath(spattacker, start, arLocation, afSpeed, afMinDistance);
    if (success && aFlags.flags[0]) {
        NiPoint3 direction = arLocation - start;
        float length = UnitizeGetLengthCustom(direction);
        const bool reverse = (aFlags.flags[0] & (int)0x80000000) != 0;
        if (!reverse && CheckLocation(arLocation, length / afSpeed, aFlags)) {
            success = true;
            goto finished;
        }
        success = false;
        float range = length - afMinDistance;
        unsigned count = unsigned(range / fCombatPathingStraightPathIntervalDistance_uValue_str) + (afMinDistance > 0);
        count = count > iCombatPathingStraightPathIntervalMaxCount_uValue_str ? iCombatPathingStraightPathIntervalMaxCount_uValue_str : count < 1 ? 1 : count;
        float step = range / (count + (afMinDistance <= 0));
        count += reverse != false;
        BSPathingLocation actorPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(spattacker);
        NiPoint3 currentLocation = reverse ? start : arLocation;
        for (unsigned i = 0; i < count && !success; ++i) {
            unsigned index = reverse ? count - i - 1 : i + 1;
            float distance = length - index * step;
            currentLocation.x = start.x + distance * direction.x;
            currentLocation.y = start.y + distance * direction.y;
            BSPathingLocation currentPathingLocation;
            if (spattacker.GetPtr() != (Actor*)2) currentPathingLocation.BSPathingLocation_ctor_NiPoint3(currentLocation, actorPathingLocation); else currentPathingLocation.BSPathingLocation_ctor_NiPoint3(currentLocation, actorPathingLocation);
            bool bNav = (spattacker.GetPtr() != (Actor*)1) ? BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetNavMeshZForLocation(currentPathingLocation, currentLocation.z) : BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetNavMeshZForLocation(currentPathingLocation, currentLocation.z);
            if (bNav && CheckLocation(currentLocation, distance / afSpeed, aFlags)) {
                arLocation = currentLocation;
                success = true;
            }
            currentPathingLocation.BSPathingLocation_dtor();
        }
        actorPathingLocation.BSPathingLocation_dtor();
    }
finished:
    spattacker.Release();
    return success;
}
}   // namespace ns_CombatController_CheckStraightPath
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1408a1d80  game/ai/combat/CombatController.cpp:1693
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatController_SetupPathingRequest {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}

  ~NiPointer() throw() {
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
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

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
  ActorSource(Actor *ptr, const ActorHandle &h)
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

class BSPathingLocation {
public:
  NiPoint3 point;
  char alignment[4];
  BSNavmeshInfo* pNavMesh;
  void *pNavMeshes;
  BSPathingCell* spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  ~BSPathingLocation() throw();
};
class BSPathingStart {
public:
  BSPathingLocation Location;
  float zDelta, radius;
};
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T *beginPtr() throw() {
    T *first = static_cast<T *>(data);
    if (!size)
      first = 0;
    return first;
  }
  T *endPtr() throw() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return last;
  }
  ~BSScrapArray() throw() {
    T *first = static_cast<T *>(data);
    if (first) {
      unsigned n = size;
      if (n) {
        size_t count = n;
        do {
          first->~T();
          ++first;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
namespace CombatMathUtilities {
class GenericShape;
}
class CombatPathingRequest;
class CombatArea {
public:
  virtual ~CombatArea();
  virtual void DeleteThis() throw();
  virtual void GetObjectType();
  virtual void SaveGame();
  virtual void LoadGame();
  virtual bool Contains(const BSPathingLocation &, float) throw();
  virtual void slot06();
  virtual void slot07();
  virtual void CheckStraightLine();
  virtual void GetWorldLocation();
  virtual void SetupPathingRequest(CombatPathingRequest *) throw();
};
class CombatPathingRequest {
public:
  virtual ~CombatPathingRequest();
  virtual void PathOperation1();
  virtual void PathOperation2();
  virtual void PathOperation3();
  virtual void PathOperation4();
  virtual void PathOperation5();
  virtual void PathOperation6();
  virtual void PathOperation7();
  virtual void PathOperation8();
  virtual void PathOperation9();
  virtual void PathOperation10();
  virtual void PathOperation11();
  virtual void PathOperation12();
  virtual void PathOperation13();

  virtual unsigned GetClassType() const throw();
  char startState[0x50];
  BSPathingLocation GoalLocation;
  char goalRange[4];
  float fGoalRadius;
  char restrictions[0xba - 0x90];
  unsigned short searchFlags;
  char parameters[0x144 - 0xbc];
  union {
    unsigned flags;
    unsigned char flagBytes[4];
  };
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
  bool HasGoalFlag(unsigned bit) const {
    return (GoalLocation.uiFlags & (1u << bit)) > 0u;
  }
  void AddPreferredSearchArea(const CombatMathUtilities::GenericShape &,
                              unsigned short, bool) throw();
  void AddAlternatePathStart(const BSPathingStart &) throw();
};
namespace CombatMathUtilities {
class Box {
public:
  int type;
  __m128 Orientation[3];
  NiPoint3 Center, HalfExtents;
  void AddPoint(const NiPoint3 &, float) throw();
};
class GenericShape {
public:
  __declspec(align(16)) unsigned char shape[0xa0];
  GenericShape(const Box &box) throw() {
    memcpy_s(shape, sizeof(shape), &box, sizeof(box));
  }
};
} // namespace CombatMathUtilities
class CombatCluster {
public:
  static unsigned short GetShapeID() throw();
  char clusterState[0x30];
  CombatMathUtilities::Box Box;
};
class CombatGroup {
public:
  const CombatCluster *GetMemberCluster(Actor &) const throw();
};
class CombatThreatMap {
public:
  void SetupPathingRequest(CombatPathingRequest *) const throw();
};
struct TESCombatStyle {
  char general[0x44];
  float avoidThreatChance;
};
class CombatPathBuilderStandard {
public:
  static unsigned GetClassType() throw();
};
class CombatPathUtilities {
public:
  static bool
  CalculateAlternatePathStartLocations(Actor *,
                                       BSScrapArray<BSPathingStart> &) throw();
};
extern CombatThreatMap *BSTSingletonSDMBase_pinstanceS_CombatThreatMap;

extern void BSPathingRequest_RemoveAvoidNodes(CombatPathingRequest *, int) throw();
struct StaticAvoidNodeManager;
struct AddStaticAvoidNode {
  CombatPathingRequest **request;
};
extern StaticAvoidNodeManager *BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager;
extern int StaticAvoidNodeManager_ForEachAvoidNode_lambda_af896bd3(StaticAvoidNodeManager *,
                         AddStaticAvoidNode &) throw();

extern const float fCombatClusterPreferredAreaOffset_uValue_str;

class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char behaviorState[0x20];
  ActorHandle hAttacker;
  char stanceState[0x14];
  TESCombatStyle *pCurrentCombatStyle;
  char movementState[0x70];
  CombatArea *pActiveCombatArea;
  char selectorState[0x78];
  Actor *spCachedAttacker;
  bool SetupPathingRequest(CombatPathingRequest *apRequest) const throw();
};
// src: PC_PDB_2019 0x1408a1d80
bool CombatController::SetupPathingRequest(
    CombatPathingRequest *apRequest) const throw() {
  bool success = true;
  ActorRef spattacker(
      ActorSource(spCachedAttacker, ActorHandle(hAttacker.value)));
  if (pActiveCombatArea) {
    if (!apRequest->HasGoalFlag(1) && !apRequest->HasFlag(21) &&
        !(apRequest->searchFlags & 1) &&
        apRequest->GetClassType() ==
            CombatPathBuilderStandard::GetClassType() &&
        !pActiveCombatArea->Contains(apRequest->GoalLocation,
                                     apRequest->fGoalRadius)) {
      success = false;
      goto done;
    }
    pActiveCombatArea->SetupPathingRequest(apRequest);
  }
  {
    BSScrapArray<BSPathingStart> pathStartArray;
    if (!apRequest->HasFlag(22) &&
        CombatPathUtilities::CalculateAlternatePathStartLocations(
            spattacker.actor, pathStartArray)) {
      for (BSTArrayIterator<BSPathingStart> i(pathStartArray.beginPtr()),
           end(pathStartArray.endPtr());
           i != end; ++i)
        apRequest->AddAlternatePathStart(*i);
    }
    if (pCurrentCombatStyle->avoidThreatChance > 0)
      BSTSingletonSDMBase_pinstanceS_CombatThreatMap->SetupPathingRequest(apRequest);
    BSPathingRequest_RemoveAvoidNodes(apRequest, BSPathingAvoidNode::AVOID_NODE_SPHERE_OBSTACLE);
    AddStaticAvoidNode visitor = {&apRequest};
    StaticAvoidNodeManager_ForEachAvoidNode_lambda_af896bd3(BSTSingletonSDMBase_pinstanceS_StaticAvoidNodeManager, visitor);
    const CombatCluster *cluster =
        pCombatGroup->GetMemberCluster(*spattacker.actor);
    if (cluster && !(apRequest->flagBytes[2] & 1)) {
      CombatMathUtilities::Box area;
      area.type = cluster->Box.type;
      for (unsigned i = 0; i < 3; ++i)
        area.Orientation[i] = cluster->Box.Orientation[i];
      area.Center.x = cluster->Box.Center.x;
      area.Center.y = cluster->Box.Center.y;
      area.Center.z = cluster->Box.Center.z;
      area.HalfExtents.x = cluster->Box.HalfExtents.x;
      area.HalfExtents.z = cluster->Box.HalfExtents.z;
      area.HalfExtents.y = cluster->Box.HalfExtents.y;
      area.HalfExtents.x += fCombatClusterPreferredAreaOffset_uValue_str;
      area.HalfExtents.y += fCombatClusterPreferredAreaOffset_uValue_str;
      area.HalfExtents.z += fCombatClusterPreferredAreaOffset_uValue_str;
      area.AddPoint(spattacker.actor->location, fCombatClusterPreferredAreaOffset_uValue_str);
      CombatMathUtilities::GenericShape shape(area);
      apRequest->AddPreferredSearchArea(shape, CombatCluster::GetShapeID(),
                                        true);
    }
  }
done:
  return success;
}
}   // namespace ns_CombatController_SetupPathingRequest
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1408a2910  game/ai/combat/CombatController.cpp:1120
namespace ns_CombatController_UpdateAimLocation {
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
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm() throw();
  TESFileArray* sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESRace {
public:
  char raceData[0x1c8];
  float fAimAngleTolerance;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorData[0x418 - 0x30];
  TESRace *pRace;
  bool GetMaximumAimHeadingAngles(float &arfHeadingMaxLeft, float &arfHeadingMaxRight) const throw();
  float GetNormalizedAngleAcceleration() const throw();
  void SetLookAtTarget(float afAngleToleranceCCW, float afAngleToleranceCW, const NiPoint3 &arPoint, float afNormalizedRotationSpeed, float afNormalizedRotationAcceleration) throw();
  void ClearLookAtTarget() throw();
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
  ActorSource(Actor *ptr, const ActorHandle &h) throw()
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
class CombatAimController {
public:
  char aimState[0x18];
  NiPoint3 AimLocation;
  char aimData[0x34 - 0x24];
  unsigned uiFlags;
  float fLastUpdateTime;
  bool GetFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
extern float AITimer_fTimer;
extern float fCombatAngleTolerance_uValue_str;
extern float DEG_TO_RAD_CombatController;
extern float fCombatPathingRotationAccelerationMult_uValue_str;
extern float fCombatPathingNormalizedRotationSpeed_uValue_str;
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char controllerData[0xb8 - 0x70];
  CombatAimController *pCurrentAimController;
  char behaviorState[0x178 - 0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
  bool bFirstUpdate, bStopCombat, bStoppingCombat;

protected:
  void UpdateActiveAimController() throw();
  void UpdateAimLocation();
};

// src: PC_PDB_2019 0x1408a2910
void CombatController::UpdateAimLocation() {
  CombatAimController *pPrevious = pCurrentAimController;
  UpdateActiveAimController();
  if (pPrevious == pCurrentAimController &&
      (!pCurrentAimController || AITimer_fTimer != pCurrentAimController->fLastUpdateTime))
    return;
  ActorRef spattacker(ActorSource(spCachedAttacker, ActorHandle(hAttacker)));
  if (!spattacker.actor)
    return;
  if (pCurrentAimController && !pCurrentAimController->GetFlag(4)) {
    float faimToleranceCCW = 0.0f;
    float faimToleranceCW = 0.0f;
    if (!pCurrentAimController->GetFlag(7) ||
        !spattacker.actor->GetMaximumAimHeadingAngles(faimToleranceCCW, faimToleranceCW)) {
      float fTolerance = spattacker.actor->pRace->fAimAngleTolerance;
      if (!(fTolerance > fCombatAngleTolerance_uValue_str))
        fTolerance = fCombatAngleTolerance_uValue_str;
      fTolerance *= DEG_TO_RAD_CombatController;
      faimToleranceCW = fTolerance;
      faimToleranceCCW = fTolerance;
    }
    float fAccelerationMult = fCombatPathingRotationAccelerationMult_uValue_str;
    float fRotationSpeed = fCombatPathingNormalizedRotationSpeed_uValue_str;
    CombatAimController *pAim = pCurrentAimController;
    spattacker.actor->SetLookAtTarget(faimToleranceCCW, faimToleranceCW, pAim->AimLocation, fRotationSpeed,
                                      spattacker.actor->GetNormalizedAngleAcceleration() * fAccelerationMult);
  } else {
    spattacker.actor->ClearLookAtTarget();
  }
}
}   // namespace ns_CombatController_UpdateAimLocation
