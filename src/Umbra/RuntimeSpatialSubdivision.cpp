// Functions of Umbra/RuntimeSpatialSubdivision in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <emmintrin.h>
#include <stdint.h>
#include <assert.h>
#include <new>

// @f4 0x1428e50f0
namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_ctor {
namespace Umbra
{
class Allocator
{
 public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

Allocator* Umbra_getAllocator();

template <class T> class Array
{
 public:
    Array(Allocator* allocator = 0)
    {
        m_allocator = allocator;
        if (!allocator)
            m_allocator = Umbra_getAllocator();
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
    }

    ~Array()
    {
        if (m_data)
            m_allocator->deallocate(m_data - 16);
    }

 private:
    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class A> class RuntimeSpatialSubdivision
{
 public:
    struct KDSplit
    {
        int a;
        int b;
    };

    struct Node
    {
        int a;
        int b;
    };

    RuntimeSpatialSubdivision(A* allocator);

 private:
    A* m_allocator;
    Array<Node> m_nodes;
    Array<KDSplit> m_splits;
    int m_root;
};

template <class A> RuntimeSpatialSubdivision<A>::RuntimeSpatialSubdivision(A* allocator) : m_allocator(allocator), m_root(-1)
{
}

// src: PDB 1.10.155 0x1428e50f0 (Umbra::RuntimeSpatialSubdivision<Umbra::Allocator>::RuntimeSpatialSubdivision); shape
// from the CK twin 0x142c34bd0
template RuntimeSpatialSubdivision<Allocator>::RuntimeSpatialSubdivision(Allocator* allocator);
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_ctor

// @f4 0x1428e6250
// Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_dtor -- destructor: releases two allocator-backed smart-pointer
// members and clears them. src: stripped symbol; shape from disassembly.
struct RObj { void** vtable; };

struct SmartPtrB {   // +0x20, torn down first
    RObj* alloc;
    void* ptr;
    void* aux;
    ~SmartPtrB()
    {
        void* p = ptr;
        if (p)
        {
            RObj* a = alloc;
            void* arg = (char*)p - 0x10;
            void** vt = a->vtable;
            ((void (*)(RObj*, void*))vt[2])(a, arg);
        }
        ptr = 0;
        aux = 0;
    }
};

struct SmartPtrA {   // +0x08, torn down second
    RObj* alloc;
    void* ptr;
    void* aux;
    ~SmartPtrA()
    {
        void* p = ptr;
        if (p)
        {
            RObj* a = alloc;
            void* arg = p ? (char*)p - 0x10 : 0;
            void** vt = a->vtable;
            ((void (*)(RObj*, void*))vt[2])(a, arg);
        }
        aux = 0; ptr = 0;
    }
};

struct Holder {
    char pad[8];
    SmartPtrA m_a;
    SmartPtrB m_b;
    ~Holder();
};
Holder::~Holder()
{
}

// @f4 0x1428e8300
namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_construct {
struct Array {
    void* allocator;
    void* data;
    uint32_t unk10;
    int32_t size;
};

struct Object {
    uint64_t unk00;
    Array arrayA;
    Array arrayB;
    uint32_t lastIndex;
};

struct Output {
    Object* object;
    uint64_t unk08;
    uint32_t unk10;
};

extern "C" void* Umbra_getAllocator();
extern "C" void Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_reset(Array* array, int count);
extern "C" void Umbra_Array_reset(Array* array, int count);
extern "C" bool Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(Array* array, int count);
extern "C" void* memset_2(void* dst, int value, size_t count);

void Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_construct(Object* object, Output* output, int count, void* allocator)
{
    object->lastIndex = (uint32_t)-1;
    void* alloc = allocator;
    int n = count;
    (&object->arrayA.allocator)[0] = allocator;

    if (!allocator)
        object->arrayA.allocator = Umbra_getAllocator();

    Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_reset(&object->arrayA, n);
    memset_2(object->arrayA.data, 0, (size_t)n * 8);

    object->arrayB.allocator = alloc;
    if (!alloc)
        object->arrayB.allocator = Umbra_getAllocator();

    Umbra_Array_reset(&object->arrayB, n);

    int oldSize = object->arrayA.size;
    if (oldSize < 1)
    {
        if (!Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_resize(&object->arrayA, 1))
            object = 0;
        else
        {
            int newSize = object->arrayA.size;
            memset_2((uint8_t*)object->arrayA.data + (size_t)oldSize * 8, 0, (size_t)(newSize - oldSize) * 4);
        }
    }

    output->object = object;
    output->unk08 = 0;
    output->unk10 = 0;
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_construct

// @f4 0x1428ed3c0
namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSerializedSize {
namespace Umbra
{
    class KDTree
    {
    public:
        static int getLUTSize(int numNodes);
    };
}

struct Node
{
    uint32_t data;
    uint32_t pad;
};

struct Tree
{
    char pad00[0x10];
    const uint32_t* pRoot;
    char pad18[0x10];
    const Node* pNodes;

    void Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(int idx, int* pNumNodes, int* pNumLeaves) const;
    void Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSerializedSize(size_t* pLutBytes, size_t* pNodeBytes) const;
};

// src: PC_PDB_2019 0x1428ed3c0
void Tree::Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSerializedSize(size_t* pLutBytes, size_t* pNodeBytes) const
{
    int numNodes = 0;
    int numLeaves = 0;
    switch (*pRoot & 3)
    {
    case 0:
        numLeaves = 1;
        numNodes = 1;
        Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(1, &numNodes, &numLeaves);
        Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize((pNodes[(int)(*pRoot >> 2)].data >> 2) + 1, &numNodes, &numLeaves);
        break;
    case 1:
        numNodes = 1;
        Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(1, &numNodes, &numLeaves);
        Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize((*pRoot >> 4) + 1, &numNodes, &numLeaves);
        break;
    case 2:
        numNodes = 1;
        break;
    }
    const int n = numNodes;
    *pLutBytes = ((Umbra::KDTree::getLUTSize(n) >> 2) + ((n * 2 + 31) >> 5)) * sizeof(uint32_t);
    *pNodeBytes = (size_t)numNodes * sizeof(uint32_t);
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSerializedSize

// @f4 0x1428ed5a0
namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize {
// Recursive size count over a packed tree: the low two bits of a node's header (8-byte nodes at +0x10) select its
// kind. Kind 0 skips the number of nodes stored in the extended entry (8-byte entries at +0x28, indexed by
// header >> 2, count in bits 2 and up), kind 1 skips header >> 4 nodes, kind 2 counts as 1 and kind 3 as 0. Real
// names unknown.

struct Node
{
    uint32_t header;   // 00
    uint32_t unk04;    // 04
};

struct Tree
{
    int32_t CountFrom(int32_t index) const;

    char unk00[0x10];
    Node* nodes;      // 10
    char unk18[0x28 - 0x18];
    Node* extended;   // 28
};

int32_t Tree::CountFrom(int32_t index) const
{
    uint32_t header = nodes[index].header;
    switch ((int32_t)(header & 3)) {
    case 0:
        header = extended[(int32_t)(header >> 2)].header >> 2;
        return CountFrom(index + 1 + header) + 1 + header;
    case 1:
        header >>= 4;
        return CountFrom(index + 1 + header) + 1 + header;
    case 2:
        return 1;
    default:
        return 0;
    }
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize

// @f4 0x1428ed610
namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize_2 {
struct TreeNodeWord {
    unsigned int bits;
    unsigned int extra;
};

struct TreeTable {
    char header[0x10];  // not yet named
    TreeNodeWord* nodes;
    char unknown[0x10];
    TreeNodeWord* links;
};

// Counts entries of a packed node stream, recursing into nested groups.
// src: reasoned name
void Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(TreeTable* table, int index, int* outA, int* outB)
{
    int kind;
    for (;;) {
        kind = table->nodes[index].bits & 3;
        switch (kind) {
        case 0:
            ++*outB;
            ++*outA;
            Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(table, index + 1, outA, outB);
            {
 int link = table->nodes[index].bits >> 2;
 index += (table->links[link].bits >> 2) + 1;
 }
            break;
        case 1:
            ++*outA;
            Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(table, index + 1, outA, outB);
            index += 1 + (table->nodes[index].bits >> 4);
            break;
        case 2:
            ++*outA;
            return;
        default:
            return;
        }
    }
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize_2

// @f4 0x1428f3cc0
namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize {
namespace Umbra {
class ArrayAllocator {
public:
  virtual ~ArrayAllocator();
  virtual void *allocate(size_t bytes, const char *name) = 0;
  virtual void deallocate(void *storage) = 0;
};

template <class T> class Array {
public:
  ArrayAllocator *allocator;
  T *data;
  int capacity, count;
  const T &operator[](int index) const { return data[index]; }
};

template <class Owner> class RuntimeSpatialSubdivision {
public:
  struct Node {
    unsigned kind : 2;
    unsigned index : 30;
    unsigned payload;
  };
  struct KDSplit {
    unsigned axis : 2;
    unsigned offset : 30;
    float plane;
  };
  Owner *context;
  Array<Node> nodes;
  Array<KDSplit> splits;
  const KDSplit &split(int index) const { return splits[nodes[index].index]; }
};

struct Vector3 {
  float coords[3];
  Vector3(float x, float y, float z) {
    coords[0] = x;
    coords[1] = y;
    coords[2] = z;
  }
  Vector3(const Vector3 &v) {
    coords[0] = v.coords[0];
    coords[1] = v.coords[1];
    coords[2] = v.coords[2];
  }
  float operator[](int i) const { return coords[i]; }
  float &operator[](int i) { return coords[i]; }
};

struct AABB {
  Vector3 low, high;
  AABB() : low(FLT_MAX, FLT_MAX, FLT_MAX), high(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
  const Vector3 center() const {
    return Vector3((high.coords[0] + low.coords[0]) * 0.5f,
                   (high.coords[1] + low.coords[1]) * 0.5f,
                   (high.coords[2] + low.coords[2]) * 0.5f);
  }
};

struct QueueEntry {
  int index;
  AABB bounds;
  QueueEntry() {}
  QueueEntry &operator=(const QueueEntry &rhs) {
    index = rhs.index;
    bounds = rhs.bounds;
    return *this;
  }
  QueueEntry(int node, const AABB &box) : index(node), bounds(box) {}
};

struct AllocationHeader {
  int count;
  char alignment[12];
};

class OutOfMemoryException {};
extern ArrayAllocator *Umbra_getAllocator();

class NodeQueue;
NodeQueue *Umbra_FIFOQueue_ctor(NodeQueue *, ArrayAllocator *, int);
class NodeQueue {
public:
  ArrayAllocator *allocator;
  QueueEntry *data;
  int head, tail, count, capacity;

  NodeQueue(ArrayAllocator *owner, int size) {
    Umbra_FIFOQueue_ctor(this, owner, size);
  }
  ~NodeQueue() {
    if (data) {
      ArrayAllocator *owner = allocator;
      AllocationHeader *header = reinterpret_cast<AllocationHeader *>(data) - 1;
      for (int i = 0; i < header->count; ++i)
        data[i].~QueueEntry();
      owner->deallocate(header);
    }
  }
  void push(const QueueEntry &entry) {
    data[tail++] = entry;
    ++count;
    if (tail == capacity)
      tail = 0;
  }
  const QueueEntry &pop() {
    const QueueEntry &entry = data[head++];
    --count;
    if (head == capacity)
      head = 0;
    return entry;
  }
};

// @f4-second-body 0x1428e4f30
NodeQueue *Umbra_FIFOQueue_ctor(NodeQueue *queue, ArrayAllocator *owner, int size) {
  queue->allocator = owner;
  if (!queue->allocator)
    queue->allocator = Umbra_getAllocator();
  queue->head = 0;
  queue->tail = 0;
  queue->count = 0;
  queue->capacity = size;
  AllocationHeader *header =
      static_cast<AllocationHeader *>(queue->allocator->allocate(
          sizeof(AllocationHeader) + sizeof(QueueEntry) * size, 0));
  if (!header)
    throw OutOfMemoryException();
  header->count = size;
  QueueEntry *entries = reinterpret_cast<QueueEntry *>(header + 1);
  for (int i = 0; i < size; ++i)
    new (entries + i) QueueEntry;
  queue->data = entries;
  return queue;
}
} // namespace Umbra

using namespace Umbra;

template <class T> static inline const T &larger(const T &a, const T &b) {
  return a >= b ? a : b;
}
template <class T> static inline const T &smaller(const T &a, const T &b) {
  return a <= b ? a : b;
}

// @f4-second-body 0x1428f1d80
bool Umbra_Array_int_pushBack(Array<int> *cells, const int &value) {
  int old = cells->count;
  int size = cells->count + 1;
  if (size > cells->capacity) {
    int capacity = larger(16, 2 * size);
    AllocationHeader *header =
        static_cast<AllocationHeader *>(cells->allocator->allocate(
            sizeof(AllocationHeader) + sizeof(int) * capacity, 0));
    if (!header)
      throw OutOfMemoryException();
    header->count = capacity;
    int *data = reinterpret_cast<int *>(header + 1);
    cells->capacity = capacity;
    if (data) {
      if (cells->data) {
        if (cells->count) {
          const int *src = cells->data;
          int n = smaller(cells->count, size);
          for (int i = 0; i < n; ++i)
            data[i] = src[i];
        }
        if (cells->data)
          cells->allocator->deallocate(
              cells->data - 1);
      }
      cells->data = data;
    }
  }
  cells->count = size;
  cells->data[old] = value;
  return true;
}
typedef RuntimeSpatialSubdivision<ArrayAllocator> Tree;

extern void Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(const Tree *, int, int &, int &);
extern void Umbra_KDTree_buildLut(unsigned *, const unsigned *, int);

// Leaf tags set both bits in the packed split axis array.
static inline void writeLeaf(unsigned *words, int index) {
  int bit = index * 2;
  int offset = bit >> 5;
  unsigned shifted = 3u << (bit & 31);
  unsigned &word = words[offset];
  unsigned clear = ~shifted;
  word &= clear;
  word |= shifted;
}
static inline void writeAxis(unsigned *words, int index, unsigned axis) {
  int bit = index * 2;
  int offset = bit >> 5;
  int shift = bit & 31;
  words[offset] = (words[offset] & ~(3u << shift)) | (axis << shift);
}

// Serialize nodes in breadth-first order and build the lookup table after the
// axis words.
bool Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize(const Tree *tree, int &nodeCount, unsigned *words,
                   float *planes, Array<int> *cells, const AABB &bounds) {
  int index = 0;
  int nodes = 0, splits = 0;
  switch (tree->nodes[0].kind) {
  case 0:
    nodes = splits = 1;
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(tree, 1, nodes, splits);
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(tree, tree->split(0).offset + 1, nodes, splits);
    break;
  case 1:
    nodes = 1;
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(tree, 1, nodes, splits);
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(tree, (tree->nodes[0].index >> 2) + 1, nodes, splits);
    break;
  case 2:
    nodes = 1;
    break;
  }
  NodeQueue queue(tree->context, (nodes + 1) / 2);
  if (!queue.data)
    return false;
  queue.push(QueueEntry(0, bounds));
  while (queue.count) {
    QueueEntry entry = queue.pop();
    if (tree->nodes[entry.index].kind == 2) {
      if (cells)
        Umbra_Array_int_pushBack(cells, int(tree->nodes[entry.index].payload));
      writeLeaf(words, index);
      *planes++ = 0.0f;
    } else if (tree->nodes[entry.index].kind == 1) {
      if (cells)
        Umbra_Array_int_pushBack(cells, int(tree->nodes[entry.index].payload));
      int axis = tree->nodes[entry.index].index & 3;
      writeAxis(words, index, axis);
      int left = entry.index + 1;
      int right = entry.index + 1 + (tree->nodes[entry.index].index >> 2);
      AABB a = entry.bounds, b = entry.bounds;
      a.high[axis] = entry.bounds.center()[axis];
      b.low[axis] = entry.bounds.center()[axis];
      queue.push(QueueEntry(left, a));
      queue.push(QueueEntry(right, b));
      *planes++ = entry.bounds.center()[axis];
    } else if (tree->nodes[entry.index].kind == 0) {
      if (cells)
        Umbra_Array_int_pushBack(cells, int(tree->nodes[entry.index].payload));
      int axis = tree->splits[tree->nodes[entry.index].index].axis;
      writeAxis(words, index, axis);
      int left = entry.index + 1;
      int right =
          entry.index + 1 + tree->splits[tree->nodes[entry.index].index].offset;
      AABB a = entry.bounds, b = entry.bounds;
      float plane = tree->splits[tree->nodes[entry.index].index].plane;
      a.high[axis] = plane;
      b.low[axis] = plane;
      queue.push(QueueEntry(left, a));
      queue.push(QueueEntry(right, b));
      *planes++ = tree->splits[tree->nodes[entry.index].index].plane;
    }
    ++index;
  }
  nodeCount = index;
  Umbra_KDTree_buildLut(words + ((nodes * 2 + 31) >> 5), words, nodes);
  return true;
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize

// @f4 0x1428f4420
namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize_RuntimeStructBuilder {
struct WriteBlock {
  unsigned char *start, *cursor, *end;
};
struct SectionOffsets {
  int start, cursor;
};
struct PortalWriter {
  void *allocator;
  SectionOffsets sections[16];
  int section;
  bool pending;
  char state[11];
  WriteBlock *blocks;
  int capacity, blockCount;

  void *allocate(size_t bytes, unsigned &offset) {
    unsigned size = (static_cast<unsigned>(bytes) + 15) & ~15u;
    WriteBlock &block = blocks[blockCount - 1];
    void *result = block.cursor;
    memset(result, 0, size);
    block.cursor += size;
    offset = sections[section].cursor - sections[section].start;
    sections[section].cursor += size;
    return result;
  }
};

struct TaggedNode {
  unsigned kind : 2;
  unsigned index : 30;
  unsigned data;
};
struct TreeSource {
  void *nodeStorage[2];
  TaggedNode *nodes;
  void *planeStorage[2];
  TaggedNode *planes;
};
struct TreeHeader {
  unsigned flags : 5;
  unsigned nodeCount : 27;
  unsigned nodeOffset, treeInfo;
  int planeCount;
  unsigned planeOffset;
};
struct CellList;
struct Bounds;
extern void Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(TreeSource *, int, int &, int &);
extern size_t Umbra_KDTree_getLUTSize(int);
extern bool Umbra_RuntimeStructBuilder_reserveHeap(PortalWriter *, size_t, unsigned);
extern bool Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize(TreeSource *, int &, unsigned *, unsigned *,
                          CellList *, const Bounds &);
static inline int treeWords(int nodes) {
  return ((nodes * 2 + 31) >> 5) +
         (static_cast<int>(Umbra_KDTree_getLUTSize(nodes)) >> 2);
}
bool Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize_RuntimeStructBuilder(TreeSource *source, PortalWriter *writer, TreeHeader *out,
                   CellList *cells, unsigned **nodeOut, unsigned **planeOut,
                   const Bounds &bounds) {
  int nodes = 0, planes = 0;
  switch (source->nodes[0].kind) {
  case 0:
    nodes = planes = 1;
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(source, 1, nodes, planes);
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(
        source,
        (source->planes[static_cast<int>(source->nodes[0].index)].index) + 1,
        nodes, planes);
    break;
  case 1:
    nodes = 1;
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(source, 1, nodes, planes);
    Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_getSize(source, (source->nodes[0].index >> 2) + 1, nodes, planes);
    break;
  case 2:
    nodes = 1;
    break;
  }
  int words = treeWords(nodes);
  size_t nodeBytes = sizeof(unsigned) * words;
  size_t planeBytes = sizeof(unsigned) * nodes;
  if (!Umbra_RuntimeStructBuilder_reserveHeap(writer, nodeBytes + planeBytes + 32, 65536))
    return false;
  unsigned *nodeData =
      static_cast<unsigned *>(writer->allocate(nodeBytes, out->nodeOffset));
  unsigned *planeData =
      static_cast<unsigned *>(writer->allocate(planeBytes, out->planeOffset));
  writer->pending = false;
  if (nodeOut)
    *nodeOut = nodeData;
  if (planeOut)
    *planeOut = planeData;
  nodes = 0;
  if (!Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize(source, nodes, nodeData, planeData, cells, bounds))
    return false;
  out->nodeCount = nodes;
  out->planeCount = nodes;
  return true;
}
}   // namespace ns_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_serialize_RuntimeStructBuilder
