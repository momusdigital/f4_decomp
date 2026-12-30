// Functions of bspathfinding/BSNavmeshObstacleCutter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray_inst.h"
#include <new>
#include "Setting.h"
#include "types/BSNavmeshObstacleData.h"

// @f4 0x14255c4f0  bspathfinding/BSNavmeshObstacleCutter.cpp:1035
extern __declspec(thread) unsigned etMemContextS;
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
class BSNavmesh;
struct RestoreFunctor {
  BSNavmesh *mesh;
};
extern void BSTScatterTableBase_ForEachImpl_lambda_20d549fb(void *, const RestoreFunctor &);
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 72; }
  ~MemoryContext() { etMemContextS = previous; }
};
typedef unsigned short Index;
struct NavIteratorBase {
  ~NavIteratorBase() {}
};
template <class T> struct NavIterator : NavIteratorBase {
  T *ptr;
  NavIterator(T *p) : ptr(p) {}
  bool operator!=(const NavIterator &rhs) const { return ptr != rhs.ptr; }
  void operator++() { ++ptr; }
  T &operator*() const { return *ptr; }
};
template <class T> struct NavArray : BSTArray<T, BSTArrayHeapAllocator> {
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  NavIterator<T> begin() const {
    return size == 0 ? (T *)0 : static_cast<T *>(data);
  }
  NavIterator<T> end() const {
    return size == 0 ? (T *)0 : static_cast<T *>(data) + size;
  }
  void Add(const T &value) {
    struct ArrayFunctor {
      void *vtable;
      BSTArrayHeapAllocator *allocator;
    };
    unsigned allocSize = capacity;
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
                                  allocSize, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u)
      new (static_cast<T *>(data) + i) T(value);
  }
};
struct BSNavmeshTriangle {
  Index Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
  bool Has(unsigned bit) const { return (TriangleFlags >> bit) & 1; }
  void RemoveBound() {
    TriangleFlags &= ~256u;
    Index count = ((TriangleFlags >> 13) & 7) - 1;
    if (count > 7)
      count = 7;
    TriangleFlags = (TriangleFlags & ~0xe000u) | (count << 13);
  }
};
struct ObstacleMap {
  struct Entry {
    Index tri;
    BSNavmeshObstacleData *object;
    Entry *next;
    void Clear() {
      next = 0;
      BSNavmeshObstacleData *old = object;
      if (old)
        old->DecRefCount();
    }
  };
  void *policy;
  unsigned flags, capacity, freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void Erase(Index tri) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, tri, 0);
    if (!entries)
      return;
    Entry *current = entries + (crc & (capacity - 1));
    if (!current->next)
      return;
    Entry *previous = 0;
    do {
      if (current->tri == tri) {
        Entry *next = current->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          current->Clear();
        } else {
          current->Clear();
          memcpy_s(current, sizeof(Entry), next, sizeof(Entry));
          next->next = 0;
        }
        ++freeCount;
        return;
      }
      previous = current;
      current = current->next;
    } while (current != sentinel);
  }
};
struct EdgeMap {
  struct Edge {
    void *mesh;
    Index triangle;
    int handleFlags;
    int edge;
  };
  struct Entry {
    Edge key;
    Index value;
    Entry *next;
  };
  struct Iterator {
    Entry *current;
    Entry *limit;
    bool AtEmpty() const { return current < limit && !current->next; }
    void Skip() {
      while (AtEmpty())
        ++current;
    }
    void operator++() {
      do {
        ++current;
      } while (AtEmpty());
    }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
    Entry &operator*() const { return *current; }
  };
  void *policy;
  unsigned flags, capacity, freeCount, freeOffset;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Iterator begin() const {
    Iterator it = {0, 0};
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.Skip();
    }
    return it;
  }
  Iterator end() const {
    Entry *limit = entries ? entries + capacity : 0;
    Iterator it = {limit, limit};
    return it;
  }
};
class BSNavmesh {
public:
  char vertexData[40];
  NavArray<BSNavmeshTriangle> Triangles;
  char edgeAndGridData[216];
  ObstacleMap *pTriangleToObstacleMap;
  void RemovePrecutsForTriangleRange(Index, Index);
  void ClearPortalSwapsForTriangleRange(Index, Index);
  void RemoveCoverFromEdge(Index, int);
  void AddCoverToEdge(Index, int, Index);
};
class BSNavmeshObstacleUndoData : public NiRefObject {
public:
  int eState;
  BSNavmeshObstacleData *spObstacle;
  int iFirstAddedVertexIndex, iAddedVertexCount, iFirstAddedTriangleIndex,
      iAddedTriangleCount, iFirstAddedCoverEdgeIndex, iAddedCoverEdgeCount;
  NavArray<Index> DisabledTrianglesA, BoundsTrianglesA;
  ObstacleMap RemovedTriangleToObstacleMap;
  EdgeMap PreviousEdgeMap, PreviousCoverEdgeMap;
};
class BSNavmeshObstacleCutter {
public:
  BSNavmeshObstacleData *spObstacle;
  BSNavmeshObstacleUndoData *pUndoData;
  BSTArray<Index, BSTArrayHeapAllocator> OverlappedTriangles;
  bool UndoNavmeshCut(BSNavmesh &, BSNavmeshObstacleUndoData &, bool);
};
// src: PC_PDB_2019 0x14255c4f0
bool BSNavmeshObstacleCutter::UndoNavmeshCut(
    BSNavmesh &arNavmesh, BSNavmeshObstacleUndoData &arUndoData,
    bool abUpdateState) {
  MemoryContext context;
  pUndoData = &arUndoData;
  for (Index i : arUndoData.DisabledTrianglesA) {
    BSNavmeshTriangle &tri = arNavmesh.Triangles[i];
    if (tri.Has(5))
      tri.TriangleFlags &= ~32u;
  }
  for (Index i : arUndoData.BoundsTrianglesA)
    arNavmesh.Triangles[i].RemoveBound();
  Index first = static_cast<Index>(arUndoData.iFirstAddedTriangleIndex);
  Index end = first + static_cast<Index>(arUndoData.iAddedTriangleCount);
  arNavmesh.RemovePrecutsForTriangleRange(first, end - 1);
  arNavmesh.ClearPortalSwapsForTriangleRange(first, end - 1);
  for (Index i = first; i < end; ++i) {
    BSNavmeshTriangle &tri = arNavmesh.Triangles[i];
    if (!tri.Has(5)) {
      if (pUndoData && i < pUndoData->iFirstAddedTriangleIndex)
        pUndoData->DisabledTrianglesA.Add(i);
      tri.TriangleFlags |= 32;
    }
  }

  {
    RestoreFunctor restore;

    for (auto &entry : pUndoData->PreviousEdgeMap) {
      Index previous = entry.value;
      BSNavmeshTriangle &tri = arNavmesh.Triangles[entry.key.triangle];
      const int edge = entry.key.edge;
      tri.TriangleFlags &= ~(1u << edge);
      tri.Triangles[edge] = 0xffff;
      tri.Triangles[static_cast<unsigned>(edge)] = previous;
    }
    for (auto &entry : pUndoData->PreviousCoverEdgeMap) {
      if (entry.value != 0xffff)
        arNavmesh.AddCoverToEdge(entry.key.triangle, entry.key.edge, entry.value);
      else
        arNavmesh.RemoveCoverFromEdge(entry.key.triangle, entry.key.edge);
    }
    for (Index i = first; i < end; ++i)
      arNavmesh.pTriangleToObstacleMap->Erase(i);

    restore.mesh = &arNavmesh;
    BSTScatterTableBase_ForEachImpl_lambda_20d549fb(&arUndoData.RemovedTriangleToObstacleMap.flags, restore);
  }
  if (abUpdateState)
    arUndoData.eState = 2;
  return true;
}

// @f4 0x142c03f80
// src: PC_PDB_2019 0x142b402d0: fMaxHeightFromNavmeshToObstacleBoxBottomC. One definition, two functions: its dynamic initializer 0x142b402d0 and its atexit
// destructor 0x142c03f80.
SettingT<INISettingCollection> fMaxHeightFromNavmeshToObstacleBoxBottomC("fMaxHeightFromNavmeshToObstacleBoxBottom:Pathfinding", 128.0f);

// @f4 0x142c03fc0
// src: PC_PDB_2019 0x142b40340: fMaxHeightFromObstacleBoxTopToNavmeshC. One definition, two functions: its dynamic initializer 0x142b40340 and its atexit
// destructor 0x142c03fc0.
SettingT<INISettingCollection> fMaxHeightFromObstacleBoxTopToNavmeshC("fMaxHeightFromObstacleBoxToToNavmesh:Pathfinding", 16.0f);
