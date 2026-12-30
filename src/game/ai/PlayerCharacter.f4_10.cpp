// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "shared/CFilter.h"
#include "NiAVObject.h"

// @f4 0x140eb3980  game/ai/PlayerCharacter.cpp:4134
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UpdatePickRef {
#define NIPOINT3_SPECIAL_MEMBERS
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class bhkWorld;
class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class Actor;
class TESBoundObject : public TESForm {
public:
  ENUM_FORM_ID GetFormType() const {
    return static_cast<ENUM_FORM_ID>(cFormType);
  }
};
struct REFR_LOCK {
  char lockAndKey[16];
  char cFlags;
};
struct LOADED_REF_DATA {
  char loadedState[32];
  unsigned short iFlags;
  bool UsesCollisionGroup() const { return (iFlags & 1) != 0; }
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *p) {
    T *old = m_pObject;
    if (old != p) {
      if (p)
        p->IncRefCount();
      m_pObject = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  T *m_pObject;
};
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &rhs)
      : iBits(rhs.iBits) {}
  unsigned iBits;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  bool operator!=(const BSPointerHandle &other) const {
    return this->iBits != other.iBits;
  }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  char transform[0x20];
  TESBoundObject *pObjectReference;
  char referenceFlags[8];
  LOADED_REF_DATA *pLoadedData;
  REFR_LOCK *GetLock() const;
  bool IsAnOwner(const Actor *, bool, bool) const;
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
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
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
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class Actor : public TESObjectREFR {
public:
  CFilter GetCollisionFilter() const;
  bool IsSneaking() const;
};
class NiCamera {
public:
  char objectState[0x70];
  NiPoint3 direction;
  char otherAxes[0x30 - 12];
  NiPoint3 position;
};
class BSSceneGraph {
public:
  char sceneState[0x140];
  NiCamera *spCamera;
};
extern BSSceneGraph *Main_spWorldRoot;
struct ViewCasterData {
  RefHandle hActivatePickRef, hMagnetismRef, hTelekinesisPickRef,
      hDialoguePickRef;
  NiAVObject *pAVObject, *pShapeCastAVObject;
  unsigned uiCollisionGroup;
  bool PickChanged(const ViewCasterData &other) const {
    return hActivatePickRef != other.hActivatePickRef ||
           hTelekinesisPickRef != other.hTelekinesisPickRef ||
           hDialoguePickRef != other.hDialoguePickRef;
  }
  bool HasPick() const {
    RefHandle invalid;
    return hActivatePickRef != invalid || hTelekinesisPickRef != invalid ||
           hDialoguePickRef != invalid;
  }
};
class ViewCasterBase {
public:
  ViewCasterData GetViewCasterData() const;
  void ResetViewCaster();
};
class ViewCaster : public ViewCasterBase {
public:
  void UpdatePickRef(bhkWorld *, const NiPoint3 &, const NiPoint3 &, unsigned);
};
extern ViewCaster *BSTSingletonSDMBase_pinstanceS_ViewCaster;
class PlayerCamera {
public:
  bool CanActivateObjects() const;
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
struct PickRefUpdateEvent {
  RefHandle Handle;
  bool HasChanged, ActivateDistChange, ConnectionTypeChange;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &);
};
enum { Activator = 27, Container = 31, Door = 32, NonPlayerCharacter = 45 };
enum PLAYER_ACTION { PickLock = 10, PickPocket = 11 };
class PlayerCharacter : public Actor {
public:
  char actorAndEventSources[0x5d0 - sizeof(Actor)];
  BSTEventSource<PickRefUpdateEvent> pickRefEvents;
  void UpdatePickRef();
  bool ObjectCloseEnoughToPickUp(const TESObjectREFR *) const;
  void AddPlayerAction(PLAYER_ACTION, TESObjectREFR *);
  void EvaluateAndSetCommandTypeForTarget(TESObjectREFR *);
};
extern PlayerCharacter *pPlayer_2;
namespace UIUtils {
void PlayMenuSound(const char *);
}

// src: PC_PDB_2019 0x140eb3980
void PlayerCharacter::UpdatePickRef() {
  ViewCaster *caster = BSTSingletonSDMBase_pinstanceS_ViewCaster;
  ViewCasterData previousData = caster->GetViewCasterData();
  bhkWorld *world = pParentCell ? pParentCell->GetHavokWorld() : 0;
  NiPointer<TESObjectREFR> spprevPickRef;
  RefrHandles::GetSmartPointer(previousData.hActivatePickRef, spprevPickRef);
  bool wasClose = spprevPickRef.m_pObject
                      ? ObjectCloseEnoughToPickUp(spprevPickRef.m_pObject)
                      : false;
  if (!BSTSingletonSDMBase_pinstanceS_PlayerCamera->CanActivateObjects()) {
    caster->ResetViewCaster();
  } else if (world) {
    NiCamera *camera = Main_spWorldRoot->spCamera;
    NiPoint3 origin;
    origin.x = camera->position.x;
    origin.y = camera->position.y;
    origin.z = camera->position.z;
    NiPoint3 dir;
    dir.x = camera->direction.x;
    dir.y = camera->direction.y;
    dir.z = camera->direction.z;
    unsigned group = (pLoadedData ? pLoadedData->UsesCollisionGroup() : false)
                         ? GetCollisionFilter().uiFilter >> 16
                         : 6;
    caster->UpdatePickRef(world, origin, dir, group);
  }
  ViewCasterData newData = caster->GetViewCasterData();
  NiPointer<TESObjectREFR> sppickRef;
  RefrHandles::GetSmartPointer(newData.hActivatePickRef, sppickRef);
  TESObjectREFR *picked = sppickRef.m_pObject;
  if (picked) {
    switch (picked->pObjectReference->GetFormType()) {
    case Activator:
    case Container:
    case Door: {
      REFR_LOCK *lock = picked->GetLock();
      if (lock && (lock->cFlags & 1) &&
          !picked->IsAnOwner(pPlayer_2, true, false))
        AddPlayerAction(PickLock, picked);
      break;
    }
    case NonPlayerCharacter:
      if (IsSneaking())
        AddPlayerAction(PickPocket, picked);
      break;
    }
  }
  EvaluateAndSetCommandTypeForTarget(picked);
  bool distanceChanged =
      wasClose != pPlayer_2->ObjectCloseEnoughToPickUp(picked);
  PickRefUpdateEvent updateEvent;
  updateEvent.Handle = newData.hActivatePickRef;
  updateEvent.HasChanged =
      previousData.hActivatePickRef.iBits != newData.hActivatePickRef.iBits;
  updateEvent.ActivateDistChange = distanceChanged;
  updateEvent.ConnectionTypeChange = false;
  pickRefEvents.Notify(updateEvent);
  bool changed = previousData.PickChanged(newData);
  bool valid = newData.HasPick();
  if (changed && valid)
    UIUtils::PlayMenuSound("UIItemFocus");
}
}   // namespace ns_PlayerCharacter_UpdatePickRef
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
