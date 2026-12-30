// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140813560  shared/animation/BGSSynchronizedAnimationManager.cpp:475
namespace ns_GetMatchingSyncEvent_BGSSynchronizedAnimationManager {
struct BSFixedString {
  const void *entry;
  BSFixedString() { BSFixedString_ctor(); }
  ~BSFixedString() { BSFixedString_dtor(); }
  void BSFixedString_ctor();
  void BSFixedString_dtor();
  void BSFixedString_operator_assign(const BSFixedString &) throw();
  BSFixedString &operator=(const BSFixedString &s) throw() {
    BSFixedString_operator_assign(s);
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float length() const { return sqrtf(dot(*this)); }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float distance(const NiPoint3 &p) const { return (*this - p).length(); }
};
struct NiTransform;
extern const NiTransform NiTransform_IDENTITY;

struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translate;
  float scale;
  NiTransform(const NiTransform &other)
      : rotation(other.rotation), scale(1.0f) {
    _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
  }
};
struct SceneEventData {
  NiTransform transform;
  unsigned group;
  BSFixedString BehaviorGraphName;
  SceneEventData() : transform(NiTransform_IDENTITY), group(0) {}
};
struct NamedPlacement {
  BSFixedString key;
  SceneEventData value;
};
struct PlacementPage {
  NamedPlacement entries[32];
  PlacementPage *next;
};
struct PlacementIterator {
  NamedPlacement *position;
  PlacementPage *page;
  PlacementIterator(NamedPlacement *at, PlacementPage *owner)
      : position(at), page(owner) {}
  PlacementIterator(const PlacementIterator &i)
      : position(i.position), page(i.page) {}
  void operator++() {
    if (++position >= page->entries + 32) {
      page = page->next;
      if (page)
        position = page->entries;
    }
  }
};
struct PlacementList {
  PlacementPage *head, **link, *tail, *unused;
  NamedPlacement *endPosition, *first;
  PlacementIterator end() const {
    NamedPlacement *stop = endPosition;
    if (tail && stop >= tail->entries + 32 && tail->next)
      stop = tail->next->entries;
    return PlacementIterator(stop, 0);
  }
  PlacementIterator begin() const {
    return first == endPosition ? end()
                                : PlacementIterator(head ? first : 0, head);
  }
};
struct PlacementEntry {
  BSFixedString key;
  PlacementList *items;
  PlacementEntry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const void *, unsigned) throw();
struct PlacementTable {
  unsigned storagePolicy, capacity, freeCount, lastFree;
  PlacementEntry *sentinel;
  void *storage;
  PlacementEntry *entries;
  bool findList(const BSFixedString &key, PlacementList *&list) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, key.entry, 0);
    PlacementEntry *found = 0;
    if (entries) {
      PlacementEntry *entry = &entries[(capacity - 1) & hash];
      if (entry && entry->next) {
        do {
          if (entry->key.entry == key.entry) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      list = found->items;
    return present;
  }
};
extern PlacementTable SyncAnimData_at_8;
static inline PlacementTable *GetPlacementTable() { return &SyncAnimData_at_8; }
bool GetMatchingSyncEvent_SubgraphIdentifier_BGSSynchronizedAnimationManager(const BSFixedString &arGraphIdentifier, const SceneEventData &arSceneData,
                   BSFixedString &arFoundEvent) {
  SceneEventData eventData;
  PlacementList *placements;
  SceneEventData *best = 0;
  PlacementTable *table = GetPlacementTable();
  if (table && table->findList(arGraphIdentifier, placements)) {
    PlacementList &list = *placements;
    for (PlacementIterator it = list.begin();
         it.position != list.end().position; ++it) {
      NamedPlacement &pair = *it.position;
      if (pair.value.group == arSceneData.group && &pair.value != &arSceneData) {
        if (!best) {
          best = &pair.value;
          arFoundEvent = pair.key;
        } else {
          float previousDistance =
              best->transform.translate.distance(arSceneData.transform.translate);
          float candidateDistance = pair.value.transform.translate.distance(
              arSceneData.transform.translate);
          if (candidateDistance > previousDistance) {
            best = &pair.value;
            arFoundEvent = pair.key;
          }
        }
      }
    }
  }
  return best != 0;
}
}   // namespace ns_GetMatchingSyncEvent_BGSSynchronizedAnimationManager
