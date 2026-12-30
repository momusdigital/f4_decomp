#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "Actor.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiAVObject.h"
#include "types/TESObjectCELL.h"

extern void *AllocateDefaultAlignedBytes(unsigned __int64);
extern __declspec(thread) unsigned etMemContextS;
extern BSSpinLock AttractMapLock;
extern float AITimer_fTimer;
extern float DEG_360_AttractionObjectLOS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
// Both member calls return handles by value. Their hidden result address follows the object pointer.
extern ActorHandle *Actor_GetActorHandle(Actor *, ActorHandle *);
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *, RefHandle *);

namespace AttractionObjectLOSUtils {
class CacheEntry : public NiRefObject {
public:
  using NiRefObject::DeleteThis;
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
  CacheEntry(const ActorHandle &ahActor, const RefHandle &ahTarget) {
    const ActorHandle &actor = ahActor;
    const RefHandle &target = ahTarget;
    ActorHandle &thisActor = hActor;
    RefHandle &thisTarget = hTarget;
    thisActor.iBits = actor.iBits;
    thisTarget.iBits = target.iBits;
    fTime = -FLT_MAX;
    bResult = bQueued = false;
  }
  virtual ~CacheEntry();
  ActorHandle hActor;
  RefHandle hTarget;
  float fTime;
  bool bResult;
  bool bQueued;
};
}
using AttractionObjectLOSUtils::CacheEntry;


struct Entry {
  unsigned __int64 key;
  NiPointer<CacheEntry> value;
  Entry *next;
};
struct Kernel;
// SetAt reads the retained pointer by address. The caller takes one reference on either
// path and releases it directly after the queue check, so the local is a raw pointer.
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(Kernel *self, Entry *apTable, unsigned auiHashValue,
                          const unsigned __int64 &aKey, CacheEntry *const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_AttractionObjectLOSUtils(Kernel *self);
extern void BSCRC32_GenerateCRC_uint64(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);

struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(unsigned __int64 key) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  // Forward the same pointer slot through any table growth.
  __forceinline void SetAt(unsigned __int64 hashKey, const unsigned __int64 &key,
                           CacheEntry *const &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, hashKey, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(this, entries, hashValue, key, value, handler))
      BSTScatterTableBase_Rehash_AttractionObjectLOSUtils(this);
  }
};


// Get3D is the virtual call at slot 140 on the target reference.
struct ReferenceMethods {
  void *otherMethods[140];
  NiAVObject *(*Get3D)(TESObjectREFR *);
};

extern bool Actor_IsPointInViewCone(const Actor *self, const NiPoint3 &arPoint, float afFOV);

class AttractionObjectLOSManager
    : public BSTSingletonSDM<AttractionObjectLOSManager, BSTSingletonSDMOpStaticBuffer> {
public:
  bool CalculateAttractionObjectLOS(Actor *apActor, TESObjectREFR *apTarget, float afFOV);

  struct {
    void *allocator;
    Kernel table;
  } CachedAttractionObjectLOSMap;
  BSTArray<NiPointer<CacheEntry>, BSTArrayHeapAllocator> QueuedCachedAttractionObjectLOSArray;
  BSSpinLock AttractionObjectLOSQueueLock;
};

// Insert takes the same pointer slot by address. The final release reads that slot again.
extern bool BSTArray_Insert_AttractionObjectLOSUtils(void *self, unsigned aiIndex, CacheEntry *const &aValue);

// src: PC_PDB_2019 0x1408350f0
bool AttractionObjectLOSManager::CalculateAttractionObjectLOS(Actor *apActor, TESObjectREFR *apTarget, float afFOV) {
  bool result = false;
  if (apTarget && (*reinterpret_cast<ReferenceMethods **>(apTarget))->Get3D(apTarget)) {
    NiPoint3 targetLoc = apTarget->data.Location;
    if ((!(afFOV >= 0.0f && afFOV < DEG_360_AttractionObjectLOS) ||
         Actor_IsPointInViewCone(apActor, targetLoc, afFOV)) &&
        apActor->pParentCell && apActor->pParentCell->cCellState == 8) {
      ActorHandle hthis;
      Actor_GetActorHandle(apActor, &hthis);
      RefHandle htarget;
      TESObjectREFR_GetHandle(apTarget, &htarget);
      unsigned __int64 uikey = (static_cast<unsigned __int64>(htarget.iBits) << 32) | hthis.iBits;
      unsigned __int64 setKey = uikey;
      CacheEntry *spcachedAttractionObjectLOS = 0;
      AttractMapLock.Lock();
      Entry *found = CachedAttractionObjectLOSMap.table.Find(uikey);
      bool hit = found != 0;
      if (hit) {
        if (CacheEntry *entry = found->value) {
          entry->IncRefCount();
          spcachedAttractionObjectLOS = entry;
        }
      }
      if (!hit) {
        MemoryContext context(0x6d);
        if (CacheEntry *entry = new CacheEntry(ActorHandle(hthis), RefHandle(htarget))) {
          entry->IncRefCount();
          spcachedAttractionObjectLOS = entry;
          uikey = setKey;
        }
        CachedAttractionObjectLOSMap.table.SetAt(uikey, setKey, spcachedAttractionObjectLOS);
      }

      AttractMapLock.Unlock();
      CacheEntry *entry = spcachedAttractionObjectLOS;
      if (entry->fTime - AITimer_fTimer > 0.0f) {
        result = entry->bResult;
      } else if (!entry->bQueued) {
        AttractionObjectLOSQueueLock.Lock();
        BSTArray_Insert_AttractionObjectLOSUtils(&QueuedCachedAttractionObjectLOSArray, 0, spcachedAttractionObjectLOS);
        entry->bQueued = true;
        AttractionObjectLOSQueueLock.Unlock();
      }
      unsigned count = _InterlockedDecrement(
          reinterpret_cast<long *>(&spcachedAttractionObjectLOS->m_uiRefCount));
      if (count == 0)
        spcachedAttractionObjectLOS->DeleteThis();
    }
  }
  return result;
}
