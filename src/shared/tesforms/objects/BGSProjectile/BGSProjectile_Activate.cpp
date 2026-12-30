#define NIPOINT3_SPECIAL_MEMBERS
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "types/BGSObjectInstanceExtra.h"
#include "types/INSTANCE_FILTER.h"

class BGSPrimitiveBox;
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList *);
class ExtraDataList {
public:
  long refCount;
  void release() {
    if (!_InterlockedDecrement(&refCount)) {
      ExtraDataList_dtor(this);
      MemoryManager::Instance().Deallocate(this, false);
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T> class NiPointer;
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {
public:
  BSPointerHandle() {}
  NiPointer<T> get() const;
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

class TESObjectCELL;
class TESWorldSpace;
class TESBoundObject : public TESForm {};
class Projectile;
class Actor;
class BGSProjectile : public TESBoundObject {
public:
  virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *,
                        int);
  char boundObjectComponents[0xa0];
  struct BGSProjectileData {
    unsigned iFlags;
    bool IsSet(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  } Data;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
struct ProjectileMethods {
  void *referenceMethods[182];
  Projectile *(*IsProjectile)(TESObjectREFR *);
  void *projectileMethods[32];
  bool (*TurnOff)(Projectile *, Actor *, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceInterfaces[0x88];
  TESObjectCELL *pParentCell;
  NiPoint3 angle;
  float angleW;
  NiPoint3 location;
  float locationW;
  TESBoundObject *pObjectReference;
  char loadedReferenceState[0x28];
  const ProjectileMethods &Methods() const {
    return **reinterpret_cast<const ProjectileMethods *const *>(this);
  }
  TESWorldSpace *GetWorldSpace() const;
  void SetOwner(TESForm *);
  bool ActivateRef(TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
};
class Actor : public TESObjectREFR {};
class Projectile : public TESObjectREFR {
public:
  char movementAndImpactData[0x128];
  BGSObjectInstance WeaponSource;
  TESForm *pAmmoSource;
  char equipAndDistance[0x10];
  uint64_t uiFlags;
  bool IsSet(unsigned i) const { return ((uiFlags >> i) & 1) != 0; }
  BGSProjectile *GetProjectileBase() const;
  void Kill();
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &other) : ptr(other.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
struct NEW_REFR_DATA {
  NEW_REFR_DATA(const NiPoint3 &arLocation, const NiPoint3 &arDirection,
                TESBoundObject *apObject, TESObjectCELL *apInterior,
                TESWorldSpace *apWorld, BGSPrimitiveBox *primitive)
      : location(arLocation.x, arLocation.y, arLocation.z),
        direction(arDirection.x, arDirection.y, arDirection.z),
        object(apObject), interior(apInterior), world(apWorld), reference(0),
        addPrimitive(primitive), additionalData(0), instanceFilter(0),
        modExtra(0), maxLevel(0), forcePersist(false),
        clearStillLoadingFlag(true), initializeScripts(true),
        initiallyDisabled(false) {}
  virtual void HandlePre3D(TESObjectREFR *) {}
  NiPoint3 location, direction;
  TESBoundObject *object;
  TESObjectCELL *interior;
  TESWorldSpace *world;
  TESObjectREFR *reference;
  BGSPrimitiveBox *addPrimitive;
  void *additionalData;
  struct ExtraOwner {
    ExtraDataList *ptr;
    ExtraOwner() : ptr(0) {}
    ~ExtraOwner() {
      if (ptr)
        ptr->release();
    }
  } extra;
  INSTANCE_FILTER* instanceFilter;
  BGSObjectInstanceExtra* modExtra;
  unsigned short maxLevel;
  bool forcePersist, clearStillLoadingFlag, initializeScripts,
      initiallyDisabled;
};
class TESDataHandler {
public:
  ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA &);
};

extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->m_uiRefCount) >> 11) !=
            iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T, class Storage>
inline NiPointer<T> BSPointerHandle<T, Storage>::get() const {
  NiPointer<T> result;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     result);
  return result;
}
struct PickRefStateChangedEvent {
  bool changed, valid;
};
struct EventHub {
  void *base[2];
  char source;
};
extern EventHub *BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent, *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer, BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;
extern EventHub *BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(EventHub *, void *);
extern void BSTEventSource_PickRefStateChangedEvent_Notify(void *, const PickRefStateChangedEvent &);
extern Actor *TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 0x1402fad30
bool BGSProjectile::Activate(TESObjectREFR *apItemActivated,
                             TESObjectREFR *apActionRef,
                             TESBoundObject *apObjecttoGet, int aiCount) {
  Actor *actor =
      apActionRef->cFormType == 0x41 ? static_cast<Actor *>(apActionRef) : 0;
  Projectile *projectile =
      apItemActivated->Methods().IsProjectile(apItemActivated);
  bool handled = false;
  if (actor && projectile) {
    if (projectile->GetProjectileBase()->Data.IsSet(5) &&
        !projectile->IsSet(9)) {
      if (projectile->Methods().TurnOff(projectile, actor, false)) {
        handled = true;
        if (actor == TESObjectREFR_pPlayerRefr) {
          PickRefStateChangedEvent event = {true, true};
          if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent =
                BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->source);
          BSTEventSource_PickRefStateChangedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->source, event);
        }
      }
    } else if (projectile->GetProjectileBase()->Data.IsSet(6)) {
      BGSObjectInstance projectileObject(
          projectile->pAmmoSource
              ? BGSObjectInstance(projectile->pAmmoSource, 0)
              : BGSObjectInstance(projectile->WeaponSource));
      TESObjectCELL *parent = projectile->pParentCell;
      TESBoundObject *baseObject =
          static_cast<TESBoundObject *>(projectileObject.pObject);
      TESWorldSpace *world = projectile->GetWorldSpace();
      NEW_REFR_DATA refData(projectile->location, projectile->angle, baseObject,
                            parent, world, 0);
      NiPointer<TESObjectREFR> spobject =
          BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData).get();
      if (spobject) {
        spobject->SetOwner(actor->pObjectReference);
        handled = spobject->ActivateRef(apActionRef, apObjecttoGet, aiCount,
                                        false, false, false);
      }
      projectile->Kill();
    }
  }
  return handled;
}
