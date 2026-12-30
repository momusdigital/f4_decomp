#include "BSTArray.h"
#include <new>
#include <float.h>
#include "types/ScrapHeap.h"
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
class BSPathingLocation {
public:
  NiPoint3 Location;
};
extern void ScrapHeap_Deallocate(ScrapHeap *, void *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(void *) throw();
struct Functor {
  const void *const *vtable;
  void *allocator;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[],
    *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[], *VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, Functor &, unsigned,
                          unsigned) throw();
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, Functor &, unsigned, unsigned,
                          unsigned) throw();
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, Functor &, unsigned,
                              unsigned) throw();
class BSScrapArrayAllocator {
public:
  ScrapHeap *heap;
  void *data;
  unsigned capacity;
  unsigned Capacity() const { return capacity; }
  void* Data() { return data; }
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacityAndFlags;
  union {
    void *heap;
    unsigned char local[N];
  };
  BSTSmallArrayHeapAllocator() : capacityAndFlags(0x80000000u) {}
  unsigned Capacity() const { return capacityAndFlags & 0x7fffffff; }
  void *Data() { return capacityAndFlags & 0x80000000 ? local : heap; }
};
template <class A> struct ArrayStorage : A {};
template <> struct ArrayStorage<BSTArrayHeapAllocator> : BSTArrayHeapAllocator {
  unsigned Capacity() const { return capacity; }
  void *Data() { return data; }
};
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
template <class T, class A> class BSTArray : public ArrayStorage<A>, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  void SetCapacity(unsigned n, const void *const *vtable) {
    Functor f = {vtable, this};
    BSTArrayBase_SetAllocSize(this, f, this->Capacity(), n, sizeof(T));
  }
  unsigned Grow(const void *const *vt) throw() {
    unsigned cap = this->Capacity();
    Functor f = {vt, this};
    unsigned idx = BSTArrayBase_AddUninitialized(this, f, cap, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return idx;
  }
};
template <class T>
class ScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~ScrapArray() {
    if (this->data) {
      BSScrapArrayAllocator_Deallocate(this);
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Reserve(unsigned n) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, f, n, sizeof(T));
  }
  static void operator delete(void *p) {
    ScrapHeap **block = static_cast<ScrapHeap **>(p) - 1;
    ScrapHeap_Deallocate(*block, block);
  }
};
struct VertHandle;
typedef ScrapArray<VertHandle> EdgeList;
struct Arena;
extern void BSTObjectArenaScrapAllocBase_ctor(void *) throw();
extern void BSTObjectArena_dtor_BSNavmesh(Arena *) throw();
struct Arena {
  void *heap, *head, **next, *tail, *free, *endValue, *firstValue;
  unsigned size;
  Arena() {
    BSTObjectArenaScrapAllocBase_ctor(this);
    head = 0;
    next = &head;
    tail = 0;
    free = 0;
    endValue = 0;
    firstValue = 0;
    size = 0;
  }
  ~Arena() { BSTObjectArena_dtor_BSNavmesh(this); }
};
struct EdgeVisitor;
extern void BSPathing_EdgeFoundVisitor_dtor(EdgeVisitor *) throw();
struct EdgeVisitor {
  const void *const *methods;
  ScrapArray<EdgeList *> *lists;
  Arena *meshes;
  NiPoint3 center;
  float radius;
  bool facingOnly;
  EdgeVisitor(ScrapArray<EdgeList *> &a, Arena &m, const NiPoint3 &p, float r)
      : methods(VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_vftable), lists(&a), meshes(&m), center(p), radius(r),
        facingOnly(true) {
    if (a.data)
      a.size = 0;
  }
  ~EdgeVisitor() { BSPathing_EdgeFoundVisitor_dtor(this); }
};
class BSPathing;
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void BSPathing_ForEachOpenEdgeWithinRadius(BSPathing *, BSPathingLocation &, float,
                          unsigned char, EdgeVisitor &) throw();
extern void VelocityObstacle_Utilities_OffsetEdgeList(const EdgeList &, float,
                          ScrapArray<NiPoint3> &) throw();
namespace VelocityObstacle {
static inline float Minimum(float a, float b) { return a < b ? a : b; }
static inline float Maximum(float a, float b) { return a > b ? a : b; }
class ObstaclePolygon {
public:
  NiPoint3 BoundsMin, BoundsMax;
  BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>> Vertices;
  unsigned eType;
  __forceinline ObstaclePolygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
      BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX), eType(1) {}
  __forceinline void AddVertex(const NiPoint3 &p) {
    BoundsMin.x = Minimum(p.x, BoundsMin.x);
    BoundsMax.x = Maximum(p.x, BoundsMax.x);
    BoundsMin.y = Minimum(p.y, BoundsMin.y);
    BoundsMax.y = Maximum(p.y, BoundsMax.y);
    BoundsMin.z = Minimum(p.z, BoundsMin.z);
    BoundsMax.z = Maximum(p.z, BoundsMax.z);
    unsigned idx = Vertices.Grow(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable);
    if (idx != ~0u)
      new (static_cast<NiPoint3 *>(Vertices.Data()) + idx) NiPoint3(p);
  }
};
} // namespace VelocityObstacle
namespace VelocityObstacle {
namespace Utilities {
template <class A>
bool DoBuildVOsFromNavmeshEdges(BSPathingLocation &, float, float,
                                BSTArray<ObstaclePolygon, A> &);
template <>
// src: PC_PDB_2019 0x142565aa0
bool DoBuildVOsFromNavmeshEdges<BSTArrayHeapAllocator>(
    BSPathingLocation &arCenter, float afDist, float afOffset,
    BSTArray<ObstaclePolygon, BSTArrayHeapAllocator>
        &arRetObstaclesA) {
  ScrapArray<EdgeList *> edgesA;
  edgesA.Reserve(32);
  Arena keepMeshesAroundA;
  EdgeVisitor buildEdgeListFunctor(edgesA, keepMeshesAroundA, arCenter.Location,
                                   afDist);
  BSPathing_ForEachOpenEdgeWithinRadius(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, arCenter, afDist, 3, buildEdgeListFunctor);
  arRetObstaclesA.SetCapacity(arRetObstaclesA.size + edgesA.size,
                              BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
  for (unsigned i = 0; i < edgesA.size; ++i) {
    ScrapArray<NiPoint3> verts;
    VelocityObstacle_Utilities_OffsetEdgeList(*edgesA[i], afOffset, verts);
    if (verts.size) {
      unsigned index = arRetObstaclesA.Grow(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
      if (index != ~0u)
        new (static_cast<ObstaclePolygon*>(arRetObstaclesA.Data()) + index) ObstaclePolygon;
      for (unsigned j = 0; j < verts.size; ++j) {
        const NiPoint3 &p = verts[j];
        static_cast<ObstaclePolygon*>(arRetObstaclesA.Data())[index].AddVertex(p);
      }
    }
  }
  bool found = edgesA.size != 0;
  for (unsigned i = 0; i < edgesA.size; ++i)
    delete edgesA[i];
  return found;
}
} // namespace Utilities
} // namespace VelocityObstacle
