// src/f4staging/f4blk_140fa0000_b_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <stddef.h>

// @f4 0x140fab6c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140fab6c0 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T> class NiPointer {
public:
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

template <class T> class BSTSmartPointer {
public:
  ~BSTSmartPointer() {
    T *pObject = pPtr;
    if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
      delete pObject;
  }
  T *pPtr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() { Clear(); }
  void Clear() {
    T *pItems = static_cast<T *>(data);
    if (pItems) {
      uint32_t uiCount = size;
      for (uint32_t i = 0; i < uiCount; ++i)
        pItems[i].~T();
      Deallocate();
      size = 0;
    }
  }
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
  uint32_t uiAllocSize;
};
template <int Bytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
  union {
    void *pHeap;
    char Local[Bytes];
  };
  void *GetBuffer() { return (uiAllocSize & 0x80000000) ? Local : pHeap; }
};
template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>,
                      public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->GetBuffer()) {
      this->Deallocate();
      size = 0;
    }
  }
};

namespace BSResource {
struct EntryBase;
struct EntryDBBaseUtil {
  static bool ReleaseEntryAction(EntryBase *apEntry);
};
template <class DB> class RHandleType {
public:
  ~RHandleType() {
    EntryBase *entry = pEntry;
    if (entry)
      DB::Release(entry);
  }
  EntryBase *pEntry;
};
} // namespace BSResource

struct ModelEntryQueue {
  char data[0x18];
};
extern void FUN_14000e6f0(ModelEntryQueue *self,
                          BSResource::EntryBase *apEntry);
struct ModelEntryDB {
  char pad[0x88700];
  struct {
    ModelEntryQueue Buckets[512];
    volatile unsigned int uiStep;
    void Push(BSResource::EntryBase *apEntry, unsigned int auiStepDelay) {
      auiStepDelay += uiStep;
      auiStepDelay &= 511;
      FUN_14000e6f0(&Buckets[auiStepDelay], apEntry);
    }
  } ReleaseQueueData;
  static void Release(BSResource::EntryBase *apEntry);
};
extern ModelEntryDB *DAT_1458cd0a0;
inline void ModelEntryDB::Release(BSResource::EntryBase *apEntry) {
  ModelEntryDB *db = DAT_1458cd0a0;
  if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
    db->ReleaseQueueData.Push(apEntry, 511);
}

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned current) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = current;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

protected:
  virtual ~TESObjectREFR();
};

class hknpUniqueBodyIdHitCollector {
public:
  virtual ~hknpUniqueBodyIdHitCollector();
  char hitBuffer[0x408];
};
class ActorCause {
public:
  void DecRefCount();
};
struct ActorCausePtr {
  ActorCause *pPtr;
  void Clear() {
    ActorCause *old = pPtr;
    if (old) {
      pPtr = 0;
      old->DecRefCount();
    }
  }
  ~ActorCausePtr() {
    if (pPtr)
      pPtr->DecRefCount();
  }
};
class NonActorMagicCaster {
public:
  virtual ~NonActorMagicCaster();
};
class InstanceData {
public:
  virtual ~InstanceData();
  long uiRefCount;
};
struct WeaponSourceData {
  void *pObject;
  BSTSmartPointer<InstanceData> spInstanceData;
};

template <class T> class TargetListOwner : public BSSimpleList<T> {
public:
  ~TargetListOwner();
  __forceinline bool Empty() const { return !this->m_pkNext && !this->m_item; }
  void PopFront();
};
class NiLight : public NiRefObject {};
class hknpClosestUniqueBodyIdHitCollector
    : public hknpUniqueBodyIdHitCollector {};
class Explosion : public TESObjectREFR {
public:
  struct ExplodedLimb {
    unsigned eLimb;
    const class ActorValueInfo *pLimbCondition;
    float fDistance;
  };
  class ExplosionTarget {
  public:
    unsigned hRef, uiFlags;
    float fHitFromExplosionSqrLen;
    BSTArray<ExplodedLimb> LimbArray;
    static void operator delete(void *p) {
      MemoryManager::Instance().Deallocate(p, false);
    }
  };
  virtual ~Explosion() throw();
  hknpClosestUniqueBodyIdHitCollector Collector;
  BSResource::RHandleType<ModelEntryDB> hExplosionDBHandle;
  float fAge, f3dLifetime, fAudioLifetime, fBuildTime, fInnerRadius,
      fOuterRadius, fImageSpaceRadius, fDamageMult;
  TargetListOwner<ExplosionTarget *> TargetList;
  BSTSmallArray<BSSoundHandle, 4> SoundHandleA;
  NiPointer<NiLight> spLight;
  unsigned hOwner, hExplodedRef, hCreatedRef;
  ActorCausePtr spActorCause;
  NonActorMagicCaster *pCaster;
  WeaponSourceData WeaponSource;
};
extern void FUN_140fb5110(BSSimpleList<Explosion::ExplosionTarget *> *);

template <class T> inline void TargetListOwner<T>::PopFront() {
  BSSimpleList<T> *next = this->m_pkNext;
  if (next) {
    this->m_pkNext = next->m_pkNext;
    this->m_item = next->m_item;
    next->m_pkNext = 0;
    FUN_140fb5110(next);
    MemoryManager::Instance().Deallocate(next, false);
  } else {
    this->m_item = 0;
  }
}

template <class T> inline TargetListOwner<T>::~TargetListOwner() {
  FUN_140fb5110(this);
}

// src: PC_PDB_2019 0x140fab6c0
Explosion::~Explosion() throw() {
  {
    MemoryContext context(93);
    TargetListOwner<ExplosionTarget *> &targets = TargetList;
    while (!targets.Empty()) {
      delete targets.m_item;
      targets.PopFront();
    }
    spActorCause.Clear();
    if (pCaster) {
      delete pCaster;
      pCaster = 0;
    }
  }
}
}   // namespace f4m_140fab6c0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
