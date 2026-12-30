// Functions of shared/nvflex/CollisionGeometryCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402553c0  shared/nvflex/CollisionGeometryCache.cpp:36
struct FlexTriangleMesh;
extern "C" void flexDestroyTriangleMesh(FlexTriangleMesh *);
void BSTArrayBase_dtor(BSTArrayBase *);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);

namespace NVFlex {
struct PinnedArrayAllocator {
  void *data;
  unsigned capacity;
  void NVFlex_PinnedArrayAllocator_Deallocate();
  void Deallocate() { NVFlex_PinnedArrayAllocator_Deallocate(); }
};
static inline void finishAllocator(PinnedArrayAllocator *) {}
static inline void finishAllocator(BSTArrayHeapAllocator *allocator) {
  BSTArrayHeapAllocator_dtor(allocator);
}
template <class T, class Allocator>
class GeometryArray : public Allocator, public BSTArrayBase {
public:
  ~GeometryArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    finishAllocator(this);
  }
};
struct ObjectMapStorage {
  char state[40];
  void BSTScatterTableBase_dtor_hknpBodyId_uint();
  ~ObjectMapStorage() { BSTScatterTableBase_dtor_hknpBodyId_uint(); }
};
struct MeshMapStorage {
  char state[40];
  void BSTScatterTableBase_dtor_ShapeRef();
  ~MeshMapStorage() { BSTScatterTableBase_dtor_ShapeRef(); }
};
struct CachedShapeEntry {
  FlexTriangleMesh *mesh;
  char cachedShape[16];
  CachedShapeEntry *next;
  bool occupied() const { return next != 0; }
};
struct MeshUsageStorage {
  unsigned metadata, capacity;
  unsigned freeCount, freeIndex;
  CachedShapeEntry *sentinel;
  void *allocator;
  CachedShapeEntry *entries;
  void BSTScatterTableBase_dtor_CachedShape();
  ~MeshUsageStorage() { BSTScatterTableBase_dtor_CachedShape(); }
};
template <class Storage> struct GeometryMap {
  void *tableState;
  Storage table;
};
struct MeshIterator {
  CachedShapeEntry *entry, *last;
  bool atEmpty() const { return entry < last && entry->next == 0; }
  MeshIterator(const MeshUsageStorage &table) : entry(0), last(0) {
    if (table.entries) {
      entry = table.entries;
      last = entry + table.capacity;
      while (atEmpty())
        ++entry;
    }
  }
  void advance() {
    do {
      ++entry;
    } while (entry < last && !entry->occupied());
  }
};
struct CollisionObjectInfo;
struct Triangle;
struct Quaternion;
struct FlexCollisionGeometry;
struct NiPoint3;
struct NiPoint4;
class CollisionGeometryCache {
public:
  GeometryArray<CollisionObjectInfo, BSTArrayHeapAllocator> objectInfoArray;
  GeometryMap<ObjectMapStorage> objectMap;
  GeometryMap<MeshMapStorage> meshMap;
  GeometryMap<MeshUsageStorage> meshUsage;
  GeometryArray<Triangle, PinnedArrayAllocator> triangleIndices;
  GeometryArray<NiPoint3, PinnedArrayAllocator> triangleVertices;
  GeometryArray<FlexCollisionGeometry, PinnedArrayAllocator> shapeGeometries;
  GeometryArray<int, PinnedArrayAllocator> shapeFlags, shapeOffsets;
  GeometryArray<NiPoint4, PinnedArrayAllocator> shapeAabbMins, shapeAabbMaxs,
      shapePositions;
  GeometryArray<Quaternion, PinnedArrayAllocator> shapeRotations;
  GeometryArray<NiPoint4, PinnedArrayAllocator> shapePrevPositions;
  GeometryArray<Quaternion, PinnedArrayAllocator> shapePrevRotations;
  int updateCounter;
  ~CollisionGeometryCache();
};
// src: PC_PDB_2019 0x1402553c0
CollisionGeometryCache::~CollisionGeometryCache() {
  MeshUsageStorage &table = meshUsage.table;
  MeshIterator it(table);
  CachedShapeEntry *end = table.entries ? table.entries + table.capacity : 0;
  for (; it.entry != end; it.advance())
    flexDestroyTriangleMesh(it.entry->mesh);
}
} // namespace NVFlex
