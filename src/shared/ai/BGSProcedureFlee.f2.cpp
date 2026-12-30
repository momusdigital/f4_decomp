// Functions of shared/ai/BGSProcedureFlee in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint3A.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <float.h>
#include <xmmintrin.h>
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "types/BGSAIOperationsMeter.h"
#include "types/BGSProcedureTravelExecState.h"
#include "types/TESPackage.h"

// @f4 0x1406d5660  shared/ai/BGSProcedureFlee.cpp:577
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("pcombatActor")
#pragma push_macro("spstaticTeleportDoor")
namespace ns_BGSProcedureFleeExecState_CalculateFleePointInterior {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class, class> class BSPointerHandle;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class TESObjectCELL;
class TESWorldSpace;
class TESDataHandler;
class Pathing;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  OBJ_REFR data;
  ObjectRefHandle GetHandle();
  TESWorldSpace *GetWorldSpace() const
      throw(); // Q14: no exception frame while the door reference is in scope
};
class Actor : public TESObjectREFR {};
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual IAIWorldLocation *Clone() const = 0;
  virtual void RecycleChildren() const = 0;
  virtual bool IsInSameSpaceAs(TESObjectREFR *) const = 0;
  virtual float GetRefDistanceSqFrom(TESObjectREFR *) const = 0;
  virtual bool IsRefAt(TESObjectREFR *) const = 0;
  virtual float GetOrientation() const = 0;
  virtual const NiPoint3 &GetLocationCoord() const = 0;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits) { this->iBits = bits; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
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
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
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
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

extern unsigned BSUntypedPointerHandle_21_5_hNull;
inline ObjectRefHandle TESObjectREFR::GetHandle() {
  if (!(m_uiRefCount & 0x3ff))
    return ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<TESObjectREFR,
                                         HandleManager>::CreateHandle(this);
}

#define pcombatActor pcombatActor_BGSProcedureFlee
#define spstaticTeleportDoor spstaticTeleportDoor_BGSProcedureFlee
extern TESObjectREFR *pcombatActor;
extern NiPointer<TESObjectREFR> spstaticTeleportDoor;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern SettingT<GameSettingCollection> fFleeDistanceInterior;

extern bool TESObjectREFR_GetRefPersists(const TESObjectREFR *);
extern const NiPoint3 &
TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR *) throw(); // Q14: no exception frame while the
                                        // door reference is in scope
class TESDataHandler {
public:
  void EnumReferencesCloseToPoint(TESObjectCELL *, const NiPoint3 &, float,
                                  const NiPoint3 &, float,
                                  bool (*)(TESObjectREFR *, __int64), __int64);
};
class Pathing {
public:
  bool FindPointOnNavMesh(TESWorldSpace *, TESObjectCELL *, const NiPoint3 &,
                          float, NiPoint3 *) throw();
}; // Q14: no exception frame while the door reference is in scope
class BGSProcedureFleeExecState {
public:
  void *typeInfo;
  const IAIWorldLocation *pLocation;
  class BGSProcedureTravelExecState *pTravelExecState;
  class BSPathingRequest *spRequest;
  NiPoint3 pFleePoint;
  float fFleeDist, fFleeDestinationRadius, fAvoidNodeRadius, fDialogueTimer,
      fMaxDistRemaining;
  struct AvoidList : BSTArrayHeapAllocator, BSTArrayBase {
  } AvoidRefsA;
  ObjectRefHandle hTeleportDoor, hRefFleeTo;
  bool bFleeSucceeded, bUseDynamicGoalLocation;

protected:
  static bool EvaluateReferenceforTeleportDoor(TESObjectREFR *, __int64);
  NiPoint3 CalculateFleePointInterior(Actor *, TESObjectREFR *, bool);
};
// src: PC_PDB_2019 0x1406d5660
NiPoint3 BGSProcedureFleeExecState::CalculateFleePointInterior(
    Actor *apActor, TESObjectREFR *aptarget, bool abusedoor) {
  NiPoint3 fleepoint;
  if (bUseDynamicGoalLocation) {
    if (aptarget) {
      pcombatActor = aptarget;
      hTeleportDoor.iBits = 0;
      if (abusedoor && TESObjectREFR_GetRefPersists(apActor))
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(
            apActor->parentCell, apActor->data.Location, 4000.f,
            apActor->data.Location, 4000.f, EvaluateReferenceforTeleportDoor,
            reinterpret_cast<__int64>(apActor));
      pcombatActor = 0;
      if (spstaticTeleportDoor) {
        hTeleportDoor = spstaticTeleportDoor->GetHandle();
        spstaticTeleportDoor = 0;
      }
      NiPointer<TESObjectREFR> spteldoor;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(hTeleportDoor,
                                                         spteldoor);
      if (!spteldoor) {
        const NiPoint3 origin = apActor->data.Location;
        const NiPoint3 &target = aptarget->data.Location;
        const float distance = fFleeDistanceInterior.uValue.f;
        NiPoint3 direction = origin - target;
        float length =
            sqrtf(direction.x * direction.x + direction.y * direction.y +
                  direction.z * direction.z);
        if (length > 1.e-6f)
          direction *= 1.f / length;
        else {
          direction.x = 0;
          direction.y = 0;
          direction.z = 0;
        }
        fleepoint = origin + distance * direction;
        NiPoint3 probe = fleepoint;
        TESObjectCELL *cell = apActor->parentCell;
        Pathing *pathing = BSTSingletonSDMBase_pinstanceS_Pathing;
        TESWorldSpace *world = apActor->GetWorldSpace();
        pathing->FindPointOnNavMesh(world, cell, probe, 200.f, &fleepoint);
      } else {
        fleepoint = TESObjectREFR_GetLinkedDoorTeleportPosition(spteldoor);
      }
    }
  } else {
    fleepoint = pLocation->GetLocationCoord();
  }
  pFleePoint = fleepoint;
  return fleepoint;
}
}   // namespace ns_BGSProcedureFleeExecState_CalculateFleePointInterior
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("pcombatActor")
#pragma pop_macro("spstaticTeleportDoor")

// @f4 0x1406d5930  shared/ai/BGSProcedureFlee.cpp:631
namespace ns_BGSProcedureFleeExecState_CalculateFleePointExterior {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(NiPoint3 v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  bool operator==(const NiPoint3 &v) const {
    return x == v.x && y == v.y && z == v.z;
  }
  float unitize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1.0e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
    return length;
  }
};

struct RefObject {
  struct Methods {
    void *destroy;
    void (*deleteThis)(RefObject *);
  } *methods;
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      methods->deleteThis(this);
  }
};
struct Reference {
  char form[0x20];
  RefObject handle;
  char referenceData[0xb8 - 0x30];
  void *cell;
  char transform[0x10];
  NiPoint3 position;
  bool TESObjectREFR_GetRefPersists();
  const NiPoint3 &TESObjectREFR_GetLinkedDoorTeleportPosition();
  void *TESObjectREFR_GetWorldSpace();
};
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned *, Reference *);
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Reference *pcombatActor_BGSProcedureFlee, *spstaticTeleportDoor_BGSProcedureFlee;
extern void *BSTSingletonSDMBase_pinstanceS_TESDataHandler, *BSTSingletonSDMBase_pinstanceS_Pathing;
extern float fFleeDistanceExterior_uValue_str;
extern void BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor();
extern void TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(void *, void *, const NiPoint3 &, float,
                          const NiPoint3 &, float, void (*)(), Reference *);
extern void Pathing_FindPointOnNavMesh(void *, void *, void *, const NiPoint3 &, float,
                          NiPoint3 &);
struct IAIWorldLocation {
  struct Methods {
    void *other[7];
    const NiPoint3 &(*getPosition)(IAIWorldLocation *);
  } *methods;
};
struct BGSProcedureFleeExecState {
  void *methods;
  IAIWorldLocation *source;
  char queryState[0x10];
  NiPoint3 pFleePoint;
  char handleState[0x58 - 0x2c];
  unsigned hTeleportDoor;
  char options[5];
  bool bUseDynamicGoalLocation;
  NiPoint3 &BGSProcedureFleeExecState_CalculateFleePointExterior(NiPoint3 &, Reference *, Reference *, bool);
};
NiPoint3 &BGSProcedureFleeExecState::BGSProcedureFleeExecState_CalculateFleePointExterior(NiPoint3 &result, Reference *apActor,
                                       Reference *aptarget, bool abusedoor) {
  if (bUseDynamicGoalLocation) {
    pcombatActor_BGSProcedureFlee = aptarget;
    if (abusedoor && apActor->TESObjectREFR_GetRefPersists())
      TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apActor->cell, apActor->position, 4000.0f,
                    apActor->position, 4000.0f, BGSProcedureFleeExecState_EvaluateReferenceforTeleportDoor, apActor);
    pcombatActor_BGSProcedureFlee = 0;
    if (spstaticTeleportDoor_BGSProcedureFlee) {
      unsigned id;
      if (!(spstaticTeleportDoor_BGSProcedureFlee->handle.references & 0x3ff))
        id = BSUntypedPointerHandle_21_5_hNull;
      else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&id, spstaticTeleportDoor_BGSProcedureFlee);
      hTeleportDoor = id;
      result = spstaticTeleportDoor_BGSProcedureFlee->TESObjectREFR_GetLinkedDoorTeleportPosition();
      Reference *ref = spstaticTeleportDoor_BGSProcedureFlee;
      if (ref) {
        spstaticTeleportDoor_BGSProcedureFlee = 0;
        ref->handle.release();
      }
    } else if (aptarget) {
      float weight = fFleeDistanceExterior_uValue_str;
      NiPoint3 direction = apActor->position - aptarget->position;
      direction.unitize();
      result = direction * weight + apActor->position;
      NiPoint3 fleepoint = result;
      void *cell = apActor->cell;
      void *manager = BSTSingletonSDMBase_pinstanceS_Pathing;
      void *world = apActor->TESObjectREFR_GetWorldSpace();
      Pathing_FindPointOnNavMesh(manager, world, cell, fleepoint, 200.0f, result);
      if (fleepoint == result) {
        float weight = fFleeDistanceExterior_uValue_str;
        NiPoint3 reverse = aptarget->position - apActor->position;
        reverse.unitize();
        void *cell = apActor->cell;
        result = reverse * weight + apActor->position;
        void *manager = BSTSingletonSDMBase_pinstanceS_Pathing;
        fleepoint = result;
        void *world = apActor->TESObjectREFR_GetWorldSpace();
        Pathing_FindPointOnNavMesh(manager, world, cell, fleepoint, 200.0f, result);
      }
    }
  } else {
    result = source->methods->getPosition(source);
  }
  pFleePoint = result;
  return result;
}
}   // namespace ns_BGSProcedureFleeExecState_CalculateFleePointExterior

// @f4 0x1406d67b0  shared/ai/BGSProcedureFlee.cpp:893
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSProcedureFleeExecState_BuildPath {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Every declaration below carries throw(): the unit was built without /EHsc (PDB unit flags), the pack flags add it, and
// the listing has no unwind state, so nothing called here may be seen as throwing.

// The thread's current memory context id (thread-local, +0x9c0 in the TLS block; no symbol in the map).
extern __declspec(thread) unsigned etMemContextS;
inline unsigned GetMemoryContext() throw() { return etMemContextS; }
inline void SetMemoryContext(unsigned auiContext) throw() { etMemContextS = auiContext; }
struct BSMemoryContextScope {
    explicit BSMemoryContextScope(unsigned auiContext) throw() : uiPrevious(GetMemoryContext()) { SetMemoryContext(auiContext); }
    ~BSMemoryContextScope() throw() { SetMemoryContext(uiPrevious); }
    unsigned uiPrevious;
};

// The kit NiPoint3A is data-only and not 16-aligned; the listing subtracts the two reference locations packed (movaps
// load, subps with a 16-aligned temporary), so the engine's SSE subtraction is written on an aligned derived class.
class __declspec(align(16)) NiPoint3ASSE : public NiPoint3A {
public:
    NiPoint3ASSE() throw() {}
    NiPoint3ASSE(const NiPoint3& arPt) throw() { x = arPt.x; y = arPt.y; z = arPt.z; }
    NiPoint3ASSE operator-(const NiPoint3ASSE& arPt) const throw() { NiPoint3ASSE result; _mm_store_ps(&result.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x))); return result; }
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
    long uiRefCount;
};
// One template parameter (the PDB type also names the BSTSmartPointerIntrusiveRefCount policy): every callee that takes
// one is declared under its FUN_ placeholder, so the decorated name never has to match.
template <class T> struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer(T* p = 0) throw() : ptr(p) { if (p) p->IncRef(); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U>& other) throw() : ptr(other.ptr) { if (other.ptr) other.ptr->IncRef(); }
    ~BSTSmartPointer() throw() { T* old = ptr; if (old) old->DecRef(); }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) throw() {
        T* p = other.ptr;
        T* old = ptr;
        if (p != old) { if (p) p->IncRef(); ptr = p; if (old) old->DecRef(); }
        return *this;
    }
    template <class U> void operator=(const BSTSmartPointer<U>& other) throw() {
        U* p = other.ptr;
        T* old = ptr;
        if (p) p->IncRef();
        ptr = p;
        if (old) old->DecRef();
    }
    T* operator->() const throw() { return ptr; }
};
template <class T> class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(T* p) throw() : ptr(p) { if (p) p->IncRefCount(); }
    ~NiPointer() throw() { if (ptr) ptr->DecRefCount(); }
    NiPointer& operator=(T* p) throw() {
        T* old = ptr;
        if (old != p) { if (p) p->IncRefCount(); ptr = p; if (old) old->DecRefCount(); }
        return *this;
    }
    NiPointer& operator=(const NiPointer& other) throw() { return *this = other.ptr; }
    void reset() throw() {
        if (ptr) {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    T* operator->() const throw() { return ptr; }
};

class IMovementParameters : public BSIntrusiveRefCounted {
public:
    virtual ~IMovementParameters() throw();
    void IncRef() throw() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() throw() { if (_InterlockedExchangeAdd(&uiRefCount, -1) - 1 == 0) delete this; }
};
extern float DefaultRotationSpeedMultS_BGSProcedureFlee, DefaultRotationSpeedMultS_y_BGSProcedureFlee, DefaultRotationSpeedMultS_z_BGSProcedureFlee;
// The listing stores the three default scales in order before the four actor values; as plain members of
// MovementParameters the third default is stored after the speed, so they are a sub-object with its own constructor.
struct MovementScale { MovementScale() throw() : fA(DefaultRotationSpeedMultS_BGSProcedureFlee), fB(DefaultRotationSpeedMultS_y_BGSProcedureFlee), fC(DefaultRotationSpeedMultS_z_BGSProcedureFlee) {} float fA, fB, fC; };
class MovementParameters : public IMovementParameters {
public:
    MovementParameters(float afSpeed, float afDecel, float afAccel, float afAngleAccel) throw()
        : fSpeed(afSpeed), fDecel(afDecel), fAccel(afAccel), fAngleAccel(afAngleAccel) {}
    virtual ~MovementParameters() throw();
    MovementScale Scale;
    float fSpeed, fDecel, fAccel, fAngleAccel;
};

class BSPathingAvoidNodeArray;
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(BSPathingAvoidNodeArray*) throw();
class BSPathingAvoidNodeArray {
public:
    char nodes[24];
    long uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount() throw() { BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(this); }
};

// Private: the kit BSPathingLocation is data-only (flag-only header); the listing calls its operator= and destructor.
class BSPathingLocation {
public:
    NiPoint3 Location;
    void *pNavMesh, *pNavMeshes, *spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    void ClearAlternateTangent() throw() { uiClientData &= ~2; }
    void MarkStartTangent() throw() { uiClientData |= 1; }
    BSPathingLocation& operator=(const BSPathingLocation&) throw();
    ~BSPathingLocation() throw();
};
struct BSPathingStart {
    BSPathingLocation Location;
    float fHeading;
    void SetLocation(const BSPathingLocation& loc) throw() { unsigned char data = Location.uiClientData; Location = loc; Location.uiClientData = data; }
    void SetHeading(float angle) throw() { fHeading = angle; Location.ClearAlternateTangent(); Location.MarkStartTangent(); }
};
class BSPathingGoal {
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
    void SetLocation(const BSPathingLocation& loc) throw() { unsigned char data = Location.uiClientData; Location = loc; Location.uiClientData = data; }
    void SetPathThroughGoal() throw() { Location.ClearAlternateTangent(); Location.MarkStartTangent(); }
    void SetHeading(float heading, float tolerance) throw() {
        Location.uiClientData &= ~8;
        Location.uiClientData |= 4;
        TargetPoint.x = heading;
        if (tolerance != FLT_MIN) fTargetAngleTolerance = tolerance;
    }
};
class BSPathingRequest {
public:
    virtual ~BSPathingRequest() throw();
    void IncRef() throw() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() throw() { if (_InterlockedDecrement(&uiRefCount) == 0) delete this; }
    void SetDestination(const BSPathingLocation&) throw();
    void SetActorAvoidanceParametersAllActors() throw();
    long uiRefCount;
    BSPathingStart Start;                                  // 0x10
    BSPathingGoal Goal;                                    // 0x48
    NiPointer<BSPathingAvoidNodeArray> spAvoidNodeArray;   // 0x98 (Restrictions)
    char areaRestrictions[0xb0 - 0xa0];
    float fPreferredCostFactor, fTangentSmoothingFactor;   // 0xb0 (SearchParameters)
    unsigned short uiRetryCount, uiSearchFlags;            // 0xb8, 0xba
    char pad_bc[4];
    char actorDimensions[0x18];                            // 0xc0 (ActorAttributes)
    unsigned uiActorFlags;                                 // 0xd8
    unsigned char ucTraversalFlags;                        // 0xdc
    char actorAvoidance[0x100 - 0xdd];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;   // 0x100
    char meanderAndIdle[0x140 - 0x108];
};
extern void* operator_new(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
    static void* operator new(size_t n) throw() { return operator_new(n); }
    // The listing's second plain-request allocation calls the memory manager directly instead of operator new.
    static void* operator new(size_t n, MemoryManager& arHeap) throw() { return arHeap.Allocate(n, 0, false); }
    static void operator delete(void*) throw();
    static void operator delete(void*, MemoryManager&) throw();
    PathingRequest() throw();
};
class PathingRequestFlee : public PathingRequest {
public:
    PathingRequestFlee() throw();
    float fFleeDistance;
};

class TESObjectCELL : public TESForm {
public:
    char cellData[0x40 - 0x20];
    unsigned short cellFlags;
    bool IsInterior() const throw() { return (cellFlags & 1) != 0; }
};
class TESWorldSpace;
class DoorTeleportData;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xb8 - 0x30];
    TESObjectCELL* pParentCell;          // 0xb8
    char angle[0x10];
    NiPoint3ASSE location;               // 0xd0
    char referenceTail[0x110 - 0xe0];
    DoorTeleportData* GetTeleport() const throw();
};
// The user copy constructor on BSPointerHandle is what the listing shows: GetHandle returns through a hidden pointer and
// GetClosestAvoidedRef takes its by-value handle by address (r8 = the returned temporary).
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
    BSPointerHandle() throw() { this->value = 0; }
    BSPointerHandle(const BSPointerHandle& h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer (const handle). The game's unit saw this
// header template's body: the listing keeps spteleportDoor's slot as an unaliased local after the two look-ups (its
// release is dropped on the branch that tested it null, and its load is hoisted over the request stores), which the
// compiler only does when it has compiled the callee itself. Carried unmodified as a second body under its FUN_ name.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.value;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle&, NiPointer<TESObjectREFR>&) throw();
extern RefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(TESObjectREFR*) throw();
extern RefHandle BSUntypedPointerHandle_21_5_hNull;

class BGSWorldLocation {
public:
    BGSWorldLocation() throw();
    NiPoint3 Point;
    TESForm* pSpace;
};
extern NiPoint3 NiPoint3_ZERO;
inline BGSWorldLocation::BGSWorldLocation() throw() : Point(NiPoint3_ZERO), pSpace(0) {}
class DoorTeleportData {
public:
    void GetTeleportWorldLocation(BGSWorldLocation&) throw();
};

// Slot numbers are from the listing (+0x30 .. +0x78); the member names are descriptive, the PDB facts do not name them.
class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation() throw();
    virtual void Clone() throw();
    virtual void RecycleChildren() throw();
    virtual void IsInSameSpaceAs() throw();
    virtual void GetRefDistanceSqFrom() throw();
    virtual void IsRefAt() throw();
    virtual float GetHeading() const throw();                  // slot 6
    virtual const NiPoint3& GetLocation() const throw();       // slot 7
    virtual TESObjectCELL* GetCell() const throw();            // slot 8
    virtual TESWorldSpace* GetWorldSpace() const throw();      // slot 9
    virtual void GetOuterBoundRadius() throw();
    virtual void GetRadius() throw();
    virtual void IsMobile() throw();
    virtual bool HasHeading() const throw();                   // slot 13
    virtual bool IsPathThrough() const throw();                // slot 14
    virtual float GetHeadingTolerance() const throw();         // slot 15
};

extern int TESPackage_QMaxSpeed(const TESPackage*) throw();   // TESPackage::QMaxSpeed: the enum comes back as int (mov edx, eax feeds the unsigned char parameter)
class Actor;
class AIProcess {
public:
    bool StopCurrentIdle(Actor&, bool, bool) throw();
};
extern TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*) throw();
class ActorState {
public:
    void* vtbl;
    unsigned flags[2];
    unsigned short GetMoveModeForMaxSpeed(unsigned char) throw();
protected:
    friend class BGSProcedureFleeExecState;   // DoSetMoveMode is protected in the PDB; the listing calls it directly
    bool DoSetMoveMode(unsigned short) throw();
};
class TESRace : public TESForm {
public:
    char raceData[0x1a0 - 0x20];
    unsigned dataFlags;
    bool HasFlag(unsigned bit) const throw() { return (dataFlags >> bit) & 1; }
};
// The two Actor virtuals the listing calls (+0x578 with a bool, +0x638 returning the heading) through a typed view of
// the vtable, instead of declaring 200 virtual slots.
struct ActorDispatch {
    void* slots0[175];
    void (*Slot175)(Actor*, bool) throw();
    void* slots176[23];
    float (*GetHeading)(const Actor*) throw();
};
class Actor : public TESObjectREFR {
public:
    char actorHead[0x128 - 0x110];
    ActorState actorState;               // 0x128
    char processState[0x300 - 0x138];
    AIProcess* pCurrentProcess;          // 0x300
    char actorData[0x418 - 0x308];
    TESRace* pRace;                      // 0x418
    ActorDispatch* Dispatch() const throw() { return *reinterpret_cast<ActorDispatch* const*>(this); }
    unsigned char GetTraversalFlags() const throw();
    float GetNormalizedAngleAcceleration() const throw();
    float GetNormalizedSpeedFromMoveMode(bool, bool) const throw();
};
extern float Actor_GetNormalizedDeceleration(const Actor*) throw();
extern float Actor_GetNormalizedAcceleration(const Actor*) throw();
extern bool Actor_SetPathfindingGoal_BSTSmartPointer(Actor*, const BSTSmartPointer<BSPathingRequest>&) throw();   // Actor::SetPathfindingGoal
extern bool Actor_SetPathfindingFlee(Actor*, const BSTSmartPointer<PathingRequestFlee>&) throw();
class Pathing {
public:
    BSPathingLocation MakePathingLocation(const Actor*) throw();
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectREFR*) throw();
    BSPathingLocation MakePathingLocation(const BGSWorldLocation&) throw();
    BSPathingLocation MakePathingLocation(const NiPoint3&, TESObjectCELL*, TESWorldSpace*) throw();
    BSPathingLocation MakePathingLocation(const IAIWorldLocation& arLocation) throw() {
        return MakePathingLocation(arLocation.GetLocation(), arLocation.GetCell(), arLocation.GetWorldSpace());
    }
};
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern bool CombatUtilities_CheckStraightPathNavmesh(TESObjectREFR*, const NiPoint3&, NiPoint3&, float) throw();

struct BGSProcessContextData {
    Actor* pActor;
};
class BGSProcessContext {
public:
    BGSProcessContextData* pData;
};
extern bool BGSProcedureBase_MountOrDismountHorse(BGSProcessContext&, bool) throw();
extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;
extern float fAIDistanceRadiusMinLocation_uValue_str, fFleeDoneDistanceInterior_uValue_str, fFleeDoneDistanceExterior_uValue_str;

class BGSProcedureFleeExecState {
public:
    virtual ~BGSProcedureFleeExecState() throw();
    const IAIWorldLocation* pLocation;                    // 0x08
    BGSProcedureTravelExecState* pTravelExecState;                               // 0x10
    BSTSmartPointer<BSPathingRequest> spRequest;          // 0x18
    NiPoint3 pFleePoint;                                  // 0x20
    float fFleeDist;                                      // 0x2c
    float fFleeDestinationRadius;                         // 0x30
    float fAvoidNodeRadius;                               // 0x34
    float fDialogueTimer;                                 // 0x38
    float fMaxDistRemaining;                              // 0x3c
    char AvoidRefsA[0x18];                                // 0x40
    RefHandle hTeleportDoor;                              // 0x58
    RefHandle hRefFleeTo;                                 // 0x5c
protected:
    void StartFleeDialogue(BGSProcessContext&) throw();
    RefHandle GetClosestAvoidedRef(RefHandle) throw();
    BSPathingAvoidNodeArray* CreateAvoidNodeArray(const Actor&) throw();
    void BuildPath(BGSProcessContext& arContext, bool abRideHorse) throw();
};

// src: PC_PDB_2019 0x1406d67b0
void BGSProcedureFleeExecState::BuildPath(BGSProcessContext& arContext, bool abRideHorse) throw()
{
    if (BGSProcedureBase_MountOrDismountHorse(arContext, abRideHorse))
        return;
    if (!BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->CheckAndLogPermissionForPathing())
        return;
    Actor* pActor = arContext.pData->pActor;
    AIProcess* pProcess = pActor->pCurrentProcess;
    TESObjectCELL* pCell = pActor->pParentCell;
    NiPointer<TESObjectREFR> spfleeToRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(RefHandle(hRefFleeTo), spfleeToRef);
    NiPointer<TESObjectREFR> spteleportDoor;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(RefHandle(hTeleportDoor), spteleportDoor);
    if (pProcess) {
        TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(pProcess);
        if (pPackage)
            pActor->actorState.DoSetMoveMode(pActor->actorState.GetMoveModeForMaxSpeed(TESPackage_QMaxSpeed(pPackage)));
    }
    float fDist = fFleeDist;
    fMaxDistRemaining = 0.0f;
    if (!(fDist > fAIDistanceRadiusMinLocation_uValue_str)) {
        if (pCell && pCell->IsInterior())
            fDist = fFleeDoneDistanceInterior_uValue_str;
        else
            fDist = fFleeDoneDistanceExterior_uValue_str;
    }
    pActor->Dispatch()->Slot175(pActor, true);
    if (pProcess)
        pProcess->StopCurrentIdle(*pActor, false, true);
    StartFleeDialogue(arContext);
    if (!pLocation && !spteleportDoor.ptr) {
        RefHandle havoidRef = GetClosestAvoidedRef(BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(pActor));
        NiPointer<TESObjectREFR> spavoidRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(havoidRef, spavoidRef);
        NiPoint3ASSE avoidLoc(static_cast<const NiPoint3&>(spavoidRef->location));
        // A plain NiPoint3 copied out of the packed difference: the listing stores the 16-byte temporary once, then works
        // on x and y in registers; z is cleared so Unitize normalizes in the plane.
        NiPoint3 away = pActor->location - avoidLoc;
        away.z = 0.0f;
        away.Unitize();
        NiPoint3 fleeLoc(away.x * fDist + avoidLoc.x, away.y * fDist + avoidLoc.y, pActor->location.z);
        if (CombatUtilities_CheckStraightPathNavmesh(pActor, pActor->location, fleeLoc, -1.0f)) {
            BSTSmartPointer<PathingRequest> sprequest(new PathingRequest);
            sprequest->ucTraversalFlags = pActor->GetTraversalFlags();
            sprequest->Start.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
            sprequest->SetDestination(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(fleeLoc, pActor));
            sprequest->uiActorFlags = (sprequest->uiActorFlags & ~4u) | ((unsigned(!pActor->pRace->HasFlag(20)) | 2u) << 2);
            float fRadius = fFleeDestinationRadius;
            if (!(fRadius > 0.0f))
                fRadius = FLT_MAX;
            sprequest->Goal.fGoalRadius = fRadius;
            {
                NiPointer<BSPathingAvoidNodeArray> spavoidNodes(CreateAvoidNodeArray(*pActor));
                sprequest->spAvoidNodeArray = spavoidNodes;
            }
            sprequest->Start.SetHeading(pActor->Dispatch()->GetHeading(pActor));
            sprequest->SetActorAvoidanceParametersAllActors();
            sprequest->Goal.SetPathThroughGoal();
            Actor_SetPathfindingGoal_BSTSmartPointer(pActor, BSTSmartPointer<BSPathingRequest>(sprequest));
            spRequest = sprequest;
        } else {
            BSMemoryContextScope scope(0x4a);
            BSTSmartPointer<PathingRequestFlee> spfleeRequest(new PathingRequestFlee);
            spfleeRequest->ucTraversalFlags = pActor->GetTraversalFlags();
            spfleeRequest->Start.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
            spfleeRequest->uiActorFlags = (spfleeRequest->uiActorFlags & ~4u) | ((unsigned(!pActor->pRace->HasFlag(20)) | 2u) << 2);
            float fRadius = fFleeDestinationRadius;
            if (!(fRadius > 0.0f))
                fRadius = FLT_MAX;
            spfleeRequest->Goal.fGoalRadius = fRadius;
            {
                NiPointer<BSPathingAvoidNodeArray> spavoidNodes(CreateAvoidNodeArray(*pActor));
                spfleeRequest->spAvoidNodeArray = spavoidNodes;
            }
            spfleeRequest->fFleeDistance = fDist;
            spfleeRequest->Start.SetHeading(pActor->Dispatch()->GetHeading(pActor));
            spfleeRequest->uiSearchFlags |= 1;
            spfleeRequest->Goal.Location.uiFlags |= 2;
            spfleeRequest->SetActorAvoidanceParametersAllActors();
            spfleeRequest->Goal.SetPathThroughGoal();
            Actor_SetPathfindingFlee(pActor, spfleeRequest);
            spRequest = spfleeRequest;
        }
        if (spRequest.ptr) {
            BSTSmartPointer<MovementParameters> spparameters(new MovementParameters(
                pActor->GetNormalizedSpeedFromMoveMode(false, false), Actor_GetNormalizedAcceleration(pActor), Actor_GetNormalizedDeceleration(pActor),
                pActor->GetNormalizedAngleAcceleration()));
            spRequest->spDefaultParameters = BSTSmartPointer<IMovementParameters>(spparameters);
        }
    } else {
        BSMemoryContextScope scope(0x4a);
        BSTSmartPointer<PathingRequest> sprequest(new (MemoryManager::Instance()) PathingRequest);
        sprequest->ucTraversalFlags = pActor->GetTraversalFlags();
        sprequest->Start.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pActor));
        sprequest->uiActorFlags = (sprequest->uiActorFlags & ~4u) | ((unsigned(!pActor->pRace->HasFlag(20)) | 2u) << 2);
        float fRadius = fFleeDestinationRadius;
        if (!(fRadius > 0.0f))
            fRadius = FLT_MAX;
        sprequest->Goal.fGoalRadius = fRadius;
        {
            NiPointer<BSPathingAvoidNodeArray> spavoidNodes(CreateAvoidNodeArray(*pActor));
            sprequest->spAvoidNodeArray = spavoidNodes;
        }
        sprequest->Start.SetHeading(pActor->Dispatch()->GetHeading(pActor));
        sprequest->uiSearchFlags |= 1;
        if (spteleportDoor.ptr) {
            DoorTeleportData* pTeleport = spteleportDoor->GetTeleport();
            BGSWorldLocation teleportWorldLoc;
            pTeleport->GetTeleportWorldLocation(teleportWorldLoc);
            sprequest->Goal.SetLocation(BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(teleportWorldLoc));
            hTeleportDoor = BSUntypedPointerHandle_21_5_hNull;
        } else {
            // Named local: the listing loads the pathing singleton before the three virtual calls and keeps it in r15.
            Pathing* pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
            sprequest->Goal.SetLocation(pPathing->MakePathingLocation(pLocation->GetLocation(), pLocation->GetCell(), pLocation->GetWorldSpace()));
            if (pLocation->HasHeading())
                sprequest->Goal.SetHeading(pLocation->GetHeading(), pLocation->GetHeadingTolerance());
            if (pLocation->IsPathThrough())
                sprequest->Goal.SetPathThroughGoal();
        }
        sprequest->SetActorAvoidanceParametersAllActors();
        Actor_SetPathfindingGoal_BSTSmartPointer(pActor, BSTSmartPointer<BSPathingRequest>(sprequest));
        spRequest = sprequest;
    }
}
}   // namespace ns_BGSProcedureFleeExecState_BuildPath
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
