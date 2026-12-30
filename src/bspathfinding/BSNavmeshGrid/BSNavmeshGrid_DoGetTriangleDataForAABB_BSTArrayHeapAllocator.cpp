#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>

template <class T, class A>
static inline T& item(BSTArray<T, A>& array, unsigned i) {
  return static_cast<T*>(array.data)[i];
}

template <class T, class A>
static inline void append(BSTArray<T, A>& array, const T& value) {
  unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<A>(&array),
                                          array.capacity, sizeof(T));
  if (index != ~0u)
    new (&item(array, index)) T(value);
}

template <class T, class A>
static inline void removeAt(BSTArray<T, A>& array, unsigned i) {
  unsigned count = 1;
  if (array.size - i - 1 < count)
    count = array.size - i - 1;
  array.MoveItems(array.data, i, array.size - count, count, sizeof(T));
  --array.size;
}

class IndexArray : public BSTArray<unsigned, BSScrapArrayAllocator> {
public:
  IndexArray(unsigned n) {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), n, sizeof(unsigned));
  }

  ~IndexArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }

  void append(unsigned i) {
    unsigned idx = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                    capacity, sizeof(unsigned));
    new (&item(*this, idx)) unsigned(i);
  }
};

template <class T, class A>
void HeapSort(BSTArray<T, A>& array);

class BSNavmeshGrid {
public:
  unsigned iGridSize;
  float fColumnSectionLen, fRowSectionLen;
  NiPoint3 GridBoundsMin, GridBoundsMax;
  BSTArray<unsigned short, BSTArrayHeapAllocator> *GridData;
  void GetGridPosition(const NiPoint3 &p, int &x, int &y) const {
    x = int(floorf((p.x - GridBoundsMin.x) / fColumnSectionLen));
    y = int(floorf((p.y - GridBoundsMin.y) / fRowSectionLen));
    int max = int(iGridSize) - 1;
    y = y > max ? max : y < 0 ? 0 : y;
    x = x > max ? max : x < 0 ? 0 : x;
  }
private:
  template <class A>
  void DoGetTriangleDataForAABB(const NiPoint3 &, const NiPoint3 &,
                                BSTArray<unsigned short, A> &) const;
};
template <>
// src: PC_PDB_2019 0x14250d510
void BSNavmeshGrid::DoGetTriangleDataForAABB<BSTArrayHeapAllocator>(
    const NiPoint3 &aLocStart, const NiPoint3 &aLocEnd,
    BSTArray<unsigned short, BSTArrayHeapAllocator> &arReturnArray) const {
  int startX, startY, endX, endY;
  GetGridPosition(aLocStart, startX, startY);
  GetGridPosition(aLocEnd, endX, endY);
  for (int row = startY; row <= endY; ++row)
    for (int col = startX; col <= endX; ++col) {
      const BSTArray<unsigned short, BSTArrayHeapAllocator> &cell =
          GridData[row * iGridSize + col];
      for (unsigned i = 0; i < cell.size; ++i) {
        const unsigned short *items =
            static_cast<const unsigned short *>(cell.data);
        append(arReturnArray, items[i]);
      }
    }
  if (arReturnArray.size) {
    HeapSort(arReturnArray);
    IndexArray indicesToRemove(arReturnArray.size - 1);
    unsigned index;
    unsigned& current = index;
    for (current = 0; current < arReturnArray.size - 1; ++current) {
      if (item(arReturnArray, current + 1) == item(arReturnArray, current))
        indicesToRemove.append(current + 1);
    }
    if (indicesToRemove.size)
      for (int i = int(indicesToRemove.size - 1); i >= 0; --i)
        removeAt(arReturnArray, item(indicesToRemove, i));
  }
}
