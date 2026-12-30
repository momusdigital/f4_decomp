#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <limits>
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/RADIO_DATA.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm {};
static inline bool IsDisabled(const TESObjectREFR &ref) {
  return ((ref.iFormFlags >> 11) & 1) != 0;
}
static inline bool IsDeleted(const TESObjectCELL &cell) {
  return ((cell.iFormFlags >> 4) & 1) != 0;
}

struct RangeInfo {
  NiPoint3 transLoc, recLoc;
  void *pendingTask;
  unsigned transParent, rcvrParent;
  float distance, strength, recheckTime, effectiveDistance, effectiveStrength;
  bool effectiveInRange;
  unsigned char flags;
  bool inRange;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle,
                   NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

template <class T> struct RadioMap {
  struct Entry {
    ObjectRefHandle key;
    T *value;
    Entry *next;
  };
  struct Storage {
    unsigned flags, capacity, free, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    void Insert(const ObjectRefHandle &, T *const &);
  };
  void *policy;
  Storage storage;

  __forceinline Entry *Find(const ObjectRefHandle &key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key.iBits, 0);
    Entry *found = 0;
    if (storage.entries) {
      Entry *entry = &storage.entries[hash & (storage.capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != storage.sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const ObjectRefHandle &key, T *&result) const {
    Entry *found = Find(key);
    bool valid = found != 0;
    if (valid)
      result = found->value;
    return valid;
  }
};

static inline unsigned RadioHash(unsigned key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, key, 0);
  return hash;
}
typedef RadioMap<RangeInfo> RangeMap;
extern bool BSTScatterTableBase_GetAtImpl_RangeInfo(RangeMap::Storage *, const ObjectRefHandle &,
                          RangeInfo *&);
extern RangeInfo *StaticObjectCache_RangeInfo_256_Acquire(void *);
extern char RangeInfoCache_2;
extern bool BSTScatterTableKernel_SetAt_RadioManager(RangeMap::Storage *, RangeMap::Entry *, unsigned,
                          const ObjectRefHandle &, RangeInfo *const &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash_RangeInfo(RangeMap::Storage *);
template <>
__forceinline void
RadioMap<RangeInfo>::Storage::Insert(const ObjectRefHandle &ahTransRef,
                                     RangeInfo *const &apCurrRange) {
  unsigned hash = RadioHash(ahTransRef.iBits);
  NoOpPreviousValueFunctor previous;
  while (!BSTScatterTableKernel_SetAt_RadioManager(this, entries, hash, ahTransRef, apCurrRange, previous))
    BSTScatterTableBase_Rehash_RangeInfo(this);
}
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(const TESObjectREFR *);
// The range object arrives as the first argument and the comparisons only read
// it.
// @f4-second-body 0x140cd26d0
bool RangeInfo_LocationChanged(const RangeInfo *range, const NiPoint3 &arTransLoc,
                   const NiPoint3 &arRecLoc, unsigned auiTransParent,
                   unsigned auiRecParent) {
  return auiTransParent != range->transParent ||
         auiRecParent != range->rcvrParent || arTransLoc != range->transLoc ||
         arRecLoc != range->recLoc;
}
extern bool TESObjectREFR_Util_ExistInSameSpace(const TESObjectREFR *, const TESObjectREFR *, bool);
extern float TESObjectREFR_GetDistanceFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool);
extern void RequestDeferredTeleportDoorDistance(const TESObjectREFR &, const TESObjectREFR &,
                          RangeInfo *);
extern const float fRadioStaleLocInterval_uValue_str, fRadioRadiusCheckInterval_uValue_str;
extern unsigned uiPathSearchesThisFrame;
extern const unsigned uMaxRadioPathSearchesPerFrame_uValue_str;

struct RangeChange {
  RangeInfo *&range;
  const NiPoint3 &transLoc, &recLoc;
  unsigned &transParent, &rcvrParent;
  bool &dataChanged;
};
extern void RadioManager_lambda_e937ea77_operator_call(const RangeChange *, float, float, float, float);
struct ReceiverData {
  RangeMap ranges;
  void *receiverState;
  ObjectRefHandle hReceiver;
  // Both incoming handle arguments point to writable handle words in the
  // caller.
  const RangeInfo &UpdateRangeInfo(ObjectRefHandle &, const RADIO_DATA &,
                                   ObjectRefHandle &, RangeInfo *);
};
extern bool CheckForDeferredTeleportDoorDistanceResults(const ReceiverData *, const RADIO_DATA &,
                          RangeInfo *);
struct RepeaterData {
  void *policy;
  RangeMap::Storage ranges;
};
extern RadioMap<RepeaterData> RepeaterMap_2;



struct RangeUpdates : BSScrapArrayAllocator, BSTArrayBase {
  explicit RangeUpdates(unsigned count) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> alloc(this);
    InitialReserve(alloc, count, sizeof(RangeInfo *));
  }
  ~RangeUpdates() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  BSTArrayIterator<RangeInfo *> begin() {
    RangeInfo **first;
    if (!size)
      first = 0;
    else
      first = static_cast<RangeInfo **>(data);
    return BSTArrayIterator<RangeInfo *>(first);
  }
  BSTArrayIterator<RangeInfo *> end() {
    RangeInfo **last = !size ? 0 : static_cast<RangeInfo **>(data) + size;
    return BSTArrayIterator<RangeInfo *>(last);
  }
};
struct CollectRanges {
  ReceiverData *receiver;
  RangeInfo *&source;
  RangeUpdates &ranges;
};
struct VisitRanges {
  CollectRanges &collect;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_689284be(RangeMap::Storage *, const VisitRanges &);

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x140cc3b60
const RangeInfo &ReceiverData::UpdateRangeInfo(
    ObjectRefHandle &ahTransRef, const RADIO_DATA &arRadioData,
    ObjectRefHandle &aRepeaterSourceRef, RangeInfo *apCurrRange) {
  MemoryContext context(47);
  if (!apCurrRange &&
      !BSTScatterTableBase_GetAtImpl_RangeInfo(&ranges.storage, ahTransRef, apCurrRange)) {
    apCurrRange = StaticObjectCache_RangeInfo_256_Acquire(&RangeInfoCache_2);
    ranges.storage.Insert(ahTransRef, apCurrRange);
  }

  bool dataChanged = false;
  if (!(apCurrRange->recheckTime > 0) && !apCurrRange->pendingTask) {
    NiPointer<TESObjectREFR> sptransRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahTransRef, sptransRef);
    NiPointer<TESObjectREFR> sprcvrRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hReceiver, sprcvrRef);
    NiPointer<TESObjectREFR> sprepeaterSourceRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(aRepeaterSourceRef, sprepeaterSourceRef);
    if (!sptransRef || !sprcvrRef || IsDisabled(*sptransRef) ||
        IsDisabled(*sprcvrRef) ||
        (sprepeaterSourceRef && IsDisabled(*sprepeaterSourceRef))) {
      apCurrRange->transParent = 0;
      apCurrRange->rcvrParent = 0;
      apCurrRange->distance = FLT_MAX;
      apCurrRange->strength = 0;
      apCurrRange->recheckTime = 0;
      apCurrRange->inRange = false;
      dataChanged = true;
    } else if ((sptransRef->pParentCell &&
                IsDeleted(*sptransRef->pParentCell)) ||
               (sprcvrRef->pParentCell && IsDeleted(*sprcvrRef->pParentCell))) {
      apCurrRange->recheckTime = fRadioStaleLocInterval_uValue_str;
    } else if (arRadioData.bIgnoreDistanceCheck) {
      apCurrRange->distance = 0;
      apCurrRange->strength = 1;
      apCurrRange->recheckTime = std::numeric_limits<float>::infinity();
      apCurrRange->inRange = true;
      dataChanged = true;
    } else {
      const TESWorldSpace *transWorld = TESObjectREFR_GetWorldSpace(sptransRef),
                          *rcvrWorld = TESObjectREFR_GetWorldSpace(sprcvrRef);
      unsigned transParent = transWorld ? transWorld->GetFormID() : 0;
      if (!transParent && sptransRef->pParentCell)
        transParent = sptransRef->pParentCell->GetFormID();
      unsigned rcvrParent = rcvrWorld ? rcvrWorld->GetFormID() : 0;
      if (!rcvrParent && sprcvrRef->pParentCell)
        rcvrParent = sprcvrRef->pParentCell->GetFormID();

      if (RangeInfo_LocationChanged(apCurrRange, sptransRef->data.Location,
                        sprcvrRef->data.Location, transParent, rcvrParent)) {
        const NiPoint3 &transLoc = sptransRef->data.Location,
                       &recLoc = sprcvrRef->data.Location;
        RangeChange change = {apCurrRange, transLoc,   recLoc,
                              transParent, rcvrParent, dataChanged};
        if (TESObjectREFR_Util_ExistInSameSpace(sptransRef, sprcvrRef, true)) {
          float distance = TESObjectREFR_GetDistanceFromReference(sprcvrRef, sptransRef, false, true);
          RadioManager_lambda_e937ea77_operator_call(&change, distance, arRadioData.fMinWeakSignalRange,
                        arRadioData.fMaxWeakSignalRange, fRadioRadiusCheckInterval_uValue_str);
        } else if (uiPathSearchesThisFrame < uMaxRadioPathSearchesPerFrame_uValue_str) {
          ++uiPathSearchesThisFrame;
          RequestDeferredTeleportDoorDistance(*sptransRef, *sprcvrRef, apCurrRange);
          apCurrRange->transLoc = transLoc;
          apCurrRange->recLoc = recLoc;
          apCurrRange->transParent = transParent;
          apCurrRange->rcvrParent = rcvrParent;
          apCurrRange->recheckTime = FLT_MAX;
          dataChanged = false;
        }
      } else {
        apCurrRange->recheckTime = fRadioStaleLocInterval_uValue_str;
      }
    }
  } else if (apCurrRange->pendingTask &&
             CheckForDeferredTeleportDoorDistanceResults(this, arRadioData, apCurrRange)) {
    dataChanged = true;
  }

  if (dataChanged) {
    RangeInfo *psourceRange = 0;
    ObjectRefHandle key =
        aRepeaterSourceRef.iBits ? aRepeaterSourceRef : ahTransRef;
    if (ranges.GetAt(key, psourceRange)) {
      psourceRange->effectiveDistance = psourceRange->distance;
      psourceRange->effectiveStrength = psourceRange->strength;
      psourceRange->effectiveInRange = psourceRange->inRange;
      RepeaterData *repeater;
      if (RepeaterMap_2.GetAt(key, repeater)) {
        RangeMap::Storage &table = repeater->ranges;
        RangeUpdates RangesToUpdate(table.capacity - table.free);
        CollectRanges collect = {this, psourceRange, RangesToUpdate};
        VisitRanges visitor = {collect};
        BSTScatterTableBase_ForEachImpl_lambda_689284be(&table, visitor);
        for (RangeInfo *range : RangesToUpdate) {
          range->effectiveDistance = psourceRange->effectiveDistance;
          range->effectiveStrength = psourceRange->effectiveStrength;
          range->effectiveInRange = psourceRange->effectiveInRange;
        }
      }
    }
  }
  return *apCurrRange;
}
