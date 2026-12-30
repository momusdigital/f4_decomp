// src/f4staging/f4blk_142490000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

// @f4 0x142498480
namespace f4m_142498480 {
struct QueueAllocator {
  void *heap;
  void FUN_141b13830();
  QueueAllocator() { FUN_141b13830(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};

class BSNavmesh {
public:
  struct Methods {
    void (*destroy)(BSNavmesh *, unsigned);
  } *methods;
  long references;
};
struct MeshRef {
  BSNavmesh *ptr;
  MeshRef(const MeshRef &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
};
struct MeshQueue : ChunkQueue<MeshRef> {
  void FUN_14001fe60();
};
struct MeshWorld {
  struct Methods {
    void *other[7];
    void (*nearby)(MeshWorld *, const BSPathingLocation &, float, MeshQueue &);
  } *methods;
};
extern MeshWorld *DAT_145a060e0;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 71; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
extern const void *DAT_14302dec0[];
struct FindTriangleForLocationTraversableFilter {
  const void **methods;
  float distance, height;
  unsigned char flags;
  FindTriangleForLocationTraversableFilter(unsigned char traversal)
      : methods(DAT_14302dec0), distance(0.0f), height(64.0f),
        flags(traversal) {
    if (traversal & 8)
      distance = FLT_MAX;
  }
};
bool FUN_142489ab0(BSPathingLocation *,
                   FindTriangleForLocationTraversableFilter &);
struct BSNavmeshTriangle;
namespace BSPathing {
struct EdgeFoundVisitor;
}
typedef bool SelectEdge(BSNavmesh *, unsigned short, int,
                        const BSNavmeshTriangle &, unsigned char);
bool FUN_1424986e0(SelectEdge &, const MeshRef &, const NiPoint3 &, float,
                   unsigned char, BSPathing::EdgeFoundVisitor &);
namespace {
// src: PC_PDB_2019 0x142498480
template <class F>
void ForEachEdgeWithinRadius(F &arSelectionFunctor,
                             BSPathingLocation &arLocation, float afRadius,
                             unsigned char aucActorTraversalFlags,
                             BSPathing::EdgeFoundVisitor &arVisitor) {
  MemoryContext context;
  FindTriangleForLocationTraversableFilter filter(aucActorTraversalFlags);
  bool more = FUN_142489ab0(&arLocation, filter);
  if (more) {
    MeshQueue meshesA;
    DAT_145a060e0->methods->nearby(DAT_145a060e0, arLocation, afRadius,
                                   meshesA);
    for (const MeshRef &source : meshesA) {
      MeshRef cur(source);
      BSNavmesh *owned = cur.ptr;
      if (!more) {
        if (owned && !_InterlockedDecrement(&owned->references))
          cur.ptr->methods->destroy(cur.ptr, 1);
        break;
      }
      more = FUN_1424986e0(arSelectionFunctor, cur, arLocation.Location,
                           afRadius, aucActorTraversalFlags, arVisitor);
      if (owned && !_InterlockedDecrement(&owned->references))
        cur.ptr->methods->destroy(cur.ptr, 1);
    }
    meshesA.FUN_14001fe60();
  }
}
template void
ForEachEdgeWithinRadius<SelectEdge>(SelectEdge &, BSPathingLocation &, float,
                                    unsigned char,
                                    BSPathing::EdgeFoundVisitor &);
} // namespace
}   // namespace f4m_142498480
