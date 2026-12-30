#include "ActorValueOwner.h"
#include "BSExtraData.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "shared/HandleManager.h"

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) {
    pLock->LockForRead();
  }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const throw();
  char data[0x18];
};

class ExtraDataList {
public:
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : protected Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) : Handle(h) {}
  using Handle::value;
  bool operator==(BSPointerHandle rhs) const { return value == rhs.value; }
};
class NiAVObject;
class NiNode;
class TESObjectCELL;
class TESWorldSpace;
class BGSKeyword;
class ActorValueInfo;
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, const void *) const;
};
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventInterfaces[0x20];
  IKeywordFormBase keywords;
  ActorValueOwner values;
  char eventSource[0x58];
  TESObjectCELL *pParentCell;
  struct {
    char transform[0x20];
    TESBoundObject *pObjectReference;
    char alignment[8];
  } data;
  LOADED_REF_DATA* pLoadedData;
  BGSInventoryList* pInventoryList;
  TESWorldSpace *GetWorldspace();
  static void MoveRefToNewSpace(TESObjectREFR *, TESObjectCELL *,
                                TESWorldSpace *);
  void InitScripts();
  BSPointerHandle<TESObjectREFR> GetHandle();
  NiAVObject *Get3D() {
    struct Methods {
      void *preceding[140];
      NiAVObject *(*get3D)(TESObjectREFR *);
    };
    return (*reinterpret_cast<const Methods *const *>(this))->get3D(this);
  }

  ExtraDataList *spExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}

  void ReleaseHeld() {
    if (ptr)
      ptr->Release();
  }
  ~NiPointer() { ReleaseHeld(); }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
            iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {};
typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  NiTransform childTransform;
  RefHandle hItem;
};
extern HeapArray<MovingStackedItem> Workshop_MovingStackedItemsA;
static inline unsigned FindMovingStackedItem(const RefHandle &handle) {
  unsigned found = ~0u;
  unsigned count = Workshop_MovingStackedItemsA.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i)
    if (static_cast<MovingStackedItem *>(Workshop_MovingStackedItemsA.data)[i].hItem == handle)
      found = i;
  return found;
}

class TESBoundObject : public TESForm {};
class ActorValueInfo : public TESForm {};
class AIProcess {
public:
  void SetIgnoringCombat(bool);
};
class Actor : public TESObjectREFR {
public:
  char refAndActorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
  char actorState[0x440 - 0x308];
  unsigned uiMoreFlags;
  void SetNoBleedoutRecovery(bool);
  void SetProcessMe(bool, bool);
  void SetGhost(bool);
  void SetUnconscious(bool);
  void EvaluatePackage(bool, bool);
};
static inline Actor *AsActor(TESObjectREFR &ref) {
  return ref.cFormType == 0x41 ? static_cast<Actor *>(&ref) : 0;
}
class NiCollisionObject;
class NiAVObject {
public:
  char nameAndExtraData[0x28];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char m_kWorldBound[0x10];
  NiTransform m_kPreviousWorld;
  NiCollisionObject* m_spCollisionObject;
  unsigned __int64 m_uFlags;
};
class NiNode : public NiAVObject {
public:
  char fadeAndUserData[0x10];
  struct {
    void *methods;
    NiNode **m_pBase;
    unsigned short m_usMaxSize, m_usSize;
  } m_kChildren;
};
class bhkCollisionFilter {
public:
  char layerState[0x1c];
  unsigned uiNextFreeSystemGroup;
  unsigned GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (!uiNextFreeSystemGroup)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};
class bhkWorld {
public:
  bool AddObjects(NiAVObject *, bool, bool, unsigned, bool,
                  const struct bhkIAddToWorld *);
};
class TESWorldSpace {
public:
  TESObjectCELL *GetCellFromWorldCoord(const NiPoint3 &) const;
};
class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
  NiNode *Get3D() const;
  NiNode *StaticNode() const;
  static void QueueAttachChild(TESObjectREFR *, NiNode *, bool);
};
class TaskQueueInterface {
public:
  void QueueUpdate3D(TESObjectREFR *, unsigned);
  void QueueHavokInit(TESObjectREFR *);
};
class BGSLoadedReferenceCollection {
public:
  void AddReference(TESObjectREFR *);
};
class NavMeshObstacleManager {
public:
  void OnDoorClose(TESObjectREFR *);
};
namespace Workshop {
class ExtraData : public BSExtraData {};
bool IsPowered(TESObjectREFR &);
} // namespace Workshop
namespace PowerUtils {
bool ItemIsPowerReceiver(const TESObjectREFR &);
void SetInitialState(TESObjectREFR &);
void UpdateMovingWirelessItem(TESObjectREFR &, Workshop::ExtraData &) throw();
} // namespace PowerUtils
namespace TESObjectREFR_Events {
void SendObjectLoaded(unsigned, bool);
}
namespace SoundUtils {
void PlaceAcousticSpaceAtRef(TESObjectREFR &);
}
extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern bool Workshop_bEditMode;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern BGSKeyword *CanBePowered_pForm;
extern ActorValueInfo *CanBePoweredAV_pForm;
extern TESForm *WorkshopAcousticSpaceAV_DO_pForm;
extern RefHandle Workshop_hCurrentWorkshop;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern NavMeshObstacleManager *BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
namespace Workshop {
void MakeReferenceStatic(TESObjectREFR &arRef);
}
// src: PC_PDB_2019 0x1401fb390
void Workshop::MakeReferenceStatic(TESObjectREFR &arRef) {
  if (!AsActor(arRef)) {
    NiAVObject *object = arRef.Get3D();
    if (object) {
      TESWorldSpace *world = arRef.GetWorldspace();
      if (world) {
        TESObjectCELL *cell =
            world->GetCellFromWorldCoord(object->m_kWorld.m_Translate);
        if (cell && cell != arRef.pParentCell)
          TESObjectREFR::MoveRefToNewSpace(&arRef, 0, world);
      }
      if (TESObjectCELL *cell = arRef.pParentCell) {
        if (bhkWorld *physics = cell->GetHavokWorld())
          physics->AddObjects(object, true, true,
                              BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNewSystemGroup(), false, 0);
        NiNode *parent = object->m_pkParent;
        NiNode *root = cell->Get3D();
        NiNode *target = root && 3 < root->m_kChildren.m_usSize
                             ? root->m_kChildren.m_pBase[3]
                             : 0;
        if (parent != target)
          TESObjectCELL::QueueAttachChild(&arRef, cell->StaticNode(), true);
      }
      if (!Workshop_bEditMode || !PowerUtils::ItemIsPowerReceiver(arRef))
        object->m_uFlags |= 8;
      TaskQueueInterface_pInstance->QueueUpdate3D(&arRef, 0);
    }
  }
  if (!Workshop_bEditMode) {
    arRef.InitScripts();
    TESObjectREFR_Events::SendObjectLoaded(arRef.iFormID, true);
    PowerUtils::SetInitialState(arRef);
  }
  if (Actor *actor = AsActor(arRef)) {
    if (actor->pCurrentProcess)
      actor->pCurrentProcess->SetIgnoringCombat(false);
    actor->SetNoBleedoutRecovery(true);
    actor->uiMoreFlags |= 0x100;
    actor->SetProcessMe(true, false);
    actor->SetGhost(false);
    if (!(arRef.keywords.HasKeyword(CanBePowered_pForm, 0) ||
          (CanBePoweredAV_pForm &&
           arRef.values.GetActorValue(*CanBePoweredAV_pForm) != 0.0f)) ||
        Workshop::IsPowered(arRef))
      actor->SetUnconscious(false);
    actor->EvaluatePackage(false, false);
  }
  TaskQueueInterface_pInstance->QueueHavokInit(&arRef);
  if (FindMovingStackedItem(arRef.GetHandle()) >= ~0u) {
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop,
                                                       spworkshop);
    if (spworkshop) {
      BSExtraData *extra = spworkshop->spExtraList->GetByType(0xbf);
      if (extra)
        PowerUtils::UpdateMovingWirelessItem(
            arRef, *static_cast<Workshop::ExtraData *>(extra));
    }
  }
  pLoadedReferenceCollection->AddReference(&arRef);
  if (arRef.data.pObjectReference &&
      arRef.data.pObjectReference->cFormType == 0x20)
    BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager->OnDoorClose(&arRef);
  ActorValueInfo *value = WorkshopAcousticSpaceAV_DO_pForm && WorkshopAcousticSpaceAV_DO_pForm->cFormType == 0x62
                              ? static_cast<ActorValueInfo *>(WorkshopAcousticSpaceAV_DO_pForm)
                              : 0;
  if (value && arRef.values.GetActorValue(*value) != 0.0f)
    SoundUtils::PlaceAcousticSpaceAtRef(arRef);
}
