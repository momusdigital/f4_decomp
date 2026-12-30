// Functions of shared/tesforms/objects/BGSAddonNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <math.h>
#include "NiAVObject.h"
#include "shared/BSISoundDescriptor.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSAudioManager.h"
#include "types/BGSAddonNodeSoundHandleExtra.h"
#include "types/ScrapHeap.h"

// @f4 0x1402e1b00  shared/tesforms/objects/BGSAddonNode.cpp:346
class SoundForm {
  char form[32];

public:
  BSISoundDescriptor descriptor;
};
struct SoundEntry {
  void *owner;
  NiAVObject *node;
  BGSAddonNodeSoundHandleExtra *extra;
  SoundForm *sound;
  float range;
  bool playing;
};
struct ScoredEntry {
  SoundEntry *entry;
  float distanceSq;
};
struct MapSlot {
  void *key;
  SoundEntry *value;
  MapSlot *next;
};
struct MapIterator {
  MapSlot *current, *end;
  MapIterator(MapSlot *p = 0, MapSlot *e = 0) : current(p), end(e) {}
  MapIterator(const MapIterator &o) : current(o.current), end(o.end) {}
  static bool occupiedOrEnd(MapSlot *entry, MapSlot *limit) {
    return entry >= limit || entry->next != 0;
  }
  void skipEmpty() {
    while (!occupiedOrEnd(current, end))
      ++current;
  }
  void advance() {
    do {
      ++current;
    } while (current < end && !current->next);
  }
};
struct SoundMap {
  unsigned flags, capacity, freeCount, lastFree;
  MapSlot *sentinel;
  void *allocator;
  MapSlot *entries;
  MapSlot *end() const { return entries ? entries + capacity : 0; }
  MapIterator begin() const {
    MapIterator it;
    if (entries) {
      it.current = entries;
      it.end = entries + capacity;
      it.skipEmpty();
    }
    return MapIterator(it);
  }
};
extern SoundMap AddonLoopingSoundMap_at_8;
extern BSSpinLock AddonLoopLock;
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
template <class T> struct ArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  ArrayIterator(T *p) throw() : ptr(p) {}
  ArrayIterator(const ArrayIterator &rhs) throw() : ptr(rhs.ptr) {}
  T &operator*() const { return *ptr; }
  void operator++() { ++ptr; }
  bool operator!=(const ArrayIterator &rhs) const { return ptr != rhs.ptr; }
};
template <class T> struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  ScrapArray(unsigned count) {
    BSTArrayBase_ctor(this);
    struct ReserveFunctor {
      void *table;
      BSScrapArrayAllocator *owner;
    } functor = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &functor, count, sizeof(T));
  }
  ~ScrapArray() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T *items() throw() { return static_cast<T *>(data); }
};
struct ScoreVisitor {
  ScrapArray<ScoredEntry> &inRange;
  ScrapArray<SoundEntry *> &outOfRange;
};
extern int BGSAddonNode_lambda_a2bb76b9_operator_call(ScoreVisitor *, void *, SoundEntry **) throw();
extern int BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds_ScoredEntry_SortFunctor(const ScoredEntry &, const ScoredEntry &) throw();
typedef int CompareScores(const ScoredEntry &, const ScoredEntry &);
extern unsigned ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra(void *, CompareScores *, unsigned,
                              unsigned) throw();
extern void ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(void *, CompareScores *, unsigned, unsigned) throw();
extern BSAudioManager &BSAudioManager_QInstance() throw();
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *, BSSoundHandle &,
                          const BSISoundDescriptor *, float, unsigned,
                          void *) throw();
extern void BSSoundHandle_SetObjectToFollow(BSSoundHandle *, NiAVObject *) throw();
extern bool BSSoundHandle_Play(BSSoundHandle *) throw();
extern bool BSSoundHandle_Stop(BSSoundHandle *) throw();
// src: PC_PDB_2019 0x1402e1b00
void BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds() {
  BSAutoLock<BSSpinLock> guard(AddonLoopLock);
  ScrapArray<ScoredEntry> inRange(AddonLoopingSoundMap_at_8.capacity -
                                  AddonLoopingSoundMap_at_8.freeCount);
  ScrapArray<SoundEntry *> outOfRange(AddonLoopingSoundMap_at_8.capacity -
                                      AddonLoopingSoundMap_at_8.freeCount);
  ScoreVisitor visitor = {inRange, outOfRange};
  MapIterator it = AddonLoopingSoundMap_at_8.begin();
  MapSlot *end = AddonLoopingSoundMap_at_8.end();
  int action = 1;
  while (it.current != end && action == 1) {
    action = BGSAddonNode_lambda_a2bb76b9_operator_call(&visitor, it.current->key, &it.current->value);
    it.advance();
  }
  if (inRange.size > 1) {
    unsigned hi = inRange.size - 1;
    if (hi) {
      unsigned pivot = ArrayPartitionRecursive_BGSAddonNodeSoundHandleExtra(&inRange, BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds_ScoredEntry_SortFunctor, 0, hi);
      if (pivot)
        ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(&inRange, BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds_ScoredEntry_SortFunctor, 0, pivot - 1);
      if (pivot < inRange.size - 1)
        ArrayQuickSortRecursive_BGSAddonNodeSoundHandleExtra(&inRange, BGSAddonNodeSoundHandleExtra_UpdateLoopingSounds_ScoredEntry_SortFunctor, pivot + 1, hi);
    }
  }
  for (unsigned i = 0; i < inRange.size; ++i) {
    ScoredEntry &score = inRange.items()[i];
    SoundEntry *entry = score.entry;
    if (!entry->playing && i < 20) {
      float distance = sqrtf(score.distanceSq);
      BSSoundHandle &handle = entry->extra->SoundHandle;
      NiAVObject *node = entry->node;
      const BSISoundDescriptor *descriptor =
          entry->sound ? &entry->sound->descriptor : 0;

      BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), handle, descriptor, distance, 16, 0);
      BSSoundHandle_SetObjectToFollow(&handle, node);
      BSSoundHandle_Play(&handle);
      score.entry->playing = true;
    } else if (i >= 20 && entry->playing) {
      BSSoundHandle_Stop(&entry->extra->SoundHandle);
      score.entry->playing = false;
    }
  }
  for (ArrayIterator<SoundEntry *>
           first(!outOfRange.size ? 0 : outOfRange.items()),
       last(!outOfRange.size ? 0 : outOfRange.items() + outOfRange.size);
       first != last; ++first) {
    SoundEntry *entry = *first;
    if (entry->playing) {
      BSSoundHandle_Stop(&entry->extra->SoundHandle);
      entry->playing = false;
    }
  }
}
