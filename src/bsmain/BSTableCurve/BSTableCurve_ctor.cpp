#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#include "NiPoint2.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include <math.h>

inline void *operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

inline NiPoint2 operator+(NiPoint2 left, const NiPoint2 &right) {
  left.x += right.x;
  left.y += right.y;
  return left;
}

inline NiPoint2 operator*(float factor, const NiPoint2 &point) {
  NiPoint2 result = point;
  result.x *= factor;
  result.y *= factor;
  return result;
}

typedef BSTArray<NiPoint2, BSTArrayHeapAllocator> ControlPoints;
inline const NiPoint2 &PointAt(const ControlPoints &points, unsigned index) {
  return static_cast<const NiPoint2 *>(points.data)[index];
}

class SampleTable : public ControlPoints {
public:
  const NiPoint2 &operator[](unsigned i) const { return PointAt(*this, i); }
  unsigned AppendSlot() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return AddUninitialized(allocator, capacity, sizeof(NiPoint2));
  }
  void Add(const NiPoint2 &element) {
    unsigned i = AppendSlot();
    if (i != ~0u) {
      NiPoint2 *dest = static_cast<NiPoint2 *>(data) + i;
      if (dest)
        new (dest) NiPoint2(element);
    }
  }
  ~SampleTable() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class BSTableCurve : public NiRefObject {
public:
  virtual ~BSTableCurve();
  BSTableCurve(const BSTArray<NiPoint2, BSTArrayHeapAllocator> &, unsigned);
  float *pfTableA;
  unsigned uiTableSize;
};

// src: PC_PDB_2019 0x141d08ef0
BSTableCurve::BSTableCurve(const BSTArray<NiPoint2, BSTArrayHeapAllocator> &aControlPointsA,
                           unsigned auiTableSize) {
  uiTableSize = auiTableSize;
  unsigned resolution = auiTableSize * 1000;
  unsigned controlCount = aControlPointsA.size;
  SampleTable superSampleTableA;
  unsigned last = controlCount - 2;
  for (unsigned i = 1; i < last; ++i) {
    const NiPoint2 &p0 = PointAt(aControlPointsA, i - 1);
    const NiPoint2 &p1 = PointAt(aControlPointsA, i);
    const NiPoint2 &p2 = PointAt(aControlPointsA, i + 1);
    const NiPoint2 &p3 = PointAt(aControlPointsA, i + 2);
    unsigned count = static_cast<unsigned>((p2.x - p1.x) * resolution);
    for (unsigned j = 0; j < count; ++j) {
      float t = j / static_cast<float>(count), t2 = t * t, t3 = t * t * t;
      NiPoint2 sample = 0.5f * ((2.0f * t2 - t3 - t) * p0 + (3.0f * t3 - 5.0f * t2 + 2.0f) * p1 +
                                (4.0f * t2 - 3.0f * t3 + t) * p2 + (t3 - t2) * p3);
      superSampleTableA.Add(sample);
    }
  }
  const NiPoint2 *controlPoints = static_cast<const NiPoint2 *>(aControlPointsA.data);
  superSampleTableA.Add(controlPoints[last]);
  pfTableA = new float[uiTableSize];
  pfTableA[0] = superSampleTableA[0].y;
  unsigned output = 1;
  float target = output / (static_cast<float>(uiTableSize) - 1.0f);
  if (uiTableSize > 2) {
    for (unsigned i = 1; i < superSampleTableA.size - 1; ++i) {
      float distance = fabsf(superSampleTableA[i].x - target);
      if (distance <= fabsf(superSampleTableA[i + 1].x - target) &&
          distance < fabsf(superSampleTableA[i - 1].x - target)) {
        pfTableA[output++] = superSampleTableA[i].y;
        target = output / (static_cast<float>(uiTableSize) - 1.0f);
      }
    }
  }
  pfTableA[output] = superSampleTableA[superSampleTableA.size - 1].y;
}
