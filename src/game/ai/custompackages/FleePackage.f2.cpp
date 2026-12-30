// Functions of game/ai/custompackages/FleePackage in the original source (src: PDB 1.10.155).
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
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "types/BGSIdleCollection.h"
#include "enums/BSContainer.h"

// @f4 0x140f53f10  game/ai/custompackages/FleePackage.cpp:137
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("pcombatActor")
#pragma push_macro("spstaticTeleportDoor")
namespace ns_FleePackage_CalculateFleePointInterior {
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

#define pcombatActor pcombatActor_FleePackage
#define spstaticTeleportDoor spstaticTeleportDoor_FleePackage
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
class PackageLocation;
class PackageTarget;
enum PTYPE { kFlee = 22 };
class TESPackageData;
class TESPackage : public TESForm {
public:
protected:
  TESPackage();

public:
  const NiPoint3 GetLocationCoord(Actor *);

public:
  void SetPackageLocation(const PackageLocation *);
  void SetPackageTarget(PackageTarget *);
  void SetPackType(PTYPE);
  void SetIsCreated(bool);
  struct {
    unsigned flags;
    char data[12];
  } PackData;
  TESPackageData* pPackData;
  PackageLocation *pPackLoc;
  PackageTarget *pPackTarg;
  BGSIdleCollection* pIdleCollection;
  char packSched[16];
  void *packConditions, *pCombatStyle, *pOwnerQuest;
  char OnBegin[24], OnEnd[24], OnChange[24];
  int ePROCEDURE_TYPE;
  unsigned uiRefCount;
};

class FleePackage : public TESPackage {
public:
  NiPoint3 CalculateFleePointInterior(Actor *, TESObjectREFR *, bool);
  static bool EvaluateReferenceforTeleportDoor(TESObjectREFR *, __int64);
  virtual ~FleePackage();
  struct AvoidRefs : BSTArrayHeapAllocator, BSTArrayBase {
  } AvoidRefsA;
  NiPoint3 pFleePoint;
  float fFleeTimer;
  ObjectRefHandle hTeleportDoor, hRefFleeTo;
  bool bEvaluatePoint, bCombatMode, bFleeSucceeded, bknowstarget, busehorse;
};
// src: PC_PDB_2019 0x140f53f10
NiPoint3 FleePackage::CalculateFleePointInterior(Actor *apActor,
                                                 TESObjectREFR *aptarget,
                                                 bool abusedoor) {
  NiPoint3 fleepoint;
  if (bEvaluatePoint) {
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
    fleepoint = GetLocationCoord(apActor);
  }
  pFleePoint = fleepoint;
  return fleepoint;
}
}   // namespace ns_FleePackage_CalculateFleePointInterior
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("pcombatActor")
#pragma pop_macro("spstaticTeleportDoor")

// @f4 0x140f541f0  game/ai/custompackages/FleePackage.cpp:195
namespace ns_FleePackage_CalculateFleePointExterior {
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
extern Reference *pcombatActor_FleePackage, *spstaticTeleportDoor_FleePackage;
extern void *BSTSingletonSDMBase_pinstanceS_TESDataHandler, *BSTSingletonSDMBase_pinstanceS_Pathing;
extern float fFleeDistanceExterior_uValue_str;
extern void FleePackage_EvaluateReferenceforTeleportDoor();
extern void TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(void *, void *, const NiPoint3 &, float,
                          const NiPoint3 &, float, void (*)(), Reference *);
extern void Pathing_FindPointOnNavMesh(void *, void *, void *, const NiPoint3 &, float,
                          NiPoint3 &);
struct FleePackage {
  char packageState[0xe0];
  NiPoint3 pFleePoint;
  unsigned fFleeTimer;
  unsigned hTeleportDoor;
  unsigned hRefFleeTo;
  unsigned char bEvaluatePoint;
  NiPoint3 TESPackage_GetLocationCoord();
  NiPoint3 FleePackage_CalculateFleePointExterior(Reference *, Reference *, bool);
};
NiPoint3 FleePackage::FleePackage_CalculateFleePointExterior(Reference *apActor, Reference *aptarget,
                                      bool abusedoor) {
  NiPoint3 result;
  if (bEvaluatePoint == 1) {
    pcombatActor_FleePackage = aptarget;
    if (abusedoor && apActor->TESObjectREFR_GetRefPersists())
      TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apActor->cell, apActor->position, 4000.0f,
                    apActor->position, 4000.0f, FleePackage_EvaluateReferenceforTeleportDoor, apActor);
    pcombatActor_FleePackage = 0;
    if (spstaticTeleportDoor_FleePackage) {
      unsigned id;
      if (!(spstaticTeleportDoor_FleePackage->handle.references & 0x3ff))
        id = BSUntypedPointerHandle_21_5_hNull;
      else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&id, spstaticTeleportDoor_FleePackage);
      hTeleportDoor = id;
      result = spstaticTeleportDoor_FleePackage->TESObjectREFR_GetLinkedDoorTeleportPosition();
      Reference *ref = spstaticTeleportDoor_FleePackage;
      if (ref) {
        spstaticTeleportDoor_FleePackage = 0;
        ref->handle.release();
      }
    } else if (aptarget) {
      NiPoint3 originPosition = apActor->position;
      NiPoint3 otherPosition = aptarget->position;
      float weight = fFleeDistanceExterior_uValue_str;
      NiPoint3 direction = originPosition - otherPosition;
      direction.unitize();
      result = direction * weight + originPosition;
      NiPoint3 fleepoint = result;
      void *cell = apActor->cell;
      void *manager = BSTSingletonSDMBase_pinstanceS_Pathing;
      void *world = apActor->TESObjectREFR_GetWorldSpace();
      Pathing_FindPointOnNavMesh(manager, world, cell, fleepoint, 200.0f, result);
      if (fleepoint == result) {
        float weight = fFleeDistanceExterior_uValue_str;
        NiPoint3 reverse = otherPosition - originPosition;
        reverse.unitize();
        result = reverse * weight + originPosition;
        void *manager = BSTSingletonSDMBase_pinstanceS_Pathing;
        fleepoint = result;
        void *world = apActor->TESObjectREFR_GetWorldSpace();
        Pathing_FindPointOnNavMesh(manager, world, cell, fleepoint, 200.0f, result);
      }
    }
  } else {
    result = TESPackage_GetLocationCoord();
  }
  pFleePoint = result;
  return result;
}
}   // namespace ns_FleePackage_CalculateFleePointExterior

// @f4 0x140f55a00  game/ai/custompackages/FleePackage.cpp:276
namespace ns_FleePackage_lambda_41e3272f_operator_call {
// The remove-reference callback used by FleePackage's target pruning.
// src: PDB 1.10.155 - <lambda_41e3272f1f56f0340fab86ef8250fa28>::operator()

struct BSPointerHandleY {
    unsigned int iBits;
};

struct BSHandleRefObjectY {
    void** vtable;
    volatile long refCount;
};

struct TESObjectREFR {
    void** vtable;
    char pad08[8];
    unsigned int iFormFlags;
    char pad14[12];
    BSHandleRefObjectY handleRef;
};

struct PackageTargetY {
    unsigned int iBits;
};

struct FleeTargetHolderY {
    char pad00[0x40];
    PackageTargetY* target;
    char pad48[0xf4 - 0x48];
    unsigned int removedHandle;
};

struct FleeContextY {
    TESObjectREFR** targetRef;
    float* bestDistance;
    unsigned int* bestHandle;
    FleeTargetHolderY* holder;
    unsigned char* wasRemoved;
    unsigned int* targetHandle;
};

struct SmartPointerY {
    TESObjectREFR* m_pObject;
};

extern "C" {
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandleY* handle, SmartPointerY* out);
float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* source, TESObjectREFR* target, bool a3, bool a4, bool a5);
BSPointerHandleY* PackageTarget_GetTargReference(PackageTargetY* target, BSPointerHandleY* out);
}

typedef bool (__fastcall* IsDeadFn)(TESObjectREFR*, bool);
typedef void (__fastcall* DeleteThisFn)(BSHandleRefObjectY*);

extern "C" __int64 FleePackage_lambda_41e3272f_operator_call(FleeContextY* ctx, const BSPointerHandleY* href, unsigned char* abRemove)
{
    SmartPointerY spref;
    spref.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(href, &spref);
    TESObjectREFR* object = spref.m_pObject;
    unsigned int flags = object ? object->iFormFlags : 0;

    if (object != nullptr
        && (((unsigned char)(flags >> 0xb) & 1) == 0)
        && !((IsDeadFn)object->vtable[0x600 / 8])(object, false))
    {
        TESObjectREFR* refTarget = *ctx->targetRef;
        float distance = TESObjectREFR_GetDistanceSqFromReference(object, refTarget, false, false, true);
        if (*ctx->bestDistance > distance)
        {
            *ctx->bestDistance = distance;
            *ctx->bestHandle = href->iBits;
        }
    }
    else
    {
        PackageTargetY* target = ctx->holder->target;
        BSPointerHandleY targHandle;
        int matched = (target != nullptr
            && PackageTarget_GetTargReference(target, &targHandle)->iBits == href->iBits) ? 1 : 0;
        *ctx->wasRemoved |= (unsigned char)matched;
        FleeTargetHolderY* holder = ctx->holder;
        unsigned int* targetHandle = ctx->targetHandle;
        if (*targetHandle == holder->removedHandle)
            holder->removedHandle = 0;
        *abRemove = 1;
    }

    if (object != nullptr)
    {
        BSHandleRefObjectY* ref = &object->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ((DeleteThisFn)ref->vtable[1])(ref);
    }
    return BSContainer::Continue;
}
}   // namespace ns_FleePackage_lambda_41e3272f_operator_call
