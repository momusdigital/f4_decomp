// Functions of bspathfinding/BSPathingLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "shared/BSPathingStreamRead.h"
#include "types/BSPathingSpace.h"
#include "types/BSPathingStreamWrite.h"

// @f4 0x14248a8d0  bspathfinding/BSPathingLocation.cpp:412
namespace ns_BSPathingLocation_GetIsValid {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& rhs)
    {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    float x, y, z;
};

struct BSNavmeshVertex {
    NiPoint3 position;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t traversalFlags;
    uint8_t flags;

    bool IsDisabled() const { return (traversalFlags >> 5) & 1; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct BSIntrusiveRefCounted { long refCount; };

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer)
    {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() { Policy::Release(pointer); }
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    operator bool() const { return pointer != nullptr; }

private:
    T* pointer;
};

class bhkWorld;
struct PathingCellHandle;

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
    virtual void ResolveFormIDs(BSPathingStreamRead& stream) = 0;
    virtual bool operator==(const PathingCellHandle& other) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& space) const = 0;
    virtual bhkWorld* GetHavokWorld() const = 0;
    virtual bool IsValid() const = 0;
};

class BSNavmeshMath {
public:
    static bool IsPointInsideTriangle(const NiPoint3&, const NiPoint3&, const NiPoint3&, const NiPoint3&,
        float& height, float maxAbove, float maxBelow);
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& mesh) const;
};

struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    uint16_t triangleIndex;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 position;
};

class BSPathingLocation {
public:
    bool GetIsValid() const;
    bool GetFastNavMeshTriLocation(BSFastNavmeshTriLocation& location) const
    {
        bool found = false;
        if (navmeshInfo && triangleIndex != 0xffff) {
            BSTSmartPointer<BSNavmesh> mesh;
            if (navmeshInfo->GetNavMesh(mesh)) {
                location.handle.mesh = mesh.get();
                location.handle.triangleIndex = triangleIndex;
                location.position = position;
                found = true;
            }
        }
        return found;
    }

private:
    enum { kIgnoreCell = 2 };
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<const BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
};

// src: PC_PDB_2019 0x14248a8d0
bool BSPathingLocation::GetIsValid() const
{
    bool valid = false;
    if ((flags & kIgnoreCell) > 0u || (cell && cell->IsValid())) {
        BSFastNavmeshTriLocation triLoc;
        if (GetFastNavMeshTriLocation(triLoc) && triLoc.handle.mesh &&
            triLoc.handle.mesh->triangles.size > triLoc.handle.triangleIndex) {
            const BSNavmeshTriangle& triangle = triLoc.handle.mesh->triangles[triLoc.handle.triangleIndex];
            if (!triangle.IsDisabled()) {
                const uint16_t first = triangle.vertices[0];
                const uint16_t second = triangle.vertices[1];
                const uint16_t third = triangle.vertices[2];
                const float maxAbove = 180.0f;
                const float maxBelow = 64.0f;
                float deltaHeight = FLT_MAX;
                const BSNavmeshVertex* vertices = static_cast<const BSNavmeshVertex*>(triLoc.handle.mesh->vertices.data);
                if (BSNavmeshMath::IsPointInsideTriangle(vertices[first].position, vertices[second].position,
                        vertices[third].position, triLoc.position, deltaHeight, maxAbove, maxBelow))
                    valid = true;
            }
        }
    }
    return valid;
}
}   // namespace ns_BSPathingLocation_GetIsValid

// @f4 0x14248b5b0  bspathfinding/BSPathingLocation.cpp:1072
namespace ns_BSPathingLocation_AreAllMeshesReachable {
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned);
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct ScrapGrowth {
  const void **table;
  BSScrapArrayAllocator *allocator;
  ScrapGrowth(BSScrapArrayAllocator *owner)
      : table(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(owner) {}
  ~ScrapGrowth() { table = BSTArrayBase_IAllocatorFunctor_vftable; }
};
struct BSNavmeshInfo {
  char locationAndDoors[24];
  unsigned *pAdjacentMeshesA;
  unsigned *dynamicMeshes;
  unsigned dynamicCapacity;
  unsigned dynamicReserved;
  unsigned dynamicCount;
  unsigned arrayReserved;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  unsigned short adjacentCount() const {
    return (unsigned short)(usAdjacentMeshCount + dynamicCount);
  }
  unsigned adjacentID(unsigned short i) const {
    unsigned id = 0;
    if (i < usAdjacentMeshCount) {
      if (pAdjacentMeshesA)
        id = pAdjacentMeshesA[i];
    } else {
      i -= usAdjacentMeshCount;
      if (i < dynamicCount)
        id = dynamicMeshes[i];
    }
    return id;
  }
};

typedef const BSNavmeshInfo *Mesh;
struct MeshList : BSTArrayHeapAllocator, BSTArrayBase {};
class ReachableList : public BSScrapArrayAllocator {
public:
  BSTArrayBase list;
  explicit ReachableList(unsigned count) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(&list);
    ScrapGrowth growth(this);
    BSTArrayBase_InitialReserve(&list, &growth, count, sizeof(Mesh));
  }
  ~ReachableList() {
    if (data) {
      Deallocate();
      list.size = 0;
    }
    BSTArrayBase_dtor(&list);
  }
  void add(Mesh const &mesh) {
    unsigned index;
    {
      ScrapGrowth growth(this);
      index = list.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(growth), capacity,
          sizeof(Mesh));
    }
    if (index != ~0u) {
      Mesh *dest = static_cast<Mesh *>(data) + index;
      if (dest)
        *dest = mesh;
    }
  }
};
class BSNavmeshInfoMap {
public:
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id);
  virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
inline bool containsMesh(const ReachableList &list, Mesh mesh) {
  unsigned found = ~0u;
  for (unsigned i = 0; i < list.list.size && found == ~0u; ++i)
    if (static_cast<Mesh const *>(list.data)[i] == mesh)
      found = i;
  return found != ~0u;
}
inline bool containsMesh(const MeshList &meshes, Mesh mesh) {
  unsigned found = ~0u;
  for (unsigned i = 0; i < meshes.size && found == ~0u; ++i)
    if (static_cast<Mesh const *>(meshes.data)[i] == mesh)
      found = i;
  return found != ~0u;
}
class BSPathingLocation {
  char Location[16];
  Mesh pNavMesh;
  const MeshList *pNavMeshes;
  bool AreAllMeshesReachable() const;
};

// src: PC_PDB_2019 0x14248b5b0
bool BSPathingLocation::AreAllMeshesReachable() const {
  bool result = pNavMesh != 0;
  if (!result && pNavMeshes && pNavMeshes->size) {
    const unsigned short count =
        static_cast<Mesh *>(pNavMeshes->data)[0]->adjacentCount();
    ReachableList reachableMeshes(pNavMeshes->size);
    reachableMeshes.add(static_cast<Mesh *>(pNavMeshes->data)[0]);
    for (unsigned short j = 0; j < count; ++j) {
      BSNavmeshInfoMap *map = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
      Mesh mesh = map->GetNavMeshInfo(
          static_cast<Mesh *>(pNavMeshes->data)[0]->adjacentID(j));
      if (containsMesh(*pNavMeshes, mesh))
        reachableMeshes.add(mesh);
    }
    if (reachableMeshes.list.size != pNavMeshes->size) {
      bool changed;
      do {
        changed = false;
        for (unsigned i = 1; i < reachableMeshes.list.size; ++i) {
          Mesh node = static_cast<Mesh *>(reachableMeshes.data)[i];
          const BSNavmeshInfo &info = *node;
          const unsigned short edges =
              (unsigned short)(info.usAdjacentMeshCount + info.dynamicCount);
          for (unsigned short j = 0; j < edges; ++j) {
            BSNavmeshInfoMap *map = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            Mesh mesh = map->GetNavMeshInfo(node->adjacentID(j));
            if (containsMesh(*pNavMeshes, mesh) &&
                !containsMesh(reachableMeshes, mesh)) {
              reachableMeshes.add(mesh);
              changed = true;
            }
          }
        }
      } while (changed);
    }
    result = reachableMeshes.list.size == pNavMeshes->size;
  }
  return result;
}
}   // namespace ns_BSPathingLocation_AreAllMeshesReachable
