// Functions of Umbra/RuntimeTomeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428ee000
namespace ns_Umbra_RuntimeTomeGenerator_makeNeighborBitvector {
namespace Umbra
{
class Allocator;

template<class T>
class Array
{
public:
    bool resize(int count);

    Allocator* allocator;
    T* data;
    int capacity;
    int size;
};

// Field names are guesses from how this function walks the links.
struct CellLink
{
    uint64_t uiUnknown00; // meaning unknown
    int target;           // cell reached through this link
    int iUnknown0C;       // meaning unknown
    int next;             // next link of the same cell, -1 ends the chain
    int iUnknown14;       // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
};

struct ExternalLink
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    int target;           // cell reached through this link
    int iUnknown1C;       // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
};

struct CellGraph
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint64_t uiUnknown28; // meaning unknown
    uint64_t uiUnknown30; // meaning unknown
    uint64_t uiUnknown38; // meaning unknown
    uint64_t uiUnknown40; // meaning unknown
    uint64_t uiUnknown48; // meaning unknown
    uint64_t uiUnknown50; // meaning unknown
    uint64_t uiUnknown58; // meaning unknown
    uint64_t uiUnknown60; // meaning unknown
    Array<CellLink> links;          // 68
    uint64_t uiUnknown80; // meaning unknown
    uint64_t uiUnknown88; // meaning unknown
    uint64_t uiUnknown90; // meaning unknown
    uint64_t uiUnknown98; // meaning unknown
    uint64_t uiUnknownA0; // meaning unknown
    uint64_t uiUnknownA8; // meaning unknown
    uint64_t uiUnknownB0; // meaning unknown
    uint64_t uiUnknownB8; // meaning unknown
    uint64_t uiUnknownC0; // meaning unknown
    Array<int> firstLink;           // C8
    Array<ExternalLink> extLinks;   // E0
    uint64_t uiUnknownF8; // meaning unknown
    uint64_t uiUnknown100; // meaning unknown
    uint64_t uiUnknown108; // meaning unknown
    uint64_t uiUnknown110; // meaning unknown
    uint64_t uiUnknown118; // meaning unknown
    uint64_t uiUnknown120; // meaning unknown
    uint64_t uiUnknown128; // meaning unknown
    uint64_t uiUnknown130; // meaning unknown
    uint64_t uiUnknown138; // meaning unknown
    uint64_t uiUnknown140; // meaning unknown
    uint64_t uiUnknown148; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    Array<int> cellBit;             // 160
};

struct TileHeader
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    uint64_t uiUnknown10; // meaning unknown
    uint64_t uiUnknown18; // meaning unknown
    uint64_t uiUnknown20; // meaning unknown
    uint32_t uiUnknown28; // meaning unknown
    uint32_t uiFlags : 5;     // meaning unknown
    uint32_t uiCellCount : 27;
};

struct TileSource
{
    uint64_t uiUnknown00; // meaning unknown
    TileHeader* header;
};
}

namespace Umbra
{
inline void setBit(unsigned int* words, int bit)
{
    words[bit >> 5] |= 1 << (bit & 31);
}
}

bool Umbra_Array_unsigned_int_reset(Umbra::Array<unsigned int>* pArray, int count); // Array<unsigned int>::reset (guess)

// Real name unknown. Sets the bit of each listed cell and, optionally, of the cells its links reach.
void Umbra_RuntimeTomeGenerator_makeNeighborBitvector(Umbra::CellGraph* graph, void* unused, Umbra::Array<int>* cells, bool followLinks,
                   Umbra::Array<unsigned int>* bits, Umbra::TileSource* source)
{
    Umbra_Array_unsigned_int_reset(bits, 0);
    if (cells->size == 0 || graph->cellBit.size == 0)
        return;

    int cellCount = source->header->uiCellCount;
    bits->resize((cellCount + 31) >> 5);
    memset(bits->data, 0, bits->size * 4);

    for (int i = 0; i < cells->size; i++)
    {
        int cell = cells->data[i];
        int link = graph->firstLink.data[cells->data[i]];
        if (cell == -1)
            continue;
        Umbra::setBit(bits->data, graph->cellBit.data[cell]);
        if (!followLinks || link >= graph->links.size)
            continue;
        for (link = graph->links.data[link].next; link != -1; link = graph->links.data[link].next)
        {
            int target;
            if (link >= graph->links.size)
                target = graph->extLinks.data[link - graph->links.size].target;
            else
                target = graph->links.data[link].target;
            Umbra::setBit(bits->data, graph->cellBit.data[target]);
        }
    }
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_makeNeighborBitvector

// @f4 0x1428ee1a0
// Recursive assignment of shape ids to the nodes of a split tree: each interior node
// partitions the id range by its split plane, leaves link their single id to the node.

struct BoxBounds
{
    float min[3];
    float max[3];

    BoxBounds() {}

    BoxBounds(const BoxBounds& other)
    {
        min[0] = other.min[0];
        min[1] = other.min[1];
        min[2] = other.min[2];
        max[0] = other.max[0];
        max[1] = other.max[1];
        max[2] = other.max[2];
    }
};

struct TreeNode
{
    BoxBounds bounds;      // 0x00
    uint8_t unknown18[0x14];
    uint32_t flags;        // 0x2c
};

struct NodeSource
{
    uint8_t unknown00[0xa0];
    uint32_t nodeTableOffset; // 0xa0: byte offset from this object to its node pointer table

    TreeNode* GetNode(int32_t index)
    {
        return reinterpret_cast<TreeNode**>(reinterpret_cast<char*>(this) + nodeTableOffset)[index];
    }
};

struct SplitTree
{
    uint8_t unknown00[8];
    uint32_t* axisBits;    // 0x08: two bits per node, 3 marks a leaf
    uint8_t unknown10[8];
    char* splitData;       // 0x18
    uint32_t splitOffset;  // 0x20
    uint8_t unknown24[4];
    int32_t splitCount;    // 0x28

    int32_t GetAxis(int32_t index)
    {
        return (axisBits[(index * 2) >> 5] >> ((index & 15) * 2)) & 3;
    }

    float GetSplit(int32_t index)
    {
        return reinterpret_cast<float*>(splitData + splitOffset)[index];
    }

    // Returns the child base index of a node.
    int32_t Umbra_KDTree_rank(int32_t index);
};

struct ShapeEntry
{
    TreeNode* node;        // 0x00
    int32_t slot;          // 0x08
    uint8_t unknown0c[0x24];
};

struct ShapeTreeBuilder
{
    uint8_t unknown00[0x70];
    ShapeEntry* entries;   // 0x70
    uint8_t unknown78[4];
    int32_t entryCount;    // 0x7c
    uint8_t unknown80[0xd0];
    int32_t* slotForNode;  // 0x150
    uint8_t unknown158[0x10];
    int32_t* nodeForSlot;  // 0x168

    BoxBounds* Umbra_RuntimeTomeGenerator_getAABBByIndex(BoxBounds* bounds, int32_t id);
    int32_t Umbra_RuntimeTomeGenerator_mapIndexToSlot(int32_t id);

    void Link(int32_t nodeIndex, int32_t slot)
    {
        nodeForSlot[slot] = nodeIndex;
        slotForNode[nodeIndex] = slot;
    }

    void Umbra_RuntimeTomeGenerator_makeOldNewMap(NodeSource* source, SplitTree* tree, int32_t nodeIndex, int32_t* ids, int32_t count,
                       const BoxBounds* bounds);
};

void ShapeTreeBuilder::Umbra_RuntimeTomeGenerator_makeOldNewMap(NodeSource* source, SplitTree* tree, int32_t nodeIndex, int32_t* ids,
                                     int32_t count, const BoxBounds* bounds)
{
    int32_t axis = tree->GetAxis(nodeIndex);
    TreeNode* node = source->GetNode(nodeIndex);
    BoxBounds shapeBounds;

    if (axis == 3)
    {
        if (count == 1)
        {
            if (ids[0] >= entryCount)
            {
                if (!(node->flags & 2))
                    return;

                BoxBounds nodeBounds = node->bounds;
                const BoxBounds* found = Umbra_RuntimeTomeGenerator_getAABBByIndex(&shapeBounds, ids[0]);
                if (found->min[0] == nodeBounds.min[0] && found->min[1] == nodeBounds.min[1] &&
                    found->min[2] == nodeBounds.min[2] && found->max[0] == nodeBounds.max[0] &&
                    found->max[1] == nodeBounds.max[1] && found->max[2] == nodeBounds.max[2])
                {
                    Link(nodeIndex, Umbra_RuntimeTomeGenerator_mapIndexToSlot(ids[0]));
                }
            }
            else if (node == entries[ids[0]].node)
            {
                Link(nodeIndex, entries[ids[0]].slot);
            }
        }
        return;
    }

    float split;
    if (nodeIndex < tree->splitCount)
        split = tree->GetSplit(nodeIndex);
    else
        split = (bounds->max[axis] + bounds->min[axis]) * 0.5f;

    BoxBounds lowBounds(*bounds);
    BoxBounds highBounds(*bounds);
    lowBounds.max[axis] = split;
    highBounds.min[axis] = split;

    int32_t i = 0;
    int32_t lowCount = 0;
    for (; i < count; ++i)
    {
        Umbra_RuntimeTomeGenerator_getAABBByIndex(&shapeBounds, ids[i]);
        if (split >= shapeBounds.max[axis])
        {
            if (i != lowCount)
            {
                int32_t swapped = ids[i];
                ids[i] = ids[lowCount];
                ids[lowCount] = swapped;
            }
            ++lowCount;
        }
        else if (shapeBounds.min[axis] >= split)
        {
            continue;
        }
        else
        {
            if (ids[i] < entryCount && node == entries[ids[i]].node)
                Link(nodeIndex, entries[ids[i]].slot);

            int32_t removed = ids[i];
            ids[i] = ids[count - 1];
            ids[count - 1] = removed;
            --count;
            --i;
        }
    }

    Umbra_RuntimeTomeGenerator_makeOldNewMap(source, tree, tree->Umbra_KDTree_rank(nodeIndex) * 2 - 1, ids, lowCount, &lowBounds);
    Umbra_RuntimeTomeGenerator_makeOldNewMap(source, tree, tree->Umbra_KDTree_rank(nodeIndex) * 2, &ids[lowCount], count - lowCount, &highBounds);
}

// @f4 0x1428ee5e0
namespace ns_Umbra_RuntimeTomeGenerator_makeTopLevel {
namespace Umbra {
using ::Umbra::OutOfMemoryException;
class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* name) = 0;
    virtual void deallocate(void* storage) = 0;
};
static inline void* allocateMemory(Allocator* allocator, size_t bytes) {
    void* memory = allocator->allocate(bytes, 0);
    if (!memory)
        throw OutOfMemoryException();
    return memory;
}
extern Allocator* getAllocator();

struct Vector3 {
    float x, y, z;
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

template<class T> static inline const T& minValue(const T& a, const T& b) { return a <= b ? a : b; }
template<class T> static inline const T& maxValue(const T& a, const T& b) { return a >= b ? a : b; }

static __forceinline Vector3 minVector(const Vector3& a, const Vector3& b) {
    return Vector3(minValue(a.x, b.x), minValue(a.y, b.y), minValue(a.z, b.z));
}

static __forceinline Vector3 maxVector(const Vector3& a, const Vector3& b) {
    return Vector3(maxValue(a.x, b.x), maxValue(a.y, b.y), maxValue(a.z, b.z));
}

struct AABB {
    Vector3 low, high;
    __forceinline void grow(const AABB& box) {
        low = minVector(low, box.low);
        high = maxVector(high, box.high);
    }
    bool isValid() const {
        return high.x >= low.x && high.y >= low.y && high.z >= low.z;
    }
};

struct AllocationHeader {
    int count;
    char alignment[12];
};

template<class T> class Array {
public:
    Allocator* allocator;
    T* data;
    int capacity, count;
    bool resize(int size);

    void reset(Allocator* owner) {
        allocator = owner;
        if (!allocator)
            allocator = getAllocator();
        if (capacity < 0) {
            AllocationHeader* header = static_cast<AllocationHeader*>(allocator->allocate(sizeof(AllocationHeader), 0));
            if (!header)
                throw OutOfMemoryException();
            header->count = 0;
            T* replacement = reinterpret_cast<T*>(header + 1);
            capacity = 0;
            if (replacement) {
                if (data) {
                    Allocator* storageAllocator = allocator;
                    AllocationHeader* block = reinterpret_cast<AllocationHeader*>(data) - 1;
                    storageAllocator->deallocate(block);
                }
                data = replacement;
            }
        }
        count = 0;
    }
};

template<class Owner> class RuntimeSpatialSubdivision {
public:
    struct Node { unsigned kind; int payload; };
    struct KDSplit { unsigned kind; float plane; };
    struct Constructor {
        RuntimeSpatialSubdivision* tree;
        Constructor* parent;
        int index;
        Constructor() : tree(0), parent(0), index(0) {}
    };
    Owner* context;
    Array<Node> nodes;
    Array<KDSplit> splits;
    int highest;
    void initialize(Allocator* allocator, Constructor& root) {
        highest = -1;
        nodes.reset(allocator);
        splits.reset(allocator);
        RuntimeSpatialSubdivision* tree = this;
        int old = nodes.count;
        if (old < 1) {
            if (!nodes.resize(1))
                tree = 0;
            else {
                int count = nodes.count;
                Node* base = nodes.data;
                memset(base + old, 0, (count - old) * sizeof(unsigned));
            }
        }
        root.tree = tree;
        root.parent = 0;
        root.index = 0;
    }
};

class ImpTome {
    char header[0x14];
public:
    AABB bounds;
};

class RuntimeTomeGenerator {
    Allocator* allocator;
    char inputConfiguration[0x50];
    const ImpTome** tomes;
    int numTomes;
    char inputArrays[0x1c];
    AABB bounds, generatedBounds;
    char generationState[0x1b8];
    int error;
    typedef RuntimeSpatialSubdivision<Allocator> Tree;
    bool constructTopLevel(Tree::Constructor&, const AABB&, int* entries, int count, unsigned faces);
    bool makeTopLevel(Tree& tree);
};

// src: PDB 1.10.155
bool RuntimeTomeGenerator::makeTopLevel(Tree& tree) {
    int* entries = 0;
    try {
        for (int i = 0; i < numTomes; ++i) {
            AABB box = tomes[i]->bounds;
            generatedBounds.grow(box);
        }
        if (bounds.isValid()) {
            bounds.low.x = floorf(bounds.low.x);
            bounds.low.y = floorf(bounds.low.y);
            bounds.low.z = floorf(bounds.low.z);
            bounds.high.x = ceilf(bounds.high.x);
            bounds.high.y = ceilf(bounds.high.y);
            bounds.high.z = ceilf(bounds.high.z);
            generatedBounds.grow(bounds);
        }
        Tree::Constructor root;
        tree.initialize(allocator, root);
        Allocator* owner = allocator;
        entries = static_cast<int*>(allocateMemory(owner, sizeof(int) * numTomes));
        int count = 0;
        for (int i = 0; i < numTomes; ++i)
            entries[count++] = i;
        bool built = constructTopLevel(root, generatedBounds, entries, count, 63);
        allocator->deallocate(entries);
        if (!built) {
            if (!error)
                error = 5;
            return false;
        }
    } catch (OutOfMemoryException) {
        if (entries)
            allocator->deallocate(entries);
        throw;
    }
    return true;
}
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_makeTopLevel

// @f4 0x1428eead0
namespace ns_Umbra_RuntimeTomeGenerator_mapIndexToSlot {
struct Entry {
    char pad00[0x18];
    uint32_t value;  // 18
    char pad1c[0x14];
};
struct First {
    char pad00[8];
    uint32_t value;  // 08
    char pad0c[0x24];
};
struct Object {
    char pad00[0x70];
    First* first;   // 70
    char pad78[4];
    int32_t split;            // 7C
    char pad80[0x68];
    Entry* second;  // E8
};

// The value of entry index: from the first table below the split, else from the second.
uint32_t Umbra_RuntimeTomeGenerator_mapIndexToSlot(Object* object, int index)
{
    int split = object->split;
    if (index >= split) {
        return object->second[index - split].value;
    }
    return object->first[index].value;
}
}   // namespace ns_Umbra_RuntimeTomeGenerator_mapIndexToSlot
