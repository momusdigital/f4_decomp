#include "BSTArray.h"
#include "BSExtraData.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"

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
class NiTransform {
public:
  __declspec(align(16)) float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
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
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
};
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
  void *pLoadedData;
  void *pInventoryList;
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
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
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
extern HeapArray<MovingStackedItem> DAT_1458e07b0;
static inline unsigned FindMovingStackedItem(const RefHandle &handle) {
  unsigned found = ~0u;
  unsigned count = DAT_1458e07b0.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i)
    if (static_cast<MovingStackedItem *>(DAT_1458e07b0.data)[i].hItem == handle)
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
class NiAVObject {
public:
  char nameAndExtraData[0x28];
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char m_kWorldBound[0x10];
  NiTransform m_kPreviousWorld;
  void *m_spCollisionObject;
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
extern bhkCollisionFilter *DAT_1458e0ad8;
extern bool DAT_1436dba81;
extern TaskQueueInterface *DAT_145ac64f0;
extern BGSKeyword *DAT_1458df800;
extern ActorValueInfo *DAT_1458df838;
extern TESForm *DAT_1458df6e8;
extern RefHandle DAT_1458dfdbc;
extern BGSLoadedReferenceCollection *DAT_1459d64c8;
extern NavMeshObstacleManager *DAT_1458d0af8;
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
                              DAT_1458e0ad8->GetNewSystemGroup(), false, 0);
        NiNode *parent = object->m_pkParent;
        NiNode *root = cell->Get3D();
        NiNode *target = root && 3 < root->m_kChildren.m_usSize
                             ? root->m_kChildren.m_pBase[3]
                             : 0;
        if (parent != target)
          TESObjectCELL::QueueAttachChild(&arRef, cell->StaticNode(), true);
      }
      if (!DAT_1436dba81 || !PowerUtils::ItemIsPowerReceiver(arRef))
        object->m_uFlags |= 8;
      DAT_145ac64f0->QueueUpdate3D(&arRef, 0);
    }
  }
  if (!DAT_1436dba81) {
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
    if (!(arRef.keywords.HasKeyword(DAT_1458df800, 0) ||
          (DAT_1458df838 &&
           arRef.values.GetActorValue(*DAT_1458df838) != 0.0f)) ||
        Workshop::IsPowered(arRef))
      actor->SetUnconscious(false);
    actor->EvaluatePackage(false, false);
  }
  DAT_145ac64f0->QueueHavokInit(&arRef);
  if (FindMovingStackedItem(arRef.GetHandle()) >= ~0u) {
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc,
                                                       spworkshop);
    if (spworkshop) {
      BSExtraData *extra = spworkshop->spExtraList->GetByType(0xbf);
      if (extra)
        PowerUtils::UpdateMovingWirelessItem(
            arRef, *static_cast<Workshop::ExtraData *>(extra));
    }
  }
  DAT_1459d64c8->AddReference(&arRef);
  if (arRef.data.pObjectReference &&
      arRef.data.pObjectReference->cFormType == 0x20)
    DAT_1458d0af8->OnDoorClose(&arRef);
  ActorValueInfo *value = DAT_1458df6e8 && DAT_1458df6e8->cFormType == 0x62
                              ? static_cast<ActorValueInfo *>(DAT_1458df6e8)
                              : 0;
  if (value && arRef.values.GetActorValue(*value) != 0.0f)
    SoundUtils::PlaceAcousticSpaceAtRef(arRef);
}
