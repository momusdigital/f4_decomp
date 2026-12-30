// Functions of Umbra/LineSegmentFinder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <xmmintrin.h>
#include <float.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>

// @f4 0x1428a7b80
namespace ns_Umbra_LineSegmentFinder_ctor {
namespace Umbra
{
// src: registered Umbra query and array mapper symbols. Field names reflect their inferred roles.
struct QueryContext;
class StackAlloc
{
public:
    void deallocate(void* allocation);

private:
    void* stackBase;
    void* stackEnd;
    void* stackTop;
    void* lastAllocation;
    size_t stackSize;
    size_t highWaterMark;
    void* overflowBase;
    void* overflowEnd;
    void* overflowTop;
};

struct MapperSequence
{
    uint32_t activeCount;
    uint32_t nextId;

    uint32_t acquireId()
    {
        return nextId++;
    }
};

// src: inferred base-relative displacement in the serialized tome.
struct RelativeOffset
{
    uint32_t displacement;

    const void* resolve(const void* base) const
    {
        if (displacement == 0)
            return 0;
        return static_cast<const char*>(base) + displacement;
    }
};

struct DataArray
{
    DataArray(const void* base, const RelativeOffset& offset, int count, size_t stride)
        : base(base), offset(offset), count(count), stride(stride)
    {
    }

    const void* get() const
    {
        return offset.resolve(base);
    }

    const void* base;
    RelativeOffset offset;
    int count;
    size_t stride;
};

class ImpTome
{
public:
    // src: inferred serialized header extent. The prefix words are unidentified.
    uint64_t headerWord00;
    uint64_t headerWord08;
    uint64_t headerWord10;
    uint64_t headerWord18;
    uint64_t headerWord20;
    uint64_t headerWord28;
    uint64_t headerWord30;
    uint64_t headerWord38;
    uint64_t headerWord40;
    uint64_t headerWord48;
    uint64_t headerWord50;
    uint64_t headerWord58;
    uint64_t headerWord60;
    uint64_t headerWord68;
    uint64_t headerWord70;
    uint64_t headerWord78;
    uint64_t headerWord80;
    RelativeOffset clusterOffsetTable;
    uint32_t clusterOffsetAlignment;
    int lastClusterIndex;

    int getClusterCount() const
    {
        if (!clusterOffsetTable.displacement)
            return 0;

        const int* offsets = reinterpret_cast<const int*>(
            reinterpret_cast<const char*>(this) + clusterOffsetTable.displacement);
        return offsets[lastClusterIndex];
    }

    DataArray getClusterOffsets() const
    {
        return DataArray(this, clusterOffsetTable, lastClusterIndex + 1, sizeof(int));
    }
};

struct QueryState
{
    const ImpTome* tome;
};

struct QueryContext
{
    QueryState* state;
    StackAlloc allocator;
    MapperSequence mapperSequence;

    void* allocWorkMem(size_t bytes, bool clear);
};

// src: inferred owner of the mapper's stack allocation.
// The number a mapper takes from the running counter, given back when the mapper goes.
struct MapperIndex
{
    MapperIndex(MapperSequence* counter) : sequence(counter), id(sequence->acquireId()) {}
    ~MapperIndex();

    MapperSequence* sequence;
    uint32_t id;
};

class MapperAllocation
{
public:
    MapperAllocation(QueryContext* context)
        : allocator(&context->allocator)
    {
    }


protected:
    StackAlloc* allocator;
    const void* data;
    void* cache;
};

class ArrayMapper : private MapperAllocation
{
public:
    ArrayMapper(QueryContext* context, size_t elementSize, size_t capacity)
        : MapperAllocation(context), index(&context->mapperSequence)
    {
        Umbra_ArrayMapper_init(elementSize, capacity);
    }

    ArrayMapper(QueryContext* context, const DataArray& array, size_t capacity)
        : MapperAllocation(context), index(&context->mapperSequence)
    {
        Umbra_ArrayMapper_init(array.stride, capacity);
        // Q14: Preserve the table binding order.
        const int entryCount = array.count;
        const void* entries = array.get();
        count = entryCount;
        data = entries;
    }

    ~ArrayMapper();

private:
    void Umbra_ArrayMapper_init(size_t elementSize, size_t capacity);

    MapperIndex index;
    int cachedCount;
    int elementSize;
    int capacity;
    int count;
};

// src: inferred traversal entries and query state.
struct SegmentTraversalEntry
{
    SegmentTraversalEntry() : cellIndex(-1) {}

    int cellIndex;
    float enterDistance;
    float exitDistance;
};

#pragma pack(push, 4)
struct SegmentBounds
{
    SegmentBounds() : start(0), middle(0), end(0) {}

    uint64_t start;
    uint64_t middle;
    uint64_t end;
};
#pragma pack(pop)

struct SegmentHitList
{
    SegmentHitList() : first(0), last(0), writePosition(0), end(0), count(0) {}

    void* first;
    void* last;
    void* writePosition;
    void* end;
    int count;
};

// src: registered LineSegmentFinder destructor name. The constructor initializes traversal and cluster data.
class LineSegmentFinder
{
public:
    LineSegmentFinder(QueryContext* context);

private:
    QueryContext* context;
    SegmentTraversalEntry traversalStack[256];
    uint32_t cellHistory[256];
    int stackCount;
    int segmentCount;
    int cellCount;
    float minDistance;
    float maxDistance;
    SegmentBounds segmentBounds;
    void* queryResult;
    void* visitedClusters;
    ArrayMapper clusterNodes;
    ArrayMapper clusterLinks;
    SegmentHitList hits;
    ArrayMapper clusterOffsets;
};

// src: reasoned name from the LineSegmentFinder destructor and the traversal initialization.
LineSegmentFinder::LineSegmentFinder(QueryContext* context)
    : context(context), queryResult(0),
      clusterNodes(this->context, 36, 512), clusterLinks(this->context, 8, 512),
      clusterOffsets(this->context, this->context->state->tome->getClusterOffsets(), 512)
{
    visitedClusters = this->context->allocWorkMem(
        static_cast<size_t>((this->context->state->tome->getClusterCount() + 31) >> 5) * sizeof(uint32_t), true);
}
}
}   // namespace ns_Umbra_LineSegmentFinder_ctor

// @f4 0x1428a8a10
namespace ns_Umbra_LineSegmentFinder_dtor {
namespace Umbra
{
class StackAlloc
{
 public:
    void deallocate(void* memory);

 private:
    unsigned char m_data[0x28];
};

class ArrayMapper
{
 public:
    ~ArrayMapper();

 private:
    unsigned char m_data[0x38];
};

class QueryContext
{
 public:
    StackAlloc* getAllocator()
    {
        return &m_allocator;
    }

 private:
    void* m_state;
    StackAlloc m_allocator;
};

class LineSegmentFinder
{
 public:
    ~LineSegmentFinder();

 private:
    QueryContext* m_query;
    unsigned char m_pad8[0x1040 - 8];
    void* m_buffer;
    ArrayMapper m_mapperA;
    ArrayMapper m_mapperB;
    unsigned char m_pad10b8[0x10e0 - 0x10b8];
    ArrayMapper m_mapperC;
};

// src: PDB 1.10.155 0x1428a8a10 (Umbra::LineSegmentFinder::~LineSegmentFinder)
LineSegmentFinder::~LineSegmentFinder()
{
    m_query->getAllocator()->deallocate(m_buffer);
}
}
}   // namespace ns_Umbra_LineSegmentFinder_dtor

// @f4 0x14290c450
namespace ns_Umbra_LineSegmentFinder_execute {
inline const int &smaller(const int &a, const int &b) { return a <= b ? a : b; }
struct QueryPoint {
  float x, y, z;
  bool operator==(const QueryPoint &rhs) const {
    return x == rhs.x && y == rhs.y && z == rhs.z;
  }
};
struct QueryCell {
  int tile, cell;
  QueryCell() : tile(-1), cell(-1) {}
  bool valid() const { return tile != -1 && cell != -1; }
};
struct ObjectList {
  int *items;
  int capacity, size;
};
struct QuerySegment {
  QueryPoint start, end;
  int result;
  ObjectList *objects;
  char intersectionData[24];
};
struct WorldBounds {
  char bounds[64];
  int objectCount;
};
struct SceneIndex {
  WorldBounds *bounds;
};
struct QueryHeap {
  void Umbra_StackAlloc_deallocate(void *);
};
struct QueryContext {
  SceneIndex *scene;
  QueryHeap heap;
  void *allocWorkMem(size_t bytes, bool clear);
  QueryCell findCell(const QueryPoint &);
  void findMultipleCells(const QueryPoint *, QueryCell *, int);
};
struct SegmentQuery {
  QueryContext *context;
  char traversalState[0x1030];
  unsigned *visited;
  bool Umbra_LineSegmentFinder_queryInternal_1(const QueryPoint &, const QueryPoint &, const QueryCell &,
                     QueryCell &, ObjectList *);
  void Umbra_LineSegmentFinder_execute(QuerySegment *, int);
};
void SegmentQuery::Umbra_LineSegmentFinder_execute(QuerySegment *segments, int count) {
  if (!count)
    return;
  bool sharedOrigin = true;
  for (int i = 1; i < count; ++i) {
    if (!(segments[i].start == segments[0].start)) {
      sharedOrigin = false;
      break;
    }
  }
  ObjectList *previous = 0;
  enum { capacity = 32 };
  QueryPoint *starts = static_cast<QueryPoint *>(
      context->allocWorkMem(capacity * sizeof(QueryPoint), false));
  QueryPoint *ends = static_cast<QueryPoint *>(
      context->allocWorkMem(capacity * sizeof(QueryPoint), false));
  QueryCell *startCells = static_cast<QueryCell *>(
      context->allocWorkMem(capacity * sizeof(QueryCell), false));
  QueryCell *endCells = static_cast<QueryCell *>(
      context->allocWorkMem(capacity * sizeof(QueryCell), false));
  QueryCell common;
  if (sharedOrigin)
    common = context->findCell(segments->start);
  do {
    int batch = smaller(count, int(capacity));
    for (int i = 0; i < batch; ++i) {
      starts[i] = segments[i].start;
      ends[i] = segments[i].end;
      startCells[i] = common;
      endCells[i] = QueryCell();
    }
    if (!sharedOrigin)
      context->findMultipleCells(starts, startCells, batch);
    for (int i = 0; i < batch; ++i) {
      QuerySegment &segment = segments[i];
      if (startCells[i].valid()) {
        ObjectList *list = segment.objects;
        if (segment.objects && segment.objects != previous) {
          context->heap.Umbra_StackAlloc_deallocate(visited);
          list->size = 0;
          visited = static_cast<unsigned *>(context->allocWorkMem(
              ((context->scene->bounds->objectCount + 31) >> 5) *
                  sizeof(unsigned),
              true));
          previous = segment.objects;
        }
        segment.result =
            Umbra_LineSegmentFinder_queryInternal_1(starts[i], ends[i], startCells[i], endCells[i], list)
                ? 1
                : 0;
      } else
        segment.result = 2;
    }
    count -= batch;
    segments += batch;
  } while (count);
  context->heap.Umbra_StackAlloc_deallocate(visited);
  context->heap.Umbra_StackAlloc_deallocate(endCells);
  context->heap.Umbra_StackAlloc_deallocate(startCells);
  context->heap.Umbra_StackAlloc_deallocate(ends);
  context->heap.Umbra_StackAlloc_deallocate(starts);
  visited = 0;
}
}   // namespace ns_Umbra_LineSegmentFinder_execute
