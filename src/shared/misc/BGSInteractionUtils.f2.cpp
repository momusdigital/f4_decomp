// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <stddef.h>

// @f4 0x14019b7b0  shared/misc/BGSInteractionUtils.cpp:1226
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  float squaredLength() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sum;
  }
  NiPoint3 &operator*=(float f) {
    x *= f;
    y *= f;
    z *= f;
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  float rows[3][4];
  NiPoint3 apply(const NiPoint3 &v) const {
    float ox = v.x * rows[0][0];
    ox += v.y * rows[1][0];
    ox += v.z * rows[2][0];
    float oy = v.x * rows[0][1];
    oy += v.y * rows[1][1];
    oy += v.z * rows[2][1];
    float oz = v.x * rows[0][2];
    oz += v.y * rows[1][2];
    oz += v.z * rows[2][2];
    return NiPoint3(ox, oy, oz);
  }
};
struct TESObjectREFR {
  char formAndRotation[0xd0];
  NiPoint3 position;
  void GetOrientation(NiMatrix3 &) const;
  float GetScale() const;
};
struct ScrapStorage {
  void *heap;
  void *backing;
  unsigned capacity;
  ScrapStorage() : heap(0), backing(0), capacity(0) {}
  void *data() const { return backing; }
  void BSScrapArrayAllocator_Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
template <class T> struct ScrapArray : ScrapStorage {
  BSTArrayBase array;
  ScrapArray() { BSTArrayBase_ctor(&array); }
  bool empty() const { return array.size == 0; }
  T *storage() const { return static_cast<T *>(data()); }
  struct Iterator {
    T *item;
    Iterator(T *p) : item(p) {}
    T &operator*() const { return *item; }
    Iterator &operator++() {
      ++item;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Iterator begin() const { return empty() ? 0 : storage(); }
  Iterator end() const {
    return Iterator(empty() ? 0 : storage() + array.size);
  }
  ~ScrapArray() {
    if (backing) {
      T *items = static_cast<T *>(data());
      unsigned count = array.size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      BSScrapArrayAllocator_Deallocate();
      array.size = 0;
    }
    BSTArrayBase_dtor(&array);
  }
};
struct MarkerPoint {
  NiPoint3 position;
  char placement[36];
};
struct MarkerGroup {
  unsigned index;
  ScrapArray<MarkerPoint> points;
};
extern bool InteractionUtils_GetAllAvailableExitPoints(TESObjectREFR *, void *, unsigned, bool, bool,
                          TESObjectREFR *, ScrapArray<MarkerGroup> &);
extern bool InteractionUtils_GetFurnitureExitTranslation(TESObjectREFR *, void *, unsigned, bool,
                          TESObjectREFR *, NiPoint3 &);
bool InteractionUtils_GetNearestUnobstructedFurnitureExitPosition(TESObjectREFR *arInteractingRef, void *arInteractingRace, unsigned aInteractingSex,
                   bool abForPlayer, TESObjectREFR *arInteractionRef, int aiOccupiedFurnitureMarkerIndex,
                   NiPoint3 &arPositionOUT) throw() {
  NiPoint3 exitTranslation;
  bool found = false;
  ScrapArray<MarkerGroup> markerDataA;
  float best = FLT_MAX;
  NiPoint3 origin = arInteractingRef->position;
  bool any = aiOccupiedFurnitureMarkerIndex == -1;
  if (InteractionUtils_GetAllAvailableExitPoints(arInteractingRef, arInteractingRace, aInteractingSex, abForPlayer, false, arInteractionRef,
                    markerDataA)) {
    for (const MarkerGroup &group : markerDataA) {
      if (!any && group.index != static_cast<unsigned>(aiOccupiedFurnitureMarkerIndex))
        continue;
      for (const MarkerPoint &marker : group.points) {
        float distance = (origin - marker.position).squaredLength();
        if (distance < best) {
          arPositionOUT = marker.position;
          best = distance;
          found = true;
        }
      }
    }
  }
  if (!found &&
      InteractionUtils_GetFurnitureExitTranslation(arInteractingRef, arInteractingRace, aInteractingSex, abForPlayer, arInteractionRef, exitTranslation)) {
    exitTranslation *= arInteractingRef->GetScale();
    NiMatrix3 myrotation;
    arInteractingRef->GetOrientation(myrotation);
    exitTranslation = myrotation.apply(exitTranslation);
    arPositionOUT = exitTranslation + arInteractingRef->position;
    found = true;
  }
  return found;
}
