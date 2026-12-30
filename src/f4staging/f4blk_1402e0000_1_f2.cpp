// src/f4staging/f4blk_1402e0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1402e1b00
namespace f4m_1402e1b00 {
class NiAVObject;
class BSISoundDescriptor {};
class SoundForm {
  char form[32];

public:
  BSISoundDescriptor descriptor;
};
class BGSAddonNodeSoundHandleExtra {
public:
  char extraData[24];
  BSSoundHandle SoundHandle;
  static void UpdateLoopingSounds();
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
extern SoundMap DAT_1436e12f8;
extern BSSpinLock DAT_1458e2e90;
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern void FUN_141b114b0(BSScrapArrayAllocator *) throw();
extern char DAT_142c49db8[];
struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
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
    FUN_141b10d00(this);
    struct ReserveFunctor {
      void *table;
      BSScrapArrayAllocator *owner;
    } functor = {DAT_142c49db8, this};
    FUN_141b10d50(this, &functor, count, sizeof(T));
  }
  ~ScrapArray() {
    if (data) {
      FUN_141b114b0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  T *items() throw() { return static_cast<T *>(data); }
};
struct ScoreVisitor {
  ScrapArray<ScoredEntry> &inRange;
  ScrapArray<SoundEntry *> &outOfRange;
};
extern int FUN_1402e2430(ScoreVisitor *, void *, SoundEntry **) throw();
extern int FUN_1402e23e0(const ScoredEntry &, const ScoredEntry &) throw();
typedef int CompareScores(const ScoredEntry &, const ScoredEntry &);
extern unsigned FUN_1402e26f0(void *, CompareScores *, unsigned,
                              unsigned) throw();
extern void FUN_1402e27e0(void *, CompareScores *, unsigned, unsigned) throw();
class BSAudioManager;
extern BSAudioManager &FUN_141ac9a70() throw();
extern bool FUN_141aca5d0(BSAudioManager *, BSSoundHandle &,
                          const BSISoundDescriptor *, float, unsigned,
                          void *) throw();
extern void FUN_141ac8720(BSSoundHandle *, NiAVObject *) throw();
extern bool FUN_141ac8040(BSSoundHandle *) throw();
extern bool FUN_141ac8110(BSSoundHandle *) throw();
// src: PC_PDB_2019 0x1402e1b00
void BGSAddonNodeSoundHandleExtra::UpdateLoopingSounds() {
  BSAutoLock<BSSpinLock> guard(DAT_1458e2e90);
  ScrapArray<ScoredEntry> inRange(DAT_1436e12f8.capacity -
                                  DAT_1436e12f8.freeCount);
  ScrapArray<SoundEntry *> outOfRange(DAT_1436e12f8.capacity -
                                      DAT_1436e12f8.freeCount);
  ScoreVisitor visitor = {inRange, outOfRange};
  MapIterator it = DAT_1436e12f8.begin();
  MapSlot *end = DAT_1436e12f8.end();
  int action = 1;
  while (it.current != end && action == 1) {
    action = FUN_1402e2430(&visitor, it.current->key, &it.current->value);
    it.advance();
  }
  if (inRange.size > 1) {
    unsigned hi = inRange.size - 1;
    if (hi) {
      unsigned pivot = FUN_1402e26f0(&inRange, FUN_1402e23e0, 0, hi);
      if (pivot)
        FUN_1402e27e0(&inRange, FUN_1402e23e0, 0, pivot - 1);
      if (pivot < inRange.size - 1)
        FUN_1402e27e0(&inRange, FUN_1402e23e0, pivot + 1, hi);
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

      FUN_141aca5d0(&FUN_141ac9a70(), handle, descriptor, distance, 16, 0);
      FUN_141ac8720(&handle, node);
      FUN_141ac8040(&handle);
      score.entry->playing = true;
    } else if (i >= 20 && entry->playing) {
      FUN_141ac8110(&entry->extra->SoundHandle);
      score.entry->playing = false;
    }
  }
  for (ArrayIterator<SoundEntry *>
           first(!outOfRange.size ? 0 : outOfRange.items()),
       last(!outOfRange.size ? 0 : outOfRange.items() + outOfRange.size);
       first != last; ++first) {
    SoundEntry *entry = *first;
    if (entry->playing) {
      FUN_141ac8110(&entry->extra->SoundHandle);
      entry->playing = false;
    }
  }
}
}   // namespace f4m_1402e1b00
