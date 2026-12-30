// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmesh.h"

// @f4 0x14075a7f0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:688
namespace ns_NavMeshObstacleManager_UpdateObstacle {
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];

template <class T> struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
  void clearAndFree() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *entries() const { return static_cast<T *>(data); }
  const T &operator[](unsigned i) const { return entries()[i]; }
  unsigned find(const T &object) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if ((*this)[i] == object)
        index = i;
    return index;
  }
  void addUnique(const T &item) {
    if (find(item) != ~0u)
      return;
    struct Functor {
      const void **vtable;
      BSTArrayHeapAllocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (entries() + index) T(item);
  }
};
class BSNavmeshObstacleData {
public:
  char geometryAndTransforms[224];
  __m128 aabbMin, aabbMax;
  __m128 Rotation;
  unsigned __int64 iLastUpdateTime;
  unsigned SourceFormID;
  float SourceScale;
  bool bActive, bExterior, bExternallyControlled;
  EntryArray<BSNavmeshInfo *> Navmeshes;
};
template <class T> class NiPointer {
public:
  T *ptr;
  T *operator->() const { return ptr; }
};
template <class T> class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->references);
  }
  ~BSTSmartPointer() {
    if (ptr)
      ptr->release();
  }
  T *operator->() const { return ptr; }
};
class NavMeshObstacleManager;
class ObstacleTaskData;

extern ObstacleTaskData *NavMeshObstacleManager_GetTaskForNavMesh(NavMeshObstacleManager *,
                                       BSNavmeshInfo *);
extern bool ObstacleTaskData_AddOperation(ObstacleTaskData *,
                          const NiPointer<BSNavmeshObstacleData> &, int);
class NavMeshObstacleManager {
  void UpdateObstacle(NiPointer<BSNavmeshObstacleData> &spObstacle);
};
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *);
struct NavMesh {
  virtual ~NavMesh();
  char formState[0x20];
  void *navmeshMethods;
  long references;
  BSNavmeshInfo *info() const {
    return BSNavmesh_QNavmeshInfo(reinterpret_cast<const BSNavmesh *>(&navmeshMethods));
  }
  void release() {
    if (!_InterlockedDecrement(&references))
      delete this;
  }
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(void *);
struct MeshArray {
  void *pScrapHeap;
  NavMesh **data;
  unsigned capacity;
  unsigned char allocatorTail[4];
  BSTArrayBase elements;
  MeshArray() {
    pScrapHeap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&elements);
  }
  ~MeshArray() {
    if (data) {
      NavMesh **mesh = data;
      if (elements.size) {
        size_t left = elements.size;
        do {
          NavMesh *p = *mesh;
          if (p)
            p->release();
          ++mesh;
        } while (--left);
      }
      BSScrapArrayAllocator_Deallocate(this);
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
  }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    NavMesh **p;
    Iterator(NavMesh **p) : p(p) {}
    NavMesh *const &operator*() const { return *p; }
    bool operator!=(const Iterator &rhs) const { return p != rhs.p; }
    void operator++() { ++p; }
  };
  Iterator begin() {
    NavMesh **p = data;
    if (!elements.size)
      p = 0;
    return Iterator(p);
  }
  Iterator end() {
    NavMesh **p = 0;
    if (elements.size)
      p = data + elements.size;
    return Iterator(p);
  }
};
extern bool GetNavMeshListForObstacle(const NiPointer<BSNavmeshObstacleData> &,
                          MeshArray &);
extern bool NavMeshObstacleManager_UpdateObstacleData(BSNavmeshObstacleData *);
extern float fObstacleManagerMinHeightS_uValue_str, fObstacleManagerMinWidthS_uValue_str;

// src: PC_PDB_2019 0x14075a7f0
void NavMeshObstacleManager::UpdateObstacle(
    NiPointer<BSNavmeshObstacleData> &spObstacle) {
  if (spObstacle->bActive) {
    for (unsigned i = 0; i < spObstacle->Navmeshes.size; ++i)
      ObstacleTaskData_AddOperation(NavMeshObstacleManager_GetTaskForNavMesh(this, spObstacle->Navmeshes[i]), spObstacle,
                    33);
    spObstacle->Navmeshes.clearAndFree();
  }
  NavMeshObstacleManager_UpdateObstacleData(spObstacle.ptr);
  float minHeight = fObstacleManagerMinHeightS_uValue_str, minWidth = fObstacleManagerMinWidthS_uValue_str;
  __m128 extent = _mm_sub_ps(spObstacle->aabbMax, spObstacle->aabbMin);
  float height = extent.m128_f32[2];
  spObstacle->bActive =
      height >= 2.f * minHeight ||
      (height >= minHeight &&
       (extent.m128_f32[0] >= minWidth || extent.m128_f32[1] >= minWidth));
  if (spObstacle->bActive) {
    MeshArray navmeshes;
    GetNavMeshListForObstacle(spObstacle, navmeshes);
    for (MeshArray::Iterator it = navmeshes.begin(), end = navmeshes.end();
         it != end; ++it) {
      BSTSmartPointer<NavMesh> mesh(*it);
      ObstacleTaskData_AddOperation(NavMeshObstacleManager_GetTaskForNavMesh(this, mesh->info()), spObstacle, 17);
      spObstacle->Navmeshes.addUnique(mesh->info());
    }
  }
}
}   // namespace ns_NavMeshObstacleManager_UpdateObstacle
